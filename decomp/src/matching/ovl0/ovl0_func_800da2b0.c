/* @rodata_f32 0x4019999a=ovl0_D_800997f8 0x41200000=ovl0_D_800997fc 0x3f4ccccd=ovl0_D_80099800 */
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
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x24];
} Transform_800da2b0;

typedef struct {
    Transform_800da2b0 tf;
    u8 pad30[8];
    void *unk38;
    u8 pad3C[8];
    f32 unk44;
} Obj_800da2b0;

typedef struct {
    u8 pad0[4];
    Obj_800da2b0 *unk4;
} Wrapper_800da2b0;

extern void ovl0_func_800e2a60(void *, void *, f32, f32);
extern s32 ovl0_func_800e3340(void *, void *, s32, f32 *);
extern u16 ovl0_func_800e4ab8(void *, s32, void *, void *, s32, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800fccac;

s32 ovl0_func_800da2b0(Wrapper_800da2b0 *arg0) {
    Obj_800da2b0 *s0 = arg0->unk4;
    Transform_800da2b0 sp28;
    f32 sp58;
    u8 res;

    sp28 = s0->tf;
    sp28.y -= s0->unk44 * 2.4f;
    ovl0_func_800e2a60(s0->unk38, &sp28, 10.0f, 45.0f);
    res = ovl0_func_800e3340(s0->unk38, &sp28, 0, &sp58);
    if (res == 1) {
        ovl0_func_800e4ab8(s0->unk38, 6, &sp28, &ovl0_D_800fccac, res, 10.0f, sp58);
        func_800864bc(0, s0, (u8 *)s0 + 0x24, 12.0f, 0.8f, 0, 0x1C, 0x6E, 0x28);
    }
    return 0;
}
