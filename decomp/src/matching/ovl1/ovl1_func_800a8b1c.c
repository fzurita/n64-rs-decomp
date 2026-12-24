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

extern void *func_800020c0(s32, u16);

typedef struct {
    u8 pad0[0xE];
    u16 f0E;
    u8 pad10[0x76C];
    s32 f77C[16];
} Unk800a8b1c;

void ovl1_func_800a8b1c(Unk800a8b1c *arg0) {
    u8 *ptr;
    u8 i;

    ptr = (u8 *)func_800020c0(0x800, arg0->f0E);
    for (i = 0; i < 16; i++) {
        arg0->f77C[i] = (s32)(ptr + (i << 7));
    }
}
