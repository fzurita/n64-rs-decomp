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

typedef struct {
    u8 pad0[0x10];
    u32 pad_hi : 24;
    u32 b7 : 1;
    u32 pad65 : 2;
    u32 b4 : 1;
    u32 b3 : 1;
    u32 b2 : 1;
    u32 pad10 : 2;
    u8 pad14[0xC];
    s8 f20;
    s8 f21;
    s8 f22;
} S_8006381c;
extern S_8006381c D_80121710;
void func_8006381c(void) {
    S_8006381c *p = &D_80121710;
    p->f20 = 0x7F;
    p->f21 = 0x7F;
    p->f22 = 0x7F;
    p->b7 = 0;
    p->b2 = 0;
    p->b3 = 0;
    p->b4 = 1;
}
