/* @rodata_f32 0x3e4ccccd=D_800337ec 0x42800000=D_800337f0,D_80033844,D_80033884 0x414ccccd=D_800337f4,D_8003384c 0x3c000000=D_80033800,D_80033858 0x43a00000=D_80033810,D_80033868 0x3f4ccccd=D_80033820,D_8003389c 0x3f800000=D_80033824,D_8003382c,D_80033838,D_8003383c,D_8003387c 0x40400000=D_80033828,D_80033880 0x3ecccccd=D_80033830 0x40c00000=D_80033834 0x3f000000=D_80033840,D_80033848 0x40200000=D_80033878 0x3c800000=D_80033888 0x3fc00000=D_80033898 */
/* @rodata_f64 0x4028000000000000=D_800337f8,D_80033850 0x3fe3333340000000=D_80033808 0x3fc99999a0000000=D_80033818,D_80033870 0x3ff0000000000000=D_80033860 0x3ff8000000000000=D_80033890 */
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
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x44];
    f32 sphereScale;
    f32 radiusSq;
} ModelDef;

typedef struct {
    ModelDef *def;
    u32 pad04;
    u16 flags;
    u8 pad0A[0x1E];
    f32 local[12];
} ModelInst;

typedef struct {
    u8 pad00[0x06];
    u16 objId;
    u8 pad08[0x08];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 pad34[0x28];
    char *modelName;
    u8 pad60[0x0C];
    s32 health;
    s32 ev2;
    s32 ev3;
    s32 ev0;
    s32 ev1;
    s32 ev4;
    s32 ev5;
    s32 side;
    s32 inRadarList;
    u8 pad90[3];
    u8 wreck;
    u8 pad94[0x0C];
    s32 playerProof;
    s32 noTarget;
} DestroyableActor;

typedef struct {
    Vec3 pos;
    u8 pad0C[0x18];
    Vec3 vel;
    ModelInst *inst;
    DestroyableActor *actor;
    f32 radius;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    u8 farTicks;
    u8 isWreck;
    u8 hasGlows;
    u8 pad47;
    u8 glows[1];
} DestroyableVars;

typedef struct {
    u32 pad00;
    DestroyableVars *data;
    void *frame;
    ModelInst *inst;
    u32 pad10;
    u16 flags;
    u16 id;
} GameObj;

typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    Vec3 *pos;
} ObjHitMsg;

typedef struct {
    Vec3 pos;
    u8 pad0C[0x14];
    f32 impact;
} WorldHit;

typedef struct {
    s32 side;
    u8 pad04[0x14];
    u8 kind;
} ActorNote;

typedef struct {
    u16 pad00;
    u16 type;
    s32 health;
} ActorQuery;

