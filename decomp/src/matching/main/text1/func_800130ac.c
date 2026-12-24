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
    u8 pad[0x80];
    u32 f80;
} HalCtx;
typedef struct BufInfo {
    s32 f0;
    u8 *f4;
} BufInfo;
typedef struct PoolBuf {
    u8 pad[0x1000];
    u8 arr[0x400];
} PoolBuf;
extern BufInfo D_80100498;
extern PoolBuf D_801004a0;
extern s32 D_80105f70;
extern s32 D_80105f94;
extern u8 D_8010c044;
extern HalCtx D_8010c430;
void func_800130ac(void) {
    u32 i;
    D_8010c044 = 1;
    for (i = 0; i < D_8010c430.f80; i++) {
        D_80100498.f4[i] = 0;
    }
    D_80105f70 = 0;
    for (i = 0; i < 0x400; i++) {
        D_801004a0.arr[i] = 0;
    }
    D_80105f94 = 0;
}
