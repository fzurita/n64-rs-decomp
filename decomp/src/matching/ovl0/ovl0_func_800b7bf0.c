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

extern s32 func_8003eed8(u8 *);
extern s32 ovl0_D_800fdbf0[];
extern s16 ovl0_D_800fdc70;

void ovl0_func_800b7bf0(s32 arg0) {
    s32 off;
    s32 res;
    u16 cnt;
    u8 *p;

    cnt = (u16)ovl0_D_800fdc70;
    if (ovl0_D_800fdc70 < 0x20) {
        ovl0_D_800fdbf0[ovl0_D_800fdc70] = arg0;
        off = *(s32 *)((s8 *)arg0 + 0x2C);
        ovl0_D_800fdc70 = cnt + 1;
        if (off != 0) {
            p = (u8 *)(off + arg0);
            if (*p == '-') {
                *(s32 *)((s8 *)arg0 + 0x2C) = 0;
            } else {
                res = func_8003eed8(p);
                if (res != 0) {
                    *(s32 *)((s8 *)arg0 + 0x2C) = res;
                } else {
                    *(s32 *)((s8 *)arg0 + 0x2C) = 0;
                }
            }
        }
    }
}
