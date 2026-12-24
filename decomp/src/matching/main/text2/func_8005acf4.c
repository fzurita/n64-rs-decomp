/* @rodata_f32 0x3f800000=D_80033044 */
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

extern void func_8005a480(s32, s32, s32, void *, f32, f32, f32);
void func_8005acf4(s32 arg0, s32 arg1, s32 arg2, void *arg3, f32 arg4) {
    func_8005a480(arg0, arg1, arg2, arg3, 1.0f, 1.0f, arg4);
    *(s32 *)((u8 *)arg3 + 8) = 0;
}
