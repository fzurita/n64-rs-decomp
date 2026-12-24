/* @rodata_f32 0x3f000000=ovl0_D_8009902c */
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
    u8 pad0[0xDC];
    f32 fDC[4];
} AiCfg;

typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    AiCfg *cfg;
    void *unk38;
    u8 pad3C[0xCF - 0x3C];
    u8 unkCF;
    u8 padD0[0xDC - 0xD0];
    f32 unkDC;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern void ovl0_func_800e2a60(void *, Mat3x4 *, f32, f32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, WepEntry *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80099018;
extern WepEntry ovl0_D_800fc5b4[];
extern s32 D_801288b4;

s32 ovl0_func_800cf350(AiWrap *arg0) {
    Mat3x4 mat;
    f32 spd;
    AiObj *obj = arg0->obj;
    f32 val;

    func_8004fbc4(obj->model, &ovl0_D_80099018, 0, &mat, 0, 0);
    val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xDC);
    if (val != 0.0f) {
        ovl0_func_800e2a60(obj->unk38, &mat, ovl0_D_800fc5b4[obj->unkCF].fC, val);
    }
    if (ovl0_func_800e3340(obj->unk38, &mat, 0, &spd) == 1) {
        obj->unkDC = 0.0f;
        ovl0_func_800e4ab8(obj->unk38, 0, &mat, &ovl0_D_800fc5b4[obj->unkCF], 1, ovl0_D_800fc5b4[obj->unkCF].fC, spd);
        func_800864bc(NULL, obj, obj->vel, 19.0f, 0.5f, 0, 0x47, 0x78, 0x28);
    }
    return 0;
}
