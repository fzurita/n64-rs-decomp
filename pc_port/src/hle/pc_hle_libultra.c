/* pc_hle_libultra.c — LP64-safe 4B-guest-struct libultra 2.0I HLE for RS64.
 *
 * Replaces the ~20 RS64 main/libultra/ul20i/*.c & io/pfs*.c TUs that include
 * raw-pointer ultralib/PR headers (where sizeof(void*)==8 on LP64 would corrupt
 * 4-byte N64 guest structs in RAM). Every guest struct accessed here uses
 * explicit 4-byte guest VA fields matching the exact N64 ILP32 memory layout.
 */
#include "pc_guestmem.h"
#include "pc_hle.h"
#include "pc_persistence.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REG32(va) (*(volatile uint32_t *)(uintptr_t)(va))

static inline void *u32_to_ptr(uint32_t va) { return (void *)(uintptr_t)va; }
static inline uint32_t ptr_to_u32(const void *p) { return (uint32_t)(uintptr_t)p; }

/* ---------------- Guest 4B libultra struct layouts ----------------------- */
typedef struct {
    int32_t  active;
    uint32_t thread;
    uint32_t cmdQueue;
    uint32_t evtQueue;
    uint32_t acsQueue;
    uint32_t dma;
    uint32_t edma;
} GuestOSDevMgr;

typedef struct {
    uint32_t next;
    uint32_t prev;
    uint64_t interval;
    uint64_t value;
    uint32_t mq;
    uint32_t msg;
} GuestOSTimer;

typedef struct {
    uint16_t state;
    uint16_t retraceCount;
    uint32_t framep;
    uint32_t modep;
    uint32_t control;
    uint32_t msgq;
    uint32_t msg;
    uint32_t x_factor;
    uint32_t x_offset_pad;
    uint32_t x_scale;
    uint32_t y_factor;
    uint32_t y_offset_pad;
    uint32_t y_scale;
} GuestOSViContext;
_Static_assert(sizeof(GuestOSViContext) == 0x30, "GuestOSViContext must match N64 __OSViContext (0x30 B)");

typedef struct {
    uint32_t type;
    uint32_t flags;
    uint32_t ucode_boot;
    uint32_t ucode_boot_size;
    uint32_t ucode;
    uint32_t ucode_size;
    uint32_t ucode_data;
    uint32_t ucode_data_size;
    uint32_t dram_stack;
    uint32_t dram_stack_size;
    uint32_t output_buff;
    uint32_t output_buff_size;
    uint32_t data_ptr;
    uint32_t data_size;
    uint32_t yield_data_ptr;
    uint32_t yield_data_size;
} GuestOSTask;

typedef struct {
    int32_t  status;
    uint32_t queue;
    int32_t  channel;
    uint8_t  id[32];
    uint8_t  label[32];
    int32_t  version;
    int32_t  dir_size;
    int32_t  inode_table;
    int32_t  minode_table;
    int32_t  dir_table;
    int32_t  inode_start_page;
    uint8_t  banks;
    uint8_t  activebank;
} GuestOSPfs;

typedef struct {
    uint16_t type;
    uint8_t  status;
    uint8_t  errnum;
} GuestOSContStatus;

/* External guest symbols bound by data_symbols.S */
extern GuestOSDevMgr __osPiDevMgr;
extern GuestOSDevMgr __osViDevMgr;
extern uint32_t __osViCurr;
extern uint32_t __osViNext;
extern uint32_t __osTimerList;
extern uint32_t __osBaseCounter;
extern uint64_t __osCurrentTime;
extern int osGetCount(void);
extern uint32_t __osPiAccessQueue;
extern uint32_t piEventQueue;
extern uint32_t osMemSize;
extern uint32_t osTvType;
extern uint8_t __osEepromTimerQ[0x18];
extern uint32_t __osEepromTimerMsg;