extern s16 func_80003b60(void);
extern void c_memcpy(void *, void *, s32);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80036144(u16);
extern void func_8003d9b0(DestroyableActor *, Vec3 *);
extern s32 func_8003f0d0(Vec3 *);
extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern u8 func_8004f4f0(void *, ModelInst *, Vec3 *, f32);
extern void func_80051484(f32 *, Vec3 *, Vec3 *);
extern void func_800515d8(Vec3 *, f32, f32, f32);
extern void func_80058ba0(Vec3 *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern void func_8005f6bc(ModelInst *, Vec3 *);
extern u16 func_800613c4(s32);
extern u8 func_800613f0(GameObj *, DestroyableVars *);
extern void func_80065e08(u8 *, ModelInst *);
extern void func_80066428(u8 *, ModelInst *, void *);
extern void func_80066b2c(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void func_80066e00(Vec3 *, f32, f32);
extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
extern void func_800672c0(s32, f32 *, void *, f32, f32, f32);
extern void func_800675f8(u8 *, ModelInst *);
extern void func_800676e0(u8 *, ModelInst *, f32);
extern u16 func_80068250(Vec3 *, u16, f32, f32, f32, f32);
extern void func_8006894c(Vec3 *, f32, f32);
extern void func_80069674(u16, f32 *, void *);
extern void func_80069d30(void *, Vec3 *, f32, s32, s32, u8);
extern void func_8006c0a0(Vec3 *, u16, f32, s32);
extern void func_8006c2b4(Vec3 *, void *, Vec3 *, f32);
extern void func_800864bc(s32, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern u8 func_8009b818(char *, void *, Vec3 *, u8);
extern void func_800e4590(GameObj *);
extern void func_800e4d4c(GameObj *);
extern f64 fabs(f64);

extern s32 D_800fe610;
extern u8 D_80121709;
extern s32 D_80121720;
extern u8 D_80121733;
extern s32 D_80121740;
extern s32 D_801288b4;
extern s32 D_80128c28;
extern u16 D_8012a130[];
extern u16 D_8012a14c;

s32 func_800615e0(GameObj *obj, u16 msg, void *data) {
    DestroyableVars *generic = obj->data;

    switch (msg) {
    case 1: {
        DestroyableActor *a = (DestroyableActor *)data;
        ModelInst *inst;
        f32 big;
        u8 swap;

        obj->frame = generic;
        generic->actor = a;
        generic->pos.x = a->pos.x;
        generic->pos.y = a->pos.y;
        generic->pos.z = a->pos.z;
        func_800515d8(&generic->pos, a->euler.x, a->euler.y, a->euler.z);
        generic->farTicks = 0;
        generic->isWreck = 0;
        generic->vel.x = generic->vel.y = generic->vel.z = 0.0f;
        inst = func_8004e714(a->modelName);
        generic->inst = inst;
        if (generic->actor->scale.y > generic->actor->scale.x) {
            if (generic->actor->scale.z < generic->actor->scale.y) {
                inst->flags |= 0x400;
                big = generic->actor->scale.y;
            } else {
                inst->flags |= 0x800;
                big = generic->actor->scale.z;
            }
        } else if (generic->actor->scale.x < generic->actor->scale.z) {
            inst->flags |= 0x800;
            big = generic->actor->scale.z;
        } else {
            big = generic->actor->scale.x;
        }
        generic->radius = generic->inst->def->sphereScale * big;
        if (D_80121709 != 0) {
            swap = func_8009b818(a->modelName, NULL, &a->pos, generic->actor->wreck);
        } else {
            swap = (&generic->actor->health)[D_801288b4] <= 0;
        }
        if (swap == 0) {
            func_80051484(generic->inst->local, &generic->pos, &a->scale);
            generic->sideNode = func_80035a54(D_8012a130[a->side == 1 ? 6 : 8], obj);
            if (a->noTarget == 0) {
                generic->targetNode = func_80035a54(D_8012a130[a->side == 1 ? 19 : (a->side == 0 ? 20 : 21)], obj);
            } else {
                generic->targetNode = 0xFFFF;
                obj->flags |= 0x100;
            }
            if (a->inRadarList != 0) {
                generic->radarNode = func_80035a54(D_8012a130[a->side == 1 ? 13 : 12], obj);
            } else {
                generic->radarNode = 0xFFFF;
            }
            generic->objNode = func_80035a54(D_8012a14c, obj);
            obj->inst = generic->inst;
            generic->inst->flags |= 0x20;
        } else {
            func_800613f0(obj, generic);
        }
        func_80065e08(generic->glows, generic->inst);
        generic->hasGlows = 1;
        break;
    }
    case 2:
        generic->actor->objId = 0xFFFF;
        if (generic->isWreck == 0) {
            func_8003d9b0(generic->actor, &generic->actor->pos);
        }
        func_800675f8(generic->glows, generic->inst);
        if (generic->inst != NULL) {
            func_8004f000(generic->inst);
        }
        break;
    case 3:
        if (func_8003f0d0(&generic->pos) != 0) {
            generic->farTicks = 0;
        } else {
            generic->farTicks++;
            if (generic->farTicks > 0x14) {
                func_80036144(obj->id);
                return 1;
            }
        }
        if (generic->hasGlows != 0 && generic->glows[0] != 0xFF) {
            func_800676e0(generic->glows, generic->inst, *(f32 *)data);
        }
        break;
    case 4:
        generic->hasGlows = func_8004f4f0(*(void **)data, generic->inst, &generic->pos, generic->radius);
        if (generic->hasGlows != 0 && generic->glows[0] != 0xFF) {
            func_80066428(generic->glows, generic->inst, data);
        }
        break;
    case 5: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        DestroyableActor *a = generic->actor;
        s32 *health = &a->health;
        Vec3 p;
        Vec3 p2;
        Vec3 vel;
        Vec3 center;
        f32 frame[12];

        if (health[D_801288b4] > 0) {
            if (a->playerProof == 0 || hit->shooterId != func_800613c4(0)) {
                health[D_801288b4] -= hit->damage;
            }
            if (hit->pos != NULL) {
                u8 debris = 0;
                if (D_80121709 == 0) {
                    if (D_800fe610 == 0) {
                        func_8006c2b4(hit->pos, NULL, &p, 0.2f);
                    } else {
                        p = *hit->pos;
                    }
                } else {
                    p = *hit->pos;
                }
                switch (hit->type) {
                case 8:
                case 9:
                    break;
                case 12:
                    func_8006c0a0(&p, 0xFFFF, 0.4f, 0);
                    break;
                case 10:
                case 11:
                case 13:
                case 14:
                    func_80058ba0(&p, 0.6f);
                    debris = 1;
                    break;
                default:
                    func_80058ba0(&p, 0.2f);
                    func_8006894c(&p, 0.05f, 0.2f);
                    debris = 1;
                    break;
                }
                if (debris != 0 && (func_80003b60() % 100) < 5) {
                    f32 spin, life, scale;
                    func_80069d30(NULL, &vel, 0.0f, 0x14, 5, 1);
                    func_80066e00(&vel, -0.7f, -1.5f);
                    spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                    life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f)) + 0.6f);
                    scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + 0.2f);
                    func_80066e84(&p, &vel, spin, life, scale);
                }
            }
            func_800864bc(0, &generic->pos, &generic->vel, 24.0f, 0.8f, 0, 11, 0x7F, 0x50);
            if (health[D_801288b4] <= 0) {
                f32 v;
                f32 big;
                f32 half;
                f32 atLeast1;
                s32 count;
                s32 i;
                f32 size;
                f32 life;

                v = sqrtf(generic->inst->def->radiusSq);
                func_8005f6bc(generic->inst, &center);
                func_80058ba0(&center, v);
                v = (hit->pos != NULL) ? ((WorldHit *)hit->pos)->impact : 1.0f;
                if (v > 3.0f) {
                    c_memcpy(frame, generic, 0x30);
                    func_80069674(obj->id, &frame[9], NULL);
                    func_800672c0(2, frame, NULL, 0.8f, 1.0f, 0.4f);
                }
                if (v > 6.0f) {
                    v = 6.0f;
                }
                big = (v > 3.0f) ? 3.0f : ((v < 1.0f) ? 1.0f : v);
                half = v / 2.0f;
                atLeast1 = (v < 1.0f) ? 1.0f : v;
                count = (func_80003b60() % 3) + 4;
                count = (s32)((f32)count * atLeast1);
                if (D_80121740 == 3 || D_80121740 == 6 || D_80121740 == 9 || D_80121740 == 0xD) {
                    if (D_80121733 == 0 && count > 12) {
                        count = 12;
                    }
                }
                for (i = 0; i < count; i++) {
                    f32 spin, life2, scale2;
                    func_80066b2c(&p2, &vel, generic->radius / 2.0f, 0x3C, 0, 0);
                    p2.x += generic->pos.x;
                    p2.y += generic->pos.y;
                    p2.z += generic->pos.z;
                    func_80066e00(&vel, 2.0f, 3.5f);
                    spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                    life2 = (f32)((fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f)) + 1.0) * (f64)big);
                    scale2 = (f32)((fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + 0.2f) * (f64)half);
                    func_80066e84(&p2, &vel, spin, life2, scale2);
                }
                v = 2.5f * half;
                if (v < 1.0f) {
                    v = 1.0f;
                }
                if (v > 3.0f) {
                    v = 3.0f;
                }
                func_8005f6bc(generic->inst, &center);
                center.y = func_8005c7e0(center.x, center.z, &D_80128c28, NULL);
                life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f)) + 1.5);
                size = (D_80121720 & 1) ? (v / 1.5f) : v;
                func_80068250(&center, 0xFFFF, size, 0.8f * big, 0.8f * big, life);
                func_800864bc(0, &generic->pos, &generic->vel, 24.0f, 0.8f, 0, 0x21, 0x7F, 0x50);
                func_80035ba0(generic->objNode, obj);
                func_80035ba0(generic->sideNode, obj);
                if (generic->radarNode != 0xFFFF) {
                    func_80035ba0(generic->radarNode, obj);
                }
                if (generic->targetNode != 0xFFFF) {
                    func_80035ba0(generic->targetNode, obj);
                }
                if (D_80121709 == 0) {
                    func_8005a334(generic->actor->ev0, generic->actor->ev1, generic->actor->ev2, generic->actor->ev3, generic->actor->ev4, generic->actor->ev5);
                    func_800e4d4c(obj);
                    func_800e4590(obj);
                }
                if (func_800613f0(obj, generic) == 0) {
                    generic->isWreck = 1;
                    if (hit->sourceId != 0xFFFF) {
                        func_80036144(hit->sourceId);
                    }
                    func_80036144(obj->id);
                    return 1;
                }
                func_800675f8(generic->glows, generic->inst);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        break;
    }
    case 9: {
        ActorNote *note = (ActorNote *)data;
        if ((u8)note->kind == 8 && (&generic->actor->health)[D_801288b4] > 0) {
            if (generic->targetNode != 0xFFFF) {
                func_80035ba0(generic->targetNode, obj);
            }
            if (generic->actor->noTarget == 0) {
                generic->targetNode = func_80035a54(D_8012a130[note->side == 1 ? 23 : 22], obj);
            }
            func_80035ba0(generic->sideNode, obj);
            generic->sideNode = func_80035a54(D_8012a130[note->side == 1 ? 7 : 9], obj);
            if (generic->radarNode != 0xFFFF) {
                func_80035ba0(generic->radarNode, obj);
                if (generic->actor->inRadarList != 0) {
                    generic->radarNode = func_80035a54(D_8012a130[note->side == 1 ? 13 : 12], obj);
                }
            }
            obj->flags |= (u16)((3 - (u16)note->side) << 6);
        }
    }
    case 11:
        ((ActorQuery *)data)->type = 0x14;
        ((ActorQuery *)data)->health = (&generic->actor->health)[D_801288b4];
        return 1;
    }
    return 1;
}
