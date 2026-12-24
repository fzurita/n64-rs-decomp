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

typedef struct { u8 pad_0[0x14]; f32 f_0x14; } Elem2c28;
extern Elem2c28 ovl0_D_800feb10[];
f32 ovl0_func_800f2c28(s32 arg0) {
    return ovl0_D_800feb10[(u8)arg0].f_0x14;
}
