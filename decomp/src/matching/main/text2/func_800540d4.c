#include "f5_fpu_intrinsics.h"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define NULL ((void *)0)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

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
    u8 unk_00[0x48];
    f32 radiusSq;
} ModelDef;

typedef struct {
    ModelDef *def;
    f32 *lodDist;
    u8 unk_08[0x20];
    f32 mat[12];
    u8 unk_58[0x5C];
} SingleInst;

typedef struct {
    SingleInst inst;
    ObjBody body;
    Vec3 size;
    f32 age;
    f32 lifetime;
    u16 ownerId;
    u16 lightId;
    u16 damage;
    u8 type;
    u8 soundSlot;
    Vec3 homeDir;
    f32 homeSpeed;
    f32 homeCone;
    f32 homeRate;
    u16 targetList;
    u16 targetNode;
    u8 homing;
    u8 pad_11d[3];
} LaserVars;

typedef struct {
    u8 unk_00[4];
    void *data;
    ObjFrame *frame;
    void *inst;
    u8 unk_10[4];
    u16 flags;
    u16 id;
    u8 unk_18;
    u8 priority;
} GameObj;

typedef struct {
    f32 size[3];
    ObjBody *frame;
    f32 speed;
    s32 type;
    u16 ownerId;
    s16 flags;
    u16 damage;
    u16 pad;
} ProjectileParams;

typedef struct {
    Vec3 pos;
    f32 radius;
    u16 flags;
    u16 pad;
    void *palette;
    u8 colour;
    u8 colour2;
    u8 pad_1a[2];
    f32 rate;
} DLightParams;

typedef struct {
    Vec3 pos;
    u8 unk_0c[0x0C];
    f32 frac;
    u8 unk_1c[0x0C];
} WorldHit;

typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    Vec3 *pos;
} ObjHitMsg;

typedef struct {
    u16 a;
    s16 b;
} QueryMsg;

typedef struct {
    s16 kind;
    u16 targetId;
    u8 pad_04[8];
    f32 turnRate;
    f32 coneDeg;
    u8 pad_14[4];
    f32 value;
    u8 mode;
} LaserModifyMsg;

typedef struct {
    u8 unk_00[0x44];
} SndEmitter;

typedef struct {
    u8 unk_00[8];
    s32 hitCount;
} PlayerStats;

extern s32 D_80121740;
extern PlayerStats D_80121748;
extern u8 D_80128c28[];
extern u32 D_8012946c;
extern u16 D_8012a136;
extern u16 D_8012a138;
extern u16 D_8012a14c;
extern ModelDef *D_8012a1b0[];
extern SndEmitter D_8012a1f0[];
extern u8 D_8012a300;
extern u8 D_8012a304[];
extern u8 D_8012a30a;
extern void *D_8012a310;
extern Vec3 D_8012a6f8;
extern u8 D_80092dc0[];
extern f32 D_80092e0c[];
extern f32 D_80092e14[];
extern Vec3 D_80092e1c;

