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
    u8 pad[0x6C];
    s32 arr[4];
} HalCtx;
extern HalCtx D_8010c430;
s32 func_80012aac(s32 arg0) {
    HalCtx *c = &D_8010c430;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (c->arr[i] == 0) {
            c->arr[i] = arg0;
            return 1;
        }
    }
    return 0;
}
