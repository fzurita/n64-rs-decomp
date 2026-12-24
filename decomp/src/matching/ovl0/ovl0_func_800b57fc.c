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

extern u16 func_800373bc(void *, s32, s32, s32);
extern f32 ovl0_func_800b1724();
extern u8 ovl0_D_800fb91c[][4];
extern u16 ovl0_D_800fdbc0;
extern u8 D_801216e7;
extern s32 D_80121740;
void ovl0_func_800b57fc(void) {
    s32 i;
    s32 cnt = 0;
    for (i = 0; i < 4; i++) {
        if (ovl0_D_800fb91c[D_80121740][i] != 0) cnt++;
    }
    D_801216e7 = cnt;
    ovl0_D_800fdbc0 = func_800373bc(&ovl0_func_800b1724, 0, 4, 0x64);
}
