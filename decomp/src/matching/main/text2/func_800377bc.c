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
    f32 m[3][3];
    Vec3f pos;
} Mtx3x4;

typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    void *parent;
    void *children;
    void *objects;
    s32 unk14;
    u8 pad18[4];
    Mtx3x4 local;
};

typedef struct {
    void *next;
    void *prev;
    void *source;
    u32 flags;
    f32 fogDist;
    u32 numVerts;
    void *lights;
    u32 numNormals;
    void *prims;
    u8 pad24[0x38];
} HalObject;

typedef struct {
    f32 radius;
    Vec3f pos;
    u8 pad10[0x10];
    Vec3f dir;
    Vec3f side;
    u8 pad38[8];
    f32 rate;
    f32 rateVar;
    f32 rateDecay;
    u8 pad4C[0x28];
    u16 maxParticles;
    u16 pad76;
    u32 meshFlags;
    u16 flags;
    u16 pad7E;
    HalNode node;
    HalObject obj;
    f32 spawnAccum;
    f32 dtAccum;
    u16 particles;
    u16 pad132;
    void *forces[3];
    u16 attachLink;
    u16 pad142;
    Vec3f attachOffset;
    Vec3f vel;
    f32 velInherit;
    u8 dead;
    u8 pad161[3];
} ParticleEmitter;

typedef struct {
    u8 pad0[4];
    ParticleEmitter *data;
    u8 pad8[0xE];
    u16 id;
} GameObj;

typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
} ShadowFrame;

typedef struct {
    HalNode *root;
} HalView;

typedef struct {
    HalView *view;
} DrawMsgArgs;

