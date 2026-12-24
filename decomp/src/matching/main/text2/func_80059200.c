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

extern void *func_800020c0(u32, u32);
extern s32 func_800051dc(s32, s32, s32, s32, s32);
extern u8 func_800053a0(s32, s32);
extern u32 func_8000548c(s32, s32);
extern u8 func_800055a0(s32, s32, s32, s32, u32, void *);
extern s32 D_801288cc;
extern s32 D_801294f0;
void *func_80059200(s32 arg0, u16 arg1) {
    u32 sz;
    void *buf;
    s32 h;
    sz = func_8000548c(D_801288cc, arg0);
    buf = func_800020c0(sz, arg1);
    h = func_800051dc(D_801294f0, 0, D_801288cc, arg0, 0);
    func_800055a0(D_801294f0, 0, h, 0, sz, buf);
    func_800053a0(D_801294f0, h);
    return buf;
}