/* External matched / HLE functions */
extern void osCreateMesgQueue(void *mq, void *buf, int32_t cnt);
extern int32_t osSendMesg(void *mq, void *msg, int32_t flags);
extern int32_t osRecvMesg(void *mq, void *msg, int32_t flags);
extern void osSetEventMesg(uint32_t event, void *mq, void *msg);
extern void osCreateThread(void *t, int32_t id, void (*entry)(void *), void *arg, void *sp, int32_t pri);
extern void osStartThread(void *t);
extern void __osDevMgrMain(void *arg);
extern int32_t __osPiRawStartDma(int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size);
extern int32_t osEPiRawStartDma(void *pihandle, int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size);
extern int32_t __osSpRawStartDma(int32_t dir, uint32_t spAddr, void *dramAddr, uint32_t size);
extern int32_t __osSpDeviceBusy(void);
extern int32_t __osSpSetPc(uint32_t pc);
extern void __osSpSetStatus(uint32_t status);
extern uint32_t os_disable_interrupts(void);
extern uint32_t os_enable_interrupts(uint32_t mask);
extern void __osPiCreateAccessQueue(void);
extern void __osViInit(void);
extern int32_t __osSiRawStartDma(int32_t dir, void *dramAddr);
extern void __osSiGetAccess(void);
extern void __osSiRelAccess(void);

/* ---------------- osVirtualToPhysical ------------------------------------ */
uint32_t osVirtualToPhysical(void *vaddr)
{
    uint32_t va = ptr_to_u32(vaddr);
    if (va >= 0x80000000u && va < 0xC0000000u)
        return va & 0x1FFFFFFFu;
    return va;
}

/* ---------------- osInitialize ------------------------------------------- */
static GuestOSTimer s_base_timer;

void __osTimerServicesInit(void)
{
    __osCurrentTime = 0;
    __osBaseCounter = (uint32_t)osGetCount();
    s_base_timer.next = ptr_to_u32(&s_base_timer);
    s_base_timer.prev = ptr_to_u32(&s_base_timer);
    s_base_timer.interval = 0;
    s_base_timer.value = 0;
    s_base_timer.mq = 0;
    s_base_timer.msg = 0;
    __osTimerList = ptr_to_u32(&s_base_timer);
}

void osInitialize(void)
{
    if (osMemSize == 0)
        osMemSize = 0x00800000u; /* 8 MiB Expansion Pak */
    /* Match authentic libultra initialize.c:106 (`osClockRate = osClockRate * 3 / 4`):
     * ROM .data initializes g_os_clock_rate_box (0x800300A4) to 62,500,000 Hz, and
     * COP0 Count / osGetTime() runs at 46,875,000 Hz (3/4 of 62.5 MHz). */
    if (REG32(0x800300A4u) == 62500000u)
        REG32(0x800300A4u) = 46875000u;
    __osTimerServicesInit();
    __osViInit();
    /* Ensure SP starts halted */
    REG32(0xA4040010u) = 0x00000001u;
}

/* ---------------- Timers ------------------------------------------------- */
#include <pthread.h>
static pthread_mutex_t s_timer_mtx = PTHREAD_MUTEX_INITIALIZER;

void __osSetTimerIntr(uint64_t tim)
{
    (void)tim;
}

uint64_t __osInsertTimer(void *t_in)
{
    GuestOSTimer *t = (GuestOSTimer *)t_in;
    pthread_mutex_lock(&s_timer_mtx);
    if (__osTimerList == 0)
        __osTimerServicesInit();
    uint32_t head_va = __osTimerList;
    GuestOSTimer *head = (GuestOSTimer *)u32_to_ptr(head_va);
    t->next = head->next;
    t->prev = head_va;
    ((GuestOSTimer *)u32_to_ptr(head->next))->prev = ptr_to_u32(t);
    head->next = ptr_to_u32(t);
    uint64_t val = t->value;
    pthread_mutex_unlock(&s_timer_mtx);
    return val;
}

