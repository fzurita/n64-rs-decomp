/* @rodata_f32 0x3f000000=ovl1_D_8009a2c4 0x3c888889=ovl1_D_8009a2c8 0x3e2aaaab=ovl1_D_8009a2cc */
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
    u8 pad0[0x1C];
    f32 f1C;
    f32 f20;
    u8 pad24[4];
} FrameInfo;

extern s32 func_80009f70(FrameInfo *);
extern f32 func_80017dc0(f32, f32);
extern s32 D_8012946c;

f32 ovl1_func_800bd404(void) {
    FrameInfo sp10;
    f32 rem;
    f32 dt;

    func_80009f70(&sp10);
    dt = sp10.f20;
    D_8012946c += 1;
    rem = func_80017dc0(dt, sp10.f1C);
    if (rem > 0.0f) {
        if ((rem / sp10.f1C) < 0.5f) {
            dt -= rem;
        } else {
            dt = (dt + sp10.f1C) - rem;
        }
    }
    if (dt <= 0.0f) {
        dt = 0.016666668f;
    }
    if (dt > 0.16666667f) {
        dt = 0.16666667f;
    }
    return dt;
}
