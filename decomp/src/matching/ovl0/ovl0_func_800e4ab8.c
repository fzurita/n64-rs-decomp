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
    s16 f0;
    u8 pad2[0x16];
    f32 f18;
    s8 f1C;
    u8 pad1D[3];
} MsgFire;
extern u16 func_80055c10(s32, u16, s32, s32, u8, f32, f32);
extern void func_80035cac(u16, s32, void *);
extern f32 ovl0_func_800e4aa0(void *);
u16 ovl0_func_800e4ab8(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, f32 arg5, f32 arg6) {
    MsgFire msg;
    u16 id;
    id = func_80055c10(arg1, *(u16 *)((u8 *)arg0 + 0x198), arg2, arg3, arg4, arg5, ovl0_func_800e4aa0(arg0));
    if (arg6 >= 0.0f) {
        msg.f18 = arg6;
        msg.f1C = (arg6 == 0.0f) ? 2 : 1;
        msg.f0 = 2;
        func_80035cac(id, 0xA, &msg);
    }
    return id;
}
