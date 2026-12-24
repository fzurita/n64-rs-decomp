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
    u8 pad00[0x30];
    u8 *base;
    u8 *ptr;
} JpegDec;

static __inline__ u16 read_u16_be(JpegDec *dec) {
    u16 v = (dec->ptr[0] << 8) | dec->ptr[1];
    dec->ptr += 2;
    return v;
}

s32 ovl1_func_800a5f14(JpegDec *dec) {
    u8 hdr[2] = { 0xFF, 0xE0 };
    u8 jfif[5] = "JFIF";
    u32 i;
    u16 len;
    u16 ver;
    u8 tw;
    u8 th;

    for (i = 0; i < 2; i++) {
        if (*dec->ptr++ != hdr[i]) {
            return 3;
        }
    }
    len = read_u16_be(dec);
    for (i = 0; i < 5; i++) {
        if (*dec->ptr++ != jfif[i]) {
            return 3;
        }
    }
    ver = read_u16_be(dec);
    if (ver != 0x101) {
        return 4;
    }
    for (i = 0; i < 5; i++) {
        dec->ptr++;
    }
    tw = *dec->ptr++;
    th = *dec->ptr++;
    if (tw != 0 || th != 0) {
        return 7;
    }
    if ((u32)(dec->ptr - dec->base) != (u32)(len + 4)) {
        return 8;
    }
    return 0;
}
