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

typedef struct HalCtx {
    s32 w;
    s32 h;
    u8 pad[8];
    s16 depth;
} HalCtx;
extern HalCtx D_8010c430;
s32 func_80016bd8(void) {
    HalCtx *c = &D_8010c430;
    if (c->depth >= 0x18) {
        return c->w * c->h * 4;
    }
    return c->w * c->h * 2;
}
