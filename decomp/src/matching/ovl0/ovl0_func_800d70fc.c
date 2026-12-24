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
} Vec3_800d70fc;

typedef struct {
    u8 pad0[0x1C];
    f32 mat[12];
} Part_800d70fc;

typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3_800d70fc pivot;
    Vec3_800d70fc scale;
    f32 rot[4];
    Vec3_800d70fc trans;
} Anim_800d70fc;

typedef struct {
    u8 pad0[0x30];
    u8 *model;
    u8 pad34[4];
    s32 ai;
    Part_800d70fc *partA[2];
    Part_800d70fc *partB[2];
    Part_800d70fc *partC[2];
    Anim_800d70fc *animA[2];
    Anim_800d70fc *animB[2];
    Anim_800d70fc *animC[2];
    u8 pad6C[4];
    f32 unk70;
    f32 yaw[2];
    f32 pitch[2];
    u8 pad84[0x15];
    u8 unk99;
    u8 pad9A[0x12];
    f32 recoil[2];
} Obj_800d70fc;

typedef struct {
    u8 pad0[0x58];
    f32 recoilScale[2];
} Cfg_800d70fc;

extern void func_80017e0c(f32 *);
extern s32 func_80017e4c(f32 *, f32, f32, f32);
extern s32 func_80017e80(f32 *, f32, f32, f32);
extern s32 func_80017edc(f32 *, f32);
extern s32 func_80017f78(f32 *, f32);
extern s32 func_80018768(f32 *, f32 *);
extern void func_800513b0(void *, void *, f32);
extern s32 ovl0_func_800e3bd8(s32);
extern Cfg_800d70fc ovl0_D_800fcbe0[];

static inline void pre_xform_800d70fc(f32 *m, Anim_800d70fc *a) {
    func_80017e0c(m);
    if ((a->flags & 1) != 0) {
        func_80017e4c(m, -a->pivot.x, -a->pivot.y, -a->pivot.z);
    }
    if ((a->flags & 2) != 0) {
        func_80017e80(m, a->scale.x, a->scale.y, a->scale.z);
    }
    if ((a->flags & 4) != 0) {
        func_80018768(m, a->rot);
    }
}

static inline void post_xform_800d70fc(f32 *m, Anim_800d70fc *a) {
    if ((a->flags & 9) == 9) {
        func_80017e4c(m, a->trans.x + a->pivot.x, a->trans.y + a->pivot.y, a->trans.z + a->pivot.z);
    } else if ((a->flags & 9) == 8) {
        func_80017e4c(m, a->trans.x, a->trans.y, a->trans.z);
    } else if ((a->flags & 1) != 0) {
        func_80017e4c(m, a->pivot.x, a->pivot.y, a->pivot.z);
    }
}

void ovl0_func_800d70fc(Obj_800d70fc *arg0) {
    s32 i;

    func_800513b0(arg0->model + 0x28, arg0, arg0->unk70);
    if (ovl0_func_800e3bd8(arg0->ai) > 0) {
        for (i = 0; i < 2; i++) {
            if (arg0->partA[i] != NULL) {
                f32 *m = arg0->partA[i]->mat;
                Anim_800d70fc *a = arg0->animA[i];
                pre_xform_800d70fc(m, a);
                func_80017f78(m, arg0->yaw[i]);
                post_xform_800d70fc(m, a);
            }
            if (arg0->partB[i] != NULL) {
                f32 *m = arg0->partB[i]->mat;
                Anim_800d70fc *a = arg0->animB[i];
                pre_xform_800d70fc(m, a);
                if (arg0->partC[i] == NULL) {
                    func_80017e4c(m, 0.0f, 0.0f, -arg0->recoil[i] * ovl0_D_800fcbe0[arg0->unk99].recoilScale[i]);
                }
                func_80017edc(m, arg0->pitch[i]);
                post_xform_800d70fc(m, a);
            }
            if (arg0->partC[i] != NULL) {
                f32 *m = arg0->partC[i]->mat;
                Anim_800d70fc *a = arg0->animC[i];
                pre_xform_800d70fc(m, a);
                func_80017e4c(m, 0.0f, 0.0f, -arg0->recoil[i] * ovl0_D_800fcbe0[arg0->unk99].recoilScale[i]);
                post_xform_800d70fc(m, a);
            }
        }
    }
}
