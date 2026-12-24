/* @rodata_f32 0x3fb374bc=ovl1_D_80096f54 0x3fe2d0e5=ovl1_D_80096f58 0x3f36d1e1=ovl1_D_80096f5c 0x3eb0331e=ovl1_D_80096f60 0x47800000=ovl1_D_80096f64 0x3f000000=ovl1_D_80096f68 */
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

typedef struct JpegDec {
    u8 pad00[0x04];
    u16 flags;
    u8 pad06[0x08];
    u16 memFlags;
    u8 pad10[0x08];
    f32 ycc[4];
    u8 pad28[0x7B0];
    s32 *crR;
    s32 *cbB;
    s32 *crG;
    s32 *cbG;
} JpegDec;

extern void *func_800020c0(s32, s32);

void ovl1_func_800a7a54(JpegDec *dec) {
    f32 c[4];
    s32 i;
    s32 x;

    if (dec->flags & 0x20) {
        for (i = 0; i < 4; i++) {
            c[i] = dec->ycc[i];
        }
    } else {
        c[0] = 1.402f;
        c[1] = 1.772f;
        c[2] = 0.71414f;
        c[3] = 0.34414f;
    }
    dec->crR = func_800020c0(0x400, dec->memFlags);
    dec->cbB = func_800020c0(0x400, dec->memFlags);
    dec->crG = func_800020c0(0x400, dec->memFlags);
    dec->cbG = func_800020c0(0x400, dec->memFlags);
    for (i = 0, x = -128; i < 256; i++, x++) {
        dec->crR[i] = ((s32)(c[0] * 65536.0f + 0.5f) * x + 0x8000) >> 16;
        dec->cbB[i] = ((s32)(c[1] * 65536.0f + 0.5f) * x + 0x8000) >> 16;
        dec->crG[i] = -(s32)(c[2] * 65536.0f + 0.5f) * x;
        dec->cbG[i] = -(s32)(c[3] * 65536.0f + 0.5f) * x + 0x8000;
    }
}
