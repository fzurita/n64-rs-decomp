/* @rodata_f32 0x3f800000=ovl1_D_80097290 */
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

extern s32 func_8000227c(void *);
extern u8 func_8005b650(u16, u8);
extern s32 func_8005b7dc(f32);
extern u8 func_8005c58c(u8);
extern s32 func_8005c5e0(u8);

typedef struct {
    f32 delay;
    f32 timer;
    u16 samples[8];
    u16 count;
    u8 idx;
    u8 vol;
    u8 handle;
    u8 active;
    u8 stopping;
    u8 pad1F;
    f32 fade;
} SpeechQueue;

s32 ovl1_func_800aad70(SpeechQueue *arg0, f32 arg1) {
    if (arg0 == NULL) {
        return 1;
    }
    if (arg0->stopping == 1) {
        if (arg0->handle != 0) {
            arg0->fade += arg1;
            if (arg0->fade > 1.0f) {
                arg0->fade = 1.0f;
            }
            func_8005b7dc(1.0f - arg0->fade);
            if (arg0->fade == 1.0f) {
                func_8005c5e0(arg0->handle);
                return 1;
            }
            return 0;
        }
        func_8000227c(arg0);
        return 1;
    }
    if (arg0->active != 0) {
        if (arg0->handle != 0) {
            if (!func_8005c58c(arg0->handle)) {
                arg0->handle = 0;
            }
        } else {
            arg0->timer += arg1;
            if (arg0->timer > arg0->delay) {
                arg0->timer = 0.0f;
                arg0->active = 0;
            }
        }
    } else {
        if (arg0->idx == arg0->count) {
            func_8000227c(arg0);
            return 1;
        }
        arg0->handle = func_8005b650(arg0->samples[arg0->idx], arg0->vol);
        arg0->active = 1;
        arg0->idx += 1;
    }
    return 0;
}