uint64_t osGetTime(void)
{
    pthread_mutex_lock(&s_timer_mtx);
    uint32_t tmptime = (uint32_t)osGetCount();
    uint32_t elapse = tmptime - __osBaseCounter;
    /* Guard against cross-thread counter jitter; cap sub-field delta to <2 VI fields. */
    if (elapse > 1562500u)
        elapse = 0u;
    uint64_t res = __osCurrentTime + (uint64_t)elapse;
    pthread_mutex_unlock(&s_timer_mtx);
    return res;
}

void pc_hle_timers_tick(uint64_t delta_counts)
{
    pthread_mutex_lock(&s_timer_mtx);
    __osCurrentTime += delta_counts;
    __osBaseCounter = (uint32_t)osGetCount();
    if (delta_counts == 0 || __osTimerList == 0) {
        pthread_mutex_unlock(&s_timer_mtx);
        return;
    }
    uint32_t head_va = __osTimerList;
    GuestOSTimer *head = (GuestOSTimer *)u32_to_ptr(head_va);
    uint32_t cur_va = head->next;
    /* Collect expired timers first, then fire outside lock */
    uint32_t fire_mq[16];
    uint32_t fire_msg[16];
    int nfire = 0;
    int guard = 0;
    while (cur_va != 0 && cur_va != head_va && guard++ < 64) {
        GuestOSTimer *t = (GuestOSTimer *)u32_to_ptr(cur_va);
        uint32_t next_va = t->next;
        if (t->value <= delta_counts) {
            if (t->mq != 0 && nfire < 16) {
                fire_mq[nfire] = t->mq;
                fire_msg[nfire] = t->msg;
                nfire++;
            }
            if (t->interval != 0) {
                t->value = t->interval;
            } else {
                /* Unlink one-shot timer */
                ((GuestOSTimer *)u32_to_ptr(t->prev))->next = t->next;
                ((GuestOSTimer *)u32_to_ptr(t->next))->prev = t->prev;
                t->next = t->prev = 0;
            }
        } else {
            t->value -= delta_counts;
        }
        cur_va = next_va;
    }
    pthread_mutex_unlock(&s_timer_mtx);
    for (int i = 0; i < nfire; i++) {
        osSendMesg(u32_to_ptr(fire_mq[i]), u32_to_ptr(fire_msg[i]), 0);
    }
}

void __osTimerInterrupt(void)
{
    pc_hle_timers_tick(781250ull);
}

/* ---------------- PI Manager --------------------------------------------- */
static uint32_t s_pi_evt_buf[2];
static uint8_t s_pi_thread[0x1B8];
static uint8_t s_pi_stack[0x400];

void osCreatePiManager(int32_t pri, void *cmdQ, void *cmdBuf, int32_t cmdMsgCnt)
{
    uint32_t mask = os_disable_interrupts();
    if (__osPiDevMgr.active) {
        os_enable_interrupts(mask);
        return;
    }
    osCreateMesgQueue(cmdQ, cmdBuf, cmdMsgCnt);
    osCreateMesgQueue(&piEventQueue, s_pi_evt_buf, 1);
    __osPiCreateAccessQueue();
    osSetEventMesg(8 /* OS_EVENT_PI */, &piEventQueue, (void *)0x22222222u);
    __osPiDevMgr.active = 1;
    __osPiDevMgr.thread = ptr_to_u32(s_pi_thread);
    __osPiDevMgr.cmdQueue = ptr_to_u32(cmdQ);
    __osPiDevMgr.evtQueue = ptr_to_u32(&piEventQueue);
    __osPiDevMgr.acsQueue = ptr_to_u32(&__osPiAccessQueue);
    __osPiDevMgr.dma = ptr_to_u32((const void *)__osPiRawStartDma);
    __osPiDevMgr.edma = ptr_to_u32((const void *)osEPiRawStartDma);
    osCreateThread(s_pi_thread, 0, __osDevMgrMain, &__osPiDevMgr,
                   s_pi_stack + sizeof(s_pi_stack), pri);
    osStartThread(s_pi_thread);
    os_enable_interrupts(mask);
}

void *osPiGetCmdQueue(void)
{
    if (!__osPiDevMgr.active)
        return NULL;
    return u32_to_ptr(__osPiDevMgr.cmdQueue);
}

