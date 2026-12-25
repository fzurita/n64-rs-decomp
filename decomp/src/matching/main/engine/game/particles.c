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
u16 particle_spawn(ParticleEmitterSpawn *arg0, Vec3f *arg1, u16 *arg2, Vec3f *arg3);
void particle_list_update(ParticleEmitterUpdate *arg0, f32 arg1, Vec3f *arg2, F5_PTR_CELL(HalSprite) *arg3, void *arg4);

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

s32 actor_particle_emitter_handler(GameObj *arg0, u16 arg1, void *arg2) {
    ParticleEmitter *vars = F5_PTR_GET(arg0->data, ParticleEmitter);
    Vec3f delta;
    Vec3f off;
    Mtx3x4 m;
    f32 n;

    switch (arg1) {
        case MSG_CREATE:
            vars = heap_alloc(sizeof(ParticleEmitter), 0);
            F5_PTR_SET(arg0->data, ParticleEmitter, vars);
            c_memcpy(vars, arg2, 0x80);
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
            actor_list_add(g_ObjListMisc, arg0);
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
                    actor_destroy(arg0->id);
                }
            } else {
                vars->spawnAccum.f += (*(f32 *)arg2) * (vars->rate + (vars->rateVar * (f32)(s16)(Rand_Next() % 100)) / 100.0f);
            }
            vars->dtAccum.f += *(f32 *)arg2;
            break;
        case MSG_DRAW:
        {
            DrawMsgArgs *draw;
            delta.x = delta.y = delta.z = 0.0f;
            draw = (DrawMsgArgs *)arg2;
            if ((((u32)vars << 1) & 1U) != 0U) {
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
            F5_PTR_STORE(arg2, ParticleEmitter, vars);
            break;
    }
    return 1;
}

