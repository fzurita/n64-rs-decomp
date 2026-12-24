/* @rodata_f32 0x41200000=ovl0_D_80098824,ovl0_D_80098834 */
/* @rodata_f32 0x3e800000=ovl0_D_80098828 */
/* @rodata_f32 0x42480000=ovl0_D_8009882c */
/* @rodata_f32 0x3e99999a=ovl0_D_80098830 */
/* @rodata_f32 0x3dcccccd=ovl0_D_80098838 */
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
    u8 pad2[0x16];
    f32 f18;
    s8 f1C;
    u8 pad1D[3];
} Msg58;

typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    void *cfg;
    void *unk38;
    u8 pad3C[0xF8 - 0x3C];
    s32 unkF8;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_80035cac(u16, s32, Msg58 *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern void ovl0_func_800e2a60(void *, Mat3x4 *, f32, f32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_8009881c;
extern s32 ovl0_D_80098820;
extern s32 ovl0_D_800fc480;
extern s32 ovl0_D_800fc48c;
extern s32 D_801288b4;

s32 ovl0_func_800c7ae4(AiWrap *arg0, s32 arg1, s32 arg2) {
    Mat3x4 mat;
    Msg58 msg;
    f32 spd;
    AiObj *obj = arg0->obj;
    f32 val;

    if (arg2 == 0) {
        func_8004fbc4(obj->model, &ovl0_D_8009881c, 0, &mat, 0, 0);
        if (ovl0_func_800e3340(obj->unk38, &mat, 0, &spd) == 1) {
            val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xC0);
            val += 10.0f;
            val *= 0.25f;
            msg.f1C = 0;
            msg.f18 = val;
            if (val > 50.0f) {
                msg.f18 = 50.0f;
            }
            msg.f0 = 2;
            obj->unkF8 = 0;
            func_80035cac(ovl0_func_800e4ab8(obj->unk38, 2, &mat, &ovl0_D_800fc480, 1, 10.0f, spd), 10, &msg);
            func_800864bc(NULL, obj, obj->vel, 10.0f, 0.3f, 0, 0xC, 0x7D, 0x28);
        }
    } else {
        func_8004fbc4(obj->model, &ovl0_D_80098820, 0, &mat, 0, 0);
        val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xD4);
        if (val != 0.0f) {
            ovl0_func_800e2a60(obj->unk38, &mat, 10.0f, val);
        }
        if (ovl0_func_800e3340(obj->unk38, &mat, 1, &spd) == 1) {
            ovl0_func_800e4ab8(obj->unk38, 2, &mat, &ovl0_D_800fc48c, 1, 10.0f, spd);
            func_800864bc(NULL, obj, obj->vel, 10.0f, 0.1f, 0, 0x1C, 0x78, 0x28);
        }
    }
    return 0;
}
