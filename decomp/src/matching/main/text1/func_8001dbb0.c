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

extern s32 D_8011ab08;
u16 func_8001dbb0(u16 arg0) {
    return (*(u16 *)((s8 *)(((arg0 * 0x24) + D_8011ab08)) + (0xA)));
}
