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
    u8 pad0[0x44];
    f32 f44;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad4[4];
    u16 flags;
    u8 padA[0x1E];
    u8 mtx[0x30];
} ModelInst;

typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 sx;
    f32 sy;
    f32 sz;
    u8 pad34[0x28];
    char *modelName;
} ActorInit;

typedef struct {
    ModelInst *inst;
    ActorInit *init;
    Vec3f pos;
    u8 pad14[0x24];
    s32 missCount;
    f32 cullRadius;
    u8 anim[0x10];
} NonDestVars;

typedef struct {
    u8 pad0[4];
    NonDestVars *vars;
    void *frame;
    ModelInst *inst;
    u8 pad10[6];
    u16 id;
} GameObj;

extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017e80(void *, f32, f32, f32);
extern void func_80017f78(void *, f32);
extern void func_80018014(void *, f32);
extern void func_80018128(void *, f32);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern void func_8003d9b0(ActorInit *, Vec3f *);
extern s32 func_8003f13c(void *, Vec3f *);
extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(s32, ModelInst *, Vec3f *, f32);
extern void *func_80061320(s32);
extern void func_80065e08(void *, ModelInst *);
extern void func_80066428(void *, ModelInst *, void *);
extern void func_800675f8(void *, ModelInst *);
extern void func_800676e0(void *, ModelInst *, f32);
extern u8 func_8009b818(char *, char *, Vec3f *, s32);
extern void *func_8009f9f8(void);

extern s32 D_800fe60c;
extern u8 D_80121709;
extern s32 D_801281c8;
extern u16 D_8012a144[1];

s32 func_8003eb30(GameObj *arg0, u16 arg1, void *arg2) {
    char nameBuf[16];
    NonDestVars *vars = arg0->vars;

    switch (arg1) {
    case 1: {
        ActorInit *init = (ActorInit *)arg2;
        char *name = init->modelName;
        f32 maxScale;

        if (D_80121709 == 1 && func_8009b818(name, nameBuf, &init->pos, 0)) {
            name = nameBuf;
        }
        vars->inst = func_8004e714(name);
        if (vars->inst == NULL) {
            func_80036144(arg0->id);
            return 0;
        }
        vars->inst->flags |= 0x20;
        vars->pos.x = init->pos.x;
        vars->pos.y = init->pos.y;
        vars->pos.z = init->pos.z;
        func_80018128(vars->inst->mtx, init->rx);
        func_80017f78(vars->inst->mtx, init->ry);
        func_80018014(vars->inst->mtx, init->rz);
        func_80017e80(vars->inst->mtx, init->sx, init->sy, init->sz);
        func_80017e4c(vars->inst->mtx, vars->pos.x, vars->pos.y, vars->pos.z);
        arg0->frame = &vars->pos;
        arg0->inst = vars->inst;
        func_80035a54(D_8012a144[0], arg0);
        vars->missCount = 0;
        vars->init = init;

        if (init->sy > init->sx) {
            if (init->sy > init->sz) {
                vars->inst->flags |= 0x400;
                maxScale = vars->init->sy;
            } else {
                vars->inst->flags |= 0x800;
                maxScale = vars->init->sz;
            }
        } else if (init->sx < init->sz) {
            vars->inst->flags |= 0x800;
            maxScale = vars->init->sz;
        } else {
            maxScale = init->sx;
        }
        vars->cullRadius = vars->inst->def->f44 * maxScale;
        func_80065e08(vars->anim, vars->inst);
        return 1;
    }
    case 2:
        if (vars->inst != NULL) {
            func_8003d9b0(vars->init, &vars->init->pos);
            func_800675f8(vars->anim, vars->inst);
            func_8004f000(vars->inst);
        }
        arg0->id = 0xFFFF;
        return 1;
    case 3: {
        void *ref;
        Vec3f *pos = &vars->pos;
        if (D_80121709 == 0) {
            if (!(D_800fe60c & 8)) {
                ref = func_80061320(0);
            } else {
                ref = &D_801281c8;
            }
        } else {
            ref = func_8009f9f8();
        }
        if (func_8003f13c(ref, pos) != 0) {
            vars->missCount = 0;
        } else {
            vars->missCount++;
            if (vars->missCount >= 21) {
                func_80036144(arg0->id);
                return 1;
            }
        }
        if (vars->anim[0] != 0xFF) {
            func_800676e0(vars->anim, vars->inst, *(f32 *)arg2);
        }
        return 1;
    }
    case 5:
        if (*(u16 *)arg2 != 0xFFFF) {
            *(u16 *)arg2 = 0xFFFF;
        }
        return 1;
    case 4:
        if (func_8004f4f0(*(s32 *)arg2, vars->inst, &vars->pos, vars->cullRadius) != 0 && vars->anim[0] != 0xFF) {
            func_80066428(vars->anim, vars->inst, arg2);
        }
        return 1;
    }
    return 1;
}
