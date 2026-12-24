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

extern s32 func_80006090(s32);
extern void func_80007ff0(void *, s32, s32);
extern u32 adler32(u32, void *, u32);
extern s32 osContStartQuery(void *);
extern void osContGetQuery(OSContStatus *);
extern s32 func_800296d0(OSPfs *, s32, u8, s32, s32, void *);
extern s32 osPfsFindFile(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
extern s32 osRecvMesg(void *, void *, s32);
extern void *memcpy(void *, void *, s32);

extern SaveCfg D_801042b0;
extern void *D_801042d0;
extern OSContStatus *D_801042d8;
extern s32 (*D_801042e0)(s32);
extern SaveBuf *D_80104314;
extern OSPfs D_80104320[];

s32 func_80006648(s32 chan, s32 slot, void *dst, s32 size) {
    u8 extName[4];
    s32 fileNo;
    s32 readSize;
    s32 initErr;
    s32 findErr;
    s32 res;

retry:
    initErr = func_80006090(chan);
    if (initErr != 0) {
        goto ret_init;
    }
    func_80007ff0(extName, 0, 4);
    if (slot != 0) {
        extName[0] = slot + 0x11;
    } else {
        extName[0] = 0;
    }
    readSize = (size + 0x117) & ~0xFF;
    switch (osPfsFindFile(&D_80104320[chan], D_801042b0.companyCode, D_801042b0.gameCode, D_801042b0.gameName, extName, &fileNo)) {
        case 0:
            findErr = 0;
            break;
        case 1:
            findErr = 1;
            osContStartQuery(D_801042d0);
            osRecvMesg(D_801042d0, NULL, 1);
            osContGetQuery(D_801042d8);
            if (D_801042d8[chan].errno == 8) {
                findErr = 11;
            }
            break;
        case 2:
            findErr = 7;
            break;
        case 3:
        case 4:
            findErr = 9;
            break;
        case 5:
            findErr = 3;
            break;
    }
    if (findErr != 0) {
        return findErr;
    }
    if (func_800296d0(&D_80104320[chan], fileNo, 0, 0, readSize, D_80104314) != 0) {
        findErr = 4;
        if (D_801042e0 != NULL) {
            res = D_801042e0(4);
        } else {
            res = 0;
        }
        if (res != 0) {
            goto retry;
        }
        return findErr;
    }
    {
        SaveBuf *buf = D_80104314;
        if (buf->hdrCrc == adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
            if (buf->dataCrc == adler32(adler32(0, NULL, 0), buf->data, D_801042b0.dataSize)) {
                memcpy(dst, buf->data, size);
                goto ret_init;
            }
        }
        return 4;
    }
ret_init:
    return initErr;
}
