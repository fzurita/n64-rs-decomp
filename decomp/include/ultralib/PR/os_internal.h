#ifndef _OS_INTERNAL_H_
#define _OS_INTERNAL_H_

/* Clean-room N64 OS ABI type, constant, and prototype definitions. */

#include <PR/ultratypes.h>
#include <PR/R4300.h>
#include <PR/os_version.h>

/* ---- Basic OS scalar types ---- */
typedef s32   OSPri;
typedef s32   OSId;
typedef u64   OSTime;
typedef void *OSMesg;
typedef u32   OSEvent;
typedef u32   OSIntMask;
typedef u32   OSHWIntr;

/* ---- Thread priorities & states ---- */
#define OS_PRIORITY_IDLE       0
#define OS_PRIORITY_APPMAX     127
#define OS_PRIORITY_SIMGR      140
#define OS_PRIORITY_PIMGR      150
#define OS_PRIORITY_RMON       250
#define OS_PRIORITY_VIMGR      254
#define OS_PRIORITY_MAX        255

#define OS_STATE_STOPPED       1
#define OS_STATE_RUNNABLE      2
#define OS_STATE_RUNNING       4
#define OS_STATE_WAITING       8

#define OS_PIM_STACKSIZE       4096
#define OS_VIM_STACKSIZE       4096

/* ---- Messages & Events ---- */
#define OS_MESG_NOBLOCK        0
#define OS_MESG_BLOCK          1
#define OS_MESG_PRI_NORMAL     0
#define OS_MESG_PRI_HIGH       1

#define OS_MESG_TYPE_BASE      10
#define OS_MESG_TYPE_LOOPBACK  (OS_MESG_TYPE_BASE + 0)
#define OS_MESG_TYPE_DMAREAD   (OS_MESG_TYPE_BASE + 1)
#define OS_MESG_TYPE_DMAWRITE  (OS_MESG_TYPE_BASE + 2)
#define OS_MESG_TYPE_VRETRACE  (OS_MESG_TYPE_BASE + 3)
#define OS_MESG_TYPE_COUNTER   (OS_MESG_TYPE_BASE + 4)
#define OS_MESG_TYPE_EDMAREAD  (OS_MESG_TYPE_BASE + 5)
#define OS_MESG_TYPE_EDMAWRITE (OS_MESG_TYPE_BASE + 6)

#define OS_NUM_EVENTS          23
#define OS_EVENT_SW1           0
#define OS_EVENT_SW2           1
#define OS_EVENT_CART          2
#define OS_EVENT_COUNTER       3
#define OS_EVENT_SP            4
#define OS_EVENT_SI            5
#define OS_EVENT_AI            6
#define OS_EVENT_VI            7
#define OS_EVENT_PI            8
#define OS_EVENT_DP            9
#define OS_EVENT_CPU_BREAK     10
#define OS_EVENT_SP_BREAK      11
#define OS_EVENT_FAULT         12
#define OS_EVENT_THREADSTATUS  13
#define OS_EVENT_PRENMI        14
#define OS_EVENT_RDB_READ_DONE 15
#define OS_EVENT_RDB_LOG_DONE  16
#define OS_EVENT_RDB_DATA_DONE 17
#define OS_EVENT_RDB_REQ_RAMROM 18
#define OS_EVENT_RDB_FREE_RAMROM 19
#define OS_EVENT_RDB_DBG_DONE  20
#define OS_EVENT_RDB_FLUSH_PROF 21
#define OS_EVENT_RDB_ACK_PROF  22

/* ---- TV & System constants ---- */
#define OS_TV_PAL              0
#define OS_TV_NTSC             1
#define OS_TV_MPAL             2
#define OS_TV_TYPE_PAL         OS_TV_PAL
#define OS_TV_TYPE_NTSC        OS_TV_NTSC
#define OS_TV_TYPE_MPAL        OS_TV_MPAL

#define OS_CLOCK_RATE          62500000ULL
#define OS_CPU_COUNTER         (OS_CLOCK_RATE * 3 / 4)
#define OS_NSEC_TO_CYCLES(n)   (((u64)(n) * (OS_CPU_COUNTER / 15625000ULL)) / (1000000000ULL / 15625000ULL))
#define OS_USEC_TO_CYCLES(n)   (((u64)(n) * (OS_CPU_COUNTER / 15625ULL)) / (1000000ULL / 15625ULL))
#define OS_CYCLES_TO_NSEC(c)   (((u64)(c) * (1000000000ULL / 15625000ULL)) / (OS_CPU_COUNTER / 15625000ULL))
#define OS_CYCLES_TO_USEC(c)   (((u64)(c) * (1000000ULL / 15625ULL)) / (OS_CPU_COUNTER / 15625ULL))

