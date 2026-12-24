/* @rodata_f32 0x3fc90fdb=D_800008c0 */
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

extern f32 func_80016ce0();
f32 func_80017de4(void) {
    return 1.5707964f - func_80016ce0();
}
