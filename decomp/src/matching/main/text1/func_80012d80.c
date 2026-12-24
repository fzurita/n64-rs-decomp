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

typedef struct TimerCtx {
    u8 pad[0x10];
    s32 f10;
    s32 f14;
} TimerCtx;
extern TimerCtx D_8010c4e8;
extern s32 D_8011aad8;
void func_80012d80(void) {
    TimerCtx *t = &D_8010c4e8;
    if (t->f10 == -1) {
        t->f14 = 0;
    } else {
        t->f14 = D_8011aad8 - t->f10;
    }
    D_8010c4e8.f10 = D_8011aad8;
}
