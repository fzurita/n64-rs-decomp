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
} Vec3_800d397c;

typedef struct {
    u8 pad0[0x1C];
    f32 mat[12];
} Part_800d397c;

typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3_800d397c pivot;
    Vec3_800d397c scale;
    f32 rot[4];
    Vec3_800d397c trans;
} Anim_800d397c;

typedef struct {
    u8 pad0[0x1C];
    f32 recoil[3];
} AiSub_800d397c;

typedef struct {
    u8 pad0[0x1A8];
    AiSub_800d397c *sub;
} Ai_800d397c;

typedef struct {
    u8 pad0[0x30];
    u8 *model;
    u8 pad34[4];
    Ai_800d397c *ai;
    Part_800d397c *partA[3];
    Part_800d397c *partB[3];
    Part_800d397c *partC[3];
    Anim_800d397c *animA[3];
    Anim_800d397c *animB[3];
    Anim_800d397c *animC[3];
    u8 pad84[4];
    f32 unk88;
    f32 yaw[3];
    f32 pitch[3];
    u8 padA4[0xE];
    u8 unkB2;
} Obj_800d397c;

typedef struct {
    u8 pad0[0x84];
    f32 recoilScale[3];
} Cfg_800d397c;

extern void func_80017e0c(f32 *);
extern s32 func_80017e4c(f32 *, f32, f32, f32);
extern s32 func_80017e80(f32 *, f32, f32, f32);
extern s32 func_80017edc(f32 *, f32);
extern s32 func_80017f78(f32 *, f32);
extern s32 func_80018768(f32 *, f32 *);
extern void func_800513b0(void *, void *, f32);
extern s32 ovl0_func_800e3bd8(Ai_800d397c *);
extern Cfg_800d397c ovl0_D_800fc880[];

static inline void pre_xform_800d397c(f32 *m, Anim_800d397c *a) {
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

static inline void post_xform_800d397c(f32 *m, Anim_800d397c *a) {
    if ((a->flags & 9) == 9) {
        func_80017e4c(m, a->trans.x + a->pivot.x, a->trans.y + a->pivot.y, a->trans.z + a->pivot.z);
    } else if ((a->flags & 9) == 8) {
        func_80017e4c(m, a->trans.x, a->trans.y, a->trans.z);
    } else if ((a->flags & 1) != 0) {
        func_80017e4c(m, a->pivot.x, a->pivot.y, a->pivot.z);
    }
}

void ovl0_func_800d397c(Obj_800d397c *arg0) {
    AiSub_800d397c *sub = arg0->ai->sub;
    s32 i;

    if (ovl0_func_800e3bd8(arg0->ai) > 0) {
        for (i = 0; i < 3; i++) {
            if (arg0->partA[i] != NULL) {
                f32 *m = arg0->partA[i]->mat;
                Anim_800d397c *a = arg0->animA[i];
                pre_xform_800d397c(m, a);
                func_80017f78(m, arg0->yaw[i]);
                post_xform_800d397c(m, a);
            }
            if (arg0->partB[i] != NULL) {
                f32 *m = arg0->partB[i]->mat;
                Anim_800d397c *a = arg0->animB[i];
                pre_xform_800d397c(m, a);
                if (arg0->partC[i] == NULL) {
                    func_80017e4c(m, 0.0f, 0.0f, -sub->recoil[i] * ovl0_D_800fc880[arg0->unkB2].recoilScale[i]);
                }
                func_80017edc(m, arg0->pitch[i]);
                post_xform_800d397c(m, a);
            }
            if (arg0->partC[i] != NULL) {
                f32 *m = arg0->partC[i]->mat;
                Anim_800d397c *a = arg0->animC[i];
                pre_xform_800d397c(m, a);
                func_80017e4c(m, 0.0f, 0.0f, -sub->recoil[i] * ovl0_D_800fc880[arg0->unkB2].recoilScale[i]);
                post_xform_800d397c(m, a);
            }
        }
    }
    func_800513b0(arg0->model + 0x28, arg0, arg0->unk88);
}