extern void *func_800020c0(s32, s32);
extern s16 func_80003b60(void);
extern void func_80012900(HalObject *);
extern void c_memcpy(void *, void *, s32);
extern void func_80013e38(Mtx3x4 *, Vec3f *, Vec3f *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern u8 func_8001780c(HalView *, void *, Vec3f *, f32, void *);
extern void func_800180b0(Mtx3x4 *, f32, f32, f32);
extern void func_800180f0(Mtx3x4 *, f32, f32, f32);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern void func_80036498(u16);
extern ShadowFrame *func_8003752c(u16);
extern u16 func_800375e8(u16);
extern void func_80037d74(ParticleEmitter *, Vec3f *, u16 *, Vec3f *);
extern void func_8003855c(ParticleEmitter *, f32, Vec3f *, void **, void *);
extern void func_800513b0(Mtx3x4 *, ShadowFrame *, f32);

extern u16 D_8012a144;

s32 func_800377bc(GameObj *arg0, u16 arg1, void *arg2) {
    ParticleEmitter *vars = arg0->data;
    Vec3f delta;
    Vec3f off;
    Mtx3x4 m;
    f32 n;

    switch (arg1) {
        case 1:
            vars = func_800020c0(sizeof(ParticleEmitter), 0);
            arg0->data = vars;
            c_memcpy(vars, arg2, 0x80);
            vars->particles = 0xFFFF;
            vars->attachLink = 0xFFFF;
            *(u32 *)&vars->spawnAccum = 0;
            *(u32 *)&vars->dtAccum = 0;
            vars->forces[0] = NULL;
            vars->dead = 0;
            vars->node.children = NULL;
            vars->node.parent = NULL;
            vars->node.prev = NULL;
            vars->node.next = NULL;
            vars->node.objects = &vars->obj;
            vars->node.unk14 = 0;
            vars->obj.source = NULL;
            vars->obj.prev = NULL;
            vars->obj.next = NULL;
            *(u32 *)&vars->obj.fogDist = 0;
            vars->obj.lights = NULL;
            vars->obj.numVerts = 0;
            vars->obj.prims = NULL;
            vars->attachOffset.x = vars->attachOffset.y = vars->attachOffset.z = 0.0f;
            vars->vel.x = vars->vel.y = vars->vel.z = 0.0f;
            vars->obj.flags = vars->meshFlags | 0x40000000;
            func_80012900(&vars->obj);
            func_80035a54(D_8012a144, arg0);
            break;
        case 2:
            func_80036498(vars->attachLink);
            if (vars->particles != 0xFFFF) {
                delta.x = delta.y = delta.z = 0.0f;
                func_8003855c(vars, 10000.0f, &delta, NULL, NULL);
            }
            break;
        case 3:
            if (vars->dead != 0) {
                vars->spawnAccum = 0.0f;
                if (vars->particles == 0xFFFF) {
                    func_80036144(arg0->id);
                }
            } else {
                vars->spawnAccum += (*(f32 *)arg2) * (vars->rate + (vars->rateVar * (f32)(s16)(func_80003b60() % 100)) / 100.0f);
            }
            vars->dtAccum += *(f32 *)arg2;
            break;
        case 4:
        {
            DrawMsgArgs *draw;
            delta.x = delta.y = delta.z = 0.0f;
            draw = (DrawMsgArgs *)arg2;
            if ((((u32)vars << 1) & 1U) != 0U) {
                draw = (DrawMsgArgs *)vars;
            }
            if (vars->attachLink != 0xFFFF && vars->dtAccum > 0.0f) {
                u16 target = func_800375e8(vars->attachLink);
                if (target != 0xFFFF) {
                    ShadowFrame *frame = func_8003752c(target);
                    func_800513b0(&m, frame, 1.0f);
                    func_80013e38(&m, &vars->attachOffset, &delta);
                    delta.x -= vars->pos.x;
                    vars->pos.x += delta.x;
                    delta.y -= vars->pos.y;
                    vars->pos.y += delta.y;
                    delta.z -= vars->pos.z;
                    vars->pos.z += delta.z;
                    vars->vel.x = (delta.x / vars->dtAccum) * vars->velInherit;
                    vars->vel.y = (delta.y / vars->dtAccum) * vars->velInherit;
                    vars->vel.z = (delta.z / vars->dtAccum) * vars->velInherit;
                    if ((vars->flags & 2) && vars->spawnAccum > 1.0f) {
                        vars->dir = frame->fwd;
                        func_80013f98(&vars->side, &frame->fwd, &frame->up);
                    }
                } else {
                    vars->dead = 1;
                }
            }

            delta.x = -delta.x * 0.25f;
            delta.y = -delta.y * 0.25f;
            delta.z = -delta.z * 0.25f;

            if (vars->spawnAccum >= 1.0f) {
                for (n = 1.0f; n <= vars->spawnAccum; n += 1.0f) {
                    f32 t = (n / vars->spawnAccum) + -1.0f;
                    off.x = delta.x * t;
                    off.y = delta.y * t;
                    off.z = delta.z * t;
                    func_80037d74(vars, &vars->vel, &vars->particles, &off);
                    if (vars->maxParticles != 0) {
                        vars->maxParticles--;
                        if (vars->maxParticles == 0) {
                            vars->dead = 1;
                            break;
                        }
                    }
                }
                vars->spawnAccum -= (n - 1.0f);
            }

            vars->rate -= vars->rateDecay * vars->dtAccum;
            if (vars->rate < 0.0f) {
                vars->dead = 1;
            }

            vars->obj.prims = NULL;
            func_8003855c(vars, vars->dtAccum, &delta, &vars->obj.prims, draw);
            vars->dtAccum = 0.0f;
            if (vars->obj.prims != NULL) {
                func_800180f0(&vars->node.local, 0.25f, 0.25f, 0.25f);
                func_800180b0(&vars->node.local, vars->pos.x, vars->pos.y, vars->pos.z);
                if (func_8001780c(draw->view, NULL, &vars->pos, vars->radius, NULL)) {
                    HalNode *head = draw->view->root;
                    vars->node.next = head;
                    if (head != NULL) {
                        head->prev = &vars->node;
                    }
                    vars->node.prev = NULL;
                    draw->view->root = &vars->node;
                }
            }
            break;
        }
        case 0x1000:
            *(ParticleEmitter **)arg2 = vars;
            break;
    }
    return 1;
}
