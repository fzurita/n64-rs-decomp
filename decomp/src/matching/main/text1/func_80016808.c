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
    u8 pad[0x90];
    s8 f90;
    s8 f91;
} HalCtx;
extern HalCtx D_8010c430;
void func_80016808(void) {
    HalCtx *c = &D_8010c430;
    c->f90 = 1;
    c->f91 = 1;
}
