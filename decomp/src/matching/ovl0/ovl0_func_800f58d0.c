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

extern s32 ovl0_func_800b90fc();
extern void ovl0_func_800f5a1c();
extern void ovl0_func_800f5b0c();
extern void ovl0_func_800f5b28();
extern void ovl0_func_800f5b48();
extern void ovl0_func_800f5b68();
extern void ovl0_func_800f5b88();
extern void ovl0_func_800f5bf0();
extern void ovl0_func_800f5c40();
extern void ovl0_func_800f5c70();
extern void ovl0_func_800f5c90();
extern s32 ovl0_D_800fec70;
extern s32 ovl0_D_800fec74;
s32 ovl0_func_800f58d0(void) {
    ovl0_D_800fec70 = 0;
    ovl0_D_800fec74 = 0;
    ovl0_func_800b90fc(&ovl0_func_800f5a1c, 0x23, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5b0c, 0, 0, 2, 1);
    ovl0_func_800b90fc(&ovl0_func_800f5b28, 0, 0, 2, 2);
    ovl0_func_800b90fc(&ovl0_func_800f5b48, 0, 0, 2, 3);
    ovl0_func_800b90fc(&ovl0_func_800f5b68, 0x20, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5b88, 4, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5bf0, 2, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5c40, 0x28, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5c70, 0x1F, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5c90, 0x33, 1, 0, 0);
    return 0;
}
