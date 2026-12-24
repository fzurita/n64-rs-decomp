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

extern u16 D_8012b0c8[14];
void func_800610f8(void) {
    s32 i;
    u16 v = 0xFFFF;
    for (i = 13; i >= 0; i--) {
        D_8012b0c8[i] = v;
    }
}
