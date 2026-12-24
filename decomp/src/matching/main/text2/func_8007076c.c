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
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f t;
} Mtx;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} Frame;

typedef struct {
    Frame frame;
    Vec3f vel;
} ObjBody;

typedef struct {
    u8 pad00[0x34];
    f32 radius;
    u8 pad38[0x0C];
    f32 sphereScale;
    u8 pad48[0x10];
    void *shapes;
} ModelDef;

typedef struct ModelNode ModelNode;
struct ModelNode {
    ModelNode *drawNext;
    ModelNode *drawPrev;
};

typedef struct {
    ModelDef *def;
    u8 pad04[0x08];
    ModelNode node;
    u8 pad14[0x14];
    Mtx local;
} ModelInst;

typedef struct {
    u8 color[4];
    f32 delta[4];
    f32 threshold;
    s16 dir[3];
    u16 pad1E;
    u16 flags;
    u16 pad22;
    Vec3f spin;
    f32 age;
    f32 rate;
    f32 fade;
} ShieldRipple;

typedef struct {
    void *fxData;
    u32 pad04;
    ShieldRipple ripples[4];
    u32 padF8[2];
} ShieldFx;

typedef struct {
    ModelInst *inst;
    u32 pad04;
    ObjBody body;
    ShieldFx fx;
    f32 radius;
    Vec3f scale;
    Mtx attach;
    u16 parent;
    u16 pad17A;
    s8 state;
} ShieldVars;

typedef struct {
    ObjBody body;
    Vec3f scale;
    u16 parent;
    u16 pad3E;
    char *model;
} ShieldFxParams;

typedef struct {
    u32 f00;
    ShieldVars *data;
    Frame *frame;
    ModelInst *inst;
} GameObj;

typedef struct {
    ModelNode *root;
} HalView;

typedef struct {
    HalView *view;
} DrawMsgArgs;

typedef struct {
    Vec3f pos;
    Vec3f normal;
} WorldHit;

typedef struct {
    u16 sourceId;
    u16 pad02;
    u16 type;
    u16 pad06;
    WorldHit *hit;
} ObjHitMsg;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern s16 func_80003b60(void);
extern void func_80013c14(Mtx *, Mtx *, Mtx *);
extern void func_80013e38(Mtx *, Vec3f *, Vec3f *);
extern void func_80013ef4(Mtx *, Vec3f *, Vec3f *);
extern void func_8001700c(Mtx *, Mtx *);
extern void func_800181b4(Mtx *, f32);
extern f32 func_800188d0(Vec3f *);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern ObjBody *func_8003752c(u16);
extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern s32 func_80050c70(HalView *, ModelInst *, Frame *, f32);
extern void func_800513b0(Mtx *, Frame *, f32);
extern void func_80051484(Mtx *, Frame *, Vec3f *);
extern void func_80051578(Frame *, Mtx *);
extern void func_80058c38(WorldHit *, f32, f32, void *);
extern void func_8006f3c0(ShieldFx *, ModelInst *);
extern void func_8006f518(ShieldFx *);
extern void func_8006f880(ShieldFx *, f32);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);

extern f32 D_80093f80;
extern s32 D_80093f84;
extern s32 D_80093f88;
extern u16 D_8012a130[];
extern u8 *D_8012b510;

static inline ShieldRipple *find_free_ripple(ShieldFx *fx) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (fx->ripples[i].flags == 0) {
            return &fx->ripples[i];
        }
    }
    return NULL;
}

