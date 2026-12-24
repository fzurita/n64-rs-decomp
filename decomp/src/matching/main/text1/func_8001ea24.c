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

extern u16 D_8011db2a;
extern u16 D_8011db2c;
void func_8001ea24(s32 arg0, s32 arg1) {
    D_8011db2a = ((s32) (arg0 << 0x10) >> 0xD) + 0x28;
    D_8011db2c = ((s32) (arg1 << 0x10) >> 0xD) + 0x10;
}
