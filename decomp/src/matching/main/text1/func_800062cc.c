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
    u32 eepromSize;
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
extern s32 osPfsAllocateFile(OSPfs *, u16, u32, u8 *, u8 *, s32, s32 *);
extern s32 osPfsDeleteFile(OSPfs *, u16, u32, u8 *, u8 *);
extern s32 osRecvMesg(void *, void *, s32);
extern void *memcpy(void *, void *, s32);

extern SaveCfg D_801042b0;
extern void *D_801042d0;
extern OSContStatus *D_801042d8;
extern s32 (*D_801042e0)(s32);
extern SaveBuf *D_80104314;
extern OSPfs D_80104320[];

s32 func_800062cc(s32 chan, s32 slot, void *hdr, void *data, s32 size) {
    u8 extName[4];
    s32 fileNo;
    s32 initErr;
    s32 allocSize;
    s32 err;
    s32 res;

retry_init:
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
    allocSize = (size + 0x117) & ~0xFF;
retry_alloc:
    switch (osPfsAllocateFile(&D_80104320[chan], D_801042b0.companyCode, D_801042b0.gameCode, D_801042b0.gameName, extName, allocSize, &fileNo)) {
        case 0:
            err = 0;
            break;
        case 1:
            osContStartQuery(D_801042d0);
            osRecvMesg(D_801042d0, NULL, 1);
            osContGetQuery(D_801042d8);
            if (D_801042d8[chan].errno == 8) {
                if (D_801042e0 != NULL) {
                    D_801042e0(11);
                }
                return 11;
            }
            err = 1;
            break;
        case 2:
            err = 7;
            break;
        case 3:
        case 4:
        case 5:
            err = 9;
            break;
        case 7:
        case 8:
            err = 2;
            break;
        case 9:
            err = 6;
            break;
    }
    if (err != 0) {
        res = 0;
        if (D_801042e0 != NULL) {
            res = D_801042e0(err);
        }
        switch (err) {
            case 1:
            case 9:
                if (res != 0) {
                    goto retry_alloc;
                }
                goto ret_err;
            case 6:
                if (res != 0) {
                    if (osPfsDeleteFile(&D_80104320[chan], D_801042b0.companyCode, D_801042b0.gameCode, D_801042b0.gameName, extName) != 0) {
                        err = 5;
                        if (D_801042e0 != NULL) {
                            D_801042e0(err);
                        }
                        goto ret_err;
                    }
                    goto retry_alloc;
                }
                goto ret_err;
            case 2:
                goto ret_err;
            case 7:
                goto check_retry_init;
            default:
                goto ret_err;
        }
    } else {
        SaveBuf *buf = D_80104314;
        func_80007ff0(buf, 0, allocSize);
        memcpy(buf->data, data, size);
        memcpy(buf->hdr, hdr, 0x10);
        buf->hdrCrc = adler32(adler32(0, NULL, 0), buf->hdr, 0x10);
        buf->dataCrc = adler32(adler32(0, NULL, 0), buf->data, D_801042b0.dataSize);
        if (func_800296d0(&D_80104320[chan], fileNo, 1, 0, allocSize, D_80104314) != 0) {
            err = 5;
            if (D_801042e0 != NULL) {
                res = D_801042e0(err);
            } else {
                res = 0;
            }
        check_retry_init:
            if (res != 0) {
                goto retry_init;
            }
        ret_err:
            return err;
        }
        goto ret_init;
    }
ret_init:
    return initErr;
}