extern void *gsys_malloc(u32 size, s32 flags);
extern f32 func_800188a4(Vec3 *v);
extern f32 func_80018960(Vec3 *a, Vec3 *b);
extern f32 func_80025000(f32 x);
extern u16 func_800359c8(GameObj *obj);
extern u16 func_80035a54(u16 list, GameObj *obj);
extern void func_80035ba0(u16 node, GameObj *obj);
extern void func_80035cac(u16 id, s32 msg, void *data);
extern void func_80036144(u16 id);
extern u16 func_800362c4(void *iter);
extern u16 func_80036ff8(u16 list, void *iter);
extern u16 func_800373bc(void *handler, void *data, s32 flags, u8 priority);
extern GameObj *func_8003750c(u16 id);
extern s32 func_80043a9c(GameObj *obj, s16 msg, void *data);
extern void func_8004f4f0(void *view, SingleInst *inst, ObjFrame *frame, f32 scale);
extern void func_80050af8(ModelDef *def, SingleInst *inst);
extern void func_80051484(f32 *mat, ObjFrame *frame, Vec3 *scale);
extern void func_80053e80(LaserVars *v, f32 dt);
extern void func_800564c0(Vec3 *pos, s32 type);
extern void func_80058b64(Vec3 *pos);
extern f32 func_8005c7e0(f32 x, f32 z, void *cache, void *outNorm);
extern s32 func_8005f388(void *inst, ObjFrame *frame, Vec3 *delta, WorldHit *hit);
extern u16 func_800613c4(s32 player);
extern u8 func_8006933c(Vec3 *pos, Vec3 *fwd, u16 ownerId, s32 a3);
extern void func_800864bc(void *em, Vec3 *pos, Vec3 *vel, f32 a3, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void func_800866c0(void *em, Vec3 *pos, Vec3 *vel, f32 a3, f32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9);
extern void func_800868bc(void *em);
extern void func_80086958(void *em, Vec3 *pos, Vec3 *vel, s32 a3);

static __inline__ u16 Laser_FindTargetAhead(ObjBody *src, f32 lead, u16 ignoreId, u16 list, WorldHit *out) {
    u32 iter[2];
    Vec3 delta;
    u16 cur;
    u16 best = 0xFFFF;
    f32 bestFrac = 2.0f;

    delta.x = src->vel.x * lead;
    delta.y = src->vel.y * lead;
    delta.z = src->vel.z * lead;

    cur = func_80036ff8(list, iter);
    while (cur != 0xFFFF) {
        if (ignoreId == 0xFFFF || ignoreId != cur) {
            GameObj *t = func_8003750c(cur);
            if (t->inst != NULL) {
                if (func_8005f388(t->inst, &src->frame, &delta, out) != 0) {
                    if (out->frac < bestFrac) {
                        bestFrac = out->frac;
                        best = cur;
                    }
                }
            }
        }
        cur = func_800362c4(iter);
    }
    return best;
}

static __inline__ u16 Laser_Probe(LaserVars *v, f32 dt, WorldHit *hit) {
    f32 lead; u16 ignore; do { lead = dt * 3.5f; } while (0);
    if (v->age < 1.0f) {
        ignore = v->ownerId;
    } else {
        ignore = 0xFFFF;
    }
    return Laser_FindTargetAhead(&v->body, lead, ignore, D_8012a14c, hit);
}

s32 func_800540d4(GameObj *obj, u16 msg, void *data) {
    LaserVars *v = (LaserVars *)obj->data;
    DLightParams lp;
    ObjHitMsg m;
    WorldHit hit;

    switch (msg) {
    case 1: {
        ProjectileParams *p = (ProjectileParams *)data;
        u16 player = func_800613c4(0);
        f32 ahead;

        switch (D_8012a30a) {
        case 1:
            obj->flags |= 0x200;
            break;
        case 2:
            obj->flags |= 0x400;
            break;
        }
        D_8012a30a = (u8)((D_8012a30a + 1) % 3);

        p->type &= 0x1F;
        switch (p->type) {
        case 1:
        case 4:
        case 5:
            obj->data = gsys_malloc(sizeof(LaserVars), 0);
            v = (LaserVars *)obj->data;
            break;
        }

        func_80050af8(D_8012a1b0[p->type], &v->inst);
        if (p->ownerId == player) {
            v->inst.lodDist = D_80092e14;
        } else {
            v->inst.lodDist = D_80092e0c;
        }

        v->body = *p->frame;
        v->body.vel.x = v->body.frame.fwd.x * p->speed;
        v->body.vel.y = v->body.frame.fwd.y * p->speed;
        v->body.vel.z = v->body.frame.fwd.z * p->speed;
        v->size.x = p->size[0];
        v->size.y = p->size[1];
        v->size.z = p->size[2];
        obj->frame = &v->body.frame;

        ahead = sqrtf(v->inst.def->radiusSq) * v->size.z;
        v->body.frame.pos.x = (p->frame->frame.pos.x + v->body.frame.fwd.x * ahead) + v->body.vel.x / 30.0f;
        v->body.frame.pos.y = (p->frame->frame.pos.y + v->body.frame.fwd.y * ahead) + v->body.vel.y / 30.0f;
        v->body.frame.pos.z = (p->frame->frame.pos.z + v->body.frame.fwd.z * ahead) + v->body.vel.z / 30.0f;

        v->damage = p->damage;
        v->ownerId = p->ownerId;
        v->age = 0.0f;
        v->lifetime = 1.5f;
        if (v->ownerId == player) {
            v->lifetime = 1.875f;
        }
        v->soundSlot = 0xFF;
        v->type = (u8)p->type;

        switch (v->type) {
        case 1:
        case 4:
        case 5:
            v->targetList = 0xFFFF;
            v->homing = 0;
            v->homeSpeed = p->speed;
        case 2:
        case 3:
        case 6:
            func_80035a54(D_8012a138, obj);
            break;
        default:
            func_80035a54(D_8012a136, obj);
            break;
        }

        if (D_80121740 == 10) {
            p->flags = 0;
        }
        if (p->flags != 0) {
            if (v->ownerId != player && func_80018960(&D_80092e1c, &v->body.frame.fwd) <= -0.17364810407161713f) {
                QueryMsg query;
                query.a = 0xFFFF;
                query.b = -1;
                func_80035cac(v->ownerId, 11, &query);
                if (query.b == 13) {
                    func_800564c0(&v->body.frame.pos, 0xB0);
                }
                v->lightId = 0xFFFF;
            } else {
                lp.pos.x = v->body.frame.pos.x;
                lp.pos.y = v->body.frame.pos.y;
                lp.pos.z = v->body.frame.pos.z;
                lp.radius = 1.3f;
                lp.palette = D_8012a310;
                lp.colour = D_80092dc0[v->type];
                lp.colour2 = (u8)(D_80092dc0[v->type] + 0x10);
                lp.rate = 60.0f;
                lp.flags = 0x100;
                v->lightId = func_800373bc(func_80043a9c, &lp, 2, (u8)(obj->priority + 10));
            }
        } else {
            v->lightId = 0xFFFF;
        }
        break;
    }

    case 2: {
        switch (v->type & 0x1F) {
        case 1:
        case 4:
        case 5:
            if (v->targetList != 0xFFFF && func_80036ff8(v->targetList, NULL) != 0xFFFF) {
                func_80035ba0(v->targetNode, func_8003750c(v->targetNode));
            }
            break;
        }
        if (v->lightId != 0xFFFF) {
            func_80036144(v->lightId);
        }
        if (v->soundSlot != 0xFF) {
            func_800868bc(&D_8012a1f0[v->soundSlot]);
            D_8012a304[D_8012a300++] = v->soundSlot;
        }
        break;
    }

    case 3: {
        f32 *dtp = (f32 *)data;
        u8 groundHit = 0;
        u8 waterImpact = 0;
        f32 d;
        f32 dist2;

        v->age += *dtp;
        if (v->age >= v->lifetime) {
            if (!(v->type & 0x40)) {
                v->type &= 0x1F;
                if (v->lightId != 0xFFFF) {
                    func_80036144(v->lightId);
                    v->lightId = 0xFFFF;
                }
                v->size.z -= 0.2f;
                if (v->damage > 1) {
                    v->damage--;
                }
                if (v->size.z <= 0.0f) {
                    func_80036144(obj->id);
                    return 1;
                }
            } else {
                groundHit = 1;
                goto impact;
            }
        }

        {
            u32 phase = D_8012946c % 3;
            u16 hitId;

            if (phase == 0 && (obj->flags & 0x600) == 0) {
                hitId = Laser_Probe(v, *dtp, &hit);
                if (hitId != 0xFFFF) {
                    if (hit.frac <= 0.34f) {
                    } else if (hit.frac <= 0.67f) {
                        hitId = 0xFFFF;
                        obj->flags |= 0x200;
                    } else {
                        hitId = 0xFFFF;
                        obj->flags |= 0x400;
                    }
                }
            } else if (phase == 1 && (obj->flags & 0x600) == 0x200) {
                hitId = Laser_Probe(v, *dtp, &hit);
                if (hitId != 0xFFFF) {
                    if (hit.frac <= 0.34f) {
                    } else if (hit.frac <= 0.67f) {
                        hitId = 0xFFFF;
                        obj->flags = (obj->flags & ~0x200) | 0x400;
                    } else {
                        hitId = 0xFFFF;
                        obj->flags &= ~0x600;
                    }
                }
            } else if (phase == 2 && (obj->flags & 0x600) == 0x400) {
                hitId = Laser_Probe(v, *dtp, &hit);
                if (hitId != 0xFFFF) {
                    if (hit.frac <= 0.34f) {
                    } else if (hit.frac <= 0.67f) {
                        hitId = 0xFFFF;
                        obj->flags &= ~0x600;
                    } else {
                        hitId = 0xFFFF;
                        obj->flags = (obj->flags | 0x200) & ~0x400;
                    }
                }
            } else {
                hitId = 0xFFFF;
            }

            if (hitId != 0xFFFF) {
                if (v->ownerId == func_800613c4(0)) {
                    D_80121748.hitCount++;
                }
                m.sourceId = obj->id;
                m.shooterId = v->ownerId;
                m.type = v->type & 0x1F;
                m.damage = v->damage;
                m.pos = &hit.pos;
                func_80035cac(hitId, 5, &m);
                if (m.sourceId == 0xFFFF) {
                    func_80058b64(&hit.pos);
                    goto sound;
                }
            }

            if (!(v->type & 0x80)) {
                groundHit = (func_8005c7e0(v->body.frame.pos.x, v->body.frame.pos.z, D_80128c28, NULL) <= v->body.frame.pos.y);
            }
        }

    impact:
        if (groundHit) {
            Vec3 tmp;
            tmp.x = v->body.frame.pos.x - v->body.vel.x * *dtp;
            tmp.y = v->body.frame.pos.y - v->body.vel.y * *dtp;
            tmp.z = v->body.frame.pos.z - v->body.vel.z * *dtp;
            waterImpact = func_8006933c(&tmp, &v->body.frame.fwd, v->ownerId, 0);
        sound:
            tmp.x = 0.0f;
            tmp.y = 0.0f;
            tmp.z = 0.0f;
            if (!waterImpact) {
                func_800864bc(NULL, &v->body.frame.pos, &tmp, 24.0f, 0.5f, 0, 0xB, 0x78, 0x1E);
            } else {
                func_800864bc(NULL, &v->body.frame.pos, &tmp, 18.0f, 0.5f, 0, 0x73, 0x78, 0x1E);
            }
            func_80036144(obj->id);
            return 1;
        }

        {
            u32 t = v->type & 0x1F;
            if (t == 4 || t == 5 || t == 1) {
                func_80053e80(v, *dtp);
            }
        }

        v->body.frame.pos.x += v->body.vel.x * *dtp;
        v->body.frame.pos.y += v->body.vel.y * *dtp;
        v->body.frame.pos.z += v->body.vel.z * *dtp;

        if (v->lightId != 0xFFFF) {
            lp.pos.x = v->body.frame.pos.x;
            lp.pos.y = v->body.frame.pos.y;
            lp.pos.z = v->body.frame.pos.z;
            lp.radius = 1.3f;
            lp.flags = 1;
            func_80035cac(v->lightId, 0x1000, &lp);
        }

        d = v->body.frame.pos.x - D_8012a6f8.x;
        dist2 = d * d;
        d = v->body.frame.pos.y - D_8012a6f8.y;
        dist2 += d * d;
        d = v->body.frame.pos.z - D_8012a6f8.z;
        dist2 += d * d;

        if (v->soundSlot != 0xFF) {
            if (dist2 > 2.25f) {
                func_800868bc(&D_8012a1f0[v->soundSlot]);
                D_8012a304[D_8012a300++] = v->soundSlot;
                v->soundSlot = 0xFF;
            } else {
                func_80086958(&D_8012a1f0[v->soundSlot], &v->body.frame.pos, &v->body.vel, 0x50);
            }
        } else if (D_8012a300 != 0 && dist2 < 2.25f) {
            v->soundSlot = D_8012a304[--D_8012a300];
            func_800866c0(&D_8012a1f0[v->soundSlot], &v->body.frame.pos, &v->body.vel, 1.5f, 0.5f, 0xF, 0x28, 0xA, 0x50, 0x14);
        }
        break;
    }

    case 4:
        func_80051484(v->inst.mat, &v->body.frame, &v->size);
        func_8004f4f0(*(void **)data, &v->inst, &v->body.frame, 1.0f);
        break;

    case 10: {
        LaserModifyMsg *mm = (LaserModifyMsg *)data;
        switch (mm->kind) {
        case 1: {
            f32 dmg = (f32)v->damage * mm->value;
            if (dmg > 65535.0f) {
                dmg = 65535.0f;
            }
            v->damage = (u16)dmg;
            break;
        }
        case 2:
            if (mm->value != 0.0f) {
                v->lifetime = mm->value / func_800188a4(&v->body.vel);
            }
            if (mm->mode != 0) {
                v->type |= 0x80;
                if (mm->mode == 1) {
                    v->type |= 0x40;
                }
            }
            break;
        case 0: {
            u32 t = v->type & 0x1F;
            if (t != 4 && t != 5 && t != 1) {
                break;
            }
            v->homing = 0;
            if (mm->targetId == 0xFFFF || mm->coneDeg == 0.0f) {
                break;
            }
            if (v->targetList == 0xFFFF) {
                v->targetList = func_800359c8(obj);
            }
            if (v->targetList == 0xFFFF) {
                break;
            }
            v->targetNode = func_80035a54(v->targetList, func_8003750c(mm->targetId));
            if (v->targetNode == 0xFFFF) {
                break;
            }
            v->homing = 1;
            v->homeDir = v->body.frame.fwd;
            v->homeCone = func_80025000(mm->coneDeg * 0.01745329238474369f);
            v->homeRate = mm->turnRate;
            break;
        }
        }
        break;
    }

    case 11: {
        u16 *out = (u16 *)data;
        if ((v->type & 0x1F) == 12) {
            out[1] = 0x1001;
        } else {
            out[1] = 0x1000;
        }
        break;
    }
    }

    return 1;
}