u16 particle_spawn(ParticleEmitterSpawn *arg0, Vec3f *arg1, u16 *arg2, Vec3f *arg3) {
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
    if ((arg0->flags & 0x40) && next_free_obj < 4) {
        return 0xFFFF;
    }

    pt = &F5_PTR_GET(particle_pool, Particle)[idx];
    g_particleFreeHead = pt->next;
    if (g_particleFreeHead != 0xFFFF) {
        F5_PTR_GET(particle_pool, Particle)[g_particleFreeHead].prev = 0xFFFF;
    }
    if (arg2 != NULL) {
        pt->next = *arg2;
        if (pt->next != 0xFFFF) {
            F5_PTR_GET(particle_pool, Particle)[pt->next].prev = idx;
        }
        pt->prev = 0xFFFF;
        *arg2 = idx;
    }

    pt->flags = arg0->flags;

    if (arg0->spawnRadius != 0.0f) {
        f32 r;
        hal_VecCross(&v, &arg0->dir, &arg0->side);
        drive_trig_pair_step(&qDir, &v, (f32)(s16)(Rand_Next() % 360));
        quat_rotate_vector(&qDir, &arg0->dir, &v);
        r = (arg0->spawnRadius * (f32)(s16)(Rand_Next() % 100)) / 100.0f;
        pt->pos.x = r * v.x + arg3->x;
        pt->pos.y = r * v.y + arg3->y;
        pt->pos.z = r * v.z + arg3->z;
    } else {
        pt->pos = *arg3;
    }

    if (arg0->spreadDir != 0) {
        s16 m = (u16)Rand_Next() % arg0->spreadDir;
        quat_from_unit_axis_angle(&qDir, &arg0->dir, (f32)(m - arg0->spreadDir / 2));
    } else {
        quat_from_cardinal_axis_angle(&qDir, 0, 0.0f);
    }

    if (arg0->spreadSide != 0) {
        s16 m = (u16)Rand_Next() % arg0->spreadSide;
        quat_from_unit_axis_angle(&qSide, &arg0->side, (f32)(m - arg0->spreadSide / 2));
    } else {
        quat_from_cardinal_axis_angle(&qSide, 0, 0.0f);
    }

    hal_QuatMul(&qDir, &qSide, &qSpread);

    if (arg0->speedVar != 0.0f) {
        f32 scale = ((arg0->speedVar * (f32)(s16)(Rand_Next() % 100)) / 100.0f + 1.0f) - (arg0->speedVar * 0.5f);
        quat_rotate_vector(&qSpread, &arg0->vel, &v);
        pt->vel.x = v.x * scale;
        pt->vel.y = v.y * scale;
        pt->vel.z = v.z * scale;
    } else {
        quat_rotate_vector(&qSpread, &arg0->vel, &pt->vel);
    }

    if (arg1 != NULL) {
        pt->vel.x += arg1->x;
    }
    pt->vel.y += arg1->y;
    pt->vel.z += arg1->z;

    pt->life = arg0->life + (arg0->lifeVar * (f32)(s16)(Rand_Next() % 100)) / 100.0f;

    if (arg0->flags & 0x40) {
        pt->u.lifeCopy = pt->life;
        F5_PTR_SET(msg.em, ParticleEmitterSpawn, arg0);
        F5_PTR_SET(msg.pt, Particle, pt);
        msg.zero0 = 0;
        msg.zero1 = 0;
        pt->frameCount = actor_create(F5_PTR_GET(arg0->childHandler, void), &msg, (arg0->flags & 0x80) ? 2 : 1, 0xF);
        pt->framePos = Obj_MakeRef(0xFFFF, pt->frameCount);
        return idx;
    }

    pt->spr.flags = 0;
    if (arg0->flags & 8) {
        pt->spr.flags |= Rand_Next() & 0x1C00;
    }

    F5_PTR_SET(pt->frames, u16, F5_PTR_GET(arg0->frames, u16));
    if (arg0->numFrames >= 2) {
        pt->frameCount = arg0->numFrames << 8;
        pt->u.s.frameSpeed = (arg0->flags & 0x30) ? (u16)(f32)arg0->fixedFrameSpeed : (u16)((f32)pt->frameCount / pt->life);
    } else {
        pt->frameCount = 0x100;
        pt->u.s.frameSpeed = 0;
    }
    pt->framePos = 0;
    pt->spr.material = F5_PTR_GET(pt->frames, u16)[0];

    F5_PTR_SET(pt->colors, Color4, F5_PTR_GET(arg0->colors, Color4));
    if (arg0->numColors != 0) {
        pt->u.s.colorCount = arg0->numColors << 8;
        pt->colorSpeed = (u16)((f32)pt->u.s.colorCount / pt->life);
        pt->spr.flags |= 0x200;
        pt->spr.rgba = F5_PTR_GET(pt->colors, Color4)[0];
        pt->colorPos = 0;
    } else {
        pt->u.s.colorCount = 0x100;
        pt->colorSpeed = 0;
        pt->colorPos = 0;
    }

    pt->spr.width = pt->spr.height = (f32)arg0->sizeStart * 0.00390625f;
    if (arg0->sizeEnd != 0 && arg0->sizeEnd != arg0->sizeStart) {
        pt->sizeSpeed = (s16)((f32)(arg0->sizeEnd - arg0->sizeStart) / pt->life);
    } else {
        pt->sizeSpeed = 0;
    }
    if (arg0->flags & 1) {
        pt->spr.flags |= 0x100;
    }
    return idx;
}

