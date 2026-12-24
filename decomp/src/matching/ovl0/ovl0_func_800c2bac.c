/* @rodata_f32 0x3e4ccccd=ovl0_D_80098350 0x41700000=ovl0_D_80098354 0x40c00000=ovl0_D_80098358 0x40600000=ovl0_D_8009835c 0x41200000=ovl0_D_80098368 0x3f800000=ovl0_D_8009836c 0x3ecccccd=ovl0_D_80098370 */
/* @rodata_f64 0x3f847ae140000000=ovl0_D_80098360 */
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

extern f64 fabs(f64);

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
    f32 q[4];
} Quat;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    f32 unk18;
    f32 unk1C;
    s32 unk20;
    u8 *types;
    u16 self_id;
    s8 unk2A;
    u8 pad2B;
    u16 hit_id;
    u8 pad2E[0x70 - 0x2E];
} SearchQuery;

typedef struct {
    u8 pad0[8];
    Mat3x4 *vars;
    s32 model;
} GameObj;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    u8 pad34[0x1C];
    s32 unk50;
    u8 pad54[0x1E];
    u16 obj_id;
} GunObj;

extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern GameObj *func_8003750c(u16);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern s32 func_80055c10(s32, u16, Mat3x4 *, Vec3f *, u16, f32, f32);
extern void func_8005f6bc(s32, Mat3x4 *);
extern void func_800864bc(void *, GunObj *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_func_800e3088(SearchQuery *);
extern f32 ovl0_func_800e402c(Mat3x4 *, Mat3x4 *, Vec3f *);
extern void ovl0_func_800e45b0(Mat3x4 *, Mat3x4 *, f32, Vec3f *);

extern s32 ovl0_D_8009811c;
extern s32 ovl0_D_80098120;
extern Vec3f ovl0_D_80098344;

s32 ovl0_func_800c2bac(GunObj *arg0, s32 arg1) {
    Mat3x4 mat;
    Vec3f params = ovl0_D_80098344;
    SearchQuery query;
    u8 types[2];
    Mat3x4 target_mat;
    Vec3f aim;
    Quat q;

    types[0] = 0xE;
    types[1] = 0xFF;
    if (arg1 == 0) {
        func_8004fbc4(arg0->model, &ovl0_D_8009811c, 0, &mat, 0, 0);
    } else {
        func_8004fbc4(arg0->model, &ovl0_D_80098120, 0, &mat, 0, 0);
    }
    arg0->unk50 = 0;
    mat.pos.x -= mat.fwd.x * 0.2f;
    mat.pos.y -= mat.fwd.y * 0.2f;
    mat.pos.z -= mat.fwd.z * 0.2f;
    query.pos = mat.pos;
    query.fwd = mat.fwd;
    query.unk18 = 6.0f;
    query.unk1C = 15.0f;
    query.unk20 = 0;
    query.types = types;
    query.self_id = arg0->obj_id;
    query.unk2A = 0;
    if (ovl0_func_800e3088(&query) == 0) {
        func_80055c10(3, arg0->obj_id, &mat, &params, 1, 10.0f, 1.0f);
    } else {
        GameObj *obj = func_8003750c(query.hit_id);
        f32 max_ang = 3.5f;
        f32 ang;
        if (obj->model == 0) {
            target_mat = *obj->vars;
        } else {
            target_mat = *obj->vars;
            func_8005f6bc(obj->model, &target_mat);
        }
        ovl0_func_800e45b0(&mat, &target_mat, 10.0f, &aim);
        target_mat.pos = aim;
        ang = ovl0_func_800e402c(&mat, &target_mat, &aim);
        if (fabs((f64)ang) > (f64)0.01f) {
            if (ang > max_ang) {
                ang = max_ang;
            } else if (ang < -max_ang) {
                ang = -max_ang;
            }
            func_800183d4(&q, &aim, ang);
            func_8001721c(&q, &mat.fwd, &mat.fwd);
            func_8001721c(&q, &mat.up, &mat.up);
        }
        func_80055c10(3, arg0->obj_id, &mat, &params, 1, 10.0f, 1.0f);
    }
    func_800864bc(NULL, arg0, &arg0->vel, 20.0f, 0.4f, 0, 0xC, 0x78, 0x28);
    return 0;
}
