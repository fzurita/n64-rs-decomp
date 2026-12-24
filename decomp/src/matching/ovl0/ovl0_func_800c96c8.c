/* @rodata_f32 0x3e4ccccd=ovl0_D_800989cc,ovl0_D_800989d0 */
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
    u8 pad34[0x53 - 0x34];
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
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800989bc;
extern s32 ovl0_D_800989c0;
extern s32 ovl0_D_800989c4;

s32 ovl0_func_800c96c8(AiWrap *arg0) {
    Mat3x4 mat;
    AiObj *obj = arg0->obj;
    void *node = NULL;
    s32 idx = 0;

    {
        s32 t = obj->unk53;
        if (t < 4) {
            if (t >= 2) goto c235;
        } else if (t == 5) {
            goto c235;
        }
    }
    switch (obj->barrel) {
        case 0:
            node = &ovl0_D_800989bc;
            idx = 0;
            break;
        case 1:
            node = &ovl0_D_800989bc;
            idx = 1;
            break;
        case 2:
            node = &ovl0_D_800989c0;
            idx = 0;
            break;
        case 3:
            node = &ovl0_D_800989c0;
            idx = 1;
            break;
    }
    obj->barrel = (obj->barrel + 1) & 3;
    func_8004fbc4(obj->model, node, idx, &mat, 0, 0);
    if (ovl0_func_800c943c(obj, &mat, 0.0f, obj->unk53) == 1) {
        if (obj->unk53 == 1) {
            func_800864bc(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 0x33, 0x78, 0x3C);
        } else {
            func_800864bc(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
        }
    }
    goto done;
c235:
    obj->barrel = (obj->barrel & 1) ^ 1;
    func_8004fbc4(obj->model, &ovl0_D_800989c4, obj->barrel, &mat, 0, 0);
    ovl0_func_800c943c(obj, &mat, 0.0f, obj->unk53);
done:
    return 0;
}