void particle_list_update(ParticleEmitterUpdate *arg0, f32 arg1, Vec3f *arg2, F5_PTR_CELL(HalSprite) *arg3, void *arg4) {
    f32 dGravity[3];
    ChildDrawMsg msg;
    f32 drag = arg0->drag;
    F5_PTR_CELL(ParticleForce) *forces = arg0->forces;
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
    dGravity[0] = gx * arg1;
    dGravity[1] = gy * arg1;
    dGravity[2] = gz * arg1;
    if (numPoint == 0) {
        forces = NULL;
    }

    for (idx = arg0->particles; idx != 0xFFFF; idx = numPoint) {
        Particle *pt = &F5_PTR_GET(particle_pool, Particle)[idx];

        numPoint = pt->next;
        pt->life -= arg1;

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
                arg0->particles = numPoint;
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
                    f32 tmp;
                    f32 xx;
                    f32 yy;
                    f32 distSq;

                    tmp = (pt->pos.x + arg0->pos.x) - f->pos.x;
                    xx = tmp * tmp;
                    tmp = (pt->pos.y + arg0->pos.y) - f->pos.y;
                    yy = tmp * tmp;
                    tmp = (pt->pos.z + arg0->pos.z) - f->pos.z;
                    distSq = xx + yy + tmp * tmp;
                    if (distSq < f->radiusSq) {
                        f32 dist = sqrtf(distSq);
                        distSq = (1.0f - distSq / f->radiusSq) * arg1;
                        tmp = (f->strength * distSq) / dist;
                        if (tmp != 0.0f) {
                            gx += ((f->pos.x - pt->pos.x) - arg0->pos.x) * tmp;
                            gy += ((f->pos.y - pt->pos.y) - arg0->pos.y) * tmp;
                            gz += ((f->pos.z - pt->pos.z) - arg0->pos.z) * tmp;
                        }
                        gx += f->accel.x * distSq;
                        gy += f->accel.y * distSq;
                        gz += f->accel.z * distSq;
                    }
                }
            }
        }

        pt->vel.x += gx;
        gx = pt->vel.x * arg1;
        pt->vel.y += gy;
        gy = pt->vel.y * arg1;
        pt->vel.z += gz;
        gz = pt->vel.z * arg1;
        if (drag != 0.0f) {
            gx -= gx * drag;
            gy -= gy * drag;
            gz -= gz * drag;
        }
        pt->pos.x += gx + arg2->x;
        pt->pos.y += gy + arg2->y;
        pt->pos.z += gz + arg2->z;

        if (pt->flags & 0x40) {
            if (Ref_GetId(pt->framePos) != 0xFFFF) {
                F5_PTR_SET(msg.em, ParticleEmitterUpdate, arg0);
                F5_PTR_SET(msg.pt, Particle, pt);
                msg.dt = arg1;
                F5_PTR_SET(msg.drawCtx, void, arg4);
                actor_send_msg(pt->frameCount, 4, &msg);
            }
            continue;
        }

        pt->spr.pos[0] = (s16)(s32)(pt->pos.x * 256.0f * 4.0f);
        pt->spr.pos[1] = (s16)(s32)(pt->pos.y * 256.0f * 4.0f);
        pt->spr.pos[2] = (s16)(s32)(pt->pos.z * 256.0f * 4.0f);

        j = pt->framePos & 0xFF00;
        pt->framePos = (u16)((f32)pt->framePos + (f32)pt->u.s.frameSpeed * arg1);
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
        pt->colorPos = (u16)((f32)pt->colorPos + (f32)pt->colorSpeed * arg1);
        if ((pt->colorPos & 0xFF00) != j) {
            pt->spr.rgba = F5_PTR_GET(pt->colors, Color4)[pt->colorPos >> 8];
        }

        pt->spr.width += ((f32)pt->sizeSpeed * 0.00390625f) * arg1;
        if (pt->spr.width < 0.0001f) {
            pt->spr.width = 0.0001f;
        }
        pt->spr.height = pt->spr.width;

        if (arg3 != NULL) {
            HalSprite *head = F5_PTR_GET(*arg3, HalSprite);
            F5_PTR_SET(pt->spr.next, HalSprite, head);
            if (head != NULL) {
                F5_PTR_SET(head->prev, HalSprite, &pt->spr);
            }
            F5_PTR_SET(pt->spr.prev, HalSprite, NULL);
            F5_PTR_SET(*arg3, HalSprite, &pt->spr);
        }
    }
}

static __inline__ void init_emitter_defaults(ParticleEmitterParams *em, ParticleOriginFrame *arg1) {
    s32 tmp;
    float fval;
    em->pos = arg1->pos;
    em->dir = arg1->fwd;
    hal_VecCross(&em->side, &arg1->fwd, &arg1->up);
    tmp = (s32)F5_PTR_ADDR(F5_PTR_GET(g_ParticleSprites, void));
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
    { unsigned int p_tag = F5_PTR_ADDR(arg1) ^ 3U; if ((p_tag << 1) & 1U) { arg1 = F5_PTR(ParticleOriginFrame, p_tag + 4U); arg1 = F5_PTR(ParticleOriginFrame, F5_PTR_ADDR(arg1) ^ p_tag); } }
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
    em->frames = tmp;
    em->radius = 5.0f;
}

