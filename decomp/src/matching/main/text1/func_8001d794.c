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
u16 func_8001d794(u16 arg0) {
    void *temp_a0 = (void *)((arg0 * 4) + D_8010c034);
    if ((*(u16 *)(temp_a0)) & 1) {
        return (*(u16 *)((s8 *)((((*(u16 *)((s8 *)(temp_a0) + (2))) * 0x24) + D_8011ab08)) + (0xE)));
    }
    return 0xFFFF;
}