int pc_state_pimgr_rw(int save, void *buf, unsigned int *io_len)
{
    (void)save; (void)buf;
    if (io_len) *io_len = 0;
    return 0;
}

/* ---------------- VI Manager & Context Swap ------------------------------ */
static uint8_t s_vi_evt_q[0x18];
static uint32_t s_vi_evt_buf[8];
static uint8_t s_vi_thread[0x1B8];
static uint8_t s_vi_stack[0x400];

static void rs_vi_mgr_main(void *arg)
{
    (void)arg;
    /* VI retrace is driven deterministically by boot_main.c's virtual-tick
     * poller calling __osViSwapContext + posting vc->msgq on retraceCount==0.
     * Park this thread cleanly on its event queue. */
    for (;;) {
        uint32_t msg = 0;
        osRecvMesg(s_vi_evt_q, &msg, 1);
    }
}

void osCreateViManager(int32_t pri)
{
    uint32_t mask = os_disable_interrupts();
    if (__osViDevMgr.active) {
        os_enable_interrupts(mask);
        return;
    }
    __osViInit();
    osCreateMesgQueue(s_vi_evt_q, s_vi_evt_buf, 8);
    __osViDevMgr.active = 1;
    __osViDevMgr.thread = ptr_to_u32(s_vi_thread);
    __osViDevMgr.cmdQueue = ptr_to_u32(s_vi_evt_q);
    __osViDevMgr.evtQueue = ptr_to_u32(s_vi_evt_q);
    __osViDevMgr.acsQueue = 0;
    __osViDevMgr.dma = 0;
    __osViDevMgr.edma = 0;
    osCreateThread(s_vi_thread, 0, rs_vi_mgr_main, &__osViDevMgr,
                   s_vi_stack + sizeof(s_vi_stack), pri);
    osStartThread(s_vi_thread);
    os_enable_interrupts(mask);
}

void __osViSwapContext(void)
{
    if (__osViNext == 0 || __osViCurr == 0)
        return;
    GuestOSViContext *vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    GuestOSViContext *vc = (GuestOSViContext *)u32_to_ptr(__osViCurr);

    /* Update VI hardware shadow registers for pc_gfx / RT64 */
    uint32_t origin = vn->framep ? (vn->framep & 0x1FFFFFFFu) : 0u;
    if (vn->modep != 0) {
        const uint32_t *mode = (const uint32_t *)u32_to_ptr(vn->modep);
        /* OSViMode: +0 type, +4 ctrl(1), +8 width(2), +12 burst(3), +16 vSync(4),
         * +20 hSync(5), +24 leap(6), +28 hStart(7), +32 xScale(8), +36 vCurrent(9),
         * +40 fld0.origin(10), +44 fld0.yScale(11), +48 fld0.vStart(12), +52 fld0.vBurst(13).
         * Libultra adds fldRegs[field].origin (1 scanline) to framep; RT64 subtracts
         * width*pixelBytes to recover SETCIMG fbAddress. */
        uint32_t ctrl = vn->control ? vn->control : mode[1];
        uint32_t width = mode[2];
        uint32_t yScale = mode[11];
        uint32_t pixBytes = ((ctrl & 3u) == 3u) ? 4u : 2u;
        /* Factor 5's interlaced dupFb mode sets comRegs.width = 2 * fbWidth,
         * fld0.origin = fbWidth * pixBytes, and halves yScale. Normalize back
         * to progressive fbWidth so RT64 matches SETCIMG width and origin. */
        if (width != 0 && mode[10] != 0 && width * pixBytes == mode[10] * 2u) {
            width >>= 1;
            yScale = (yScale & 0xFFFF0000u) | (((yScale & 0xFFFFu) << 1) & 0xFFFFu);
        }
        if (origin != 0)
            origin += mode[10];
        REG32(0xA4400000u) = ctrl;     /* VI_STATUS */
        if (width != 0)
            REG32(0xA4400008u) = width; /* VI_WIDTH */
        REG32(0xA4400014u) = mode[3];  /* VI_BURST / TIMING */
        REG32(0xA4400018u) = mode[4];  /* VI_V_SYNC */
        REG32(0xA440001Cu) = mode[5];  /* VI_H_SYNC */
        REG32(0xA4400020u) = mode[6];  /* VI_LEAP */
        REG32(0xA4400024u) = mode[7];  /* VI_H_START */
        REG32(0xA4400028u) = mode[12]; /* VI_V_START */
        REG32(0xA440002Cu) = mode[13]; /* VI_V_BURST */
        REG32(0xA4400030u) = mode[8];  /* VI_X_SCALE */
        REG32(0xA4400034u) = yScale;   /* VI_Y_SCALE */
    }
    if (origin != 0)
        REG32(0xA4400004u) = origin; /* VI_ORIGIN */
    vn->state = (uint16_t)((vn->state & ~0x0010u) | 0x0008u);
    uint32_t tmp = __osViCurr;
    __osViCurr = __osViNext;
    __osViNext = tmp;
    /* Match real libultra viswapcontext.c (*__osViNext = *__osViCurr) so
     * msgq, msg, retraceCount, framep, modep, control, and x/y scale persist
     * across every VI field instead of dropping alternate VI retraces. */
    vc = (GuestOSViContext *)u32_to_ptr(__osViCurr);
    vn = (GuestOSViContext *)u32_to_ptr(__osViNext);
    *vn = *vc;
}

