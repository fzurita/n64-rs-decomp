/* Merged Pure-C TU: main/engine/game/particles (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct { u16 prev; u16 next; u8 pad[0x68]; } Part_800376e0;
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
typedef union {
    f32 f;
    u32 bits;
} FloatBits;
typedef struct {
    void *next;
    void *prev;
    void *source;
    u32 flags;
    FloatBits fogDist;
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
    FloatBits spawnAccum;
    FloatBits dtAccum;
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
    HalSprite *next;
    HalSprite *prev;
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
    u16 *frames;
    Color4 *colors;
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
    void *childHandler;
    u16 *frames;
    Color4 *colors;
    u8 numFrames;
    u8 numColors;
    u16 fixedFrameSpeed;
    u16 sizeStart;
    u16 sizeEnd;
    u8 pad74[8];
    u16 flags;
} ParticleEmitter_u2;
typedef struct {
    ParticleEmitter_u2 *em;
    Particle *pt;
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
typedef struct HalSprite_u3 HalSprite_u3;
struct HalSprite_u3 {
    HalSprite_u3 *next;
    HalSprite_u3 *prev;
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
    HalSprite_u3 spr;
    u16 *frames;
    Color4 *colors;
} Particle_u3;
typedef struct {
    u8 pad0[4];
    Vec3f pos;
    u8 pad10[0x44];
    f32 drag;
    u8 pad58[0xD8];
    u16 particles;
    u16 pad132;
    ParticleForce *forces[1];
} ParticleEmitter_u3;
typedef struct {
    ParticleEmitter_u3 *em;
    Particle_u3 *pt;
    f32 dt;
    void *drawCtx;
} ChildDrawMsg;
typedef struct {
    f32 x, y, z;
} Vec3f_u4;
typedef struct {
    Vec3f_u4 unk0;
    Vec3f_u4 unkC;
    Vec3f_u4 unk18;
} InitArg;
typedef struct {
    f32 unk0;
    Vec3f_u4 unk4;
    Vec3f_u4 unk10;
    f32 unk1C;
    Vec3f_u4 unk20;
    Vec3f_u4 unk2C;
    f32 unk38;
    s16 unk3C;
    s16 unk3E;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s8 unk6C;
    s8 unk6D;
    s16 pad6E;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 pad76;
    s32 unk78;
    u16 unk7C;
    u16 pad7E;
} CamObj;
typedef struct {
    f32 unk0;
    s32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    f32 unk18;
    f32 unk1C;
    s8 unk20;
} GlobalCamCfg;
typedef struct {
    u8 pad0[0x140];
    u16 unk140;
    u8 pad142[0x1A];
    s32 unk15C;
} CamInst;
typedef struct {
    f32 x, y, z;
} Vec3f_u6;
typedef struct {
    Vec3f_u6 unk0;
    Vec3f_u6 unkC;
    Vec3f_u6 unk18;
} InitArg_u6;
typedef struct {
    f32 unk0;
    Vec3f_u6 unk4;
    Vec3f_u6 unk10;
    f32 unk1C;
    Vec3f_u6 unk20;
    Vec3f_u6 unk2C;
    f32 unk38;
    s16 unk3C;
    s16 unk3E;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s8 unk6C;
    s8 unk6D;
    s16 pad6E;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 pad76;
    s32 unk78;
    s16 unk7C;
} CamObj_u6;
typedef struct { u8 pad[0x134]; s32 unk134[2]; } E_800390d8;
typedef struct { f32 x, y, z; } Vec3_8003915c;
typedef struct { f32 x, y, z; } Vec3_8003921c;

extern u8 k_str_part_spr[];
extern u8 k_str_part_pal[];
extern u16 g_particleFreeHead;
extern u16 g_ObjListMisc;
extern s32 next_free_obj;
extern GlobalCamCfg g_particleTestForce;
extern u16 g_PlayerTargetObjId[1];

extern void *tex_load_pack(void *, s32, s32, s32, s32);
extern u8 *asset_load_file(void *);
extern s16 Rand_Next(void);
extern void node_pending_pair_clear(HalObject *);
extern void c_memcpy(void *, void *, s32);
extern void hal_MtxTransformPoint(Mtx3x4 *, Vec3f *, Vec3f *);
extern u8 frustum_sphere_test(HalView *, void *, Vec3f *, f32, void *);
extern void cast_walk_rec_init_triple(Mtx3x4 *, f32, f32, f32);
extern void hal_MtxSetScale(Mtx3x4 *, f32, f32, f32);
extern void actor_list_add(u16, GameObj *);
extern void List_Free(u16);
extern u16 Ref_GetId(u16);
extern void pose_to_mtx34_scaled(Mtx3x4 *, ShadowFrame *, f32);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern void quat_from_cardinal_axis_angle(Quat *, s32, f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern s32 heap_free();
u16 particle_spawn(ParticleEmitter_u2 *arg0, Vec3f *arg1, u16 *arg2, Vec3f *arg3);
void particle_list_update(ParticleEmitter_u3 *arg0, f32 arg1, Vec3f *arg2, HalSprite_u3 **arg3, void *arg4);

void particles_init(void) {
    extern Part_800376e0 *heap_alloc(u32, s32);
    extern Part_800376e0 *particle_pool;
    extern u8 *particle_colors;
    extern void *g_ParticleSprites;

    s32 i;
    particle_pool = heap_alloc(0x3600, 0);
    for (i = 0; i < 128; i++) {
        particle_pool[i].prev = (i != 0) ? (i - 1) : 0xFFFF;
        particle_pool[i].next = (i != 127) ? (i + 1) : 0xFFFF;
    }
    g_particleFreeHead = 0;
    g_ParticleSprites = tex_load_pack(k_str_part_spr, 0, 0, 0, 0);
    particle_colors = asset_load_file(k_str_part_pal);
    for (i = 0; i < 128; i++) {
        particle_colors[i * 4 + 3] = particle_colors[i * 4 + 0x200];
    }
}

s32 actor_particle_emitter_handler(GameObj *arg0, u16 arg1, void *arg2) {
    extern void *heap_alloc(s32, s32);
    extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
    extern void actor_destroy(u16);
    extern ShadowFrame *Obj_GetFrame(u16);

    ParticleEmitter *vars = arg0->data;
    Vec3f delta;
    Vec3f off;
    Mtx3x4 m;
    f32 n;

    switch (arg1) {
        case 1:
            vars = heap_alloc(sizeof(ParticleEmitter), 0);
            arg0->data = vars;
            c_memcpy(vars, arg2, 0x80);
            vars->particles = 0xFFFF;
            vars->attachLink = 0xFFFF;
            vars->spawnAccum.bits = 0;
            vars->dtAccum.bits = 0;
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
            vars->obj.fogDist.bits = 0;
            vars->obj.lights = NULL;
            vars->obj.numVerts = 0;
            vars->obj.prims = NULL;
            vars->attachOffset.x = vars->attachOffset.y = vars->attachOffset.z = 0.0f;
            vars->vel.x = vars->vel.y = vars->vel.z = 0.0f;
            vars->obj.flags = vars->meshFlags | 0x40000000;
            node_pending_pair_clear(&vars->obj);
            actor_list_add(g_ObjListMisc, arg0);
            break;
        case 2:
            List_Free(vars->attachLink);
            if (vars->particles != 0xFFFF) {
                delta.x = delta.y = delta.z = 0.0f;
                particle_list_update(vars, 10000.0f, &delta, NULL, NULL);
            }
            break;
        case 3:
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
        case 4:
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

            vars->obj.prims = NULL;
            particle_list_update(vars, vars->dtAccum.f, &delta, &vars->obj.prims, draw);
            vars->dtAccum.f = 0.0f;
            if (vars->obj.prims != NULL) {
                hal_MtxSetScale(&vars->node.local, 0.25f, 0.25f, 0.25f);
                cast_walk_rec_init_triple(&vars->node.local, vars->pos.x, vars->pos.y, vars->pos.z);
                if (frustum_sphere_test(draw->view, NULL, &vars->pos, vars->radius, NULL)) {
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

u16 particle_spawn(ParticleEmitter_u2 *arg0, Vec3f *arg1, u16 *arg2, Vec3f *arg3) {
    extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
    extern u16 actor_create(void *, ChildCreateMsg *, s32, s32);
    extern u16 Obj_MakeRef(u16, u16);
    extern Particle *particle_pool;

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

    pt = &particle_pool[idx];
    g_particleFreeHead = pt->next;
    if (g_particleFreeHead != 0xFFFF) {
        particle_pool[g_particleFreeHead].prev = 0xFFFF;
    }
    if (arg2 != NULL) {
        pt->next = *arg2;
        if (pt->next != 0xFFFF) {
            particle_pool[pt->next].prev = idx;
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
        msg.em = arg0;
        msg.pt = pt;
        msg.zero0 = 0;
        msg.zero1 = 0;
        pt->frameCount = actor_create(arg0->childHandler, &msg, (arg0->flags & 0x80) ? 2 : 1, 0xF);
        pt->framePos = Obj_MakeRef(0xFFFF, pt->frameCount);
        return idx;
    }

    pt->spr.flags = 0;
    if (arg0->flags & 8) {
        pt->spr.flags |= Rand_Next() & 0x1C00;
    }

    pt->frames = arg0->frames;
    if (arg0->numFrames >= 2) {
        pt->frameCount = arg0->numFrames << 8;
        pt->u.s.frameSpeed = (arg0->flags & 0x30) ? (u16)(f32)arg0->fixedFrameSpeed : (u16)((f32)pt->frameCount / pt->life);
    } else {
        pt->frameCount = 0x100;
        pt->u.s.frameSpeed = 0;
    }
    pt->framePos = 0;
    pt->spr.material = pt->frames[0];

    pt->colors = arg0->colors;
    if (arg0->numColors != 0) {
        pt->u.s.colorCount = arg0->numColors << 8;
        pt->colorSpeed = (u16)((f32)pt->u.s.colorCount / pt->life);
        pt->spr.flags |= 0x200;
        pt->spr.rgba = pt->colors[0];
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

void particle_list_update(ParticleEmitter_u3 *arg0, f32 arg1, Vec3f *arg2, HalSprite_u3 **arg3, void *arg4) {
    extern void actor_send_msg(u16, s32, ChildDrawMsg *);
    extern void actor_destroy(u16);
    extern Particle_u3 *particle_pool;

    f32 dGravity[3];
    ChildDrawMsg msg;
    f32 drag = arg0->drag;
    ParticleForce **forces = arg0->forces;
    f32 gx;
    f32 gy;
    f32 gz;
    u16 numPoint = 0;
    u16 idx = 0;
    u16 j;

    gx = gy = gz = 0.0f;

    for (idx = 0; forces[idx] != NULL; idx++) {
        if (forces[idx]->isPoint == 0) {
            gx += forces[idx]->accel.x;
            gy += forces[idx]->accel.y;
            gz += forces[idx]->accel.z;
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
        Particle_u3 *pt = &particle_pool[idx];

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
                particle_pool[pt->prev].next = numPoint;
                if (numPoint != 0xFFFF) {
                    particle_pool[numPoint].prev = pt->prev;
                }
            } else {
                arg0->particles = numPoint;
                if (numPoint != 0xFFFF) {
                    particle_pool[numPoint].prev = 0xFFFF;
                }
            }
            pt->next = g_particleFreeHead;
            if (g_particleFreeHead != 0xFFFF) {
                particle_pool[g_particleFreeHead].prev = idx;
            }
            pt->prev = 0xFFFF;
            g_particleFreeHead = idx;
            continue;
        }

        gx = dGravity[0];
        gy = dGravity[1];
        gz = dGravity[2];
        if (forces != NULL) {
            for (j = 0; forces[j] != NULL; j++) {
                ParticleForce *f = forces[j];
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
                msg.em = arg0;
                msg.pt = pt;
                msg.dt = arg1;
                msg.drawCtx = arg4;
                actor_send_msg(pt->frameCount, 4, &msg);
            }
            continue;
        }

        pt->spr.pos[0] = (s16)(s32)(pt->pos.x * 256.0f * 4.0f);
        pt->spr.pos[1] = (s16)(s32)(pt->pos.y * 256.0f * 4.0f);
        pt->spr.pos[2] = (s16)(s32)(pt->pos.z * 256.0f * 4.0f);

        j = pt->framePos & 0xFF00;
        pt->framePos = (u16)((f32)pt->framePos + (f32)pt->frameSpeed * arg1);
        if ((pt->framePos & 0xFF00) != j) {
            if (pt->framePos >= pt->frameCount) {
                if (pt->flags & 0x10) {
                    pt->framePos = pt->frameCount - 0x100;
                    pt->frameSpeed = 0;
                } else {
                    pt->framePos -= pt->frameCount;
                }
            }
            pt->spr.material = pt->frames[pt->framePos >> 8];
        }

        j = pt->colorPos & 0xFF00;
        pt->colorPos = (u16)((f32)pt->colorPos + (f32)pt->colorSpeed * arg1);
        if ((pt->colorPos & 0xFF00) != j) {
            pt->spr.rgba = pt->colors[pt->colorPos >> 8];
        }

        pt->spr.width += ((f32)pt->sizeSpeed * 0.00390625f) * arg1;
        if (pt->spr.width < 0.0001f) {
            pt->spr.width = 0.0001f;
        }
        pt->spr.height = pt->spr.width;

        if (arg3 != NULL) {
            HalSprite_u3 *head = *arg3;
            pt->spr.next = head;
            if (head != NULL) {
                head->prev = &pt->spr;
            }
            pt->spr.prev = NULL;
            *arg3 = &pt->spr;
        }
    }
}

static __inline__ void init_cam_defaults(CamObj *cam, InitArg *arg1) {
    extern void hal_VecCross(Vec3f_u4 *, Vec3f_u4 *, Vec3f_u4 *);
    extern s32 g_ParticleSprites;

    s32 tmp;
    float fval;
    cam->unk4 = arg1->unk0;
    cam->unk20 = arg1->unkC;
    hal_VecCross(&cam->unk2C, &arg1->unkC, &arg1->unk18);
    tmp = g_ParticleSprites;
    cam->unk10.z = 0.0f;
    cam->unk10.y = 0.0f;
    cam->unk10.x = 0.0f;
    cam->unk1C = 0.0f;
    cam->unk38 = 0.0f;
    cam->unk3E = 0;
    cam->unk3C = 0;
    cam->unk44 = 0.0f;
    cam->unk48 = 0.0f;
    fval = 0.0f;
    cam->unk50 = fval;
    cam->unk54 = 0.0f;
    { unsigned int p_tag = ((unsigned int)arg1) ^ 3U; if ((p_tag << 1) & 1U) { arg1 = (InitArg *)(p_tag + 4U); arg1 = (InitArg *)((unsigned int)arg1 ^ p_tag); } }
    cam->unk68 = 0;
    cam->unk6C = 0;
    cam->unk70 = 0xC;
    cam->unk6D = 0;
    cam->unk72 = 0;
    cam->unk74 = 0;
    cam->unk7C = 1;
    cam->unk78 = 0;
    cam->unk40 = 10.0f;
    cam->unk4C = 2.0f;
    cam->unk58 = 1.0f;
    cam->unk5C = 0.7f;
    cam->unk64 = tmp;
    cam->unk0 = 5.0f;
}

void particle_emitter_spawn_test(u16 arg0) {
    extern s32 actor_send_msg(s32, s32, CamInst **);
    extern u16 actor_create(void *, CamObj *, s32, s32);
    extern InitArg *Obj_GetFrame(u16);
    extern u16 Obj_MakeRef(s32, u16);
    extern s32 particle_colors;
    extern s32 g_ParticleSprites;

    CamObj sp;
    CamInst *inst;
    InitArg *src = Obj_GetFrame(arg0);

    if (src != NULL) {
        u16 target;
        s32 id;
        s32 inv;
        unsigned int ival;
        float fval;
        init_cam_defaults(&sp, src);
        sp.unk64 = g_ParticleSprites;
        ival = 0x100;
        sp.unk6C = 6;
        sp.unk68 = particle_colors;
        sp.unk6D = 0x10;
        sp.unk70 = 0x19;
        sp.unk72 = ival;
        sp.unk58 = 1.0f;
        fval = -1.0f;
        sp.unk10.y = fval;
        sp.unk3C = 0x168;
        sp.unk7C |= 2;
        id = actor_create(&actor_particle_emitter_handler, &sp, 4, 0xF);
        g_particleTestForce.unk20 = 1;
        g_particleTestForce.unk4 = 0;
        g_particleTestForce.unkC = 0;
        g_particleTestForce.unk10 = 0;
        g_particleTestForce.unk14 = 0;
        g_particleTestForce.unk1C = 1.0f;
        inst = NULL;
        g_particleTestForce.unk0 = 113.0f;
        g_particleTestForce.unk8 = 115.0f;
        g_particleTestForce.unk18 = 128.0f;
        inv = 0xFFFF;
        target = g_PlayerTargetObjId[0];
        if (id != inv && target != inv) {
            actor_send_msg(id, 0x1000, &inst);
            if (inst != NULL) {
                if (inst->unk140 == 0xFFFF) {
                    inst->unk140 = Obj_MakeRef(id, target);
                }
                inst->unk15C = 0;
            }
        }
    }
}

void particles_shutdown(void) {
    extern s32 particle_pool;
    extern s32 particle_colors;
    extern s32 g_ParticleSprites;

    heap_free(particle_pool);
    heap_free(g_ParticleSprites);
    heap_free(particle_colors);
}

void particle_emitter_cfg_init(CamObj_u6 *arg0, InitArg_u6 *arg1) {
    extern void hal_VecCross(Vec3f_u6 *, Vec3f_u6 *, Vec3f_u6 *);
    extern s32 g_ParticleSprites;

    s32 tmp;

    if (arg1 != NULL) {
        arg0->unk4 = arg1->unk0;
        arg0->unk20 = arg1->unkC;
        hal_VecCross(&arg0->unk2C, &arg1->unkC, &arg1->unk18);
    } else {
        arg0->unk20.x = 0.0f;
        arg0->unk20.y = 0.0f;
        arg0->unk2C.y = 0.0f;
        arg0->unk2C.z = 0.0f;
        arg0->unk20.z = 1.0f;
        arg0->unk2C.x = 1.0f;
    }
    tmp = g_ParticleSprites;
    arg0->unk70 = 0xC;
    arg0->unk3E = 0;
    arg0->unk3C = 0;
    arg0->unk68 = 0;
    arg0->unk6C = 0;
    arg0->unk6D = 0;
    arg0->unk72 = 0;
    arg0->unk74 = 0;
    arg0->unk7C = 1;
    arg0->unk78 = 0;
    arg0->unk10.x = arg0->unk10.y = arg0->unk10.z = 0.0f;
    arg0->unk1C = 0.0f;
    arg0->unk38 = 0.0f;
    arg0->unk40 = 10.0f;
    arg0->unk44 = 0.0f;
    arg0->unk48 = 0.0f;
    arg0->unk4C = 2.0f;
    arg0->unk50 = 0.0f;
    arg0->unk54 = 0.0f;
    arg0->unk58 = 1.0f;
    arg0->unk5C = 0.7f;
    arg0->unk64 = tmp;
    arg0->unk0 = 5.0f;
}

s32 particle_emitter_create(s32 arg0) {
    extern s32 actor_create();

    return actor_create(&actor_particle_emitter_handler, arg0, 4, 0xF) & 0xFFFF;
}

void particle_emitter_destroy(u16 arg0) {
    extern s32 actor_destroy();

    actor_destroy(arg0);
}

void particle_emitter_add_force_field(u16 arg0, s32 arg1) {
    extern s32 actor_send_msg(u16, s32, E_800390d8 **);

    E_800390d8 *sp10 = NULL;
    s32 i;
    if (arg0 != 0xFFFF) {
        actor_send_msg(arg0, 0x1000, &sp10);
        if (sp10 != NULL) {
            for (i = 0; i < 2; i++) {
                if (sp10->unk134[i] == 0) {
                    sp10->unk134[i] = arg1;
                    sp10->unk134[i + 1] = 0;
                    return;
                }
            }
        }
    }
}

void Particle_AttachEmitter(u16 arg0, u16 arg1, Vec3_8003915c *arg2, f32 arg3) {
    extern s32 actor_send_msg(u16, s32, void **);
    extern u16 Obj_MakeRef(u16, u16);

    void *sp10 = NULL;
    if (arg0 != 0xFFFF && arg1 != 0xFFFF) {
        actor_send_msg(arg0, 0x1000, &sp10);
        if (sp10 != NULL) {
            if (*(u16 *)((s8 *)sp10 + 0x140) == 0xFFFF) {
                *(u16 *)((s8 *)sp10 + 0x140) = Obj_MakeRef(arg0, arg1);
            }
            if (arg2 != NULL) {
                *(Vec3_8003915c *)((s8 *)sp10 + 0x144) = *arg2;
            }
            *(f32 *)((s8 *)sp10 + 0x15C) = arg3;
        }
    }
}

void particle_emitter_set_pos(u16 arg0, Vec3_8003921c *arg1) {
    extern s32 actor_send_msg(u16, s32, void **);

    void *sp10 = NULL;
    if (arg0 != 0xFFFF) {
        actor_send_msg(arg0, 0x1000, &sp10);
        if (sp10 != NULL) {
            *(Vec3_8003921c *)((s8 *)sp10 + 4) = *arg1;
        }
    }
}

s32 particle_emitter_get_state(u16 arg0) {
    extern s32 actor_send_msg(u16, s32, s32 *);

    s32 sp10 = 0;
    if (arg0 != 0xFFFF) {
        actor_send_msg(arg0, 0x1000, &sp10);
        if (sp10 != 0) {
            return sp10;
        }
    }
    return 0;
}
