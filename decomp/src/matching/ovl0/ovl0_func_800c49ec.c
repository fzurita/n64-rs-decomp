/* @rodata_f32 0x428c0000=ovl0_D_8009853c */
/* @rodata_f32 0x41200000=ovl0_D_80098540 */
/* @rodata_f32 0x3e99999a=ovl0_D_80098544 */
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
    void *cfg;
    void *unk38;
    u8 pad3C[0x5C - 0x3C];
    s16 unk5C;
    s16 pad5E;
    f32 unk60;
    u8 pad64[0xC5 - 0x64];
    u8 unkC5;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern void ovl0_func_800e2a60(void *, Mat3x4 *, f32, f32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern void ovl0_func_800e4860(void *, f32, s32);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80098534;
extern s32 ovl0_D_80098538;
extern s32 ovl0_D_800fc44c;
extern s32 D_801288b4;

s32 ovl0_func_800c49ec(AiWrap *arg0, s32 arg1) {
    Mat3x4 mat;
    f32 spd;
    AiObj *obj = arg0->obj;
    f32 val;

    if (obj->unk60 < 70.0f) {
        return 0;
    }
    if (obj->unk5C == 0) {
        if (arg1 == 0) {
            func_8004fbc4(obj->model, &ovl0_D_80098534, 0, &mat, 0, 0);
            ovl0_func_800e4860(obj->unk38, 1.0f / 6.0f, 0);
        } else {
            func_8004fbc4(obj->model, &ovl0_D_80098534, 1, &mat, 0, 0);
            obj->unk5C ^= 1;
        }
    } else {
        if (arg1 == 0) {
            func_8004fbc4(obj->model, &ovl0_D_80098538, 0, &mat, 0, 0);
            ovl0_func_800e4860(obj->unk38, 1.0f / 6.0f, 0);
        } else {
            func_8004fbc4(obj->model, &ovl0_D_80098538, 1, &mat, 0, 0);
            obj->unk5C ^= 1;
        }
    }
    if (obj->unkC5 == 1) {
        val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xE0);
    } else {
        val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0x100);
    }
    if (val != 0.0f) {
        ovl0_func_800e2a60(obj->unk38, &mat, 10.0f, val);
    }
    if (ovl0_func_800e3340(obj->unk38, &mat, 0, &spd) == 1) {
        ovl0_func_800e4ab8(obj->unk38, 2, &mat, &ovl0_D_800fc44c, 1, 10.0f, spd);
        func_800864bc(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x47, 0x6E, 0x28);
        return 0;
    }
    return 0;
}
