/* @rodata_f32 0x41200000=ovl0_D_80097c54 */
/* @rodata_f32 0x3f000000=ovl0_D_80097c58 */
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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} Mat3x4;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    void *unk38;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern Vec3f *ovl0_func_800e4474(void *, Mat3x4 *);
extern void ovl0_func_800e48b4(void *, Mat3x4 *, s32);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern Vec3f ovl0_D_80097c48;

s32 ovl0_func_800bbc8c(AiWrap *arg0) {
    Vec3f up;
    Vec3f fwd;
    Vec3f right;
    Mat3x4 tmp_mat;
    Mat3x4 mat;
    f32 spd;
    AiObj *obj;
    Vec3f *tgt;

    up = ovl0_D_80097c48;
    obj = arg0->obj;
    tgt = ovl0_func_800e4474(obj->unk38, &tmp_mat);
    fwd.x = tgt->x - obj->pos.x;
    fwd.y = tgt->y - obj->pos.y;
    fwd.z = tgt->z - obj->pos.z;
    func_80013f98(&right, &up, &fwd);
    func_80013f98(&up, &fwd, &right);
    func_800188d0(&up);
    func_800188d0(&right);
    func_800188d0(&fwd);
    mat.fwd = fwd;
    mat.up = up;
    mat.pos = obj->pos;
    ovl0_func_800e48b4(obj->unk38, &mat, 0);
    if (ovl0_func_800e3340(obj->unk38, &mat, 0, &spd) == 1) {
        ovl0_func_800e4ab8(obj->unk38, 3, &mat, NULL, 1, 10.0f, spd);
        func_800864bc(NULL, obj, &obj->vel, 20.0f, 0.5f, 0, 0x1C, 0x73, 0);
    }
    return 0;
}