void *__osViGetCurrentContext(void)
{
    return u32_to_ptr(__osViCurr);
}

int pc_state_vimgr_rw(int save, void *buf, unsigned int *io_len)
{
    (void)save; (void)buf;
    if (io_len) *io_len = 0;
    return 0;
}

int pc_state_timerintr_rw(int save, void *buf, unsigned int *io_len)
{
    (void)save; (void)buf;
    if (io_len) *io_len = 0;
    return 0;
}

/* ---------------- osSpTaskLoad (4B GuestOSTask) -------------------------- */
void osSpTaskLoad(void *tp_in)
{
    GuestOSTask tmp;
    GuestOSTask *tp = (GuestOSTask *)tp_in;
    memcpy(&tmp, tp, sizeof(GuestOSTask));

    /* Convert KSEG0/KUSEG pointers in OSTask copy to physical addresses */
    if (tmp.ucode_boot)       tmp.ucode_boot       = osVirtualToPhysical(u32_to_ptr(tmp.ucode_boot));
    if (tmp.ucode)            tmp.ucode            = osVirtualToPhysical(u32_to_ptr(tmp.ucode));
    if (tmp.ucode_data)       tmp.ucode_data       = osVirtualToPhysical(u32_to_ptr(tmp.ucode_data));
    if (tmp.dram_stack)       tmp.dram_stack       = osVirtualToPhysical(u32_to_ptr(tmp.dram_stack));
    if (tmp.output_buff)      tmp.output_buff      = osVirtualToPhysical(u32_to_ptr(tmp.output_buff));
    if (tmp.output_buff_size) tmp.output_buff_size = osVirtualToPhysical(u32_to_ptr(tmp.output_buff_size));
    if (tmp.data_ptr)         tmp.data_ptr         = osVirtualToPhysical(u32_to_ptr(tmp.data_ptr));
    if (tmp.yield_data_ptr)   tmp.yield_data_ptr   = osVirtualToPhysical(u32_to_ptr(tmp.yield_data_ptr));

    while (__osSpDeviceBusy()) {}
    /* OS_WRITE = 1 (DRAM -> SP DMEM+0xFC0) */
    __osSpRawStartDma(1, 0x04000FC0u, &tmp, sizeof(GuestOSTask));
    while (__osSpDeviceBusy()) {}
    /* Load ucode_boot into SP IMEM+0x000 */
    if (tmp.ucode_boot && tmp.ucode_boot_size) {
        uint32_t bsz = tmp.ucode_boot_size;
        if (bsz > 0x1000u) bsz = 0xD0u;
        __osSpRawStartDma(1, 0x04001000u, u32_to_ptr(0x80000000u | tmp.ucode_boot), bsz);
        while (__osSpDeviceBusy()) {}
    }
    __osSpSetPc(0x04001000u);
}

