typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 type;
    u8 status;
    u8 errno;
} OSContStatus;

typedef struct {
    u8 data[0x68];
} OSPfs;

typedef struct {
    u32 gameCode;
    u32 f04;
    u32 dataSize;
    u16 companyCode;
    u16 numSlots;
    u8 gameName[16];
} SaveCfg;

typedef struct {
    u32 dataCrc;
    u32 hdrCrc;
    u8 hdr[0x10];
    u8 data[1];
} SaveBuf;

extern void event_gate_idle_stop_thread(void);
extern void event_gate_reset_start_thread(void);
extern void func_80007ff0(void *, s32, s32);
extern void *memcpy(void *, void *, s32);
extern u32 adler32(u32, void *, u32);
extern s32 osEepromLongRead(void *, u8, void *, s32);
extern void func_800068c8(s32, void *);

extern SaveCfg D_801042b0;
extern void *D_801042d0;
extern s32 D_80104310;
extern SaveBuf *D_80104314;
extern u32 D_80104318;

void func_800071cc(s32 dev, s32 chan, u8 *dst) {
    if (dev == 0) {
        dev = D_80104310;
    }
    event_gate_idle_stop_thread();
    switch (dev) {
        case 1: {
            s32 i;
            for (i = 0; i < D_801042b0.numSlots; i++) {
                SaveBuf *buf;
                u8 addr = (i * D_80104318 + 0x20) >> 3;
                osEepromLongRead(D_801042d0, addr, D_80104314, 0x18);
                buf = D_80104314;
                if (buf->hdrCrc != adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
                    func_80007ff0(dst, 0, 0x10);
                    dst += 0x10;
                } else {
                    memcpy(dst, buf->hdr, 0x10);
                    dst += 0x10;
                }
            }
            break;
        }
        case 2:
            func_800068c8(chan, dst);
            break;
    }
    event_gate_reset_start_thread();
}
