/* @rodata_f32 0x3e4ccccd=ovl0_D_80098ca4 */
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
extern s32 ovl0_D_800989e4;
extern s32 ovl0_D_800989ec;

s32 ovl0_func_800cbc04(AiWrap *arg0) {
    Mat3x4 mat;
    AiObj *obj = arg0->obj;
    void *node = NULL;
    u8 fired;

    switch (obj->barrel) {
        case 0:
            node = &ovl0_D_800989e4;
            break;
        case 1:
            node = &ovl0_D_800989ec;
            break;
    }
    obj->barrel ^= 1;
    func_8004fbc4(obj->model, node, 0, &mat, 0, 0);
    fired = ovl0_func_800c943c(obj, &mat, 0.0f, obj->unk53);
    func_8004fbc4(obj->model, node, 1, &mat, 0, 0);
    fired |= ovl0_func_800c943c(obj, &mat, 0.0f, obj->unk53);
    if (fired == 1) {
        func_800864bc(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 0x2E, 0x6E, 0x3C);
    }
    return 0;
}
