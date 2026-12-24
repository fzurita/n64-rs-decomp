/* @rodata_f32 0x40f00000=ovl0_D_8009aa68 */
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

extern s32 ovl0_func_800b95b8(f32);
extern s32 ovl0_D_800fec80;
extern s32 ovl0_D_800fec84;
extern s32 ovl0_D_800fec88;
extern s32 ovl0_D_800fec8c;
extern s32 ovl0_D_800fec90;
s32 ovl0_func_800f65fc(void) {
    ovl0_D_800fec80 = 0;
    ovl0_D_800fec84 = 0;
    ovl0_D_800fec88 = 0;
    ovl0_D_800fec8c = 0;
    ovl0_D_800fec90 = 0;
    ovl0_func_800b95b8(7.5f);
    return 0;
}