void particle_emitter_spawn_test(u16 arg0) {
    ParticleEmitterParams sp;
    ParticleEmitterAttach *inst;
    ParticleOriginFrame *src = Obj_GetFrame(arg0);

    if (src != NULL) {
        u16 target;
        s32 id;
        s32 inv;
        unsigned int ival;
        float fval;
        init_emitter_defaults(&sp, src);
        sp.frames = (s32)F5_PTR_ADDR(F5_PTR_GET(g_ParticleSprites, void));
        ival = 0x100;
        sp.numFrames = 6;
        sp.colors = (s32)F5_PTR_ADDR(F5_PTR_GET(particle_colors, u8));
        sp.numColors = 0x10;
        sp.sizeStart = 0x19;
        sp.sizeEnd = ival;
        sp.alphaScale = 1.0f;
        fval = -1.0f;
        sp.vel.y = fval;
        sp.spreadDir = 0x168;
        sp.flags |= 2;
        id = actor_create(&actor_particle_emitter_handler, &sp, 4, 0xF);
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

void particle_emitter_cfg_init(ParticleEmitterInitParams *arg0, ParticleOriginFrame *arg1, s32 arg2) {
    s32 tmp;

    if (arg1 != NULL) {
        arg0->pos = arg1->pos;
        arg0->dir = arg1->fwd;
        hal_VecCross(&arg0->side, &arg1->fwd, &arg1->up);
    } else {
        arg0->dir.x = 0.0f;
        arg0->dir.y = 0.0f;
        arg0->side.y = 0.0f;
        arg0->side.z = 0.0f;
        arg0->dir.z = 1.0f;
        arg0->side.x = 1.0f;
    }
    tmp = (s32)F5_PTR_ADDR(F5_PTR_GET(g_ParticleSprites, void));
    arg0->sizeStart = 0xC;
    arg0->spreadSide = 0;
    arg0->spreadDir = 0;
    arg0->colors = 0;
    arg0->numFrames = 0;
    arg0->numColors = 0;
    arg0->sizeEnd = 0;
    arg0->maxParticles = 0;
    arg0->flags = 1;
    arg0->meshFlags = 0;
    arg0->vel.x = arg0->vel.y = arg0->vel.z = 0.0f;
    arg0->speedVar = 0.0f;
    arg0->spawnRadius = 0.0f;
    arg0->rate = 10.0f;
    arg0->rateVar = 0.0f;
    arg0->rateDecay = 0.0f;
    arg0->life = 2.0f;
    arg0->lifeVar = 0.0f;
    arg0->drag = 0.0f;
    arg0->alphaScale = 1.0f;
    arg0->alphaDecay = 0.7f;
    arg0->frames = tmp;
    arg0->radius = 5.0f;
}

u16 particle_emitter_create(void *arg0) {
    return actor_create(&actor_particle_emitter_handler, arg0, 4, 0xF) & 0xFFFF;
}

void particle_emitter_destroy(u16 arg0) {
    actor_destroy(arg0);
}

void particle_emitter_add_force_field(u16 arg0, void *arg1) {
    ParticleEmitterForces *sp10 = NULL;
    s32 i;
    if (arg0 != 0xFFFF) {
        actor_send_msg(arg0, 0x1000, &sp10);
        if (sp10 != NULL) {
            for (i = 0; i < 2; i++) {
                if (F5_PTR_GET(sp10->forces[i], void) == NULL) {
                    F5_PTR_SET(sp10->forces[i], void, arg1);
                    F5_PTR_SET(sp10->forces[i + 1], void, NULL);
                    return;
                }
            }
        }
    }
}

void Particle_AttachEmitter(u16 arg0, u16 arg1, Vec3f *arg2, f32 arg3) {
    void *sp10 = NULL;
    if (arg0 != 0xFFFF && arg1 != 0xFFFF) {
        actor_send_msg(arg0, 0x1000, &sp10);
        if (sp10 != NULL) {
            if (*(u16 *)((s8 *)sp10 + 0x140) == 0xFFFF) {
                *(u16 *)((s8 *)sp10 + 0x140) = Obj_MakeRef(arg0, arg1);
            }
            if (arg2 != NULL) {
                *(Vec3f *)((s8 *)sp10 + 0x144) = *arg2;
            }
            *(f32 *)((s8 *)sp10 + 0x15C) = arg3;
        }
    }
}

void particle_emitter_set_pos(u16 arg0, Vec3f *arg1) {
    void *sp10 = NULL;
    if (arg0 != 0xFFFF) {
        actor_send_msg(arg0, 0x1000, &sp10);
        if (sp10 != NULL) {
            *(Vec3f *)((s8 *)sp10 + 4) = *arg1;
        }
    }
}

s32 particle_emitter_get_state(u16 arg0) {
    s32 sp10 = 0;
    if (arg0 != 0xFFFF) {
        actor_send_msg(arg0, 0x1000, &sp10);
        if (sp10 != 0) {
            return sp10;
        }
    }
    return 0;
}
