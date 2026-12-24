/* @rodata_f32 0x3f000000=ovl0_D_8009a334 */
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

extern void func_80007ff0(void *, s32, s32);
extern void ovl0_func_800b58a8(void *, f32);
extern f32 ovl0_D_800fe5dc;
extern s32 ovl0_D_800fe60c;
void ovl0_func_800ed76c(f32 arg0) {
    u8 sp10[4];

    func_80007ff0(sp10, 0, 4);
    sp10[3] = 0xFF;
    if (ovl0_D_800fe5dc > 0.5f) {
        if ((ovl0_D_800fe5dc - arg0) <= 0.5f) {
            ovl0_func_800b58a8(sp10, 2.0f);
        }
    }
    ovl0_D_800fe5dc -= arg0;
    if (ovl0_D_800fe5dc < 0.0f) {
        ovl0_D_800fe60c |= 0x40;
    }
}
