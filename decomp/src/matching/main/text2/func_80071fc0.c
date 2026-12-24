#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 m[4][3];
} Mat43;

typedef struct {
    u8 pad_0x00[0x28];
    Vec3 scale;
} Obj71fc0Vars;

typedef struct {
    u8 pad_0x00[0x198];
    u16 actorId;
} AiState;

typedef struct {
    Vec3 pos;
    u8 pad_0x0c[0x24];
    void *model;
    Obj71fc0Vars *vars;
    AiState *ai;
    u8 pad_0x3c[0x6c];
    Vec3 offsets[4];
    u8 pad_0xd8[0x24];
    u16 f_0xfc[4];
    u16 f_0x104[4];
    u16 f_0x10c[4];
    u16 f_0x114[4];
    u16 f_0x11c[4];
} Obj71fc0;

typedef struct {
    Mat43 mtx;
    Vec3 scale;
    u16 parentId;
    s16 idx;
    void *model;
} EngArg;

typedef struct {
    Mat43 mtx;
    Vec3 scale;
    u16 parentId;
    u16 pad_0x3e;
    char *name;
    u32 pad_0x44;
} ShldArg;

typedef struct {
    u8 pad_0x00[0x19];
    u8 prio;
} ActorInfo;

extern u8 D_80121709;
extern void func_8004fbc4(void *, char *, s32, Mat43 *, s32, s32);
extern ActorInfo *func_8003750c(u16);
extern u16 func_800373bc(void *, void *, s32, u8);
extern void func_80035cac(u16, s32, f32 *);
extern u16 func_80036c50(u16, void *);
extern void func_800513b0(Mat43 *, Obj71fc0 *, f32);
extern void func_8001700c(Mat43 *, Mat43 *);
extern void func_80013e38(Mat43 *, Vec3 *, Vec3 *);
extern s32 sprintf(char *, const char *, ...);
extern void func_80076648(void);
extern void func_8007076c(void);

void func_80071fc0(Obj71fc0 *obj, void *model) {
    char name[8];
    Vec3 diff;
    Mat43 m0;
    Mat43 m1;
    EngArg eng;
    ShldArg shld;
    f32 dt = 1.0f / 30.0f;
    s32 i;

    if (!D_80121709) {
        eng.scale.x = obj->vars->scale.x * 100.0f;
        eng.scale.y = obj->vars->scale.x * 100.0f;
        eng.scale.z = obj->vars->scale.x * 100.0f;
        eng.parentId = obj->ai->actorId;
    } else {
        eng.parentId = 0xFFFF;
        eng.model = model;
        eng.scale.x = 5.0f;
        eng.scale.y = 5.0f;
        eng.scale.z = 5.0f;
    }

    for (i = 0; i < 4; i++) {
        name[0] = '0';
        name[1] = (char)(i + '1');
        name[2] = '\0';
        func_8004fbc4(D_80121709 ? model : obj->model, name, 0, &eng.mtx, 0, 0);
        eng.idx = i;
        eng.mtx.m[2][0] = -eng.mtx.m[2][0];
        eng.mtx.m[2][1] = -eng.mtx.m[2][1];
        eng.mtx.m[2][2] = -eng.mtx.m[2][2];

        if (!D_80121709) {
            obj->f_0xfc[i] = func_800373bc(func_80076648, &eng, 4, (u8)(func_8003750c(obj->ai->actorId)->prio + 1));
            func_80035cac(obj->f_0xfc[i], 3, &dt);
            obj->f_0x104[i] = 0xFFFF;
        } else {
            u16 id = func_800373bc(func_80076648, &eng, 4, 0x56);
            func_80035cac(id, 3, &dt);
        }

        if (!D_80121709) {
            eng.mtx.m[0][1] -= eng.scale.y * 0.25f;
            obj->f_0x114[i] = func_80036c50(obj->ai->actorId, &eng);
            func_800513b0(&m0, obj, 1.0f);
            m0.m[3][0] = m0.m[3][1] = m0.m[3][2] = 0.0f;
            func_8001700c(&m1, &m0);
            diff.x = eng.mtx.m[0][0] - obj->pos.x;
            diff.y = eng.mtx.m[0][1] - obj->pos.y;
            diff.z = eng.mtx.m[0][2] - obj->pos.z;
            func_80013e38(&m1, &diff, &obj->offsets[i]);

            shld.scale.x = obj->vars->scale.x * 100.0f;
            shld.scale.y = obj->vars->scale.y * 100.0f;
            shld.scale.z = obj->vars->scale.z * 100.0f;
            shld.parentId = obj->ai->actorId;
            shld.name = name;
            sprintf(name, "wshld%d", i + 1);
            shld.mtx = eng.mtx;
            shld.mtx.m[0][1] += shld.scale.y * 0.08f;
            obj->f_0x10c[i] = func_800373bc(func_8007076c, &shld, 4, (u8)(func_8003750c(obj->ai->actorId)->prio + 1));
            func_80035cac(obj->f_0x10c[i], 3, &dt);
            obj->f_0x11c[i] = 0xFFFF;
        }
    }
}
