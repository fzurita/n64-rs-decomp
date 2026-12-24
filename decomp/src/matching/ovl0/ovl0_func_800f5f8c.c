/* @rodata_f32 0x41700000=ovl0_D_8009aa18 */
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
extern void ovl0_func_800f603c();
extern void ovl0_func_800f606c();
extern void ovl0_func_800f6088();
extern void ovl0_func_800f60a4();
s32 ovl0_func_800f5f8c(void) {
    ovl0_func_800b95b8(15.0f);
    ovl0_func_800b90fc(&ovl0_func_800f603c, 0, 0, 0x14, 1);
    ovl0_func_800b90fc(&ovl0_func_800f606c, 0, 0, 0x15, 1);
    ovl0_func_800b90fc(&ovl0_func_800f6088, 0, 0, 0xD, 1);
    ovl0_func_800b90fc(&ovl0_func_800f60a4, 0x7F, 1, 0, 0);
    return 0;
}
