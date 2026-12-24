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
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 m[12];
} Mat34;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;

typedef struct {
    ObjFrame frame;
    Vec3 vel;
} ObjBody;

typedef struct {
    u8 color[4];
    f32 delta[4];
    f32 threshold;
    s16 dir[3];
    u16 pad_1E;
    u16 flags;
    u16 pad_22;
    Vec3 spin;
    f32 age;
    f32 rate;
    f32 fade;
} ShieldRipple;

typedef struct {
    void *colors;
    void *unk4;
    ShieldRipple ripples[4];
} ShieldFx;

typedef struct {
    u8 pad_0[0x34];
    f32 radius;
    u8 pad_38[0xC];
    f32 sphereScale;
    f32 radiusSq;
    Vec3 center;
    void *shapes;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad_4[0x8];
    void *drawNext;
    void *drawPrev;
    u8 pad_14[0x14];
    Mat34 local;
} ModelInst;

typedef struct {
    u8 pad_0[0x6];
    u16 objId;
    u8 pad_8[0x8];
    Vec3 pos;
    u8 pad_1C[0xC];
    Vec3 scale;
    u8 pad_34[0x38];
    s32 removeWhenFar;
    u8 pad_70[0x4];
    s32 counter;
    s32 counterValue;
    s32 flag;
    s32 flagValue;
} ShieldActor;

typedef struct {
    ModelInst *inst;
    ShieldActor *actor;
    ObjBody body;
    ShieldFx fx;
    f32 timer;
    u8 pad_134[0x4];
    f32 radius;
    Vec3 scale;
    u8 pad_148[0x32];
    u16 farTicks;
    u8 state;
    u8 pad_17D[3];
} ShieldVars;

typedef struct {
    u8 pad_0[0x4];
    void *data;
    ObjFrame *frame;
    ModelInst *inst;
    u8 pad_10[0x6];
    u16 id;
} GameObj;

typedef struct {
    u16 sourceId;
    u16 pad_2;
    u16 type;
    u16 pad_6;
    void *pos;
} HitMsg;

