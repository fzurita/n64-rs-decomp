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

extern void * func_800592ac();
extern s32 D_8003442c;
extern s32 D_8012b510;
void func_80070dbc(void) {
    D_8012b510 = func_800592ac(&D_8003442c);
}
