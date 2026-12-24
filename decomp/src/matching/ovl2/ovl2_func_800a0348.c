/* @rodata_f32 0x3f000000=ovl2_D_80096d24 0x3c888889=ovl2_D_80096d28 */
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
    u8 pad[0x1C];
    f32 refreshPeriod;
    f32 flipTime;
    u8 pad2[0x4];
} HalFrameTiming;

extern s32 func_80009f70(HalFrameTiming *);
extern f32 func_80017dc0(f32, f32);
extern s32 D_8012946c;

f32 ovl2_func_800a0348(void) {
    HalFrameTiming timing;
    f32 t;
    f32 rem;

    func_80009f70(&timing);
    t = timing.flipTime;
    D_8012946c++;
    rem = func_80017dc0(t, timing.refreshPeriod);
    if (rem > 0.0f) {
        if ((rem / timing.refreshPeriod) < 0.5f) {
            t -= rem;
        } else {
            t = (t + timing.refreshPeriod) - rem;
        }
    }
    if (t <= 0.0f) {
        t = 0.016666668f;
    }
    return t;
}
