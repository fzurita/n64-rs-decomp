/* Merged Pure-C TU: main/engine/gfx/sfx_obj (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "rs_types.h"
#include "rs_enums.h"

typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    u16 ref;
    F5_PTR_CELL(ModelNode) node;
    ObjFrame frame;
    f32 gravity;
    f32 bounce;
    f32 life;
    Mat3x4 world;
    Vec3f offset;
    Vec3f axis;
    f32 spin;
    f32 age;
} SfxDetach;
typedef struct {
    u16 objId;
    F5_PTR_CELL(char) nodeName;
    Vec3f vel;
    f32 gravity;
    f32 life;
    f32 bounce;
    Vec3f offset;
    f32 spin;
} SfxDetachParams;
typedef struct {
    u16 id;
    Vec3f pos;
} DetachLandedMsg;

extern s32 g_HeightCache;
extern u16 g_ObjListMisc[1];

extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern u8 frustum_sphere_test(HalView *, void *, Vec3f *, f32, void *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern u16 actor_list_add(u16, void *);
extern s32 actor_send_msg(u16, u32, void *);
extern void actor_destroy(u16);
extern void List_Free(u16);
extern GameObj *Obj_Get(u16);
extern u16 Obj_MakeRef(u16, u16);
extern u16 Ref_GetId(u16);
extern ModelNode *hob_inst_find_node_by_name(void *, char *, void *);
extern void pose_to_mtx34_scaled(Mat3x4 *, ObjFrame *, f32);
extern void basis_orthonormalize(ObjFrame *);
extern f32 World_GetHeight(f32, f32, void *, WorldHit *);
extern void Sfx_Init(void);
extern void quad_particle_palettes_init(void);
extern s16 Rand_Next(void);
extern void sincos_rotate_buffer_apply(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern F5_RET_ABI(u16, s32) actor_create(void *, void *, s32, s32);

extern void hal_MtxMul(void *, void *, void *);
extern void c_memcpy(void *, void *, u32);

static inline void get_world_mtx(ModelNode *node, Mat3x4 *out) {
    Mat3x4 tmpMtx[2];
    s32 idx = 0;

    if (F5_PTR_GET(node->parent, ModelNode) == NULL) {
        c_memcpy(out, node->local, sizeof(Mat3x4));
    } else {
        void *src = node->local;
        node = F5_PTR_GET(node->parent, ModelNode);
        do {
            Mat3x4 *dst = out;
            if (F5_PTR_GET(node->parent, ModelNode) != NULL) {
                idx++;
                dst = &tmpMtx[idx & 1];
            }
            hal_MtxMul(node->local, src, dst);
            node = F5_PTR_GET(node->parent, ModelNode);
            src = dst;
        } while (node != NULL);
    }
}

s32 SfxObj_DetachHandler(GameObj *obj, u16 msg, void *data) {

    SfxDetach *m = F5_PTR_GET(obj->data, SfxDetach);
    Vec3f vec;

    switch (msg) {
    case MSG_CREATE: {
        F5_PTR_SET(m->node, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(Obj_Get(((SfxDetachParams *)data)->objId)->inst, void), F5_PTR_GET(((SfxDetachParams *)data)->nodeName, char), NULL));
        m->ref = Obj_MakeRef(obj->id, ((SfxDetachParams *)data)->objId);
        get_world_mtx(F5_PTR_GET(m->node, ModelNode), &m->world);
        m->offset = ((SfxDetachParams *)data)->offset;
        m->frame.pos.x = m->world.m[9];
        m->frame.pos.y = m->world.m[10];
        m->frame.pos.z = m->world.m[11];
        m->world.m[9] = -m->offset.x;
        m->world.m[10] = -m->offset.y;
        m->world.m[11] = -m->offset.z;
        m->frame.vel = ((SfxDetachParams *)data)->vel;
        m->frame.fwd.z = 1.0f;
        m->frame.up.y = 1.0f;
        m->frame.up.x = m->frame.up.z = m->frame.fwd.x = m->frame.fwd.y = 0.0f;
        m->axis.x = -m->frame.vel.z;
        m->axis.y = 0.0f;
        m->axis.z = m->frame.vel.x;
        if (m->axis.x == 0.0f && m->axis.z == 0.0f) {
            m->axis.x = 1.0f;
        }
        hal_VecNormalize(&m->axis);
        m->spin = ((SfxDetachParams *)data)->spin;
        m->gravity = ((SfxDetachParams *)data)->gravity;
        m->life = ((SfxDetachParams *)data)->life;
        m->bounce = ((SfxDetachParams *)data)->bounce;
        m->age = 0.0f;

        if (F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->prev, ModelNode) == NULL) {
            if (F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->next, ModelNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->next, ModelNode)->prev, ModelNode, NULL);
                F5_PTR_STORE(&F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->parent, ModelNode)->child, ModelNode, F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->next, ModelNode));
            } else {
                F5_PTR_STORE(&F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->parent, ModelNode)->child, ModelNode, NULL);
            }
        } else {
            ModelNode *next = F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->next, ModelNode);
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->prev, ModelNode)->next, ModelNode, next);
            if (next != NULL) {
                F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->next, ModelNode)->prev, ModelNode, F5_PTR_GET(F5_PTR_GET(m->node, ModelNode)->prev, ModelNode));
            }
        }
        F5_PTR_SET(F5_PTR_GET(m->node, ModelNode)->parent, ModelNode, NULL);
        {
            ModelNode *node = F5_PTR_GET(m->node, ModelNode);
            F5_PTR_SET(node->prev, ModelNode, NULL);
            F5_PTR_SET(node->next, ModelNode, NULL);
        }
        F5_PTR_SET(obj->frame, void, &m->frame);
        actor_list_add(g_ObjListMisc[0], obj);
        actor_send_msg(obj->id, 14, NULL);
        break;
    }
    case MSG_DESTROY:
        List_Free(m->ref);
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        WorldHit hit;
        Quat qt;
        u16 ref;

        if (Ref_GetId(m->ref) == 0xFFFF) {
            actor_destroy(obj->id);
            break;
        }
        if (F5_PTR_GET(obj->frame, ObjFrame) == NULL) {
            break;
        }
        if (m->life >= 0.0f) {
            m->life -= dt;
            if (m->life < 0.0f) {
                ref = Ref_GetId(m->ref);
                if (ref != 0xFFFF) {
                    DetachLandedMsg q;
                    q.id = obj->id;
                    q.pos.x = m->frame.pos.x + m->offset.x;
                    q.pos.y = m->frame.pos.y + m->offset.y;
                    q.pos.z = m->frame.pos.z + m->offset.z;
                    actor_send_msg(ref, 15, &q);
                    if (q.id == 0xFFFF) {
                        F5_PTR_SET(obj->frame, void, NULL);
                    }
                }
                if (F5_PTR_GET(obj->frame, ObjFrame) != NULL) {
                    actor_destroy(obj->id);
                }
                break;
            }
        }
        m->age += dt;
        if (World_GetHeight(m->frame.pos.x + m->offset.x, m->frame.pos.z + m->offset.z, &g_HeightCache, &hit) < m->frame.pos.y + m->offset.y + 0.0f) {
            f32 len = hal_VecNormalizeTo(&vec, &m->frame.vel);
            f32 dot = 2.0f * (vec.x * hit.normal.x + vec.y * hit.normal.y + vec.z * hit.normal.z);

            if (dot > 0.0f) {
                if (m->age < 0.25f) {
                    if (m->frame.vel.x * m->frame.vel.x + m->frame.vel.z * m->frame.vel.z < 0.040000003f) {
                        len = 0.0f;
                    }
                }
                m->age = 0.0f;
                len *= m->bounce;
                if (len < 0.01f) {
                    m->frame.vel.x = m->frame.vel.y = m->frame.vel.z = 0.0f;
                    m->spin = 0.0f;
                } else {
                    if (m->life < 0.0f) {
                        m->life += 1.0f;
                        if (m->life >= 0.0f) {
                            m->life = 0.0f;
                            break;
                        }
                    }
                    m->frame.vel.x = (vec.x - dot * hit.normal.x) * len;
                    m->frame.vel.y = (vec.y - dot * hit.normal.y) * len;
                    m->frame.vel.z = (vec.z - dot * hit.normal.z) * len;
                    m->axis.x = -m->frame.vel.z;
                    m->axis.y = 0.0f;
                    m->axis.z = m->frame.vel.x;
                    if (m->axis.x == 0.0f && m->axis.z == 0.0f) {
                        m->axis.x = 1.0f;
                    }
                    hal_VecNormalize(&m->axis);
                    m->spin *= m->bounce;
                }
            }
        }
        m->frame.pos.x += m->frame.vel.x * dt;
        m->frame.pos.y += m->frame.vel.y * dt;
        m->frame.pos.z += m->frame.vel.z * dt;
        m->frame.vel.y += m->gravity * dt;
        quat_from_unit_axis_angle(&qt, &m->axis, m->spin * dt);
        vec = m->frame.fwd;
        quat_rotate_vector(&qt, &vec, &m->frame.fwd);
        vec = m->frame.up;
        quat_rotate_vector(&qt, &vec, &m->frame.up);
        basis_orthonormalize(&m->frame);
        break;
    }
    case MSG_DRAW_CHILD: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        ModelNode *node = F5_PTR_GET(m->node, ModelNode);
        Mat3x4 mat;

        pose_to_mtx34_scaled(&mat, &m->frame, 1.0f);
        vec3_add_inplace(&mat, m->offset.x, m->offset.y, m->offset.z);
        hal_MtxMul(&mat, &m->world, node->local);
        if (args != NULL) {
            Vec3f pt;
            pt.x = m->frame.pos.x + m->offset.x;
            pt.y = m->frame.pos.y + m->offset.y;
            pt.z = m->frame.pos.z + m->offset.z;
            if (frustum_sphere_test(F5_PTR_GET(args->view, HalView), NULL, &pt, 5.0f, NULL)) {
                F5_PTR_SET(node->next, ModelNode, F5_PTR_GET(F5_PTR_GET(args->view, HalView)->root, ModelNode));
                if (F5_PTR_GET(node->next, ModelNode) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(node->next, ModelNode)->prev, ModelNode, node);
                }
                F5_PTR_SET(F5_PTR_GET(args->view, HalView)->root, void, node);
            }
        }
        break;
    }
    }
    return 1;
}

void SfxObj_GetWorldMatrix(ModelNode *node, Mat3x4 *out) {
    Mat3x4 buf[2];
    s32 n = 0;
    void *acc;
    if (F5_PTR_GET(node->parent, ModelNode) == NULL) {
        c_memcpy(out, node->local, 0x30);
        return;
    }
    acc = node->local;
    node = F5_PTR_GET(node->parent, ModelNode);
    do {
        Mat3x4 *t;
        if (F5_PTR_GET(node->parent, ModelNode) != NULL) {
            n++;
            t = &buf[n & 1];
        } else {
            t = out;
        }
        hal_MtxMul(node->local, acc, t);
        acc = t;
        node = F5_PTR_GET(node->parent, ModelNode);
    } while (node != NULL);
}

void fb_reinit_then_dc0_lock_sequence(void) {
    Sfx_Init();
    quad_particle_palettes_init();
}

static inline void rand_dir(f32 *out, s16 max_angle) {
    Mat3x4 m;
    sincos_rotate_buffer_apply(&m, (f32)(Rand_Next() % max_angle));
    rot_matrix_angle_neg_call(&m, (f32)Rand_Next());
    out[0] = -m.m[1];
    out[1] = -m.m[4];
    out[2] = -m.m[7];
}

void SfxObj_InitDetachParams(SfxDetachParams *params) {
    rand_dir(&params->vel.x, 45);
    params->gravity = 8.0f;
    params->vel.x *= 4.0f;
    params->vel.y *= 4.0f;
    params->vel.z *= 4.0f;
    params->spin = 360.0f;
    params->bounce = 0.5f;
    params->life = -2.0f;
    params->offset.x = 0.0f;
    params->offset.y = -0.05f;
    params->offset.z = 0.0f;
}

u16 SfxObj_Detach(SfxDetachParams *params, GameObj *owner, const char *node_name) {
    params->objId = owner->id;
    F5_PTR_SET(params->nodeName, char, (char *)node_name);
    return actor_create(&SfxObj_DetachHandler, params, 2, ((u8)owner->priority + 1) & 0xFF);
}

void SfxObj_RandomDir(f32 *out, s16 max_angle) {
    Mat3x4 m;
    sincos_rotate_buffer_apply(&m, (f32)(Rand_Next() % max_angle));
    rot_matrix_angle_neg_call(&m, (f32)Rand_Next());
    out[0] = -m.m[1];
    out[1] = -m.m[4];
    out[2] = -m.m[7];
}