/* ---------------- Controllers, EEPROM, Controller Pak, Rumble ------------ */
/* Guest PIF buffer used by matched contreaddata.c / contquery.c / conteepprobe.c */
extern uint8_t __osContPifRam[64] __attribute__((weak));
extern uint8_t __osMaxControllers;

int32_t osContInit(void *mq, uint8_t *bitpattern, void *data_in)
{
    (void)mq;
    __osMaxControllers = 4;
    osCreateMesgQueue(__osEepromTimerQ, &__osEepromTimerMsg, 1);
    GuestOSContStatus *st = (GuestOSContStatus *)data_in;
    if (bitpattern) *bitpattern = 0x01; /* Controller 1 plugged in */
    if (st) {
        memset(st, 0, sizeof(GuestOSContStatus) * 4);
        st[0].type = 0x0005u;  /* CONT_TYPE_NORMAL */
        st[0].status = 0x01u;  /* CONT_CARD_ON */
        st[0].errnum = 0;
        for (int i = 1; i < 4; i++) {
            st[i].type = 0;
            st[i].status = 0;
            st[i].errnum = 0x08u; /* CONT_NO_RESPONSE_ERROR */
        }
    }
    return 0;
}

void __osContGetInitData(uint8_t *pattern, void *data_in)
{
    osContInit(NULL, pattern, data_in);
}

void __osPackRequestData(uint8_t cmd)
{
    (void)cmd;
}

int32_t __osEepStatus(void *mq, void *data_in)
{
    (void)mq;
    GuestOSContStatus *st = (GuestOSContStatus *)data_in;
    if (st) {
        st->type = 0x8000u; /* 4K EEPROM */
        st->status = 0;
        st->errnum = 0;
    }
    return 0;
}

static uint8_t s_eep_mem[2048];
static int s_eep_mem_inited;

static void rs_eep_ensure_init(void)
{
    if (s_eep_mem_inited) return;
    s_eep_mem_inited = 1;
    memset(s_eep_mem, 0, sizeof(s_eep_mem));
    if (pc_persist_eep_enabled()) {
        uint32_t nblks = pc_persist_eep_size() / 8u;
        if (nblks > 256u) nblks = 256u;
        pc_persist_reset_busy();
        for (uint32_t blk = 0; blk < nblks; blk++) {
            pc_persist_eep_read((uint8_t)blk, s_eep_mem + blk * 8u);
        }
    }
}

int32_t osEepromRead(void *mq, uint8_t address, uint8_t *buffer)
{
    (void)mq;
    if (!buffer) return -1;
    rs_eep_ensure_init();
    if (pc_persist_eep_enabled()) {
        pc_persist_reset_busy();
        if (pc_persist_eep_read(address, buffer) == 0) {
            memcpy(s_eep_mem + ((size_t)address * 8u), buffer, 8);
            return 0;
        }
    }
    memcpy(buffer, s_eep_mem + ((size_t)address * 8u), 8);
    return 0;
}

int32_t osEepromWrite(void *mq, uint8_t address, uint8_t *buffer)
{
    (void)mq;
    if (!buffer) return -1;
    rs_eep_ensure_init();
    memcpy(s_eep_mem + ((size_t)address * 8u), buffer, 8);
    if (pc_persist_eep_enabled()) {
        /* RS64 HLEs osEepromWrite directly without low-level PIF status polling;
         * clear the synthetic PIF busy counter so multi-block osEepromLongWrite
         * persists every block instead of dropping blocks 1..63 as "busy". */
        pc_persist_reset_busy();
        pc_persist_eep_write(address, buffer);
    }
    return 0;
}

int32_t __osContRamRead(void *mq, int32_t channel, uint16_t address, uint8_t *buffer)
{
    (void)mq; (void)channel; (void)address;
    if (buffer) memset(buffer, 0, 32);
    return 0;
}

