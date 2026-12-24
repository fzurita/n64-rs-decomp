typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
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
    f32 m[12];
} Mat3x4;

typedef struct ModelNode {
    u8 pad0[8];
    struct ModelNode *parent;
    u8 padC[0x1C - 0xC];
    Mat3x4 local;
} ModelNode;

typedef struct {
    u8 pad0[0xC];
    ModelNode nodes[1];
} ModelInst;

typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
} NodeAnimInfo;

typedef struct {
    ModelInst *inst;
} CraftVars;

typedef struct {
    s32 player;
    f32 speed_scale;
    NodeAnimInfo *info[4];
    ModelNode *node[4];
    u16 target[2];
    Mat3x4 base_mtx[2];
    Vec3f pivot[2];
    f32 yaw_target[2];
    f32 yaw[2];
    f32 pitch_target[2];
    f32 pitch[2];
} FalconVars;

extern ModelNode *func_80050c98(ModelInst *, char *, NodeAnimInfo **);
extern void func_80017e0c(Mat3x4 *);
extern void func_80013c14(Mat3x4 *, Mat3x4 *, Mat3x4 *);

extern char ovl0_D_80096e30[];
extern char ovl0_D_80096e3c[];
extern char ovl0_D_80096e48[];
extern char ovl0_D_80096e54[];

static __inline__ void init_turret(Mat3x4 *out, ModelNode *node, ModelNode *root) {
    ModelNode *n;
    func_80017e0c(out);
    for (n = node->parent; n != NULL && n != root; n = n->parent) {
        Mat3x4 prev = *out;
        func_80013c14(&n->local, &prev, out);
    }
}

void ovl0_func_800ac200(CraftVars *cv, FalconVars *fv) {
    fv->node[0] = func_80050c98(cv->inst, ovl0_D_80096e30, &fv->info[0]);
    fv->node[1] = func_80050c98(cv->inst, ovl0_D_80096e3c, &fv->info[1]);
    fv->node[2] = func_80050c98(cv->inst, ovl0_D_80096e48, &fv->info[2]);
    fv->node[3] = func_80050c98(cv->inst, ovl0_D_80096e54, &fv->info[3]);

    init_turret(&fv->base_mtx[0], fv->node[0], &cv->inst->nodes[0]);
    init_turret(&fv->base_mtx[1], fv->node[2], &cv->inst->nodes[0]);

    if ((fv->info[0]->flags & 1) != 0) {
        fv->pivot[0] = fv->info[0]->pivot;
    } else {
        fv->pivot[0].x = fv->pivot[0].y = fv->pivot[0].z = 0.0f;
    }

    if ((fv->info[2]->flags & 1) != 0) {
        fv->pivot[1] = fv->info[2]->pivot;
    } else {
        fv->pivot[1].x = fv->pivot[1].y = fv->pivot[1].z = 0.0f;
    }

    fv->target[0] = fv->target[1] = 0xFFFF;
    fv->yaw_target[0] = fv->yaw_target[1] = fv->yaw[0] = fv->yaw[1] = 0.0f;
    fv->pitch_target[0] = fv->pitch_target[1] = fv->pitch[0] = fv->pitch[1] = 0.0f;
}
