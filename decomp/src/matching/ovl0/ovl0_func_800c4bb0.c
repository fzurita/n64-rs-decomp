/* @rodata_f32 0x428c0000=ovl0_D_80098550 */
/* @rodata_f32 0x40a00000=ovl0_D_80098554 */
/* @rodata_f32 0xbf800000=ovl0_D_80098558 */
/* @rodata_f32 0x3e99999a=ovl0_D_8009855c */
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
    s16 f0;
    s16 f2;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    s8 f14;
    u8 pad15[0x0B];
} Msg58;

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
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_80035cac(u16, s32, Msg58 *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern void ovl0_func_800e2a60(void *, Mat3x4 *, f32, f32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern s16 ovl0_func_800e44ec(void *);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80098548;
extern s32 ovl0_D_800fc458;
extern s32 D_801288b4;

s32 ovl0_func_800c4bb0(AiWrap *arg0) {
    Mat3x4 mat;
    Msg58 msg;
    f32 spd;
    AiObj *obj = arg0->obj;
    f32 val;
    u16 id;

    if (obj->unk60 < 70.0f) {
        return 0;
    }
    func_8004fbc4(obj->model, &ovl0_D_80098548, obj->unk5C, &mat, 0, 0);
    obj->unk5C ^= 1;
    val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0x100);
    if (val != 0.0f) {
        ovl0_func_800e2a60(obj->unk38, &mat, 5.0f, val);
    }
    if (ovl0_func_800e3340(obj->unk38, &mat, 1, &spd) == 1) {
        id = ovl0_func_800e4ab8(obj->unk38, 11, &mat, &ovl0_D_800fc458, 0, 5.0f, spd);
        msg.f0 = 0;
        msg.f4 = 0.0f;
        msg.f8 = 0.0f;
        msg.fC = 0.0f;
        msg.f14 = 1;
        msg.f10 = -1.0f;
        msg.f2 = ovl0_func_800e44ec(obj->unk38);
        func_80035cac(id, 10, &msg);
        func_800864bc(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x2F, 0x78, 0x50);
    }
    return 0;
}
