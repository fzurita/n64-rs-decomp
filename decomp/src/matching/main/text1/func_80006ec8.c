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
extern s32 osEepromLongWrite(void *, u8, void *, s32);
extern s32 func_800062cc(s32, s32, void *, void *, s32);

extern SaveCfg D_801042b0;
extern void *D_801042d0;
extern s32 D_80104310;
extern SaveBuf *D_80104314;
extern u32 D_80104318;

s32 func_80006ec8(s32 dev, u32 chan, s32 slot, void *hdr, void *data, s32 size) {
    s32 ret;
    if (dev == 0) {
        dev = D_80104310;
    }
    event_gate_idle_stop_thread();
    switch (dev) {
        case 1: {
            SaveBuf *buf = D_80104314;
            func_80007ff0(buf, 0, D_80104318);
            memcpy(buf->data, data, size);
            memcpy(buf->hdr, hdr, 0x10);
            buf->hdrCrc = adler32(adler32(0, NULL, 0), buf->hdr, 0x10);
            buf->dataCrc = adler32(adler32(0, NULL, 0), buf->data, D_801042b0.dataSize);
            osEepromLongWrite(D_801042d0, (u8)((slot * D_80104318 + 0x20) >> 3), D_80104314, D_80104318);
            ret = 0;
            break;
        }
        case 2:
            if (chan >= 4) {
                return 10;
            }
            ret = func_800062cc(chan, slot, hdr, data, size);
            break;
    }
    event_gate_reset_start_thread();
    return ret;
}