int32_t __osContRamWrite(void *mq, int32_t channel, uint16_t address, uint8_t *buffer, int32_t force)
{
    (void)mq; (void)channel; (void)address; (void)buffer; (void)force;
    return 0;
}

int32_t osMotorInit(void *mq, void *pfs, int32_t channel)
{
    (void)mq; (void)pfs; (void)channel;
    return 11; /* PFS_ERR_DEVICE: no rumble pak by default */
}

int32_t __osMotorAccess(void *pfs, int32_t flag)
{
    (void)pfs; (void)flag;
    return 0;
}

int32_t osPfsInitPak(void *mq, void *pfs, int32_t channel)
{
    (void)mq; (void)pfs; (void)channel;
    return 1; /* PFS_ERR_NOPACK: RS64 saves to EEPROM */
}
int32_t osPfsChecker(void *pfs) { (void)pfs; return 1; }
int32_t osPfsFindFile(void *pfs, uint16_t company, uint32_t game, uint8_t *name, uint8_t *ext, int32_t *file_no)
{ (void)pfs; (void)company; (void)game; (void)name; (void)ext; if (file_no) *file_no = -1; return 5; }
int32_t osPfsAllocateFile(void *pfs, uint16_t company, uint32_t game, uint8_t *name, uint8_t *ext, int32_t size, int32_t *file_no)
{ (void)pfs; (void)company; (void)game; (void)name; (void)ext; (void)size; (void)file_no; return 1; }
int32_t osPfsDeleteFile(void *pfs, uint16_t company, uint32_t game, uint8_t *name, uint8_t *ext)
{ (void)pfs; (void)company; (void)game; (void)name; (void)ext; return 1; }
int32_t osPfsFreeBlocks(void *pfs, int32_t *bytes) { (void)pfs; if (bytes) *bytes = 0; return 1; }
int32_t osPfsReadWriteFile(void *pfs, int32_t file_no, uint8_t flag, int32_t offset, int32_t size, uint8_t *data)
{ (void)pfs; (void)file_no; (void)flag; (void)offset; (void)size; (void)data; return 1; }
int32_t osPfsRepairId(void *pfs) { (void)pfs; return 1; }
int32_t __osPfsSelectBank(void *pfs, uint8_t bank) { (void)pfs; (void)bank; return 1; }
int32_t __osPfsGetStatus(void *mq, int32_t channel) { (void)mq; (void)channel; return 1; }
int32_t __osGetId(void *pfs) { (void)pfs; return 1; }
int32_t __osCheckId(void *pfs) { (void)pfs; return 1; }
int32_t __osCheckPackId(void *pfs, void *id) { (void)pfs; (void)id; return 1; }
int32_t __osRepairPackId(void *pfs, void *badid, void *newid) { (void)pfs; (void)badid; (void)newid; return 1; }
int32_t __osPfsRWInode(void *pfs, void *inode, uint8_t flag, uint8_t bank) { (void)pfs; (void)inode; (void)flag; (void)bank; return 1; }
uint16_t __osSumcalc(uint8_t *ptr, int32_t length) { uint32_t s = 0; while (length-- > 0) s += *ptr++; return (uint16_t)s; }
int32_t __osIdCheckSum(uint16_t *ptr, uint16_t *csum, uint16_t *icsum) { (void)ptr; if (csum) *csum = 0; if (icsum) *icsum = 0; return 0; }
int32_t __osPfsDeclearPage(void *pfs, void *inode, int32_t file_size, int32_t *first_page, uint8_t bank, int32_t *decleared, int32_t *last_page)
{ (void)pfs; (void)inode; (void)file_size; (void)first_page; (void)bank; (void)decleared; (void)last_page; return 1; }
int32_t __osPfsReleasePages(void *pfs, void *inode, uint8_t start_page, uint8_t bank, void *last_page)
{ (void)pfs; (void)inode; (void)start_page; (void)bank; (void)last_page; return 1; }
