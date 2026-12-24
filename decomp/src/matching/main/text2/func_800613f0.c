#include "types.h"

typedef struct {
    u8 pad_0x00[0x34];
    f32 scale;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad_0x04[0x24];
    u8 mtx[0x30];
} ModelInst;

typedef struct {
    u8 pad_0x00[0x1c];
    f32 rx;
    f32 ry;
    f32 rz;
    f32 sx;
    f32 sy;
    f32 sz;
    u8 pad_0x34[0x28];
    char *modelName;
    u8 pad_0x60[0x30];
    s32 destroyType;
    f32 dstSx;
    f32 dstSy;
    f32 dstSz;
} ObjVars;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0x0c[0x24];
    ModelInst *model;
    ObjVars *vars;
} Obj613f0;

typedef struct {
    u8 pad_0x00[0x0c];
    u32 f_0x0c;
} UnkArg0;

extern u16 D_8012a144;
extern void func_8004f000(ModelInst *);
extern ModelInst *func_8004e714(char *);
extern void func_800180f0(void *, f32, f32, f32);
extern void func_80017edc(void *, f32);
extern void func_80017f78(void *, f32);
extern void func_80018014(void *, f32);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80035a54(u16, UnkArg0 *);

s32 func_800613f0(UnkArg0 *arg0, Obj613f0 *arg1) {
    f32 scale;
    char *name;
    f32 sx, sy, sz;

    scale = arg1->model->def->scale;
    func_8004f000(arg1->model);

    switch (arg1->vars->destroyType) {
        default:
            name = arg1->vars->modelName;
            break;
        case 1:
            name = "bld_a_dst";
            break;
        case 2:
            name = "bld_b_dst";
            break;
        case 3:
            name = "bld_c_dst";
            break;
        case 4:
            name = "fueltnk_dst";
            break;
        case 5:
            arg1->model = NULL;
            return 0;
    }

    arg0->f_0x0c = 0;
    arg1->model = func_8004e714(name);
    func_800180f0(
        arg1->model->mtx,
        (arg1->vars->dstSx != 0.0f) ? (arg1->vars->dstSx * 0.25f) : (arg1->vars->sx * scale),
        (arg1->vars->dstSy != 0.0f) ? (arg1->vars->dstSy * 0.25f) : (arg1->vars->sy * scale),
        (arg1->vars->dstSz != 0.0f) ? (arg1->vars->dstSz * 0.25f) : (arg1->vars->sz * scale)
    );
    func_80017edc(arg1->model->mtx, arg1->vars->rx);
    func_80017f78(arg1->model->mtx, arg1->vars->ry);
    func_80018014(arg1->model->mtx, arg1->vars->rz);
    func_80017e4c(arg1->model->mtx, arg1->x, arg1->y, arg1->z);
    func_80035a54(D_8012a144, arg0);
    return 1;
}
