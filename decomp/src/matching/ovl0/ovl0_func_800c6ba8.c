/* @rodata_base_mod8 4 */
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
    u8 pad0[0x44];
    f32 bound_radius;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad4[0x24];
    Mat3x4 mat;
} ModelInst;

typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x5C - 0x34];
    const char *model_name;
    u8 pad60[0x10];
    s32 destroyed[6];
    s32 removeWhenFar;
    s32 path_off;
    s32 spline_speed;
    f32 lift_dist;
    f32 lift_roll;
    s32 path_start;
    s32 reset_blend;
    s32 side;
    s32 in_radar;
    s32 fireproof;
    s32 burnt[6];
    s32 hitPoints[3];
} YachtActor;

typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;

typedef struct {
    const char *name;
    AppearObj *appearObj;
    Vec3f *appearPos;
    YachtActor *cloneParam;
} SpawnAltParams;

typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 type;
    u16 damage;
    Vec3f *pos;
} HitMsg;

typedef struct {
    union {
        s32 i;
        f32 f;
    } u;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB[0x18 - 0xB];
    u8 kind;
} NoteMsg;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    ModelInst *inst;
    YachtActor *actor;
    s32 ai;
    f32 radius;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s32 unk48;
    s32 farTicks;
    s32 maxHitPoints;
    s32 hitPoints;
    u8 pad58[0x6C - 0x58];
    Vec3f restFwd;
    Vec3f restUp;
    s32 engine;
    u8 pad88[0xC8 - 0x88];
    u8 engineOn;
    u8 state;
    u8 padCA[2];
    u8 glows;
    u8 padCD[0x104 - 0xCD];
} YachtVars;

