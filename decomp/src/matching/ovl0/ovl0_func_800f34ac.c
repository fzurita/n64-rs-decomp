/* @rodata_f32 0x3e99999a=ovl0_D_8009a824 */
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

extern s32 ovl0_func_800b95e8(s32, f32);
void ovl0_func_800f34ac(void) {
    ovl0_func_800b95e8(0x26E, 0.3f);
    ovl0_func_800b95e8(0x148, 0.3f);
    ovl0_func_800b95e8(0x270, 0.3f);
}
