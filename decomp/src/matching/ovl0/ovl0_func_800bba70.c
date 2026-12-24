/* @rodata_f32 0x41200000=ovl0_D_80097c24 */
/* @rodata_f32 0x3f000000=ovl0_D_80097c28 */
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
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern void ovl0_func_800e48b4(void *, Mat3x4 *, s32);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80097a20;
extern s32 ovl0_D_800fc19c;

s32 ovl0_func_800bba70(AiWrap *arg0) {
    Mat3x4 mat;
    f32 spd;
    AiObj *obj = arg0->obj;

    func_8004fbc4(obj->model, &ovl0_D_80097a20, 0, &mat, 0, 0);
    ovl0_func_800e48b4(obj->unk38, &mat, 0);
    if (ovl0_func_800e3340(obj->unk38, &mat, 0, &spd) == 1) {
        ovl0_func_800e4ab8(obj->unk38, 0, &mat, &ovl0_D_800fc19c, 1, 10.0f, spd);
        func_800864bc(NULL, obj, obj->vel, 15.0f, 0.5f, 0, 0x15, 0x7F, 0x28);
    }
    return 0;
}
