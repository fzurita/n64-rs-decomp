/* @rodata_f32 0x40a00000=ovl0_D_80097e48 */
/* @rodata_f32 0x41200000=ovl0_D_80097e4c */
/* @rodata_f32 0xbf800000=ovl0_D_80097e50 */
/* @rodata_f32 0x3ecccccd=ovl0_D_80097e54 */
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
    u8 pad4[8];
    f32 fC;
    f32 f10;
    u8 pad14[0xC];
} Msg58;

typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    s32 pad34;
    void *unk38;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_80035cac(u16, s32, Msg58 *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern s16 ovl0_func_800e44ec(void *);
extern void ovl0_func_800e4860(void *, f32, s32);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80097e40;
extern s32 ovl0_D_80097e44;
extern s32 ovl0_D_800fc214;

s32 ovl0_func_800bda78(AiWrap *arg0, s32 arg1) {
    Mat3x4 mat;
    Msg58 msg;
    AiObj *obj = arg0->obj;

    if (arg1 == 0) {
        func_8004fbc4(obj->model, &ovl0_D_80097e40, 0, &mat, 0, 0);
        ovl0_func_800e4860(obj->unk38, 1.0f / 15.0f, 0);
    } else {
        func_8004fbc4(obj->model, &ovl0_D_80097e44, 0, &mat, 0, 0);
    }
    if (ovl0_func_800e3340(obj->unk38, &mat, 0, NULL) == 1) {
        msg.f0 = 0;
        msg.f2 = ovl0_func_800e44ec(obj->unk38);
        msg.fC = 5.0f;
        msg.f10 = 10.0f;
        func_80035cac(ovl0_func_800e4ab8(obj->unk38, 5, &mat, &ovl0_D_800fc214, 1, 10.0f, -1.0f), 10, &msg);
        func_800864bc(NULL, obj, obj->vel, 20.0f, 0.4f, 0, 12, 120, 40);
    }
    return 0;
}
