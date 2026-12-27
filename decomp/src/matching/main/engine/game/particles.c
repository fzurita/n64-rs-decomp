/* Merged Pure-C TU: main/engine/game/particles (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

enum {
    MSG_GET_VARS = 0x1000
};

typedef struct { u16 prev; u16 next; u8 pad[0x68]; } ParticlePoolSlot;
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
    F5_PTR_CELL(HalNode) next;
    F5_PTR_CELL(HalNode) prev;
    F5_PTR_CELL(void) parent;
    F5_PTR_CELL(void) children;
    F5_PTR_CELL(void) objects;
    s32 nodeFlags;
    u8 pad18[4];
    Mtx3x4 local;
};
typedef union {
    f32 f;
    u32 bits;
} FloatBits;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) source;
    u32 flags;
    FloatBits fogDist;
    u32 numVerts;
    F5_PTR_CELL(void) lights;
    u32 numNormals;
    F5_PTR_CELL(void) prims;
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
    FloatBits spawnAccum;
    FloatBits dtAccum;
    u16 particles;
    u16 pad132;
    F5_PTR_CELL(void) forces[3];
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
    F5_PTR_CELL(ParticleEmitter) data;
    u8 pad8[0xE];
    u16 id;
} GameObj;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
} ShadowFrame;
typedef struct {
    F5_PTR_CELL(HalNode) root;
} HalView;
typedef struct {
    F5_PTR_CELL(HalView) view;
} DrawMsgArgs;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    u8 r, g, b, a;
} Color4;
typedef struct HalSprite HalSprite;
struct HalSprite {
    F5_PTR_CELL(HalSprite) next;
    F5_PTR_CELL(HalSprite) prev;
    s16 pos[3];
    u16 padE;
    u16 flags;
    u16 material;
    u8 pad14[0xC];
    f32 width;
    f32 height;
    u32 pad28;
    Color4 rgba;
};
typedef struct {
    u16 prev;
    u16 next;
    Vec3f pos;
    Vec3f vel;
    f32 life;
    u16 flags;
    u16 pad22;
    u16 frameCount;
    u16 framePos;
    union {
        f32 lifeCopy;
        struct {
            u16 frameSpeed;
            u16 colorCount;
        } s;
    } u;
    u16 colorPos;
    u16 colorSpeed;
    s16 sizeSpeed;
    u16 pad32;
    HalSprite spr;
    F5_PTR_CELL(u16) frames;
    F5_PTR_CELL(Color4) colors;
} Particle;
typedef struct {
    u8 pad0[0x10];
    Vec3f vel;
    f32 speedVar;
    Vec3f dir;
    Vec3f side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    u8 pad40[0xC];
    f32 life;
    f32 lifeVar;
    u8 pad54[0xC];
    F5_PTR_CELL(void) childHandler;
    F5_PTR_CELL(u16) frames;
    F5_PTR_CELL(Color4) colors;
    u8 numFrames;
    u8 numColors;
    u16 fixedFrameSpeed;
    u16 sizeStart;
    u16 sizeEnd;
    u8 pad74[8];
    u16 flags;
} ParticleEmitterSpawn;
typedef struct {
    F5_PTR_CELL(ParticleEmitterSpawn) em;
    F5_PTR_CELL(Particle) pt;
    u32 zero0;
    u32 zero1;
} ChildCreateMsg;
typedef struct {
    Vec3f pos;
    Vec3f accel;
    f32 radiusSq;
    f32 strength;
    u8 isPoint;
    u8 pad21[3];
} ParticleForce;
typedef struct HalSpriteUpdate HalSpriteUpdate;
struct HalSpriteUpdate {
    F5_PTR_CELL(HalSpriteUpdate) next;
    F5_PTR_CELL(HalSpriteUpdate) prev;
    s16 pos[3];
    u16 padE;
    u16 pad10;
    u16 material;
    u8 pad14[0xC];
    f32 width;
    f32 height;
    u32 pad28;
    Color4 rgba;
};
typedef struct {
    u16 prev;
    u16 next;
    Vec3f pos;
    Vec3f vel;
    f32 life;
    u16 flags;
    u16 pad22;
    u16 frameCount;
    u16 framePos;
    u16 frameSpeed;
    u16 pad2A;
    u16 colorPos;
    u16 colorSpeed;
    s16 sizeSpeed;
    u16 pad32;
    HalSpriteUpdate spr;
    F5_PTR_CELL(u16) frames;
    F5_PTR_CELL(Color4) colors;
} ParticleUpdate;
typedef struct {
    u8 pad0[4];
    Vec3f pos;
    u8 pad10[0x44];
    f32 drag;
    u8 pad58[0xD8];
    u16 particles;
    u16 pad132;
    F5_PTR_CELL(ParticleForce) forces[1];
} ParticleEmitterUpdate;
typedef struct {
    F5_PTR_CELL(ParticleEmitterUpdate) em;
    F5_PTR_CELL(Particle) pt;
    f32 dt;
    F5_PTR_CELL(void) drawCtx;
} ChildDrawMsg;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ParticleOriginFrame;
typedef struct {
    f32 radius;
    Vec3f pos;
    Vec3f vel;
    f32 speedVar;
    Vec3f dir;
    Vec3f side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    f32 rateVar;
    f32 rateDecay;
    f32 life;
    f32 lifeVar;
    f32 drag;
    f32 alphaScale;
    f32 alphaDecay;
    s32 childHandler;
    s32 frames;
    s32 colors;
    s8 numFrames;
    s8 numColors;
    s16 fixedFrameSpeed;
    s16 sizeStart;
    s16 sizeEnd;
    s16 maxParticles;
    s16 pad76;
    s32 meshFlags;
    u16 flags;
    u16 pad7E;
} ParticleEmitterParams;
typedef struct {
    f32 posX;
    s32 posY;
    f32 posZ;
    s32 accelX;
    s32 accelY;
    s32 accelZ;
    f32 radiusSq;
    f32 strength;
    s8 isPoint;
} ParticleTestForce;
typedef struct {
    u8 pad0[0x140];
    u16 attachLink;
    u8 pad142[0x1A];
    s32 velInheritBits;
} ParticleEmitterAttach;
typedef struct {
    f32 radius;
    Vec3f pos;
    Vec3f vel;
    f32 speedVar;
    Vec3f dir;
    Vec3f side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    f32 rateVar;
    f32 rateDecay;
    f32 life;
    f32 lifeVar;
    f32 drag;
    f32 alphaScale;
    f32 alphaDecay;
    s32 childHandler;
    s32 frames;
    s32 colors;
    s8 numFrames;
    s8 numColors;
    s16 fixedFrameSpeed;
    s16 sizeStart;
    s16 sizeEnd;
    s16 maxParticles;
    s16 pad76;
    s32 meshFlags;
    s16 flags;
} ParticleEmitterInitParams;
typedef struct { u8 pad[0x134]; F5_PTR_CELL(void) forces[2]; } ParticleEmitterForces;

extern u8 k_str_part_spr[];
extern u8 k_str_part_pal[];
extern u16 g_particleFreeHead;
extern u16 g_ObjListMisc;
extern s32 next_free_obj;
extern ParticleTestForce g_particleTestForce;
extern u16 g_PlayerTargetObjId[1];
extern F5_PTR_CELL(Particle) particle_pool;
extern F5_PTR_CELL(u8) particle_colors;
extern F5_PTR_CELL(void) g_ParticleSprites;

extern void * tex_load_pack(void *, void *, void *, s32, s32);
extern u8 *asset_load_file(void *);
extern s16 Rand_Next(void);
extern s32 node_pending_pair_clear(void *);
extern void c_memcpy(void *, void *, s32);
extern void hal_MtxTransformPoint(Mtx3x4 *, Vec3f *, Vec3f *);
extern u8 frustum_sphere_test(HalView *, void *, Vec3f *, f32, void *);
extern void cast_walk_rec_init_triple(Mtx3x4 *, f32, f32, f32);
extern void hal_MtxSetScale(Mtx3x4 *, f32, f32, f32);
extern u16 actor_list_add(u16, void *);
extern void List_Free(u16);
extern u16 Ref_GetId(u16);
extern void pose_to_mtx34_scaled(Mtx3x4 *, ShadowFrame *, f32);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern void quat_from_cardinal_axis_angle(Quat *, s32, f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern void heap_free(void *);
extern void *heap_alloc(u32, s32);
extern void actor_destroy(u16);
extern void *Obj_GetFrame(u16);
extern u16 actor_create(void *, void *, s32, s32);
extern u16 Obj_MakeRef(s32, u16);
extern s32 actor_send_msg(u16, u32, void *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
u16 particle_spawn(ParticleEmitterSpawn *emitter, Vec3f *baseVel, u16 *listHead, Vec3f *spawnOffset);
void particle_list_update(ParticleEmitterUpdate *emitter, f32 dt, Vec3f *posOffset, F5_PTR_CELL(HalSprite) *outPrims, void *drawCtx);

void particles_init(void) {
    s32 i;
    F5_PTR_SET(particle_pool, Particle, heap_alloc(0x3600, 0));
    for (i = 0; i < 128; i++) {
        F5_PTR_GET(particle_pool, Particle)[i].prev = (i != 0) ? (i - 1) : 0xFFFF;
        F5_PTR_GET(particle_pool, Particle)[i].next = (i != 127) ? (i + 1) : 0xFFFF;
    }
    g_particleFreeHead = 0;
    F5_PTR_SET(g_ParticleSprites, void, tex_load_pack(k_str_part_spr, 0, 0, 0, 0));
    F5_PTR_SET(particle_colors, u8, asset_load_file(k_str_part_pal));
    for (i = 0; i < 128; i++) {
        F5_PTR_GET(particle_colors, u8)[i * 4 + 3] = F5_PTR_GET(particle_colors, u8)[i * 4 + 0x200];
    }
}

s32 actor_particle_emitter_handler(GameObj *obj, u16 msg, void *data) {
    ParticleEmitter *vars = F5_PTR_GET(obj->data, ParticleEmitter);
    Vec3f delta;
    Vec3f off;
    Mtx3x4 m;
    f32 n;

    switch (msg) {
        case MSG_CREATE:
            vars = heap_alloc(sizeof(ParticleEmitter), 0);
            F5_PTR_SET(obj->data, ParticleEmitter, vars);
            c_memcpy(vars, data, 0x80);
            vars->particles = 0xFFFF;
            vars->attachLink = 0xFFFF;
            vars->spawnAccum.bits = 0;
            vars->dtAccum.bits = 0;
            F5_PTR_SET(vars->forces[0], void, NULL);
            vars->dead = 0;
            F5_PTR_SET(vars->node.children, void, NULL);
            F5_PTR_SET(vars->node.parent, void, NULL);
            F5_PTR_SET(vars->node.prev, HalNode, NULL);
            F5_PTR_SET(vars->node.next, HalNode, NULL);
            F5_PTR_SET(vars->node.objects, void, &vars->obj);
            vars->node.nodeFlags = 0;
            F5_PTR_SET(vars->obj.source, void, NULL);
            F5_PTR_SET(vars->obj.prev, void, NULL);
            F5_PTR_SET(vars->obj.next, void, NULL);
            vars->obj.fogDist.bits = 0;
            F5_PTR_SET(vars->obj.lights, void, NULL);
            vars->obj.numVerts = 0;
            F5_PTR_SET(vars->obj.prims, void, NULL);
            vars->attachOffset.x = vars->attachOffset.y = vars->attachOffset.z = 0.0f;
            vars->vel.x = vars->vel.y = vars->vel.z = 0.0f;
            vars->obj.flags = vars->meshFlags | 0x40000000;
            node_pending_pair_clear(&vars->obj);
            actor_list_add(g_ObjListMisc, obj);
            break;
        case MSG_DESTROY:
            List_Free(vars->attachLink);
            if (vars->particles != 0xFFFF) {
                delta.x = delta.y = delta.z = 0.0f;
                particle_list_update(vars, 10000.0f, &delta, NULL, NULL);
            }
            break;
        case MSG_UPDATE:
            if (vars->dead != 0) {
                vars->spawnAccum.f = 0.0f;
                if (vars->particles == 0xFFFF) {
                    actor_destroy(obj->id);
                }
            } else {
                vars->spawnAccum.f += (*(f32 *)data) * (vars->rate + (vars->rateVar * (f32)(s16)(Rand_Next() % 100)) / 100.0f);
            }
            vars->dtAccum.f += *(f32 *)data;
            break;
        case MSG_DRAW:
        {
            DrawMsgArgs *draw;
            delta.x = delta.y = delta.z = 0.0f;
            draw = (DrawMsgArgs *)data;
            if (((F5_PTR_ADDR(vars) << 1) & 1U) != 0U) {
                draw = (DrawMsgArgs *)vars;
            }
            if (vars->attachLink != 0xFFFF && vars->dtAccum.f > 0.0f) {
                u16 target = Ref_GetId(vars->attachLink);
                if (target != 0xFFFF) {
                    ShadowFrame *frame = Obj_GetFrame(target);
                    pose_to_mtx34_scaled(&m, frame, 1.0f);
                    hal_MtxTransformPoint(&m, &vars->attachOffset, &delta);
                    delta.x -= vars->pos.x;
                    vars->pos.x += delta.x;
                    delta.y -= vars->pos.y;
                    vars->pos.y += delta.y;
                    delta.z -= vars->pos.z;
                    vars->pos.z += delta.z;
                    vars->vel.x = (delta.x / vars->dtAccum.f) * vars->velInherit;
                    vars->vel.y = (delta.y / vars->dtAccum.f) * vars->velInherit;
                    vars->vel.z = (delta.z / vars->dtAccum.f) * vars->velInherit;
                    if ((vars->flags & 2) && vars->spawnAccum.f > 1.0f) {
                        vars->dir = frame->fwd;
                        hal_VecCross(&vars->side, &frame->fwd, &frame->up);
                    }
                } else {
                    vars->dead = 1;
                }
            }

            delta.x = -delta.x * 0.25f;
            delta.y = -delta.y * 0.25f;
            delta.z = -delta.z * 0.25f;

            if (vars->spawnAccum.f >= 1.0f) {
                for (n = 1.0f; n <= vars->spawnAccum.f; n += 1.0f) {
                    f32 t = (n / vars->spawnAccum.f) + -1.0f;
                    off.x = delta.x * t;
                    off.y = delta.y * t;
                    off.z = delta.z * t;
                    particle_spawn(vars, &vars->vel, &vars->particles, &off);
                    if (vars->maxParticles != 0) {
                        vars->maxParticles--;
                        if (vars->maxParticles == 0) {
                            vars->dead = 1;
                            break;
                        }
                    }
                }
                vars->spawnAccum.f -= (n - 1.0f);
            }

            vars->rate -= vars->rateDecay * vars->dtAccum.f;
            if (vars->rate < 0.0f) {
                vars->dead = 1;
            }

            F5_PTR_SET(vars->obj.prims, void, NULL);
            particle_list_update(vars, vars->dtAccum.f, &delta, &vars->obj.prims, draw);
            vars->dtAccum.f = 0.0f;
            if (F5_PTR_GET(vars->obj.prims, void) != NULL) {
                hal_MtxSetScale(&vars->node.local, 0.25f, 0.25f, 0.25f);
                cast_walk_rec_init_triple(&vars->node.local, vars->pos.x, vars->pos.y, vars->pos.z);
                if (frustum_sphere_test(F5_PTR_GET(draw->view, HalView), NULL, &vars->pos, vars->radius, NULL)) {
                    HalNode *head = F5_PTR_GET(F5_PTR_GET(draw->view, HalView)->root, HalNode);
                    F5_PTR_SET(vars->node.next, HalNode, head);
                    if (head != NULL) {
                        F5_PTR_SET(head->prev, HalNode, &vars->node);
                    }
                    F5_PTR_SET(vars->node.prev, HalNode, NULL);
                    F5_PTR_SET(F5_PTR_GET(draw->view, HalView)->root, HalNode, &vars->node);
                }
            }
            break;
        }
        case MSG_GET_VARS:
            F5_PTR_STORE(data, ParticleEmitter, vars);
            break;
    }
    return 1;
}

u16 particle_spawn(ParticleEmitterSpawn *emitter, Vec3f *baseVel, u16 *listHead, Vec3f *spawnOffset) {
    u16 idx = g_particleFreeHead;
    Particle *pt;
    Vec3f v;
    Quat qDir;
    Quat qSide;
    Quat qSpread;
    ChildCreateMsg msg;

    if (idx == 0xFFFF) {
        return 0xFFFF;
    }
    if ((emitter->flags & 0x40) && next_free_obj < 4) {
        return 0xFFFF;
    }

    pt = &F5_PTR_GET(particle_pool, Particle)[idx];
    g_particleFreeHead = pt->next;
    if (g_particleFreeHead != 0xFFFF) {
        F5_PTR_GET(particle_pool, Particle)[g_particleFreeHead].prev = 0xFFFF;
    }
    if (listHead != NULL) {
        pt->next = *listHead;
        if (pt->next != 0xFFFF) {
            F5_PTR_GET(particle_pool, Particle)[pt->next].prev = idx;
        }
        pt->prev = 0xFFFF;
        *listHead = idx;
    }

    pt->flags = emitter->flags;

    if (emitter->spawnRadius != 0.0f) {
        f32 r;
        hal_VecCross(&v, &emitter->dir, &emitter->side);
        drive_trig_pair_step(&qDir, &v, (f32)(s16)(Rand_Next() % 360));
        quat_rotate_vector(&qDir, &emitter->dir, &v);
        r = (emitter->spawnRadius * (f32)(s16)(Rand_Next() % 100)) / 100.0f;
        pt->pos.x = r * v.x + spawnOffset->x;
        pt->pos.y = r * v.y + spawnOffset->y;
        pt->pos.z = r * v.z + spawnOffset->z;
    } else {
        pt->pos = *spawnOffset;
    }

    if (emitter->spreadDir != 0) {
        s16 m = (u16)Rand_Next() % emitter->spreadDir;
        quat_from_unit_axis_angle(&qDir, &emitter->dir, (f32)(m - emitter->spreadDir / 2));
    } else {
        quat_from_cardinal_axis_angle(&qDir, 0, 0.0f);
    }

    if (emitter->spreadSide != 0) {
        s16 m = (u16)Rand_Next() % emitter->spreadSide;
        quat_from_unit_axis_angle(&qSide, &emitter->side, (f32)(m - emitter->spreadSide / 2));
    } else {
        quat_from_cardinal_axis_angle(&qSide, 0, 0.0f);
    }

    hal_QuatMul(&qDir, &qSide, &qSpread);

    if (emitter->speedVar != 0.0f) {
        f32 scale = ((emitter->speedVar * (f32)(s16)(Rand_Next() % 100)) / 100.0f + 1.0f) - (emitter->speedVar * 0.5f);
        quat_rotate_vector(&qSpread, &emitter->vel, &v);
        pt->vel.x = v.x * scale;
        pt->vel.y = v.y * scale;
        pt->vel.z = v.z * scale;
    } else {
        quat_rotate_vector(&qSpread, &emitter->vel, &pt->vel);
    }

    if (baseVel != NULL) {
        pt->vel.x += baseVel->x;
    }
    pt->vel.y += baseVel->y;
    pt->vel.z += baseVel->z;

    pt->life = emitter->life + (emitter->lifeVar * (f32)(s16)(Rand_Next() % 100)) / 100.0f;

    if (emitter->flags & 0x40) {
        pt->u.lifeCopy = pt->life;
        F5_PTR_SET(msg.em, ParticleEmitterSpawn, emitter);
        F5_PTR_SET(msg.pt, Particle, pt);
        msg.zero0 = 0;
        msg.zero1 = 0;
        pt->frameCount = actor_create(F5_PTR_GET(emitter->childHandler, void), &msg, (emitter->flags & 0x80) ? 2 : 1, 0xF);
        pt->framePos = Obj_MakeRef(0xFFFF, pt->frameCount);
        return idx;
    }

    pt->spr.flags = 0;
    if (emitter->flags & 8) {
        pt->spr.flags |= Rand_Next() & 0x1C00;
    }

    F5_PTR_SET(pt->frames, u16, F5_PTR_GET(emitter->frames, u16));
    if (emitter->numFrames >= 2) {
        pt->frameCount = emitter->numFrames << 8;
        pt->u.s.frameSpeed = (emitter->flags & 0x30) ? (u16)(f32)emitter->fixedFrameSpeed : (u16)((f32)pt->frameCount / pt->life);
    } else {
        pt->frameCount = 0x100;
        pt->u.s.frameSpeed = 0;
    }
    pt->framePos = 0;
    pt->spr.material = F5_PTR_GET(pt->frames, u16)[0];

    F5_PTR_SET(pt->colors, Color4, F5_PTR_GET(emitter->colors, Color4));
    if (emitter->numColors != 0) {
        pt->u.s.colorCount = emitter->numColors << 8;
        pt->colorSpeed = (u16)((f32)pt->u.s.colorCount / pt->life);
        pt->spr.flags |= 0x200;
        pt->spr.rgba = F5_PTR_GET(pt->colors, Color4)[0];
        pt->colorPos = 0;
    } else {
        pt->u.s.colorCount = 0x100;
        pt->colorSpeed = 0;
        pt->colorPos = 0;
    }

    pt->spr.width = pt->spr.height = (f32)emitter->sizeStart * 0.00390625f;
    if (emitter->sizeEnd != 0 && emitter->sizeEnd != emitter->sizeStart) {
        pt->sizeSpeed = (s16)((f32)(emitter->sizeEnd - emitter->sizeStart) / pt->life);
    } else {
        pt->sizeSpeed = 0;
    }
    if (emitter->flags & 1) {
        pt->spr.flags |= 0x100;
    }
    return idx;
}

void particle_list_update(ParticleEmitterUpdate *emitter, f32 dt, Vec3f *posOffset, F5_PTR_CELL(HalSprite) *outPrims, void *drawCtx) {
    f32 dGravity[3];
    ChildDrawMsg msg;
    f32 drag = emitter->drag;
    F5_PTR_CELL(ParticleForce) *forces = emitter->forces;
    f32 gx;
    f32 gy;
    f32 gz;
    u16 numPoint = 0;
    u16 idx = 0;
    u16 j;

    gx = gy = gz = 0.0f;

    for (idx = 0; F5_PTR_GET(forces[idx], ParticleForce) != NULL; idx++) {
        if (F5_PTR_GET(forces[idx], ParticleForce)->isPoint == 0) {
            gx += F5_PTR_GET(forces[idx], ParticleForce)->accel.x;
            gy += F5_PTR_GET(forces[idx], ParticleForce)->accel.y;
            gz += F5_PTR_GET(forces[idx], ParticleForce)->accel.z;
        } else {
            numPoint++;
        }
    }
    dGravity[0] = gx * dt;
    dGravity[1] = gy * dt;
    dGravity[2] = gz * dt;
    if (numPoint == 0) {
        forces = NULL;
    }

    for (idx = emitter->particles; idx != 0xFFFF; idx = numPoint) {
        Particle *pt = &F5_PTR_GET(particle_pool, Particle)[idx];

        numPoint = pt->next;
        pt->life -= dt;

        if (pt->life < 0.0f || ((pt->flags & 0x40) && Ref_GetId(pt->framePos) == 0xFFFF)) {
            if (pt->flags & 0x40) {
                if (Ref_GetId(pt->framePos) != 0xFFFF) {
                    actor_destroy(pt->frameCount);
                }
                List_Free(pt->framePos);
            }
            if (pt->prev != 0xFFFF) {
                F5_PTR_GET(particle_pool, Particle)[pt->prev].next = numPoint;
                if (numPoint != 0xFFFF) {
                    F5_PTR_GET(particle_pool, Particle)[numPoint].prev = pt->prev;
                }
            } else {
                emitter->particles = numPoint;
                if (numPoint != 0xFFFF) {
                    F5_PTR_GET(particle_pool, Particle)[numPoint].prev = 0xFFFF;
                }
            }
            pt->next = g_particleFreeHead;
            if (g_particleFreeHead != 0xFFFF) {
                F5_PTR_GET(particle_pool, Particle)[g_particleFreeHead].prev = idx;
            }
            pt->prev = 0xFFFF;
            g_particleFreeHead = idx;
            continue;
        }

        gx = dGravity[0];
        gy = dGravity[1];
        gz = dGravity[2];
        if (forces != NULL) {
            for (j = 0; F5_PTR_GET(forces[j], ParticleForce) != NULL; j++) {
                ParticleForce *f = F5_PTR_GET(forces[j], ParticleForce);
                if (f->isPoint != 0) {
                    f32 diff;
                    f32 xx;
                    f32 yy;
                    f32 distSq;

                    diff = (pt->pos.x + emitter->pos.x) - f->pos.x;
                    xx = diff * diff;
                    diff = (pt->pos.y + emitter->pos.y) - f->pos.y;
                    yy = diff * diff;
                    diff = (pt->pos.z + emitter->pos.z) - f->pos.z;
                    distSq = xx + yy + diff * diff;
                    if (distSq < f->radiusSq) {
                        f32 dist = sqrtf(distSq);
                        distSq = (1.0f - distSq / f->radiusSq) * dt;
                        diff = (f->strength * distSq) / dist;
                        if (diff != 0.0f) {
                            gx += ((f->pos.x - pt->pos.x) - emitter->pos.x) * diff;
                            gy += ((f->pos.y - pt->pos.y) - emitter->pos.y) * diff;
                            gz += ((f->pos.z - pt->pos.z) - emitter->pos.z) * diff;
                        }
                        gx += f->accel.x * distSq;
                        gy += f->accel.y * distSq;
                        gz += f->accel.z * distSq;
                    }
                }
            }
        }

        pt->vel.x += gx;
        gx = pt->vel.x * dt;
        pt->vel.y += gy;
        gy = pt->vel.y * dt;
        pt->vel.z += gz;
        gz = pt->vel.z * dt;
        if (drag != 0.0f) {
            gx -= gx * drag;
            gy -= gy * drag;
            gz -= gz * drag;
        }
        pt->pos.x += gx + posOffset->x;
        pt->pos.y += gy + posOffset->y;
        pt->pos.z += gz + posOffset->z;

        if (pt->flags & 0x40) {
            if (Ref_GetId(pt->framePos) != 0xFFFF) {
                F5_PTR_SET(msg.em, ParticleEmitterUpdate, emitter);
                F5_PTR_SET(msg.pt, Particle, pt);
                msg.dt = dt;
                F5_PTR_SET(msg.drawCtx, void, drawCtx);
                actor_send_msg(pt->frameCount, 4, &msg);
            }
            continue;
        }

        pt->spr.pos[0] = (s16)(s32)(pt->pos.x * 256.0f * 4.0f);
        pt->spr.pos[1] = (s16)(s32)(pt->pos.y * 256.0f * 4.0f);
        pt->spr.pos[2] = (s16)(s32)(pt->pos.z * 256.0f * 4.0f);

        j = pt->framePos & 0xFF00;
        pt->framePos = (u16)((f32)pt->framePos + (f32)pt->u.s.frameSpeed * dt);
        if ((pt->framePos & 0xFF00) != j) {
            if (pt->framePos >= pt->frameCount) {
                if (pt->flags & 0x10) {
                    pt->framePos = pt->frameCount - 0x100;
                    pt->u.s.frameSpeed = 0;
                } else {
                    pt->framePos -= pt->frameCount;
                }
            }
            pt->spr.material = F5_PTR_GET(pt->frames, u16)[pt->framePos >> 8];
        }

        j = pt->colorPos & 0xFF00;
        pt->colorPos = (u16)((f32)pt->colorPos + (f32)pt->colorSpeed * dt);
        if ((pt->colorPos & 0xFF00) != j) {
            pt->spr.rgba = F5_PTR_GET(pt->colors, Color4)[pt->colorPos >> 8];
        }

        pt->spr.width += ((f32)pt->sizeSpeed * 0.00390625f) * dt;
        if (pt->spr.width < 0.0001f) {
            pt->spr.width = 0.0001f;
        }
        pt->spr.height = pt->spr.width;

        if (outPrims != NULL) {
            HalSprite *head = F5_PTR_GET(*outPrims, HalSprite);
            F5_PTR_SET(pt->spr.next, HalSprite, head);
            if (head != NULL) {
                F5_PTR_SET(head->prev, HalSprite, &pt->spr);
            }
            F5_PTR_SET(pt->spr.prev, HalSprite, NULL);
            F5_PTR_SET(*outPrims, HalSprite, &pt->spr);
        }
    }
}

static __inline__ void init_emitter_defaults(ParticleEmitterParams *em, ParticleOriginFrame *origin) {
    s32 spritesAddr;
    float fval;
    em->pos = origin->pos;
    em->dir = origin->fwd;
    hal_VecCross(&em->side, &origin->fwd, &origin->up);
    spritesAddr = (s32)F5_PTR_ADDR(F5_PTR_GET(g_ParticleSprites, void));
    em->vel.z = 0.0f;
    em->vel.y = 0.0f;
    em->vel.x = 0.0f;
    em->speedVar = 0.0f;
    em->spawnRadius = 0.0f;
    em->spreadSide = 0;
    em->spreadDir = 0;
    em->rateVar = 0.0f;
    em->rateDecay = 0.0f;
    fval = 0.0f;
    em->lifeVar = fval;
    em->drag = 0.0f;
    { unsigned int p_tag = F5_PTR_ADDR(origin) ^ 3U; if ((p_tag << 1) & 1U) { origin = F5_PTR(ParticleOriginFrame, p_tag + 4U); origin = F5_PTR(ParticleOriginFrame, F5_PTR_ADDR(origin) ^ p_tag); } }
    em->colors = 0;
    em->numFrames = 0;
    em->sizeStart = 0xC;
    em->numColors = 0;
    em->sizeEnd = 0;
    em->maxParticles = 0;
    em->flags = 1;
    em->meshFlags = 0;
    em->rate = 10.0f;
    em->life = 2.0f;
    em->alphaScale = 1.0f;
    em->alphaDecay = 0.7f;
    em->frames = spritesAddr;
    em->radius = 5.0f;
}

void particle_emitter_spawn_test(u16 objId) {
    ParticleEmitterParams emitterCfg;
    ParticleEmitterAttach *inst;
    ParticleOriginFrame *src = Obj_GetFrame(objId);

    if (src != NULL) {
        u16 target;
        s32 id;
        s32 inv;
        unsigned int ival;
        float fval;
        init_emitter_defaults(&emitterCfg, src);
        emitterCfg.frames = (s32)F5_PTR_ADDR(F5_PTR_GET(g_ParticleSprites, void));
        ival = 0x100;
        emitterCfg.numFrames = 6;
        emitterCfg.colors = (s32)F5_PTR_ADDR(F5_PTR_GET(particle_colors, u8));
        emitterCfg.numColors = 0x10;
        emitterCfg.sizeStart = 0x19;
        emitterCfg.sizeEnd = ival;
        emitterCfg.alphaScale = 1.0f;
        fval = -1.0f;
        emitterCfg.vel.y = fval;
        emitterCfg.spreadDir = 0x168;
        emitterCfg.flags |= 2;
        id = actor_create(&actor_particle_emitter_handler, &emitterCfg, 4, 0xF);
        g_particleTestForce.isPoint = 1;
        g_particleTestForce.posY = 0;
        g_particleTestForce.accelX = 0;
        g_particleTestForce.accelY = 0;
        g_particleTestForce.accelZ = 0;
        g_particleTestForce.strength = 1.0f;
        inst = NULL;
        g_particleTestForce.posX = 113.0f;
        g_particleTestForce.posZ = 115.0f;
        g_particleTestForce.radiusSq = 128.0f;
        inv = 0xFFFF;
        target = g_PlayerTargetObjId[0];
        if (id != inv && target != inv) {
            actor_send_msg(id, 0x1000, &inst);
            if (inst != NULL) {
                if (inst->attachLink == 0xFFFF) {
                    inst->attachLink = Obj_MakeRef(id, target);
                }
                inst->velInheritBits = 0;
            }
        }
    }
}

void particles_shutdown(void) {
    heap_free(F5_PTR_GET(particle_pool, Particle));
    heap_free(F5_PTR_GET(g_ParticleSprites, void));
    heap_free(F5_PTR_GET(particle_colors, u8));
}

void particle_emitter_cfg_init(ParticleEmitterInitParams *params, ParticleOriginFrame *origin, s32 unused) {
    s32 spritesAddr;

    if (origin != NULL) {
        params->pos = origin->pos;
        params->dir = origin->fwd;
        hal_VecCross(&params->side, &origin->fwd, &origin->up);
    } else {
        params->dir.x = 0.0f;
        params->dir.y = 0.0f;
        params->side.y = 0.0f;
        params->side.z = 0.0f;
        params->dir.z = 1.0f;
        params->side.x = 1.0f;
    }
    spritesAddr = (s32)F5_PTR_ADDR(F5_PTR_GET(g_ParticleSprites, void));
    params->sizeStart = 0xC;
    params->spreadSide = 0;
    params->spreadDir = 0;
    params->colors = 0;
    params->numFrames = 0;
    params->numColors = 0;
    params->sizeEnd = 0;
    params->maxParticles = 0;
    params->flags = 1;
    params->meshFlags = 0;
    params->vel.x = params->vel.y = params->vel.z = 0.0f;
    params->speedVar = 0.0f;
    params->spawnRadius = 0.0f;
    params->rate = 10.0f;
    params->rateVar = 0.0f;
    params->rateDecay = 0.0f;
    params->life = 2.0f;
    params->lifeVar = 0.0f;
    params->drag = 0.0f;
    params->alphaScale = 1.0f;
    params->alphaDecay = 0.7f;
    params->frames = spritesAddr;
    params->radius = 5.0f;
}

u16 particle_emitter_create(void *params) {
    return actor_create(&actor_particle_emitter_handler, params, 4, 0xF) & 0xFFFF;
}

void particle_emitter_destroy(u16 emitterId) {
    actor_destroy(emitterId);
}

void particle_emitter_add_force_field(u16 emitterId, void *force) {
    ParticleEmitterForces *emitter = NULL;
    s32 i;
    if (emitterId != 0xFFFF) {
        actor_send_msg(emitterId, 0x1000, &emitter);
        if (emitter != NULL) {
            for (i = 0; i < 2; i++) {
                if (F5_PTR_GET(emitter->forces[i], void) == NULL) {
                    F5_PTR_SET(emitter->forces[i], void, force);
                    F5_PTR_SET(emitter->forces[i + 1], void, NULL);
                    return;
                }
            }
        }
    }
}

void Particle_AttachEmitter(u16 emitterId, u16 targetId, Vec3f *offset, f32 velInherit) {
    ParticleEmitter *emitter = NULL;
    if (emitterId != 0xFFFF && targetId != 0xFFFF) {
        actor_send_msg(emitterId, 0x1000, &emitter);
        if (emitter != NULL) {
            if (emitter->attachLink == 0xFFFF) {
                emitter->attachLink = Obj_MakeRef(emitterId, targetId);
            }
            if (offset != NULL) {
                emitter->attachOffset = *offset;
            }
            emitter->velInherit = velInherit;
        }
    }
}

void particle_emitter_set_pos(u16 emitterId, Vec3f *pos) {
    ParticleEmitter *emitter = NULL;
    if (emitterId != 0xFFFF) {
        actor_send_msg(emitterId, 0x1000, &emitter);
        if (emitter != NULL) {
            emitter->pos = *pos;
        }
    }
}

s32 particle_emitter_get_state(u16 emitterId) {
    s32 state = 0;
    if (emitterId != 0xFFFF) {
        actor_send_msg(emitterId, 0x1000, &state);
        if (state != 0) {
            return state;
        }
    }
    return 0;
}
