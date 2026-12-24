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

typedef struct RenderNode {
    struct RenderNode *next;
    struct RenderNode **prev_next;
} RenderNode;

typedef struct {
    u8 pad0[0xC];
    RenderNode node;
    u8 pad14[0x14];
    Mat3x4 mat;
} ModelInst;

typedef struct {
    ModelInst *model;
    s32 player;
    f32 off_x;
    f32 off_y;
    f32 off_z;
    f32 timer;
} CockpitData;

typedef struct {
    u8 pad0[4];
    CockpitData *data;
} ObjHandle;

typedef struct {
    u8 pad0[0xC];
    RenderNode **list_head;
} DrawArg;

typedef struct {
    u8 pad0[0x184];
    u16 flags;
    u8 pad186[0x2A0 - 0x186];
} PlayerCraft;

typedef struct {
    Mat3x4 mat;
    u8 pad30[0x2A0 - 0x30];
} PlayerMat;

typedef struct {
    u8 pad0[0x58];
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
    f32 f6C;
    u8 pad70[0x5D0 - 0x70];
} PlayerCam;

typedef struct {
    u8 pad0[4];
    struct {
        u8 pad0[4];
        u16 mode;
    } *view;
    u8 pad8[0x144 - 8];
} PlayerViewWrap;

typedef struct {
    u8 pad0[6];
    u16 btn1;
    u8 pad8[0x18];
    u16 btn2;
    u8 pad22[2];
} InputCfg;

typedef struct {
    f32 x;
    f32 y;
} StickXY;

typedef struct {
    u8 pad0[0xC];
    s32 flags[4];
} GlobalFlags;

