/* @rodata_f32 0x40f00000=ovl0_D_8009ad20 */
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
extern s32 ovl0_func_800b95b8(f32);
extern void ovl0_func_800fa888();
extern void ovl0_func_800fa90c();
extern void ovl0_func_800fa95c();
extern void ovl0_func_800fa988();
extern void ovl0_func_800fa9b4();
extern void ovl0_func_800fa9e0();
extern void ovl0_func_800faa00();
extern void ovl0_func_800faa38();
s32 ovl0_func_800fa780(void) {
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800fa888, 7, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa90c, 0xF, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa95c, 0x10, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa988, 0x11, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa9e0, 0x15, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800faa00, 0x16, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa9b4, 0x17, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800faa38, 0x18, 1, 0, 0);
    return 0;
}
