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

extern void *func_800020c0(s32, s32);
extern s32 func_8001c4cc(void);
extern void *D_8011aaf4;
s32 func_8001d924(void) {
    D_8011aaf4 = func_800020c0(0x3000, 0x80);
    if (D_8011aaf4 != NULL) {
        func_8001c4cc();
        return 1;
    }
    return 0;
}
