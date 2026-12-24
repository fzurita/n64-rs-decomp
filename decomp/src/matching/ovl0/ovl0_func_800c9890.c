/* @rodata_f32 0x3e4ccccd=ovl0_D_800989d8,ovl0_D_800989dc */
/* @rodata_f32 0x40800000=ovl0_D_800989e0 */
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
    f32 m[9];
    f32 vx;
    f32 vy;
    f32 vz;
} Mat3x4;

typedef struct {
    u8 pad0[0x24];
    f32 vx;
    f32 vy;
    f32 vz;
    s32 model;
    s32 pad34;
    void *unk38;
    u8 pad3C[0x53 - 0x3C];
    u8 unk53;
    u8 pad54[0x5E - 0x54];
    u8 barrel;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern u8 ovl0_func_800c943c(AiObj *, Mat3x4 *, f32, u8);
extern void ovl0_func_800e4860(void *, f32, s32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800989bc;
extern s32 ovl0_D_800989c4;
extern s32 ovl0_D_800989d4;

s32 ovl0_func_800c9890(AiWrap *arg0, s32 arg1) {
    Mat3x4 mat;
    u8 type;
    AiObj *obj;
    void *node = NULL;
    s32 idx = 0;

    obj = arg0->obj;
    type = obj->unk53;
    switch (type) {
        case 0:
        default:
            switch (obj->barrel) {
                case 0:
                    node = &ovl0_D_800989bc;
                    break;
                case 1:
                    node = &ovl0_D_800989bc;
                    idx = 1;
                    break;
            }
            obj->barrel ^= 1;
            func_8004fbc4(obj->model, node, idx, &mat, 0, 0);
            do { type = ovl0_func_800c943c(obj, &mat, 0.0f, obj->unk53); } while (0);
            if (arg1 == 0) {
                ovl0_func_800e4860(obj->unk38, 1.0f / 30.0f, 0);
            }
            if (type == 1) {
                func_800864bc(NULL, obj, &obj->vx, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
            }
            break;
        case 1:
            if (obj->barrel == 0) {
                node = &ovl0_D_800989c4;
            }
            func_8004fbc4(obj->model, node, 0, &mat, 0, 0);
            if (ovl0_func_800c943c(obj, &mat, 0.0f, obj->unk53) == type) {
                func_800864bc(NULL, obj, &obj->vx, 20.0f, 0.2f, 0, 0x33, 0x78, 0x3C);
            }
            break;
        case 4:
            func_8004fbc4(obj->model, &ovl0_D_800989d4, 0, &mat, 0, 0);
            mat.vx = obj->vx;
            mat.vy = obj->vy + 4.0f;
            mat.vz = obj->vz;
            ovl0_func_800c943c(obj, &mat, 0.0f, obj->unk53);
            break;
    }
    return 0;
}