typedef struct {
    void **view;
} DrawMsg;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern s16 func_80003b60(void);
extern void func_80013ef4(Mat34 *, void *, Vec3 *);
extern void func_8001700c(Mat34 *, Mat34 *);
extern void func_800181b4(Mat34 *, f32);
extern f32 func_800188d0(Vec3 *);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern void func_8003d9b0(void *, Vec3 *);
extern s32 func_8003f0d0(Vec3 *);
extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern s32 func_80050c70(void *, ModelInst *, ObjFrame *, f32);
extern void func_800513b0(Mat34 *, ObjFrame *, f32);
extern void func_80058c38(void *, f32, f32, void *);
extern void func_8006f3c0(ShieldFx *, ModelInst *);
extern void func_8006f518(ShieldFx *);
extern void func_8006f880(ShieldFx *, f32);
extern void func_800864bc(s32, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern f64 fabs(f64);

extern char D_80034318[];
extern f32 D_80093f80;
extern s32 D_80093f84;
extern s32 D_80093f88;
extern s32 D_80128c30[];
extern u8 D_80129470[];
extern u16 D_8012a130[];
extern u8 *D_8012b510;

static __inline__ ShieldRipple *Shield_FxFindFree(ShieldFx *fx) {
    s32 k;
    for (k = 0; k < 4; k++) {
        if (fx->ripples[k].flags == 0) {
            return &fx->ripples[k];
        }
    }
    return NULL;
}

static __inline__ void Shield_FxStartRipple(ShieldRipple *rip, u8 *colors, s32 count) {
    Mat34 m;
    func_800181b4(&m, (f32)func_80003b60());
    colors += (func_80003b60() % count) * 8;
    rip->dir[0] = (s16)(s32)(m.m[0] * 256.0f);
    rip->dir[0] = (s16)(s32)(m.m[3] * 256.0f);
    rip->dir[0] = (s16)(s32)(m.m[6] * 256.0f);
    rip->color[0] = colors[0];
    rip->color[1] = colors[1];
    rip->color[2] = colors[2];
    rip->color[3] = 0;
    rip->delta[0] = (f32)(colors[4] - colors[0]);
    rip->delta[1] = (f32)(colors[5] - colors[1]);
    rip->delta[2] = (f32)(colors[6] - colors[2]);
    rip->delta[3] = 255.0f;
    rip->threshold = 0.0f;
    rip->flags = 1;
    rip->spin.x = 0.0f;
    rip->spin.y = 0.0f;
    rip->spin.z = 0.0f;
    rip->age = 0.0f;
    rip->rate = 1.0f;
    rip->fade = 128.0f;
}

s32 func_8006fa48(GameObj *obj, u16 msg, void *data) {
    ShieldVars *shield = (ShieldVars *)obj->data;
    ShieldActor *a;
    ShieldRipple *rip;
    s32 i;

    switch (msg) {
    case 1: {
        a = (ShieldActor *)data;
        shield = (ShieldVars *)func_800020c0(sizeof(ShieldVars), 0);
        obj->data = shield;
        obj->frame = &shield->body.frame;
        shield->actor = a;
        shield->body.frame.pos.x = a->pos.x;
        shield->body.frame.pos.y = a->pos.y;
        shield->body.frame.pos.z = a->pos.z;
        shield->body.frame.up.x = 0.0f;
        shield->body.frame.up.y = 1.0f;
        shield->body.frame.up.z = 0.0f;
        shield->body.frame.fwd.x = 0.0f;
        shield->body.frame.fwd.y = 0.0f;
        shield->body.frame.fwd.z = 1.0f;
        shield->body.vel.x = shield->body.vel.y = shield->body.vel.z = 0.0f;
        shield->farTicks = 0;
        shield->state = 0;
        shield->inst = func_8004e714(D_80034318);
        obj->inst = shield->inst;
        func_8006f3c0(&shield->fx, shield->inst);
        shield->inst->def->shapes = NULL;
        shield->inst->def->radiusSq = 1.0f;
        shield->inst->def->center.x = shield->inst->def->center.y = shield->inst->def->center.z = 0.0f;
        rip = Shield_FxFindFree(&shield->fx);
        Shield_FxStartRipple(rip, D_8012b510 + 0x18, 1);
        rip->threshold = 40000.0f;
        rip->dir[0] = 0x100;
        rip->dir[2] = 0;
        rip->dir[1] = 0;
        rip->spin.z = 180.0f;
        rip->spin.x = rip->spin.y = 0.0f;
        rip->flags |= 4;
        rip->rate = 0.0f;
        rip->age = 0.5f;
        shield->timer = 0.0f;
        shield->scale.x = (1.0f / shield->inst->def->radius) * a->scale.x;
        shield->radius = shield->inst->def->sphereScale * shield->actor->scale.x;
        func_800513b0(&shield->inst->local, &shield->body.frame, shield->scale.x);
        func_80035a54(D_8012a130[6], obj);
        func_80035a54(D_8012a130[14], obj);
        break;
    }
    case 2:
        func_8000227c(shield->fx.colors);
        shield->actor->objId = 0xFFFF;
        if (shield->state == 0) {
            func_8003d9b0(shield->actor, &shield->actor->pos);
        }
        func_8004f000(shield->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)data;
        u8 state = shield->state;
        if (state == 0) {
            if (shield->actor->removeWhenFar != 0) {
                if (func_8003f0d0(&shield->body.frame.pos) != 0) {
                    shield->farTicks = 0;
                } else {
                    shield->farTicks++;
                    if ((s16)shield->farTicks > 0x14) {
                        func_80036144(obj->id);
                        return 1;
                    }
                }
            }
            a = shield->actor;
            if (a->flag != 0 && D_80129470[a->flag - 1] == a->flagValue) {
                shield->state = 1;
            }
            if (a->counter != 0 && D_80128c30[a->counter - 1] >= a->counterValue) {
                shield->state = 1;
            }
            shield->timer -= dt;
            if (shield->timer < 0.0f) {
                rip = Shield_FxFindFree(&shield->fx);
                if (rip != NULL) {
                    Shield_FxStartRipple(rip, D_8012b510, 3);
                    rip->threshold = 40000.0f;
                    rip->spin.y = (f32)(0xB4 - (func_80003b60() % 0x168));
                    if (fabs((f64)rip->spin.y) < 90.0) {
                        rip->spin.y += (rip->spin.y < 0.0f) ? -90.0f : 90.0f;
                    }
                    rip->flags |= 2;
                    shield->timer = (f32)(func_80003b60() & 0xFF) / 255.0f + 1.0f;
                }
            }
        } else if (state == 1) {
            for (i = 0; i < 4; i++) {
                if (shield->fx.ripples[i].flags != 0 && shield->fx.ripples[i].rate == 0.0f) {
                    shield->fx.ripples[i].rate = 1.0f;
                }
            }
            rip = Shield_FxFindFree(&shield->fx);
            if (rip != NULL) {
                Shield_FxStartRipple(rip, D_8012b510 + 0x18, 1);
                rip->dir[2] = 0;
                rip->dir[0] = 0;
                rip->dir[1] = -256;
                rip->fade = 255.0f;
                rip->flags |= 4;
                rip->threshold = 50000.0f;
                rip->age = 0.5f;
                rip->rate = 0.0f;
                shield->timer = 1.0f;
                shield->state = 2;
            }
        } else if (state == 2) {
            for (i = 0; i < 4; i++) {
                if (shield->fx.ripples[i].flags != 0 && shield->fx.ripples[i].dir[1] == -256) {
                    shield->fx.ripples[i].threshold = shield->timer * 50000.0f;
                    break;
                }
            }
            shield->timer -= dt;
            if (shield->timer < -1.0f) {
                shield->fx.ripples[i].rate = 0.5f;
                shield->state = 3;
            }
        } else {
            for (i = 0; i < 4 && shield->fx.ripples[i].flags == 0; i++) {
            }
            if (i >= 4) {
                func_80036144(obj->id);
                return 1;
            }
        }
        func_8006f880(&shield->fx, dt);
        break;
    }
    case 4: {
        DrawMsg *draw = (DrawMsg *)data;
        if (func_80050c70(draw->view, shield->inst, &shield->body.frame, shield->radius) != 0) {
            void *root;
            func_8006f518(&shield->fx);
            do {
                shield->inst->drawNext = (root = *draw->view);
            } while (0);
            if (root != NULL) {
                *(void **)((u8 *)shield->inst->drawNext + 4) = &shield->inst->drawNext;
            }
            shield->inst->drawPrev = NULL;
            *draw->view = &shield->inst->drawNext;
        }
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)data;
        if (hit->type != 7 && hit->pos != NULL) {
            void *color;
            i = 0xC;
            switch (hit->type) {
            case 0:
            case 1:
            case 3:
            case 5:
            case 6:
                color = &D_80093f84;
                break;
            case 2:
            case 4:
                color = &D_80093f88;
                i = 0xE;
                break;
            default:
                color = NULL;
                break;
            }
            func_80058c38(hit->pos, 0.2f, 1.4f, color);
            func_800864bc(0, &shield->body.frame.pos, &shield->body.vel, 16.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
            if (shield->state == 0) {
                rip = Shield_FxFindFree(&shield->fx);
                if (rip != NULL) {
                    Mat34 inv;
                    Vec3 dir;
                    func_8001700c(&inv, &shield->inst->local);
                    func_80013ef4(&inv, (u8 *)hit->pos + 0xC, &dir);
                    func_800188d0(&dir);
                    Shield_FxStartRipple(rip, D_8012b510 + i * 4, 1);
                    rip->threshold = D_80093f80;
                    rip->dir[0] = (s16)(s32)(dir.x * -256.0f);
                    rip->dir[1] = (s16)(s32)(dir.y * -256.0f);
                    rip->dir[2] = (s16)(s32)(dir.z * -256.0f);
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        break;
    }
    }
    return 1;
}
