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

extern u8 ovl0_D_800fbbd4[];
extern u16 ovl0_D_800fdbe0[];

u16 ovl0_func_800b7b74(s32 arg0) {
    s32 i;

    for (i = 0; ovl0_D_800fbbd4[i] != 0xFF; i += 2) {
        if (ovl0_D_800fbbd4[i] == arg0) {
            break;
        }
    }
    if (ovl0_D_800fbbd4[i] != 0xFF) {
        return ovl0_D_800fdbe0[i >> 1];
    }
    return 0;
}