extern f64 fabs(f64);
extern void *func_800020c0(s32, s32);
extern void func_80013c14(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern void func_80017e0c(Mat3x4 *);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern void func_80035a54(u16, ObjHandle *);
extern ModelInst *func_8004e714(s32);
extern void func_8004f000(ModelInst *);
extern void func_80050dc0(ModelInst *, s32, s32, s32);
extern s32 func_80061370(s32);
extern void ovl0_func_8009b690(Vec3f *, f32, Vec3f *);
extern void ovl0_func_800b7d60(CockpitData *, u8);
extern void ovl0_func_800b7e7c(CockpitData *, u8, f32);
extern u8 ovl0_func_800f0a98(s32);
extern u8 ovl0_func_800f0ac0(void);

extern Vec3f ovl0_D_800fbc80[];
extern s32 ovl0_D_800fbcec[];
extern f32 ovl0_D_800fbd10[];
extern f32 ovl0_D_800fbda0[];
extern f32 ovl0_D_800fbdc4[];
extern f32 ovl0_D_800fbde8;
extern f32 ovl0_D_800fbdec;
typedef struct { f32 v; } F32Box_800b8150;
extern f32 ovl0_D_800fbdf0;
extern StickXY ovl0_D_800fd9c8[];
extern InputCfg ovl0_D_800fda08[];
extern CockpitData *ovl0_D_800fdc80;
typedef struct {
    u16 held;
    u16 pad2;
    u16 pad4;
} PadState;

extern GlobalFlags D_80121710;
extern PadState D_80121758[];
extern PlayerCraft D_80128988[];
extern PlayerMat D_80128bdc[];
extern PlayerCam D_80128e38[];
extern PlayerViewWrap D_801298e8[];
extern u16 D_8012a144;

s32 ovl0_func_800b8150(ObjHandle *arg0, u16 arg1, void *arg2) {
    CockpitData *data = arg0->data;
    f32 *pdt = (f32 *)arg2;

    switch (arg1) {
    case 1:
        data = func_800020c0(0x1E8, 0);
        arg0->data = data;
        data->player = (s32)(*(f32 *)arg2);
        data->model = func_8004e714(ovl0_D_800fbcec[func_80061370(data->player)]);
        func_80017e0c(&data->model->mat);
        func_80035a54(D_8012a144, arg0);
        func_80050dc0(data->model, 0, 0x10008, 0);
        data->timer = 0.0f;
        ovl0_D_800fdc80 = data;
        data->off_x = 0.0f;
        data->off_y = 0.0f;
        data->off_z = 0.0f;
        ovl0_D_800fbdf0 = data->timer;
        func_80017e0c(&data->model->mat);
        ovl0_func_800b7d60(data, func_80061370(data->player));
        break;
    case 2:
        func_8004f000(data->model);
        break;
    case 3: {
        Vec3f v1;
        Vec3f v2;
        Vec3f v3;
        Mat3x4 mat;
        Mat3x4 smat;
        f32 scale;
        s32 craft;
        s32 p;

        ovl0_D_800fbdf0 = data->timer;
        scale = ovl0_D_800fbd10[func_80061370(data->player)];
        ovl0_func_8009b690(&v1, scale, &ovl0_D_800fbc80[func_80061370(data->player)]);
        mat = D_80128bdc[data->player].mat;
        craft = func_80061370(data->player);
        if (craft == 1) {
        } else if (craft == 5) {
            v2.x = v1.x;
            v2.y = 0.0f;
            v2.z = 0.0f;
            func_80013e38(&mat, &v2, &v3);
            mat.m[9] = v3.x;
            mat.m[10] = v3.y;
            mat.m[11] = v3.z;
        }
        p = data->player;
        if (D_80128988[p].flags & 1) {
            if (!(D_80121758[p].held & ovl0_D_800fda08[p].btn2) && !(D_80121758[p].held & ovl0_D_800fda08[p].btn1)) {
                if (fabs((f64)ovl0_D_800fd9c8[p].x) > (f64)0.1f) {
                    if (fabs((f64)data->off_x) < (f64)0.024999999f) {
                        data->off_x += ovl0_D_800fd9c8[p].x * -0.005f;
                        if (fabs((f64)data->off_x) > (f64)0.024999999f) {
                            data->off_x = (data->off_x > 0.0f) ? 0.024999999f : -0.024999999f;
                        }
                    }
                    data->off_y += ovl0_D_800fd9c8[data->player].y * 0.005f;
                    if (fabs((f64)data->off_y) > (f64)0.015f) {
                        data->off_y = (data->off_y > 0.0f) ? 0.015f : -0.015f;
                    }
                }
            }
            data->off_z = ovl0_D_800fd9c8[data->player].y * 0.005f;
            if (data->off_x > 0.0f) {
                data->off_x -= 0.00125f;
                if (data->off_x < 0.0f) {
                    data->off_x = 0.0f;
                }
            } else {
                data->off_x += 0.00125f;
                if (data->off_x > 0.0f) {
                    data->off_x = 0.0f;
                }
            }
            if (data->off_y > 0.0f) {
                data->off_y -= 0.00125f;
                if (data->off_y < 0.0f) {
                    data->off_y = 0.0f;
                }
            } else {
                data->off_y += 0.00125f;
                if (data->off_y > 0.0f) {
                    data->off_y = 0.0f;
                }
            }
            data->timer -= *pdt;
            if (data->timer < 0.0f) {
                data->timer = 0.0f;
            }
        } else {
            data->timer = 0.0f;
        }
        ((F32Box_800b8150 *)&ovl0_D_800fbdf0)->v = data->timer;
        {
            u8 *cam = (u8 *)&D_80128e38[data->player];
            *(f32 *)(cam + 0x58) = v1.x;
            *(f32 *)(cam + 0x5C) = *(f32 *)(cam + 0x68) - v1.y;
            *(f32 *)(cam + 0x60) = *(f32 *)(cam + 0x6C) - v1.z;
        }
        v1.x = data->off_x;
        v1.y = data->off_y;
        v1.z = data->off_z;
        func_80013e38(&mat, &v1, &v2);
        func_800180f0(&smat, scale, scale, scale);
        func_80013c14(&mat, &smat, &mat);
        mat.m[9] = v2.x;
        mat.m[10] = v2.y;
        mat.m[11] = v2.z;
        data->model->mat = mat;
        ovl0_func_800b7e7c(data, func_80061370(data->player), *pdt);
        break;
    }
    case 4: {
        s32 p = data->player;
        DrawArg *da = (DrawArg *)arg2;
        if (D_801298e8[p].view->mode == 3 && (D_80121710.flags[p] & 0x10) && !(D_80128988[p].flags & 0x100) && data->timer == 0.0f) {
            if (!ovl0_func_800f0a98(p) || !ovl0_func_800f0ac0() || !(D_80128988[data->player].flags & 1)) {
                ovl0_D_800fbdec = ovl0_D_800fbdc4[func_80061370(data->player)];
                ovl0_D_800fbde8 = ovl0_D_800fbda0[func_80061370(data->player)];
                if ((data->model->node.next = *da->list_head) != NULL) {
                    data->model->node.next->prev_next = &data->model->node.next;
                }
                *da->list_head = &data->model->node;
            }
        }
        break;
    }
    }
    return 1;
}
