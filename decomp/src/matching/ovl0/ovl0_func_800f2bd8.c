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

typedef struct { u8 pad[0x12]; s8 f12; u8 f13; s32 f14; } Elem2bd8;
extern Elem2bd8 ovl0_D_800feb10[];
void ovl0_func_800f2bd8(s32 arg0, s8 arg1, s32 arg2) {
    ovl0_D_800feb10[(u8)arg0].f12 = arg1;
    ovl0_D_800feb10[(u8)arg0].f14 = arg2;
}
