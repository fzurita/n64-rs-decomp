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
    u8 pad00[0x0E];
    u16 memFlags;
    u8 pad10[0x40];
    u8 *rangeLim;
    u8 *rangeLim5;
} JpegDec;

extern void *func_800020c0(s32, s32);
extern void func_80007ff0(void *, s32, s32);
extern void c_memcpy(void *, void *, s32);

void ovl1_func_800a8a18(JpegDec *dec) {
    u8 *tbl;
    u8 *p;
    s32 i;
    s32 sz = 0x580;

    tbl = func_800020c0(sz, dec->memFlags);
    func_80007ff0(tbl, 0, sz);
    p = tbl + 0x100;
    dec->rangeLim = p;
    for (i = 0; i < 0x100; i++) {
        dec->rangeLim[i] = i;
    }
    p += 0x80;
    for (i = 0x80; i < 0x200; i++) {
        p[i] = 0xFF;
    }
    c_memcpy(p + 0x380, dec->rangeLim, 0x80);
    dec->rangeLim5 = func_800020c0(sz, dec->memFlags);
    c_memcpy(dec->rangeLim5, tbl, sz);
    for (i = 0; i < sz; i++) {
        dec->rangeLim5[i] >>= 3;
    }
    dec->rangeLim5 += 0x100;
}
