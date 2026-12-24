/* @rodata_f32 0x3f770a3d=ovl0_D_80096bc8 0x41200000=ovl0_D_80096bcc 0x42652ee0=ovl0_D_80096bd0 0x41b40000=ovl0_D_80096bd4 0x41700000=ovl0_D_80096bd8,ovl0_D_80096bdc */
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
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} NodeAnimInfo;

typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} AnimNode;

typedef struct {
    s32 player;
    u16 target_id;
    u16 pad6;
    f32 target_yaw;
    f32 cur_yaw;
    NodeAnimInfo *node_info;
    AnimNode *node;
} TurretVars;

typedef struct {
    u8 pad0[4];
    u16 mode;
} CamMode;

typedef struct {
    s32 pad0;
    CamMode *cam;
    u8 pad8[0x13C];
} PlayerView;

extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern f32 func_80016ce0(f32);
extern void func_8001700c(Mat3x4 *, Mat3x4 *);
extern f32 func_80017de4(f32);
extern void func_80017e0c(Mat3x4 *);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018768(Mat3x4 *, f32 *);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern void func_800513b0(Mat3x4 *, void *, f32);
extern u16 ovl0_func_800a8c18(void *, Vec3f *, u16, f32, f32, f32);
extern u8 ovl0_func_800b8a04(Mat3x4 *, void *, void *);
extern s32 ovl0_D_80096bc0;
extern Vec3f ovl0_D_800fb4ec;
extern s32 ovl0_D_800fb4f8;
extern PlayerView D_801298e8[];

void ovl0_func_800a90cc(s32 *arg0, TurretVars *arg1, f32 arg2) {
    Mat3x4 m1;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f aim_pos;
    Vec3f gun_pos;
    Mat3x4 gun_mat;
    u16 tid;
    f32 pitch;
    NodeAnimInfo *info;
    Mat3x4 *nm;

    tid = ovl0_func_800a8c18(arg0 + 1, &aim_pos, arg1->target_id, 11.0f, 0.965f, 10.0f);
    if (tid != 0xFFFF) {
        f32 y;
        f32 len;
        arg1->target_id = tid;
        func_800513b0(&m1, arg0 + 1, 1.0f);
        func_8001700c(&inv, &m1);
        func_8004fbc4(*arg0, &ovl0_D_80096bc0, 0, &gun_mat, 0, 0);
        if (D_801298e8[arg1->player].cam->mode == 3) {
            ovl0_func_800b8a04(&gun_mat, &ovl0_D_800fb4f8, arg0);
        }
        func_80013e38(&inv, &aim_pos, &dir);
        func_80013e38(&inv, (Vec3f *)&gun_mat, &gun_pos);
        dir.x -= gun_pos.x;
        dir.y -= gun_pos.y;
        dir.z -= gun_pos.z;
        func_800188d0(&dir);
        y = dir.y;
        dir.y = 0.0f;
        len = func_800188d0(&dir);
        arg1->target_yaw = func_80016ce0(func_80018960(&dir, &ovl0_D_800fb4ec)) * 57.295776f;
        if (y < 0.0f) {
            pitch = func_80017de4(len) * 57.295776f;
            if (pitch > 22.5f) {
                pitch = 22.5f;
            }
        } else {
            pitch = 0.0f;
        }
    } else {
        arg1->target_yaw = 0.0f;
        pitch = 0.0f;
    }

    if (arg1->cur_yaw < arg1->target_yaw) {
        arg1->cur_yaw += arg2 * 15.0f;
        if (arg1->cur_yaw > arg1->target_yaw) {
            arg1->cur_yaw = arg1->target_yaw;
        }
    } else {
        arg1->cur_yaw -= arg2 * 15.0f;
        if (arg1->cur_yaw < arg1->target_yaw) {
            arg1->cur_yaw = arg1->target_yaw;
        }
    }

    info = arg1->node_info;
    nm = &arg1->node->mat;
    {
        f32 yaw = arg1->cur_yaw;
        func_80017e0c(nm);
        if (info->flags & 1) {
            func_80017e4c(nm, -info->pivot.x, -info->pivot.y, -info->pivot.z);
        }
        if (info->flags & 2) {
            func_80017e80(nm, info->scale.x, info->scale.y, info->scale.z);
        }
        if (info->flags & 4) {
            func_80018768(nm, info->rot);
        }
        func_80017edc(nm, pitch);
        func_80017f78(nm, yaw);
        if ((info->flags & 9) == 9) {
            func_80017e4c(nm, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
        } else if ((info->flags & 9) == 8) {
            func_80017e4c(nm, info->trans.x, info->trans.y, info->trans.z);
        } else if (info->flags & 1) {
            func_80017e4c(nm, info->pivot.x, info->pivot.y, info->pivot.z);
        }
    }
}