static inline void start_ripple(ShieldRipple *rip, u8 *colors, s32 count) {
    Mtx m;
    func_800181b4(&m, (f32)func_80003b60());
    colors += (func_80003b60() % count) * 8;
    rip->dir[0] = (s16)(s32)(m.m[0][0] * 256.0f);
    rip->dir[0] = (s16)(s32)(m.m[1][0] * 256.0f);
    rip->dir[0] = (s16)(s32)(m.m[2][0] * 256.0f);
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

s32 func_8007076c(GameObj *obj, u16 msg, void *data) {
    ShieldVars *shield = obj->data;

    switch (msg) {
    case 1: {
        ShieldFxParams *d = (ShieldFxParams *)data;
        ObjBody *parent;
        Mtx pm, pinv;
        Vec3f rel;
        ObjBody local;
        f32 inv;
        f32 big;

        shield = (ShieldVars *)func_800020c0(0x180, 0);
        obj->data = shield;
        obj->frame = &shield->body.frame;
        shield->body = d->body;
        shield->state = 0;
        shield->inst = func_8004e714(d->model);
        obj->inst = shield->inst;
        func_8006f3c0(&shield->fx, shield->inst);
        shield->inst->def->shapes = NULL;
        inv = 1.0f / shield->inst->def->radius;
        shield->scale.x = inv * d->scale.x;
        shield->scale.y = inv * d->scale.y;
        {
            f32 sz = inv * d->scale.z;
            shield->scale.z = sz;
            big = shield->scale.x;
            if (big < shield->scale.y) {
                big = shield->scale.y;
            }
            if (big < sz) {
                big = sz;
            }
            if ((((u32)shield) << 1) & 1U) { f32 a = shield->scale.x; f32 b = shield->scale.y; sz = a + a; shield->scale.x = sz + b; }
            shield->radius = shield->inst->def->sphereScale * big;
        }
        func_80035a54(D_8012a130[6], obj);
        func_80035a54(D_8012a130[14], obj);
        shield->parent = d->parent;
        parent = func_8003752c(d->parent);
        func_800513b0(&pm, &parent->frame, 1.0f);
        pm.t.x = pm.t.y = pm.t.z = 0.0f;
        func_8001700c(&pinv, &pm);
        rel.x = shield->body.frame.pos.x - parent->frame.pos.x;
        rel.y = shield->body.frame.pos.y - parent->frame.pos.y;
        rel.z = shield->body.frame.pos.z - parent->frame.pos.z;
        func_80013e38(&pinv, &rel, &local.frame.pos);
        func_80013e38(&pinv, &shield->body.frame.fwd, &local.frame.fwd);
        func_80013e38(&pinv, &shield->body.frame.up, &local.frame.up);
        func_800513b0(&shield->attach, &local.frame, 1.0f);
        break;
    }
    case 2:
        func_8000227c(shield->fx.fxData);
        func_8004f000(shield->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)data;
        ObjBody *parent = func_8003752c(shield->parent);
        Mtx pm, world;

        func_800513b0(&pm, &parent->frame, 1.0f);
        func_80013c14(&pm, &shield->attach, &world);
        func_80051578(&shield->body.frame, &world);
        shield->body.vel = parent->vel;
        func_8006f880(&shield->fx, dt);
        break;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        s32 i;

        for (i = 0; i < 4; i++) {
            if (shield->fx.ripples[i].flags != 0) {
                break;
            }
        }
        if (i < 4) {
            if (func_80050c70(args->view, shield->inst, &shield->body.frame, shield->radius) != 0) {
                func_80051484(&shield->inst->local, &shield->body.frame, &shield->scale);
                func_8006f518(&shield->fx);
                {
                    ModelInst *inst = shield->inst;
                    if ((((u32)shield) << 1) & 1U) { shield->state = 1; }
                    if ((inst->node.drawNext = args->view->root) != NULL) {
                        shield->inst->node.drawNext->drawPrev = &shield->inst->node;
                    }
                }
                shield->inst->node.drawPrev = NULL;
                args->view->root = &shield->inst->node;
            }
        }
        break;
    }
    case 5: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        if (hit->type != 7) {
            s32 palIdx = 0xC;
            if (hit->hit != NULL) {
                void *color;
                ShieldRipple *rip;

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
                    palIdx = 0xE;
                    break;
                default:
                    color = NULL;
                    break;
                }
                func_80058c38(hit->hit, 0.2f, 1.4f, color);
                func_800864bc(NULL, &shield->body.frame.pos, &shield->body.vel, 16.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
                rip = find_free_ripple(&shield->fx);
                if (rip != NULL) {
                    Mtx inv;
                    Vec3f dir;
                    func_8001700c(&inv, &shield->inst->local);
                    func_80013ef4(&inv, &hit->hit->normal, &dir);
                    func_800188d0(&dir);
                    start_ripple(rip, D_8012b510 + palIdx * 4, 1);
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
    default:
        break;
    }
    return 1;
}