#define OS_APP_NMI_BUFSIZE     64

/* ---- PI / DMA constants ---- */
#define OS_READ                0
#define OS_WRITE               1
#define OS_OTHERS              2

#define PI_DOMAIN1             0
#define PI_DOMAIN2             1
#define DEVICE_TYPE_CART       0
#define DEVICE_TYPE_BULK       1
#define DEVICE_TYPE_64DD       2
#define DEVICE_TYPE_SRAM       3
#define DEVICE_TYPE_INIT       7
#define OS_PI_STATUS_REG       0x04600010

/* ---- VI constants ---- */
#define OS_VI_GAMMA_ON           0x0001
#define OS_VI_GAMMA_OFF          0x0002
#define OS_VI_GAMMA_DITHER_ON    0x0004
#define OS_VI_GAMMA_DITHER_OFF   0x0008
#define OS_VI_DIVOT_ON           0x0010
#define OS_VI_DIVOT_OFF          0x0020
#define OS_VI_DITHER_FILTER_ON   0x0040
#define OS_VI_DITHER_FILTER_OFF  0x0080

#define OS_VI_NTSC_LPN1        0
#define OS_VI_NTSC_LAN1        2
#define OS_VI_PAL_LPN1         14
#define OS_VI_PAL_LAN1         16
#define OS_VI_MPAL_LPN1        28
#define OS_VI_MPAL_LAN1        30

/* ---- Controller, EEPROM, and Controller Pak (PFS) constants ---- */
#define MAXCONTROLLERS         4

#define CONT_ABSOLUTE          0x0001
#define CONT_RELATIVE          0x0002
#define CONT_JOYPORT           0x0004
#define CONT_EEPROM            0x8000
#define CONT_EEP16K            0x4000
#define CONT_TYPE_MASK         0x1F07
#define CONT_TYPE_NORMAL       0x0005
#define CONT_TYPE_MOUSE        0x0002
#define CONT_TYPE_VOICE        0x0100

#define CONT_CARD_ON           0x01
#define CONT_CARD_PULL         0x02
#define CONT_ADDR_CRC_ER       0x04
#define CONT_EEPROM_BUSY       0x80

#define CONT_NO_RESPONSE_ERROR 0x08
#define CONT_OVERRUN_ERROR     0x04
#define CONT_RANGE_ERROR       -1
#define CHNL_ERR_MASK          0xC0

#define EEPROM_TYPE_4K         0x01
#define EEPROM_TYPE_16K        0x02
#define EEPROM_BLOCK_SIZE      8
#define EEPROM_MAXBLOCKS       64
#define EEP16K_MAXBLOCKS       256

#define PFS_READ               0
#define PFS_WRITE              1
#define PFS_CREATE             2
#define PFS_INITIALIZED        0x01
#define PFS_CORRUPTED          0x02
#define PFS_ID_BROKEN          0x04
#define PFS_MOTOR_INITIALIZED  0x08
#define PFS_GBPAK_INITIALIZED  0x10

#define PFS_ERR_NOPACK         1
#define PFS_ERR_NEW_PACK       2
#define PFS_ERR_INCONSISTENT   3
#define PFS_ERR_CONTRFAIL      4
#define PFS_ERR_INVALID        5
#define PFS_ERR_BAD_DATA       6
#define PFS_DATA_FULL          7
#define PFS_DIR_FULL           8
#define PFS_ERR_EXIST          9
#define PFS_ERR_ID_FATAL       10
#define PFS_ERR_DEVICE         11
#define PFS_ERR_NO_GBCART      12
#define PFS_ERR_NEW_GBCART     13

