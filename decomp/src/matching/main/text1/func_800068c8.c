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

extern s32 func_80006090(s32);
extern void func_80007ff0(void *, s32, s32);
extern u32 adler32(u32, void *, u32);
extern s32 func_800296d0(OSPfs *, s32, u8, s32, s32, void *);
extern s32 osPfsFindFile(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
extern void *memcpy(void *, void *, s32);

extern SaveCfg D_801042b0;
extern SaveBuf *D_80104314;
extern OSPfs D_80104320[];

void func_800068c8(s32 chan, u8 *dst) {
    u8 extName[4];
    s32 fileNo;
    s32 i;
    SaveBuf *buf;

    for (i = 0; i < D_801042b0.numSlots; i++) {
        if (func_80006090(chan) == 0) {
            func_80007ff0(extName, 0, 4);
            if (i != 0) {
                extName[0] = i + 0x11;
            } else {
                extName[0] = 0;
            }
            if (osPfsFindFile(&D_80104320[chan], D_801042b0.companyCode, D_801042b0.gameCode, D_801042b0.gameName, extName, &fileNo) == 0 &&
                func_800296d0(&D_80104320[chan], fileNo, 0, 0, 0x20, D_80104314) == 0) {
                buf = D_80104314;
                if (buf->hdrCrc == adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
                    memcpy(dst + i * 0x10, buf->hdr, 0x10);
                } else {
                    func_80007ff0(dst + i * 0x10, 0, 0x10);
                }
            } else {
                func_80007ff0(dst + i * 0x10, 0, 0x10);
            }
        }
    }
}
