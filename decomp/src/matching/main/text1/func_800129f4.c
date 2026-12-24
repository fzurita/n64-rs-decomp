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
    u8 pad[0x48];
    s16 f48;
    s16 f4a;
    s16 f4c;
    s16 f4e;
    s8 f50;
    s8 f51;
    s8 f52;
    s8 pad53;
    s8 f54;
    s8 f55;
    s8 f56;
} HalCtx;
extern HalCtx D_8010c430;
s32 func_800129f4(s8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s8 arg5, s8 arg6, s8 arg7) {
    HalCtx *c = &D_8010c430;
    c->f54 = 1;
    c->f48 = arg1;
    c->f4a = arg2;
    c->f4c = arg3;
    c->f55 = arg0;
    c->f56 = 0;
    c->f50 = arg5;
    c->f51 = arg6;
    c->f52 = arg7;
    c->f4e = arg4;
    return 1;
}
