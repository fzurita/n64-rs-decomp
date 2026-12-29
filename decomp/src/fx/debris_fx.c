/* Merged Pure-C TU: main/engine/game/debris_fx (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    f32 radius;
    Vec3 pos;
    Vec3 vel;
    f32 speedVar;
    Vec3 dir;
    Vec3 side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    f32 rateVar;
    f32 rateDecay;
    f32 life;
    f32 lifeVar;
    f32 drag;
    f32 gravityScale;
    f32 bounceScale;
    s32 childHandler;
    F5_PTR_CELL(void) frames;
    F5_PTR_CELL(void) colors;
    u8 numFrames;
    u8 numColors;
    u16 pad6e;
    u16 sizeStart;
    u16 sizeEnd;
    u16 maxParticles;
    u16 pad76;
    u32 meshFlags;
    u16 flags;
    u16 pad7e;
} SfxEmitterParams;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} Frame;
typedef struct {
    u8 pad00[0x28];
    u32 local;
} ModelInst;
typedef struct {
    Frame frame;
    Vec3f vel;
    F5_PTR_CELL(ModelInst) inst;
    Vec3f axis;
    f32 spin;
    f32 age;
    f32 bounce;
    f32 gravity;
    f32 drag;
    f32 life;
    f32 scale;
    s16 smoke;
} SfxDebris;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(Vec3f) vel;
    f32 smokeA;
    f32 smokeB;
    f32 scale;
} SfxDebrisParams;
typedef struct {
    u32 handler;
    F5_PTR_CELL(SfxDebris) data;
    F5_PTR_CELL(Frame) frame;
    u8 pad0C[0x0A];
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) view;
} DrawMsgArgs;

extern u8 g_explo_texmat_ids[];
extern F5_PTR_CELL(u8) particle_colors;
extern s32 g_HeightCache;
extern u16 g_ObjListMisc[1];

extern void particle_emitter_cfg_init(SfxEmitterParams *, void *, s32);
extern u16 particle_emitter_create(SfxEmitterParams *);
extern void Particle_AttachEmitter(u16, u16, Vec3 *, f32);
extern s32 Rand_Next(void);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern u16 actor_list_add(u16, void *);
extern void actor_destroy(u16);
extern ModelInst *hob_inst_create(char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void pose_to_mtx34_scaled(void *, Frame *, f32);
extern void basis_orthonormalize(Frame *);
extern f32 World_GetHeight(f32, f32, void *, f32 *);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern s32 weapon_impact_fx_spawn(Vec3f *, Vec3f *, u16, s32);

u16 debris_trail_emitter_create(u16 attachObjId, void *frame, f32 life, f32 rate, f32 scale) {
    SfxEmitterParams p;
    Vec3 offset;
    u16 id;
    f32 zero;

    particle_emitter_cfg_init(&p, frame, 0);
    F5_PTR_SET(p.frames, void, g_explo_texmat_ids);
    p.numFrames = 11;
    p.pad6e = 0x1E00;
    p.numColors = 16;
    F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u8) + 0x40);
    p.flags |= 0x18;

    if (life < 0.0f) {
        life = -life;
        p.numFrames = 20;
        p.pad6e = 0;
        F5_PTR_SET(p.colors, void, NULL);
        p.numColors = 0;
        p.flags &= ~0x10;
    }

    p.sizeStart = (u16)(scale * 0.125f * 256.0f);
    p.sizeEnd = (u16)(scale / 6.0f * 256.0f);
    p.spreadDir = 0;
    p.spreadSide = 0;
    p.rate = rate;
    p.life = life;
    p.gravityScale = 1.0f;
    zero = 0.0f;
    p.vel.z = zero;
    p.vel.x = zero;
    p.vel.y = zero;
    p.spawnRadius = zero;
    p.drag = 0.8f;
    p.meshFlags |= 0x09000000;

    id = particle_emitter_create(&p);
    if (attachObjId != 0xFFFF) {
        offset.x = zero;
        offset.z = zero;
        offset.y = zero;
        Particle_AttachEmitter(id, attachObjId, &offset, zero);
    }
    return id;
}

s32 actor_debris_chunk_handler(GameObj *obj, u16 msg, void *data) {
    SfxDebris *m = F5_PTR_GET(obj->data, SfxDebris);

    switch (msg) {
    case MSG_CREATE: {
        SfxDebrisParams *p = (SfxDebrisParams *)data;
        f32 a;

        m->frame.pos = *F5_PTR_GET(p->pos, Vec3f);
        m->vel = *F5_PTR_GET(p->vel, Vec3f);
        m->frame.fwd = m->vel;
        m->frame.fwd.z = 0.0f;
        if (m->frame.fwd.x == 0.0f && m->frame.fwd.z == 0.0f) {
            m->frame.fwd.x = 0.0f;
            m->frame.fwd.y = 0.0f;
            m->frame.fwd.z = 1.0f;
            m->spin = 360.0f;
        } else {
            m->spin = hal_VecNormalize(&m->frame.fwd) * 360.0f;
        }
        m->frame.up.x = 0.0f;
        m->frame.up.z = 0.0f;
        m->frame.up.y = 1.0f;
        F5_PTR_SET(obj->frame, Frame, &m->frame);
        m->axis.x = -m->vel.z;
        m->axis.y = 0.0f;
        m->axis.z = m->vel.x;
        if (m->axis.x == 0.0f && m->axis.z == 0.0f) {
            m->axis.x = 1.0f;
        }
        hal_VecNormalize(&m->axis);
        m->gravity = 4.0f;
        m->drag = 0.0f;
        m->bounce = 0.5f;
        m->life = 2.0f;
        m->age = 0.0f;
        m->scale = p->scale * 0.05f;
        if (m->scale < 0.0f || (Rand_Next() & 3) == 0) {
            if (m->scale < 0.0f) {
                p->scale = -p->scale;
            }
            m->gravity = 0.0f;
            m->drag = 0.8f;
            F5_PTR_SET(m->inst, ModelInst, NULL);
            m->life = m->life * 0.5f;
        } else {
            F5_PTR_SET(m->inst, ModelInst, hob_inst_create("debris1"));
        }
        actor_list_add(g_ObjListMisc[0], obj);
        m->smoke = debris_trail_emitter_create(obj->id, F5_PTR_GET(obj->frame, Frame), (F5_PTR_GET(m->inst, ModelInst) != NULL) ? p->smokeA : -p->smokeA, p->smokeB, p->scale);
        break;
    }
    case MSG_DESTROY:
        if (F5_PTR_GET(m->inst, ModelInst) != NULL) {
            hob_inst_destroy(F5_PTR_GET(m->inst, ModelInst));
        }
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        Vec3f dir;
        f32 hit[10];
        Quat q;

        if (m->life >= 0.0f) {
            m->life -= dt;
            if (m->life < 0.0f) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        m->age += dt;
        if (World_GetHeight(m->frame.pos.x, m->frame.pos.z, &g_HeightCache, hit) < m->frame.pos.y) {
            if (World_GetSurfaceType(m->frame.pos.x, m->frame.pos.z, NULL) == 1) {
                weapon_impact_fx_spawn(&m->frame.pos, &m->frame.fwd, 0xFFFF, 0);
                m->life = 0.0f;
                return 1;
            }
            {
                f32 len = hal_VecNormalizeTo(&dir, &m->vel);
                f32 dot = 2.0f * (dir.x * hit[3] + dir.y * hit[4] + dir.z * hit[5]);

                if (dot > 0.0f) {
                    if (m->age < 0.25f) {
                        if (m->vel.x * m->vel.x + m->vel.z * m->vel.z < 0.040000003f) {
                            len = 0.0f;
                        }
                    }
                    m->age = 0.0f;
                    len *= m->bounce;
                    if (len < 0.01f) {
                        m->vel.x = m->vel.y = m->vel.z = 0.0f;
                    } else {
                        if (m->life < 0.0f) {
                            m->life += 1.0f;
                            if (m->life >= 0.0f) {
                                m->life = 0.0f;
                                return 1;
                            }
                        }
                        m->vel.x = (dir.x - dot * hit[3]) * len;
                        m->vel.y = (dir.y - dot * hit[4]) * len;
                        m->vel.z = (dir.z - dot * hit[5]) * len;
                    }
                }
            }
        }
        m->frame.pos.x += m->vel.x * dt;
        m->frame.pos.y += m->vel.y * dt;
        m->frame.pos.z += m->vel.z * dt;
        m->vel.y += m->gravity * dt;
        m->vel.x -= m->vel.x * m->drag * dt;
        m->vel.y -= m->vel.y * m->drag * dt;
        m->vel.z -= m->vel.z * m->drag * dt;
        quat_from_unit_axis_angle(&q, &m->axis, m->spin * dt);
        dir = m->frame.fwd;
        quat_rotate_vector(&q, &dir, &m->frame.fwd);
        dir = m->frame.up;
        quat_rotate_vector(&q, &dir, &m->frame.up);
        basis_orthonormalize(&m->frame);
        return 1;
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;

        if (F5_PTR_GET(m->inst, ModelInst) != NULL) {
            pose_to_mtx34_scaled(&F5_PTR_GET(m->inst, ModelInst)->local, &m->frame, m->scale);
            Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(m->inst, ModelInst), &m->frame, 1.0f);
        }
        break;
    }
    default:
        break;
    }
    return 1;
}
