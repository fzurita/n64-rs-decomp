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
    f32 m[12];
} Mat3x4;

typedef struct {
    u8 pad0[0x28];
    Mat3x4 mat;
} ModelInst;

typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} PartInst;

typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} PartDef;

typedef struct {
    ModelInst *model;
    u8 phys[0x30];
} CraftObj;

typedef struct {
    u8 pad0[8];
    PartDef *pdef[4];
    PartInst *pinst[4];
    u16 target_id[2];
    Mat3x4 turret_mat[2];
    Vec3f turret_off[2];
    f32 aim_yaw[2];
    f32 cur_yaw[2];
    f32 aim_pitch[2];
    f32 cur_pitch[2];
} FalconData;

extern f64 fabs(f64);
extern void func_80013c14(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern void func_8001700c(Mat3x4 *, Mat3x4 *);
extern f32 func_80017de4(f32);
extern void func_80017e0c(Mat3x4 *);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018768(Mat3x4 *, f32 *);
extern f32 func_800188d0(Vec3f *);
extern u16 ovl0_func_800a7a58(void *, Vec3f *, u16, f32, f32, f32, u8);

static __inline__ void apply_part_y(PartInst *inst, PartDef *pd, f32 ang) {
    Mat3x4 *pm = &inst->mat;
    func_80017e0c(pm);
    if (pd->flags & 1) {
        func_80017e4c(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
    }
    if (pd->flags & 2) {
        func_80017e80(pm, pd->scale.x, pd->scale.y, pd->scale.z);
    }
    if (pd->flags & 4) {
        func_80018768(pm, pd->rot);
    }
    func_80017f78(pm, ang);
    if ((pd->flags & 9) == 9) {
        func_80017e4c(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
    } else if ((pd->flags & 9) == 8) {
        func_80017e4c(pm, pd->trans.x, pd->trans.y, pd->trans.z);
    } else if (pd->flags & 1) {
        func_80017e4c(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
    }
}

static __inline__ void apply_part_x(PartInst *inst, PartDef *pd, f32 ang) {
    Mat3x4 *pm = &inst->mat;
    func_80017e0c(pm);
    if (pd->flags & 1) {
        func_80017e4c(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
    }
    if (pd->flags & 2) {
        func_80017e80(pm, pd->scale.x, pd->scale.y, pd->scale.z);
    }
    if (pd->flags & 4) {
        func_80018768(pm, pd->rot);
    }
    func_80017edc(pm, ang);
    if ((pd->flags & 9) == 9) {
        func_80017e4c(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
    } else if ((pd->flags & 9) == 8) {
        func_80017e4c(pm, pd->trans.x, pd->trans.y, pd->trans.z);
    } else if (pd->flags & 1) {
        func_80017e4c(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
    }
}

static __inline__ f32 Falcon_TurretAngle(f32 cur, f32 target, f32 dt) {
    if (fabs((f64)(target - cur)) > (f64)0.35f) {
        f32 step;
        if (cur < target) {
            step = (target - cur > 180.0f) ? (-70.0f * dt) : (70.0f * dt);
        } else {
            step = (cur - target > 180.0f) ? (70.0f * dt) : (-70.0f * dt);
        }
        cur = cur + step;
        if (cur < 0.0f) {
            cur = cur + 360.0f;
        } else if (cur > 360.0f) {
            cur = cur - 360.0f;
        }
    } else {
        cur = target;
    }
    return cur;
}

void ovl0_func_800ac45c(CraftObj *arg0, FalconData *arg1, f32 arg2) {
    Vec3f target_pos;
    Vec3f local_pos;
    Vec3f dir;
    Mat3x4 world_m;
    Mat3x4 inv_m;
    u32 i;

    for (i = 0; i < 2; i++) {
        u16 tid = ovl0_func_800a7a58(&arg0->phys, &target_pos, arg1->target_id[i], 18.0f, 0.89f, 12.5f, i + 1);
        if (tid != 0xFFFF) {
            f32 dy;
            f32 xz_len;
            f32 yaw;

            arg1->target_id[i] = tid;
            func_80013c14(&arg0->model->mat, &arg1->turret_mat[i], &world_m);
            func_8001700c(&inv_m, &world_m);
            func_80013e38(&inv_m, &target_pos, &local_pos);
            dir.x = local_pos.x - arg1->turret_off[i].x;
            dir.y = local_pos.y - arg1->turret_off[i].y;
            dir.z = local_pos.z - arg1->turret_off[i].z;
            func_800188d0(&dir);
            dy = dir.y;
            dir.y = 0.0f;
            xz_len = func_800188d0(&dir);
            yaw = func_80017de4(dir.z) * 57.295776f;
            arg1->aim_yaw[i] = yaw;
            if (dir.x < 0.0f) {
                arg1->aim_yaw[i] = 360.0f - yaw;
            }
            if ((dy < 0.0f && i == 0) || (dy > 0.0f && i == 1)) {
                arg1->aim_pitch[i] = func_80017de4(xz_len) * 57.295776f;
            } else {
                arg1->aim_pitch[i] = 0.0f;
            }
        } else {
            arg1->aim_yaw[i] = 0.0f;
            arg1->aim_pitch[i] = 0.0f;
        }

        arg1->cur_yaw[i] = Falcon_TurretAngle(arg1->cur_yaw[i], arg1->aim_yaw[i], arg2);
        arg1->cur_pitch[i] = Falcon_TurretAngle(arg1->cur_pitch[i], arg1->aim_pitch[i], arg2);
    }

    apply_part_y(arg1->pinst[0], arg1->pdef[0], arg1->cur_yaw[0]);
    apply_part_x(arg1->pinst[1], arg1->pdef[1], arg1->cur_pitch[0]);
    apply_part_y(arg1->pinst[2], arg1->pdef[2], arg1->cur_yaw[1]);
    apply_part_x(arg1->pinst[3], arg1->pdef[3], -arg1->cur_pitch[1]);
}
