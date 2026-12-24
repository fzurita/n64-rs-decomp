/* @rodata_f32 0x3e99999a=ovl0_D_80099028 */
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
    u8 pad0[0xC];
    f32 fC;
} WepEntry;

typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    void *cfg;
    void *unk38;
    u8 pad3C[0xE0 - 0x3C];
    f32 unkE0;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, Mat3x4 *, s32);
extern void ovl0_func_800e2a60(void *, Mat3x4 *, f32, f32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, WepEntry *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80099024;
extern WepEntry ovl0_D_800fc5e4;
extern s32 D_801288b4;

s32 ovl0_func_800cf1ac(AiWrap *arg0) {
    Mat3x4 mat0;
    Mat3x4 mat1;
    Mat3x4 mat2;
    f32 spd;
    AiObj *obj = arg0->obj;
    f32 val;

    func_8004fbc4(obj->model, &ovl0_D_80099024, 0, &mat0, &mat2, 0);
    func_8004fbc4(obj->model, &ovl0_D_80099024, 1, &mat1, &mat2, 1);
    val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xDC);
    if (val != 0.0f) {
        ovl0_func_800e2a60(obj->unk38, &mat0, ovl0_D_800fc5e4.fC, val);
        ovl0_func_800e2a60(obj->unk38, &mat1, ovl0_D_800fc5e4.fC, val);
    }
    if (ovl0_func_800e3340(obj->unk38, &mat0, 1, &spd) == 1) {
        obj->unkE0 = 0.0f;
        ovl0_func_800e4ab8(obj->unk38, 0, &mat0, &ovl0_D_800fc5e4, 1, ovl0_D_800fc5e4.fC, spd);
        ovl0_func_800e4ab8(obj->unk38, 0, &mat1, &ovl0_D_800fc5e4, 0, ovl0_D_800fc5e4.fC, spd);
        func_800864bc(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x1C, 0x78, 0x28);
    }
    return 0;
}
