/* @rodata_f32 0x41200000=ovl0_D_80098124 */
/* @rodata_f32 0x3ecccccd=ovl0_D_80098128 */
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
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x18];
    f32 vel[3];
    s32 model;
    void *cfg;
    void *unk38;
    u8 pad3C[0x64 - 0x3C];
    s32 unk64;
    s32 pad68;
    f32 unk6C;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern void ovl0_func_800e2a60(void *, Mat3x4 *, f32, f32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern void ovl0_func_800e4860(void *, f32, s32);
extern void ovl0_func_800e48b4(void *, Mat3x4 *, s32);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_8009811c;
extern s32 ovl0_D_80098120;
extern s32 ovl0_D_800fc288;
extern s32 D_801288b4;

s32 ovl0_func_800c09ec(AiWrap *arg0, s32 arg1) {
    Mat3x4 mat;
    f32 spd;
    AiObj *obj = arg0->obj;
    f32 val;

    if (arg1 == 0) {
        func_8004fbc4(obj->model, &ovl0_D_8009811c, 0, &mat, 0, 0);
        ovl0_func_800e4860(obj->unk38, 1.0f / 15.0f, 0);
        obj->unk6C = mat.m[1] - obj->y;
        obj->unk64 = 0;
    } else {
        func_8004fbc4(obj->model, &ovl0_D_80098120, 0, &mat, 0, 0);
    }
    val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xD8);
    if (val != 0.0f) {
        ovl0_func_800e2a60(obj->unk38, &mat, 10.0f, val);
    }
    ovl0_func_800e48b4(obj->unk38, &mat, 0);
    if (ovl0_func_800e3340(obj->unk38, &mat, 0, &spd) == 1) {
        ovl0_func_800e4ab8(obj->unk38, 3, &mat, &ovl0_D_800fc288, 1, 10.0f, spd);
        func_800864bc(NULL, obj, obj->vel, 20.0f, 0.4f, 0, 12, 120, 40);
    }
    return 0;
}
