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
    u8 pad0[0xE];
    u16 memFlags;
    u8 pad10[0x20];
    u8 *buf;
    u8 *ptr;
    u8 *scanPtr;
} JpegDec;

extern void *func_800020c0(s32, u32);
extern s32 func_800051dc(s32, s32, s32, s32, s32);
extern u8 func_800053a0(s32, s32);
extern s32 func_8000548c(s32, s32);
extern u8 func_800055a0(s32, s32, s32, s32, s32, u8 *);
extern s32 func_80007ff0(void *, s32, s32);
extern u8 ovl1_func_800a5bf0(JpegDec *, s32);
extern u8 ovl1_func_800a5f14(JpegDec *);
extern u8 ovl1_func_800a6060(JpegDec *);
extern u8 ovl1_func_800a63d4(JpegDec *);
extern u8 ovl1_func_800a6524(JpegDec *);
extern u8 ovl1_func_800a66a8(JpegDec *);
extern void ovl1_func_800a8b1c(JpegDec *);
extern s32 D_801288cc;

JpegDec *ovl1_func_800a5920(s32 arg0, s32 arg1, u8 *errOut, s32 arg3) {
    JpegDec *dec;
    s32 size;
    s32 fh;
    u8 err;
    u8 done;

    dec = (JpegDec *)func_800020c0(0x1FF0, 0);
    if (dec == NULL) {
        goto err_mem;
    }
    func_80007ff0(dec, 0, 0x1FF0);
    err = ovl1_func_800a5bf0(dec, arg1);
    if (err != 0) {
        goto err_ret;
    }
    size = func_8000548c(D_801288cc, arg0);
    if (size == 0) {
        goto err_open;
    }
    if (size == -1) {
        goto err_open;
    }
    dec->buf = (u8 *)func_800020c0(size, dec->memFlags);
    if (dec->buf == NULL) {
        goto err_mem;
    }
    fh = func_800051dc(arg3, 0, D_801288cc, arg0, 0);
    if (func_800055a0(arg3, 0, fh, 0, size, dec->buf)) {
        goto err_read;
    }
    func_800053a0(arg3, fh);
    ovl1_func_800a8b1c(dec);
    done = 0;
    dec->ptr = dec->buf;
    do {
        if (*dec->ptr++ != 0xFF) {
            goto err_fmt;
        }
        while (*dec->ptr == 0xFF) {
            dec->ptr++;
        }
        err = *dec->ptr++;
        switch (err) {
        case 0xD8:
            err = ovl1_func_800a5f14(dec);
            goto check_err;
        case 0xC1:
        case 0xC2:
        case 0xC3:
        case 0xC5:
        case 0xC6:
        case 0xC7:
        case 0xC8:
        case 0xC9:
        case 0xCA:
        case 0xCB:
        case 0xCD:
        case 0xCE:
        case 0xCF:
            *errOut = 5;
            return NULL;
        case 0xC0:
            err = ovl1_func_800a6060(dec);
            goto check_err;
        case 0xDB:
            err = ovl1_func_800a63d4(dec);
            goto check_err;
        case 0xC4:
            err = ovl1_func_800a6524(dec);
        check_err:
            if (err != 0) {
                goto err_ret;
            }
            break;
        case 0xDA:
            err = ovl1_func_800a66a8(dec);
            done = 1;
            if (err != 0) {
                goto err_ret;
            }
            dec->scanPtr = dec->ptr;
            break;
        case 0xFE: {
            u32 hi = dec->ptr[0]; u32 lo = dec->ptr[1]; u32 len = (lo | (hi << 8)) - 2;
            u32 i;
            dec->ptr += 2;
            for (i = 0; i < len; i++) {
                dec->ptr++;
            }
            break;
        }
        default: {
            u8 e = 0xB;
            do { do { do { do { do { *errOut = e; } while (0); } while (0); } while (0); } while (0); } while (0);
            return NULL;
        }
        }
    } while (!done);
    *errOut = 0;
    return dec;
err_mem:
    *errOut = 6;
    return NULL;
err_open:
    *errOut = 1;
    return NULL;
err_read:
    *errOut = 2;
    return NULL;
err_fmt:
    *errOut = 3;
    return NULL;
err_ret:
    *errOut = err;
    return NULL;
}
