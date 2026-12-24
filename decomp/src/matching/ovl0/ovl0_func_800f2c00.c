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

typedef struct { u8 pad_0[0x13]; u8 f_0x13; u8 pad_end[0x4]; } Elem2c00;
extern Elem2c00 ovl0_D_800feb10[];
u8 ovl0_func_800f2c00(s32 arg0) {
    return ovl0_D_800feb10[(u8)arg0].f_0x13;
}
