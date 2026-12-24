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
    volatile u8 f90;
    u8 f91;
} HalCtx;
extern s32 osRecvMesg();
extern void osYieldThread();
extern volatile u8 D_8002e798;
extern HalCtx D_8010c430;
extern s32 D_8011a8f0;
void func_80016820(void) {
    if (D_8010c430.f91 != 0) {
        while (D_8010c430.f90 != 0) {
            D_8002e798 = 1;
            osRecvMesg(&D_8011a8f0, 0, 1);
            D_8002e798 = 0;
            osYieldThread();
        }
        D_8010c430.f91 = 0;
    }
}
