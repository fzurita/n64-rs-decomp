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

extern s32 ovl0_func_800b8f7c();
extern s32 ovl0_func_800b9150();
extern s32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b9664();
extern s32 ovl0_D_8009ade8;
void ovl0_func_800faf14(void) {
    ovl0_func_800b9150(&ovl0_D_8009ade8);
    ovl0_func_800b95e8(0x2BD, 1.0f);
    ovl0_func_800b95e8(0x11A, 0.0f);
    ovl0_func_800b95e8(0x11B, 0.0f);
    ovl0_func_800b8f7c(1);
    ovl0_func_800b9664(3);
}
