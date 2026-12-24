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

typedef struct {
    u8 pad_0[8];
    f32 vel[3];
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1c;
    s32 f_0x20;
    f32 f_0x24;
    s32 f_0x28;
    f32 f_0x2c;
} Unk6e5e4;

extern s16 func_80003b60(void);
extern void func_80018128(Mat43 *, f32);
extern void func_80017f78(Mat43 *, f32);

static inline void rand_dir(f32 *arg0, s16 arg1) {
    Mat43 m;
    func_80018128(&m, (f32)(func_80003b60() % arg1));
    func_80017f78(&m, (f32)func_80003b60());
    arg0[0] = -m.m[0][1];
    arg0[1] = -m.m[1][1];
    arg0[2] = -m.m[2][1];
}

void func_8006e5e4(Unk6e5e4 *arg0) {
    rand_dir(arg0->vel, 45);
    arg0->f_0x14 = 8.0f;
    arg0->vel[0] *= 4.0f;
    arg0->vel[1] *= 4.0f;
    arg0->vel[2] *= 4.0f;
    arg0->f_0x2c = 360.0f;
    arg0->f_0x1c = 0.5f;
    arg0->f_0x18 = -2.0f;
    arg0->f_0x20 = 0;
    arg0->f_0x24 = -0.05f;
    arg0->f_0x28 = 0;
}
