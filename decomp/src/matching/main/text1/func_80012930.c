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
    u8 pad[0x3B];
    s8 r;
    s8 g;
    s8 b;
    u8 pad3e[2];
    f32 f40;
    f32 f44;
} HalCtx;
extern HalCtx D_8010c430;
s32 func_80012930(s8 arg0, s8 arg1, s8 arg2, f32 arg3, f32 arg4) {
    HalCtx *c = &D_8010c430;
    c->r = arg0;
    c->g = arg1;
    c->b = arg2;
    c->f40 = arg3;
    c->f44 = (32.0f / arg4) + arg3;
    return 1;
}