typedef struct {
    u8 pad0[4];
    YachtVars *data;
    YachtVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;

extern f64 fabs(f64);
extern void *func_800020c0(s32, s32);
extern s16 func_80003b60(void);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018014(Mat3x4 *, f32);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern f32 func_800188a4(Vec3f *);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80036144(u16);
extern Vec3f *func_8003752c(u16);
extern void *func_8003eed8(u8 *);
extern s32 func_8003f0d0(YachtVars *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(s32, ModelInst *, YachtVars *, f32);
extern void func_80051484(Mat3x4 *, YachtVars *, Vec3f *);
extern void func_800515d8(YachtVars *, f32, f32, f32);
extern void func_80058ba0(Vec3f *, f32);
extern void func_80058bdc(Vec3f *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern void func_80065e08(u8 *, ModelInst *);
extern void func_80066428(u8 *, ModelInst *, void *);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80066f18(Vec3f *, s32, s32, f32, f32);
extern void func_800675f8(u8 *, ModelInst *);
extern void func_800676e0(u8 *, ModelInst *, f32);
extern void func_8006ad68(void *);
extern void func_8006c0a0(s32, u16, f32, s32);
extern void func_8006c2b4(Vec3f *, s32, Vec3f *, f32);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(s32 *);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void ovl0_func_8009b9b0(YachtVars *, f32, u8 *);
extern void ovl0_func_800c6870(void);
extern void ovl0_func_800c6a18(YachtVars *, f32);
extern void ovl0_func_800de048(s32 *, s32, GameObj *, void (*)(void), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj *, void *);
extern void ovl0_func_800e3968(s32, s32, YachtActor *, s32, s32 *);
extern void ovl0_func_800e3ae0(s32, YachtActor *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4368(s32);
extern void ovl0_func_800e4590(GameObj *);
extern void ovl0_func_800e4d4c(GameObj *);
extern void ovl0_func_800eaffc(s32);
extern void ovl0_func_800eb004(s32, void *, s32, s32, f32, f32, f32);
extern void ovl0_func_800eb59c(s32, f32);
extern void ovl0_func_800eb640(s32, s32, u8, u8, s32, s32);
extern void ovl0_func_800eb67c(s32, s32, s32);
extern void ovl0_func_800eb694(s32);
extern void ovl0_func_800eb6bc(s32, f32, f32, f32, s32);
extern void ovl0_func_800eb7b8(s32, Vec3f *);

extern u8 D_80121709;
extern s32 D_801288b4;
extern u16 D_8012a130[];
extern u16 D_8012a144;

s32 ovl0_func_800c6ba8(GameObj *arg0, u16 arg1, void *arg2) {
    YachtVars *yacht = arg0->data;
    Vec3f p;
    Vec3f v;

    switch (arg1) {
    case 1:
    case 8: {
        YachtActor *a = (YachtActor *)arg2;
        SpawnAltParams *alt = (SpawnAltParams *)arg2;
        u8 *pathName;
        s32 i;

        yacht = (YachtVars *)func_800020c0(0x104, 0);
        arg0->data = yacht;
        if ((arg0->flags & 0x20) == 0) {
            yacht->actor = a;
            yacht->pos.x = a->pos.x;
            yacht->pos.y = a->pos.y;
            yacht->pos.z = a->pos.z;
            pathName = (u8 *)((u32)a->path_off + (u32)a);
        } else {
            a = alt->cloneParam;
            yacht->actor = a;
            if (alt->appearObj->noHealth == 3) {
                yacht->pos = *alt->appearPos;
                pathName = (u8 *)alt->name;
            } else {
                yacht->pos.x = 0.0f;
                yacht->pos.y = 0.0f;
                yacht->pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        yacht->inst = func_8004e714(a->model_name);
        func_800515d8(yacht, a->rot.x, a->rot.y, a->rot.z);
        yacht->vel.x = yacht->vel.y = yacht->vel.z = 0.0f;
        func_800180f0(&yacht->inst->mat, a->scale.x, a->scale.y, a->scale.z);
        func_80017edc(&yacht->inst->mat, a->rot.x);
        func_80017f78(&yacht->inst->mat, a->rot.y);
        func_80018014(&yacht->inst->mat, a->rot.z);
        func_80017e4c(&yacht->inst->mat, yacht->pos.x, yacht->pos.y, yacht->pos.z);
        arg0->frame = yacht;
        arg0->inst = yacht->inst;
        yacht->objNode = func_80035a54(D_8012a130[0x1C / 2], arg0);
        yacht->targetNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x2E / 2) : ((a->side == 0) ? (0x2C / 2) : (0x2A / 2))], arg0);
        yacht->sideNode = func_80035a54(D_8012a130[(a->side == 1) ? (0xA / 2) : 0], arg0);
        if (a->in_radar != 0) {
            yacht->radarNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
        } else {
            yacht->radarNode = 0xFFFF;
        }
        yacht->radius = yacht->inst->def->bound_radius * yacht->actor->scale.x * 1.25f;
        ovl0_func_800de048(&yacht->ai, 0, arg0, ovl0_func_800c6870, (arg1 != 1) ? (void *)alt : NULL);
        if (yacht->state != 2 && pathName[0] != '-') {
            void *spline = func_8003eed8(pathName);
            ovl0_func_800eb004(yacht->ai, spline, yacht->actor->spline_speed, yacht->actor->path_start,
                               yacht->actor->lift_dist, yacht->actor->lift_roll, 0.5f);
            ovl0_func_800eb67c(yacht->ai, 1, 0);
            ovl0_func_800eb6bc(yacht->ai, (f32)yacht->hitPoints / (f32)yacht->maxHitPoints, 0.0f, 0.0f, 1);
            yacht->state = 1;
            if (a->reset_blend != 0) {
                ovl0_func_800eb694(yacht->ai);
            }
            yacht->engineOn = 1;
            func_800866c0(&yacht->engine, &yacht->pos, &yacht->vel, 10.0f, 0.1f, 0xF, 0x35, 1, 0x6E, 0x28);
        }
        yacht->farTicks = 0;
        yacht->unk48 = 0;
        if (yacht->hitPoints <= 0) {
            for (i = 0; i < 6; i++) {
                func_8006c0a0(0, arg0->id, 0.6f, 1);
            }
        }
        func_80065e08(&yacht->glows, yacht->inst);
        break;
    }
    case 2:
        if (yacht->engineOn == 1) {
            func_800868bc(&yacht->engine);
        }
        ovl0_func_800e3968(yacht->ai, ovl0_func_800e3bd8(yacht->ai) <= 0, yacht->actor, 0, yacht->actor->destroyed);
        ovl0_func_800de144(&yacht->ai);
        func_800675f8(&yacht->glows, yacht->inst);
        func_8004f000(yacht->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        ovl0_func_8009b9b0(yacht, dt, yacht->actor->zones);
        switch (yacht->state) {
        case 0:
            break;
        case 1:
            ovl0_func_800eb59c(yacht->ai, dt);
            break;
        case 3: {
            s32 count = (s16)(func_80003b60() % 5) + 5;
            s32 i;
            for (i = 0; i < count; i++) {
                f32 spin;
                f32 life;
                f32 scale;
                func_80066b2c(&p, &v, yacht->radius * 0.5f, 0x5A, 0, 0);
                p.x += yacht->pos.x;
                p.y += yacht->pos.y;
                p.z += yacht->pos.z;
                func_80066e00(&v, 2.0f, 4.0f);
                spin = (f32)(fabs((f64)((((f32)(func_80003b60() & 0x7F) - 64.0f) / 32.0f) * 5.0f)) + 20.0);
                life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 25.6f)) + 2.0);
                scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + 0.3f);
                func_80066e84(&p, &v, spin, life, scale);
            }
            func_80066f18(&yacht->pos, 0, 0, 2.5f, 1.0f);
            func_80058ba0(&yacht->pos, yacht->radius * 3.0f);
            func_800864bc(0, &yacht->pos, &yacht->vel, 24.0f, 0.8f, 0, 0x22, 0x7D, 0x50);
            func_80036144(arg0->id);
            return 1;
        }
        case 2:
            ovl0_func_800c6a18(yacht, dt);
            break;
        default:
            break;
        }
        if (yacht->actor->removeWhenFar == 0 || func_8003f0d0(yacht) != 0) {
            yacht->farTicks = 0;
        } else {
            yacht->farTicks++;
            if (yacht->farTicks > 0x14) {
                func_80036144(arg0->id);
                return 1;
            }
        }
        if (yacht->glows != 0xFF) {
            func_800676e0(&yacht->glows, yacht->inst, *(f32 *)arg2);
        }
        ovl0_func_800de180(yacht->ai);
        break;
    }
    case 4:
        func_80051484(&yacht->inst->mat, yacht, &yacht->actor->scale);
        if (func_8004f4f0(*(s32 *)arg2, yacht->inst, yacht, yacht->radius) != 0 && yacht->glows != 0xFF) {
            func_80066428(&yacht->glows, yacht->inst, arg2);
        }
        if (yacht->engineOn == 1) {
            sndUpdateEmitter(&yacht->engine, &yacht->pos, &yacht->vel, 0x6E);
        }
        break;
    case 6: {
        u16 *who = (u16 *)arg2;
        if (*who != 0xFFFF) {
            Vec3f *other = func_8003752c(*who);
            f32 len;
            p.x = yacht->pos.x - other->x;
            p.y = yacht->pos.y - other->y;
            p.z = yacht->pos.z - other->z;
            len = func_800188a4(&p);
            if (len > 0.0f) {
                p.x = (p.x / len) * 0.2f;
                p.y = (p.y / len) * 0.2f;
                p.z = (p.z / len) * 0.2f;
                ovl0_func_800eb7b8(yacht->ai, &p);
            }
        }
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)arg2;
        if (hit->type == 0xC && yacht->actor->fireproof == 0) {
            if (hit->pos != NULL) {
                func_8006c2b4(hit->pos, 0, &p, 0.2f);
                func_80058bdc(&p, 0.4f);
            }
            if (yacht->hitPoints > 0) {
                func_800864bc(0, &yacht->pos, &yacht->vel, 20.0f, 0.3f, 0, 0x34, 0x7D, 0x50);
                if (ovl0_func_800e4368(yacht->ai) == 1 && D_80121709 == 0) {
                    ovl0_func_800e182c(0x1F4);
                }
                yacht->hitPoints -= hit->damage;
                if (yacht->hitPoints <= 0) {
                    s32 i;
                    yacht->hitPoints = 0;
                    if ((arg0->flags & 0x20) == 0) {
                        ((YachtActor *)((u32)(D_801288b4 * 4) + (u32)yacht->actor))->hitPoints[0] = 0;
                        ovl0_func_800e3ae0(yacht->ai, yacht->actor);
                    }
                    func_800864bc(0, &yacht->pos, &yacht->vel, 24.0f, 0.8f, 0, 0x43, 0x7E, 0x5A);
                    func_8005a334(yacht->actor->burnt[2], yacht->actor->burnt[3], yacht->actor->burnt[0],
                                  yacht->actor->burnt[1], yacht->actor->burnt[4], yacht->actor->burnt[5]);
                    for (i = 0; i < 6; i++) {
                        func_8006c0a0(0, arg0->id, 0.6f, 1);
                    }
                }
                ovl0_func_800eb6bc(yacht->ai, (f32)yacht->hitPoints / (f32)yacht->maxHitPoints,
                                   (yacht->hitPoints > 0) ? 0.1f : 0.0f, 4.0f, 1);
            }
        } else if (ovl0_func_800e3bd8(yacht->ai) > 0) {
            func_8006ad68(hit);
            func_800864bc(0, &yacht->pos, &yacht->vel, 18.0f, 0.3f, 0, 0x4E, 0x78, 0x28);
            if (ovl0_func_800e4368(yacht->ai) == 1 && D_80121709 == 0) {
                ovl0_func_800e182c(0x1F4);
            }
            if (ovl0_func_800e3c0c(yacht->ai, hit->damage) <= 0) {
                yacht->state = 3;
                func_80035ba0(yacht->objNode, arg0);
                func_80035ba0(yacht->targetNode, arg0);
                func_80035ba0(yacht->sideNode, arg0);
                if (yacht->radarNode != 0xFFFF) {
                    func_80035ba0(yacht->radarNode, arg0);
                }
                func_80035a54(D_8012a144, arg0);
                func_8005a334(yacht->actor->destroyed[2], yacht->actor->destroyed[3], yacht->actor->destroyed[0],
                              yacht->actor->destroyed[1], yacht->actor->destroyed[4], yacht->actor->destroyed[5]);
                ovl0_func_800e4d4c(arg0);
                ovl0_func_800e4590(arg0);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        break;
    }
    case 9: {
        NoteMsg *note = (NoteMsg *)arg2;
        switch (note->kind) {
        case 1:
            ovl0_func_800eb640(yacht->ai, note->u.i, note->f9, note->fA, note->f8, note->f4);
            break;
        case 2:
            if (note->u.f == 0.0f) {
                ovl0_func_800eaffc(yacht->ai);
                yacht->state = 2;
                yacht->restFwd = yacht->fwd;
                yacht->restUp = yacht->up;
            }
            break;
        case 8:
            if (ovl0_func_800e3bd8(yacht->ai) > 0) {
                func_80035ba0(yacht->targetNode, arg0);
                yacht->targetNode = func_80035a54(D_8012a130[(note->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                func_80035ba0(yacht->sideNode, arg0);
                yacht->sideNode = func_80035a54(D_8012a130[(note->u.i == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (yacht->radarNode != 0xFFFF) {
                    func_80035ba0(yacht->radarNode, arg0);
                    if (yacht->actor->in_radar != 0) {
                        yacht->radarNode = func_80035a54(D_8012a130[(note->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
                    }
                }
                ovl0_func_800e431c(yacht->ai, note->u.i);
            }
            break;
        default:
            break;
        }
        break;
    }
    case 7:
        ovl0_func_800e1840(arg0, arg2);
        break;
    default:
        break;
    }
    return 1;
}
