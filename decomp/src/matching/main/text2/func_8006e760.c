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
    f32 m[4][3];
} Mat43;

extern s16 func_80003b60(void);
extern void func_80018128(Mat43 *, f32);
extern void func_80017f78(Mat43 *, f32);

void func_8006e760(f32 *arg0, s16 arg1) {
    Mat43 m;
    func_80018128(&m, (f32)(func_80003b60() % arg1));
    func_80017f78(&m, (f32)func_80003b60());
    arg0[0] = -m.m[0][1];
    arg0[1] = -m.m[1][1];
    arg0[2] = -m.m[2][1];
}