#define PFS_FILE_NAME_LEN      16
#define PFS_FILE_EXT_LEN       4
#define BLOCKSIZE              32
#define PFS_ONE_PAGE           8
#define PFS_MAX_BANKS          62
#define PFS_BANK_LAPPED_BY     8
#define PFS_SECTOR_SIZE        4
#define PFS_INODE_SIZE_PER_PAGE 128
#define PFS_INODE_DIST_MAP     (PFS_INODE_SIZE_PER_PAGE * PFS_BANK_LAPPED_BY / PFS_SECTOR_SIZE)
#define PFS_ID_0AREA           1
#define PFS_ID_1AREA           3
#define PFS_ID_2AREA           4
#define PFS_ID_3AREA           6
#define PFS_LABEL_AREA         7
#define PFS_ID_BANK_256K       0
#define DEF_DIR_PAGES          2
#define PFS_EOF                1
#define PFS_PAGE_NOT_USED      3

#define MOTOR_START            1
#define MOTOR_STOP             0

/* ---- Core N64 OS ABI structs ---- */
typedef union {
    struct {
        f32 f_odd;
        f32 f_even;
    } f;
    f64 d;
} __OSfp;

typedef struct {
    u64 at, v0, v1, a0, a1, a2, a3;
    u64 t0, t1, t2, t3, t4, t5, t6, t7;
    u64 s0, s1, s2, s3, s4, s5, s6, s7;
    u64 t8, t9;
    u64 gp, sp, s8, ra;
    u64 lo, hi;
    u32 sr, pc, cause, badvaddr, rcp;
    u32 fpcsr;
    __OSfp fp0,  fp2,  fp4,  fp6,  fp8,  fp10, fp12, fp14;
    __OSfp fp16, fp18, fp20, fp22, fp24, fp26, fp28, fp30;
} __OSThreadContext;

typedef struct {
    u32 flag;
    u32 count;
    u64 time;
} __OSThreadprofile_s;

typedef struct OSThread_s {
    struct OSThread_s *next;
    OSPri priority;
    struct OSThread_s **queue;
    struct OSThread_s *tlnext;
    u16 state;
    u16 flags;
    OSId id;
    int fp;
    __OSThreadprofile_s *thprof;
    __OSThreadContext context;
} OSThread;

typedef struct OSMesgQueue_s {
    OSThread *mtqueue;
    OSThread *fullqueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    OSMesg *msg;
} OSMesgQueue;

typedef struct OSTimer_s {
    struct OSTimer_s *next;
    struct OSTimer_s *prev;
    OSTime interval;
    OSTime value;
    OSMesgQueue *mq;
    OSMesg msg;
} OSTimer;

typedef struct {
    u32 errStatus;
    void *dramAddr;
    void *C2Addr;
    u32 sectorSize;
    u32 C1ErrNum;
    u32 C1ErrSector[4];
} __OSBlockInfo;

typedef struct {
    u32 cmdType;
    u16 transferMode;
    u16 blockNum;
    s32 sectorNum;
    u32 devAddr;
    u32 bmCtlShadow;
    u32 seqCtlShadow;
    __OSBlockInfo block[2];
} __OSTranxInfo;

typedef struct OSPiHandle_s {
    struct OSPiHandle_s *next;
    u8 type;
    u8 latency;
    u8 pageSize;
    u8 relDuration;
    u8 pulse;
    u8 domain;
    u32 baseAddress;
    u32 speed;
    __OSTranxInfo transferInfo;
} OSPiHandle;

typedef struct {
    u16 type;
    u8 pri;
    u8 status;
    OSMesgQueue *retQueue;
} OSIoMesgHdr;

typedef struct {
    OSIoMesgHdr hdr;
    void *dramAddr;
    u32 devAddr;
    u32 size;
    OSPiHandle *piHandle;
} OSIoMesg;

typedef struct {
    s32 active;
    OSThread *thread;
    OSMesgQueue *cmdQueue;
    OSMesgQueue *evtQueue;
    OSMesgQueue *acsQueue;
    s32 (*dma)(s32, u32, void *, u32);
    s32 (*edma)(OSPiHandle *, s32, u32, void *, u32);
} OSDevMgr;

typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;

typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;

