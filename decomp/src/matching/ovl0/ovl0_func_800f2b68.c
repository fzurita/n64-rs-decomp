/* @rodata_f32 0x3f800000=ovl0_D_8009a7e8 */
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

typedef struct { u8 pad[0xE8]; f32 fE8; } CraftE8;
typedef struct { CraftE8 *f0; u8 pad[0xC]; u8 f10; u8 f11; u8 f12; u8 f13; u8 pad2[4]; } S_feb10;
typedef struct { u8 pad[0xF4]; f32 fF4; f32 fF8; } S_feb28;
extern void ovl0_func_800f2154(s32);
extern S_feb10 ovl0_D_800feb10[];
extern S_feb28 ovl0_D_800feb28;
void ovl0_func_800f2b68(u8 arg0) {
    ovl0_func_800f2154(arg0);
    ovl0_D_800feb10[arg0].f10 = 0;
    ovl0_D_800feb10[arg0].f11 = 0;
    ovl0_D_800feb10[arg0].f12 = 0;
    ovl0_D_800feb10[arg0].f13 = 0;
    ovl0_D_800feb28.fF4 = ovl0_D_800feb10[arg0].f0->fE8;
    ovl0_D_800feb28.fF8 = 1.0f;
}
