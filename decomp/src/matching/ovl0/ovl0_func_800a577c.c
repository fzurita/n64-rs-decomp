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

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x19C]; Vec3 f19C; u8 pad1[0x2A0 - 0x1A8]; } CraftA5;
extern CraftA5 D_80128988[];
void ovl0_func_800a577c(s32 arg0, Vec3 *arg1) {
    D_80128988[(u8)arg0].f19C = *arg1;
}
