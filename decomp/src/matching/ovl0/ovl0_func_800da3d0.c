/* @rodata_f32 0x41200000=ovl0_D_80099804 0x41700000=ovl0_D_80099808 0x3f800000=ovl0_D_8009980c */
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
    u8 pad0[0x6C];
    u8 unk6C[0x24];
    f32 unk90;
    u8 pad94[0x0C];
    s32 unkA0;
    u8 padA4[0x08];
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    f32 unkB8;
} Sub_800da3d0;

typedef struct {
    u8 pad0[0x34];
    Sub_800da3d0 *unk34;
    s32 unk38;
    u8 pad3C[0x1C];
    f32 unk58;
    f32 unk5C;
    s16 unk60;
    u8 pad62[2];
    s16 unk64;
} Obj_800da3d0;

typedef struct {
    u8 pad0[4];
    Obj_800da3d0 *unk4;
} Wrapper_800da3d0;

extern f32 ovl0_func_800da2b0();
extern s32 ovl0_func_800e3b5c(s32, void *, void *);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern s32 D_801288b4;

void ovl0_func_800da3d0(Wrapper_800da3d0 *arg0) {
    Obj_800da3d0 *s0 = arg0->unk4;

    s0->unk64 = 0;
    s0->unk58 = s0->unk34->unk90;
    s0->unk5C = 10.0f;
    ovl0_func_800e3b5c(s0->unk38, s0->unk34->unk6C, s0->unk34);
    ovl0_func_800e431c(s0->unk38, s0->unk34->unkA0);
    if (s0->unk60 == 0) {
        Sub_800da3d0 *p = (Sub_800da3d0 *)((u32)(D_801288b4 * 4) + (u32)s0->unk34);
        ovl0_func_800e4374(s0->unk38, p->unkAC, p->unkB0, p->unkB4, p->unkB8);
        ovl0_func_800e4674(s0->unk38, 1.0f, 0.0f, 1.0f, 0.0f, (void *)&ovl0_func_800da2b0, 0, 10.0f, 15.0f, 0.0f);
    }
}
