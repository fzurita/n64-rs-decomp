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

extern s32 D_8010c034;
extern s32 D_8011ab08;
s32 func_8001d40c(u16 arg0, u16 *arg1, u16 *arg2) {
    s32 temp_v0;
    void *temp_a0;

    temp_a0 = (arg0 * 4) + D_8010c034;
    if ((*(u16 *)(temp_a0)) & 1) {
        temp_v0 = (*(u16 *)((s8 *)(temp_a0) + (2))) * 0x24;
        *arg1 = (*(u16 *)((s8 *)((temp_v0 + D_8011ab08)) + (8)));
        *arg2 = (*(u16 *)((s8 *)((temp_v0 + D_8011ab08)) + (0xA)));
        return 1;
    }
    return 0;
}