typedef struct {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;

typedef struct {
    u16 type;
    u8 status;
    u8 errno;
} OSContStatus;

typedef struct {
    u16 button;
    s8 stick_x;
    s8 stick_y;
    u8 errno;
} OSContPad;

typedef struct {
    int status;
    OSMesgQueue *queue;
    int channel;
    u8 id[32];
    u8 label[32];
    int version;
    int dir_size;
    int inode_table;
    int minode_table;
    int dir_table;
    int inode_start_page;
    u8 banks;
    u8 activebank;
} OSPfs;

typedef struct {
    u32 file_size;
    u32 game_code;
    u16 company_code;
    char ext_name[4];
    char game_name[16];
} OSPfsState;

typedef struct {
    u16 *histo_base;
    u32  histo_size;
    u32 *text_start;
    u32 *text_end;
} OSProf;

/* ---- Global N64 OS variables ---- */
extern u32 osTvType;
extern u32 osRomType;
extern u32 osRomBase;
extern u32 osResetType;
extern u32 osCicId;
extern u32 osVersion;
extern u32 osMemSize;
extern OSTime osClockRate;
extern s32 osAppNMIBuffer[OS_APP_NMI_BUFSIZE / sizeof(s32)];
extern OSViMode osViModeTable[];
extern s32 osViClock;
extern u8 __osMaxControllers;
extern u32 __osShutdown;
extern OSPiHandle *__osPiTable;
extern OSPiHandle *__osCurrentHandle[2];

/* ---- OS API & internal prototypes ---- */
extern void osInitialize(void);
extern void osCreateThread(OSThread *, OSId, void (*)(void *), void *, void *, OSPri);
extern void osDestroyThread(OSThread *);
extern void osYieldThread(void);
extern void osStartThread(OSThread *);
extern void osStopThread(OSThread *);
extern OSId osGetThreadId(OSThread *);
extern void osSetThreadPri(OSThread *, OSPri);
extern OSPri osGetThreadPri(OSThread *);
extern void osCreateMesgQueue(OSMesgQueue *, OSMesg *, s32);
extern s32  osSendMesg(OSMesgQueue *, OSMesg, s32);
extern s32  osJamMesg(OSMesgQueue *, OSMesg, s32);
extern s32  osRecvMesg(OSMesgQueue *, OSMesg *, s32);
extern void osSetEventMesg(OSEvent, OSMesgQueue *, OSMesg);
extern OSIntMask osGetIntMask(void);
extern OSIntMask osSetIntMask(OSIntMask);
extern u32  osGetCount(void);
extern OSTime osGetTime(void);
extern void osSetTime(OSTime);
extern int  osSetTimer(OSTimer *, OSTime, OSTime, OSMesgQueue *, OSMesg);
extern int  osStopTimer(OSTimer *);
extern u32  osVirtualToPhysical(void *);
extern void *osPhysicalToVirtual(u32);
extern void osInvalDCache(void *, s32);
extern void osInvalICache(void *, s32);
extern void osWritebackDCache(void *, s32);
extern void osWritebackDCacheAll(void);
extern void osMapTLB(s32, u32, void *, u32, u32, s32);
extern void osUnmapTLB(s32);
extern void osUnmapTLBAll(void);
extern void osSetTLBASID(s32);
extern void osCreatePiManager(OSPri, OSMesgQueue *, OSMesg *, s32);
extern OSMesgQueue *osPiGetCmdQueue(void);
extern s32  osPiRawReadIo(u32, u32 *);
extern s32  osPiRawWriteIo(u32, u32);
extern s32  osPiRawStartDma(s32, u32, void *, u32);
extern s32  osPiStartDma(OSIoMesg *, s32, s32, u32, void *, u32, OSMesgQueue *);
extern s32  osPiReadIo(u32, u32 *);
extern s32  osPiWriteIo(u32, u32);
extern u32  osPiGetStatus(void);
extern s32  osEPiRawReadIo(OSPiHandle *, u32, u32 *);
extern s32  osEPiRawWriteIo(OSPiHandle *, u32, u32);
extern s32  osEPiRawStartDma(OSPiHandle *, s32, u32, void *, u32);
extern s32  osEPiStartDma(OSPiHandle *, OSIoMesg *, s32);
extern s32  osEPiReadIo(OSPiHandle *, u32, u32 *);
extern s32  osEPiWriteIo(OSPiHandle *, u32, u32);
extern s32  osEPiLinkHandle(OSPiHandle *);
extern void osCreateViManager(OSPri);
extern void osViSetMode(OSViMode *);
extern void osViSetEvent(OSMesgQueue *, OSMesg, u32);
extern void osViSetSpecialFeatures(u32);
extern void osViBlack(u8);
extern void osViSwapBuffer(void *);
extern u32  osViGetStatus(void);
extern u32  osViGetCurrentLine(void);
extern u32  osViGetCurrentField(void);
extern void *osViGetCurrentFramebuffer(void);
extern void *osViGetNextFramebuffer(void);
extern s32  osAiSetFrequency(u32);
extern s32  osAiSetNextBuffer(void *, u32);
extern u32  osAiGetStatus(void);
extern u32  osAiGetLength(void);
extern u32  osDpGetStatus(void);
extern s32  osDpSetStatus(u32);
extern void osDpGetCounters(u32 *);
extern s32  osContInit(OSMesgQueue *, u8 *, OSContStatus *);
extern s32  osContReset(OSMesgQueue *, OSContStatus *);
extern s32  osContStartQuery(OSMesgQueue *);
extern void osContGetQuery(OSContStatus *);
extern s32  osContStartReadData(OSMesgQueue *);
extern void osContGetReadData(OSContPad *);
extern void osContSetCh(u8);
extern s32  osEepromProbe(OSMesgQueue *);
extern s32  osEepromRead(OSMesgQueue *, u8, u8 *);
extern s32  osEepromWrite(OSMesgQueue *, u8, u8 *);
extern s32  osEepromLongRead(OSMesgQueue *, u8, u8 *, int);
extern s32  osEepromLongWrite(OSMesgQueue *, u8, u8 *, int);
extern s32  osPfsInitPak(OSMesgQueue *, OSPfs *, int);
extern s32  osPfsIsPlug(OSMesgQueue *, u8 *);
extern s32  osPfsAllocateFile(OSPfs *, u16, u32, u8 *, u8 *, int, s32 *);
extern s32  osPfsDeleteFile(OSPfs *, u16, u32, u8 *, u8 *);
extern s32  osPfsReadWriteFile(OSPfs *, s32, u8, int, int, u8 *);
extern s32  osPfsFindFile(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
extern s32  osPfsChecker(OSPfs *);
extern s32  osPfsRepairId(OSPfs *);
extern s32  osPfsFreeBlocks(OSPfs *, s32 *);
extern s32  osPfsNumFiles(OSPfs *, s32 *, s32 *);
extern s32  osPfsFileState(OSPfs *, s32, OSPfsState *);
extern s32  osMotorInit(OSMesgQueue *, OSPfs *, int);
extern s32  osMotorStart(OSPfs *);
extern s32  osMotorStop(OSPfs *);
extern void osSyncPrintf(const char *, ...);
extern void bzero(void *, int);
extern void bcopy(const void *, void *, int);
extern int  bcmp(const void *, const void *, int);

/* Internal libultra helpers */
extern u32  __osDisableInt(void);
extern void __osRestoreInt(u32);
extern u32  __osGetSR(void);
extern void __osSetSR(u32);
extern u32  __osGetCause(void);
extern void __osSetCause(u32);
extern u32  __osGetCompare(void);
extern void __osSetCompare(u32);
extern u32  __osGetFpcCsr(void);
extern u32  __osSetFpcCsr(u32);
extern u32  __osProbeTLB(void *);
extern void __osSetGlobalIntMask(OSHWIntr);
extern void __osResetGlobalIntMask(OSHWIntr);
extern void __osSetHWIntrRoutine(OSHWIntr, s32 (*)(void), void *);
extern void __osGetHWIntrRoutine(OSHWIntr, s32 (**)(void), void **);
extern void __osCreateInternal(void);
extern void __osInitialize_common(void);
extern void __osInitialize_autodetect(void);
extern void __osTimerServicesInit(void);
extern void __osDevMgrMain(void *);
extern u32  __osSpGetStatus(void);
extern void __osSpSetStatus(u32);
extern s32  __osSpSetPc(u32);
extern s32  __osSpDeviceBusy(void);
extern s32  __osSpRawStartDma(s32, u32, void *, u32);
extern s32  __osSpRawReadIo(u32, u32 *);
extern s32  __osSpRawWriteIo(u32, u32);
extern u32  __osSiGetStatus(void);
extern s32  __osSiDeviceBusy(void);
extern s32  __osSiRawStartDma(s32, void *);
extern s32  __osSiRawReadIo(u32, u32 *);
extern s32  __osSiRawWriteIo(u32, u32);
extern s32  __osAiDeviceBusy(void);
extern int  __osDpDeviceBusy(void);
extern s32  __osSpDeviceBusy(void);
extern s32  __osMotorAccess(OSPfs *, s32);

#endif /* _OS_INTERNAL_H_ */
