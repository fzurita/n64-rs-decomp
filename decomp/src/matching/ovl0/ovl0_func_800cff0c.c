typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[0x1C];
    f32 local[12];
} ModelNode;

typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} NodeAnimInfo;

typedef struct {
    u8 pad0[0x28];
    f32 root[12];
} ModelInst;

typedef struct {
    u8 pad0[0x30];
    ModelInst *model;
    u8 pad34[0x3C - 0x34];
    ModelNode *yaw_node[2];
    ModelNode *pitch_node[2];
    NodeAnimInfo *yaw_info[2];
    NodeAnimInfo *pitch_info[2];
    u8 pad5C[4];
    s32 f60;
    f32 yaw[2];
    f32 pitch[2];
    u8 pad74[0xCF - 0x74];
    u8 type;
    u8 padD0[0xE4 - 0xD0];
    f32 recoil[2];
} TurretObj;

typedef struct {
    u8 pad0[0x48];
    f32 recoil_scale[2];
} TypeRec;

extern void func_80017e0c(void *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017e80(void *, f32, f32, f32);
extern void func_80017edc(void *, f32);
extern void func_80017f78(void *, f32);
extern void func_80018768(void *, f32 *);
extern void func_800513b0(void *, TurretObj *, s32);

extern TypeRec ovl0_D_800fc5f4[];

void ovl0_func_800cff0c(TurretObj *arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (arg0->yaw_node[i] != NULL) {
            f32 *m = arg0->yaw_node[i]->local;
            NodeAnimInfo *info = arg0->yaw_info[i];
            func_80017e0c(m);
            if ((info->flags & 1) != 0) {
                func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
            }
            if ((info->flags & 2) != 0) {
                func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
            }
            if ((info->flags & 4) != 0) {
                func_80018768(m, info->rot);
            }
            func_80017f78(m, arg0->yaw[i]);
            if ((info->flags & 9) == 9) {
                func_80017e4c(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
            } else if ((info->flags & 9) == 8) {
                func_80017e4c(m, info->trans.x, info->trans.y, info->trans.z);
            } else if ((info->flags & 1) != 0) {
                func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
            }
        }
        if (arg0->pitch_node[i] != NULL) {
            f32 *m = arg0->pitch_node[i]->local;
            NodeAnimInfo *info = arg0->pitch_info[i];
            func_80017e0c(m);
            if ((info->flags & 1) != 0) {
                func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
            }
            if ((info->flags & 2) != 0) {
                func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
            }
            if ((info->flags & 4) != 0) {
                func_80018768(m, info->rot);
            }
            func_80017e4c(m, 0.0f, 0.0f, -arg0->recoil[i] * ovl0_D_800fc5f4[arg0->type].recoil_scale[i]);
            func_80017edc(m, arg0->pitch[i]);
            if ((info->flags & 9) == 9) {
                func_80017e4c(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
            } else if ((info->flags & 9) == 8) {
                func_80017e4c(m, info->trans.x, info->trans.y, info->trans.z);
            } else if ((info->flags & 1) != 0) {
                func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
            }
        }
    }
    func_800513b0(arg0->model->root, arg0, arg0->f60);
}
