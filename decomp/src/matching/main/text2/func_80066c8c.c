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

typedef struct { f32 m[4][3]; } Mat43;

extern s16 func_80003b60(void);
extern void func_80018128(Mat43 *, f32);
extern void func_80017f78(Mat43 *, f32);
extern void func_80017edc(Mat43 *, f32);

void func_80066c8c(f32 *arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Mat43 m;
    f32 angle;
    if (arg3 != 0) {
        angle = (f32)(arg4 + (func_80003b60() % arg3));
    } else {
        angle = (f32)arg4;
    }
    func_80018128(&m, angle);
    func_80017f78(&m, (f32)func_80003b60());
    if (arg5 != 0) {
        func_80017edc(&m, (f32)arg5);
    }
    if (arg6 != 0) {
        func_80017f78(&m, (f32)arg6);
    }
    arg1[0] = -m.m[0][1];
    arg1[1] = -m.m[1][1];
    arg1[2] = -m.m[2][1];
    arg0[0] = arg1[0] * arg2;
    arg0[1] = arg1[1] * arg2;
    arg0[2] = arg1[2] * arg2;
}
