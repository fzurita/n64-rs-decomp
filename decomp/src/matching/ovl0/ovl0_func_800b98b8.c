/* @rodata_f32 0x41200000=ovl0_D_80097a18 */
/* @rodata_f32 0x3f000000=ovl0_D_80097a1c */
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
    f32 m[12];
} Mat3x4;

typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    s32 pad34;
    void *unk38;
    u8 pad3C[0x7C - 0x3C];
    s32 unk7C;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, Mat3x4 *, s32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern void ovl0_func_800e48b4(void *, Mat3x4 *, s32);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80097a14;
extern s32 ovl0_D_800fc19c;

s32 ovl0_func_800b98b8(AiWrap *arg0) {
    Mat3x4 mat0;
    Mat3x4 mat1;
    Mat3x4 mat2;
    f32 spd0;
    f32 spd1;
    AiObj *obj = arg0->obj;

    func_8004fbc4(obj->model, &ovl0_D_80097a14, 0, &mat0, &mat2, 0);
    func_8004fbc4(obj->model, &ovl0_D_80097a14, 1, &mat1, &mat2, 1);
    ovl0_func_800e48b4(obj->unk38, &mat0, 0);
    ovl0_func_800e48b4(obj->unk38, &mat1, 1);
    if (ovl0_func_800e3340(obj->unk38, &mat0, 0, &spd0) == 1 &&
        ovl0_func_800e3340(obj->unk38, &mat1, 0, &spd1) == 1) {
        ovl0_func_800e4ab8(obj->unk38, 2, &mat0, &ovl0_D_800fc19c, 1, 10.0f, spd0);
        ovl0_func_800e4ab8(obj->unk38, 2, &mat1, &ovl0_D_800fc19c, 0, 10.0f, spd1);
        obj->unk7C = 0;
        func_800864bc(NULL, obj, obj->vel, 18.0f, 0.5f, 0, 0x15, 0x7F, 0x28);
    }
    return 0;
}
