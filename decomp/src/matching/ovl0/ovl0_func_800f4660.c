/* @rodata_f32 0x40f00000=ovl0_D_8009a8c0 */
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

extern s32 ovl0_func_800b8f2c();
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern void ovl0_func_800f4af4();
extern void ovl0_func_800f4bd0();
extern void ovl0_func_800f4c78();
extern void ovl0_func_800f4cb0();
extern void ovl0_func_800f4cd0();
extern void ovl0_func_800f4cfc();
extern void ovl0_func_800f4e74();
extern void ovl0_func_800f4eb0();
extern void ovl0_func_800f4f00();
extern void ovl0_func_800f4f20();
extern void ovl0_func_800f4fac();
extern void ovl0_func_800f4fe4();
extern void ovl0_func_800f5024();
extern void ovl0_func_800f505c();
extern void ovl0_func_800f5080();
extern void ovl0_func_800f50a4();
extern void ovl0_func_800f50c8();
extern s32 ovl0_D_800fec40;
extern s32 ovl0_D_800fec44;
s32 ovl0_func_800f4660(void) {
    ovl0_D_800fec40 = 0;
    ovl0_D_800fec44 = 0;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f4f20, 0, 0, 0x19, 2);
    ovl0_func_800b90fc(&ovl0_func_800f4fe4, 0x1A, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5024, 0x1C, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f4f00, 0, 0, 0x12, 2);
    ovl0_func_800b90fc(&ovl0_func_800f4cd0, 0, 0, 5, 1);
    ovl0_func_800b90fc(&ovl0_func_800f4af4, 0, 0, 0x1D, 6);
    ovl0_func_800b90fc(&ovl0_func_800f4bd0, 0, 0, 3, 1);
    ovl0_func_800b90fc(&ovl0_func_800f4c78, 0, 0, 4, 1);
    ovl0_func_800b90fc(&ovl0_func_800f4cb0, 0, 0, 0xA, 1);
    ovl0_func_800b90fc(&ovl0_func_800f4e74, 0, 0, 0xE, 4);
    ovl0_func_800b90fc(&ovl0_func_800f4eb0, 0x11, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f4cfc, 0, 0, 0x13, 8);
    ovl0_func_800b90fc(&ovl0_func_800f4fac, 0, 0, 0x15, 2);
    ovl0_func_800b90fc(&ovl0_func_800f505c, 0x24, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5080, 0x25, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f50a4, 0x26, 1, 0, 0);
    ovl0_func_800b8f2c(1, 1);
    ovl0_func_800b8f2c(1, 2);
    ovl0_func_800b8f2c(1, 3);
    ovl0_func_800b8f2c(1, 4);
    ovl0_func_800b90fc(&ovl0_func_800f50c8, 0, 0, 0x6F, 3);
    return 0;
}
