/* Merged Pure-C TU: main/gfx/vi_fb_mode (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    f32 m[3][3];
    Vec3f t;
} Mtx;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} Frame;
typedef struct ModelNode ModelNode;
struct ModelNode {
    ModelNode *drawNext;
    ModelNode *drawPrev;
    ModelNode *parent;
    ModelNode *child;
    u8 pad10[0x0C];
    Mtx local;
};
typedef struct {
    u16 ref;
    u16 pad02;
    ModelNode *node;
    Frame frame;
    Vec3f vel;
    f32 gravity;
    f32 bounce;
    f32 life;
    Mtx world;
    Vec3f offset;
    Vec3f axis;
    f32 spin;
    f32 age;
} SfxDetach;
typedef struct {
    u16 objId;
    u16 pad02;
    char *nodeName;
    Vec3f vel;
    f32 gravity;
    f32 life;
    f32 bounce;
    Vec3f offset;
    f32 spin;
} SfxDetachParams;
typedef struct {
    u32 f00;
    SfxDetach *data;
    Frame *frame;
    void *inst;
    u8 pad10[0x06];
    u16 id;
} GameObj;
typedef struct {
    ModelNode *root;
} HalView;
typedef struct {
    HalView *view;
} DrawMsgArgs;
typedef struct {
    u16 id;
    u16 pad02;
    Vec3f pos;
} DetachLandedMsg;
typedef struct { f32 m[12]; } Mtx_8006e510;
typedef struct Node_8006e510 {
    u32 f0;
    u32 f4;
    struct Node_8006e510 *parent;
    u8 padC[0x10];
    Mtx_8006e510 local;
} Node_8006e510;
typedef struct {
    f32 m[4][3];
} Mat43;
typedef struct {
    u8 pad_0[8];
    f32 vel[3];
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1c;
    s32 f_0x20;
    f32 f_0x24;
    s32 f_0x28;
    f32 f_0x2c;
} Unk6e5e4;

extern s32 D_80128c28;
extern u16 D_8012a144[1];

extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern u8 frustum_sphere_test(HalView *, void *, Vec3f *, f32, void *);
extern void vec3_add_inplace(Mtx *, f32, f32, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern void actor_list_add(u16, GameObj *);
extern void actor_send_msg(u16, s32, void *);
extern void actor_destroy(u16);
extern void List_Free(u16);
extern GameObj *Obj_Get(u16);
extern u16 Obj_MakeRef(u16, u16);
extern u16 Ref_GetId(u16);
extern ModelNode *hob_inst_find_node_by_name(void *, char *, void *);
extern void pose_to_mtx34_scaled(Mtx *, Frame *, f32);
extern void basis_orthonormalize(Frame *);
extern f32 World_GetHeight(f32, f32, void *, f32 *);
extern s32 Sfx_Init();
extern f32 quad_particle_palettes_init();
extern s16 func_80003b60(void);
extern void sincos_rotate_buffer_apply(Mat43 *, f32);
extern void rot_matrix_angle_neg_call(Mat43 *, f32);
extern s32 actor_create(void *, void *, s32, s32);

static inline void get_world_mtx(ModelNode *node, Mtx *out) {
    extern void c_memcpy(void *, void *, s32);
    extern void func_80013c14(Mtx *, Mtx *, Mtx *);

    Mtx tmpMtx[2];
    s32 idx = 0;

    if (node->parent == NULL) {
        c_memcpy(out, &node->local, sizeof(Mtx));
    } else {
        Mtx *src = &node->local;
        node = node->parent;
        do {
            Mtx *dst = out;
            if (node->parent != NULL) {
                idx++;
                dst = &tmpMtx[idx & 1];
            }
            func_80013c14(&node->local, src, dst);
            node = node->parent;
            src = dst;
        } while (node != NULL);
    }
}

s32 SfxObj_DetachHandler(GameObj *obj, u16 msg, void *data) {
    extern void func_80013c14(Mtx *, Mtx *, Mtx *);

    SfxDetach *m = obj->data;
    Vec3f tmp;

    switch (msg) {
    case 1: {
        m->node = hob_inst_find_node_by_name(Obj_Get(((SfxDetachParams *)data)->objId)->inst, ((SfxDetachParams *)data)->nodeName, NULL);
        m->ref = Obj_MakeRef(obj->id, ((SfxDetachParams *)data)->objId);
        get_world_mtx(m->node, &m->world);
        m->offset = ((SfxDetachParams *)data)->offset;
        m->frame.pos.x = m->world.t.x;
        m->frame.pos.y = m->world.t.y;
        m->frame.pos.z = m->world.t.z;
        m->world.t.x = -m->offset.x;
        m->world.t.y = -m->offset.y;
        m->world.t.z = -m->offset.z;
        m->vel = ((SfxDetachParams *)data)->vel;
        m->frame.fwd.z = 1.0f;
        m->frame.up.y = 1.0f;
        m->frame.up.x = m->frame.up.z = m->frame.fwd.x = m->frame.fwd.y = 0.0f;
        m->axis.x = -m->vel.z;
        m->axis.y = 0.0f;
        m->axis.z = m->vel.x;
        if (m->axis.x == 0.0f && m->axis.z == 0.0f) {
            m->axis.x = 1.0f;
        }
        hal_VecNormalize(&m->axis);
        m->spin = ((SfxDetachParams *)data)->spin;
        m->gravity = ((SfxDetachParams *)data)->gravity;
        m->life = ((SfxDetachParams *)data)->life;
        m->bounce = ((SfxDetachParams *)data)->bounce;
        m->age = 0.0f;

        if (m->node->drawPrev == NULL) {
            if (m->node->drawNext != NULL) {
                m->node->drawNext->drawPrev = NULL;
                m->node->parent->child = m->node->drawNext;
            } else {
                m->node->parent->child = NULL;
            }
        } else {
            ModelNode *next = m->node->drawNext;
            m->node->drawPrev->drawNext = next;
            if (next != NULL) {
                m->node->drawNext->drawPrev = m->node->drawPrev;
            }
        }
        m->node->parent = NULL;
        {
            ModelNode *node = m->node;
            node->drawPrev = NULL;
            node->drawNext = NULL;
        }
        obj->frame = &m->frame;
        actor_list_add(D_8012a144[0], obj);
        actor_send_msg(obj->id, 14, NULL);
        break;
    }
    case 2:
        List_Free(m->ref);
        break;
    case 3: {
        f32 dt = *(f32 *)data;
        f32 hit[10];
        Quat qt;
        u16 ref;

        if (Ref_GetId(m->ref) == 0xFFFF) {
            actor_destroy(obj->id);
            break;
        }
        if (obj->frame == NULL) {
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
                        obj->frame = NULL;
                    }
                }
                if (obj->frame != NULL) {
                    actor_destroy(obj->id);
                }
                break;
            }
        }
        m->age += dt;
        if (World_GetHeight(m->frame.pos.x + m->offset.x, m->frame.pos.z + m->offset.z, &D_80128c28, hit) < m->frame.pos.y + m->offset.y + 0.0f) {
            f32 len = hal_VecNormalizeTo(&tmp, &m->vel);
            f32 dot = 2.0f * (tmp.x * hit[3] + tmp.y * hit[4] + tmp.z * hit[5]);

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
                    m->spin = 0.0f;
                } else {
                    if (m->life < 0.0f) {
                        m->life += 1.0f;
                        if (m->life >= 0.0f) {
                            m->life = 0.0f;
                            break;
                        }
                    }
                    m->vel.x = (tmp.x - dot * hit[3]) * len;
                    m->vel.y = (tmp.y - dot * hit[4]) * len;
                    m->vel.z = (tmp.z - dot * hit[5]) * len;
                    m->axis.x = -m->vel.z;
                    m->axis.y = 0.0f;
                    m->axis.z = m->vel.x;
                    if (m->axis.x == 0.0f && m->axis.z == 0.0f) {
                        m->axis.x = 1.0f;
                    }
                    hal_VecNormalize(&m->axis);
                    m->spin *= m->bounce;
                }
            }
        }
        m->frame.pos.x += m->vel.x * dt;
        m->frame.pos.y += m->vel.y * dt;
        m->frame.pos.z += m->vel.z * dt;
        m->vel.y += m->gravity * dt;
        quat_from_unit_axis_angle(&qt, &m->axis, m->spin * dt);
        tmp = m->frame.fwd;
        quat_rotate_vector(&qt, &tmp, &m->frame.fwd);
        tmp = m->frame.up;
        quat_rotate_vector(&qt, &tmp, &m->frame.up);
        basis_orthonormalize(&m->frame);
        break;
    }
    case 14: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        ModelNode *node = m->node;
        Mtx mat;

        pose_to_mtx34_scaled(&mat, &m->frame, 1.0f);
        vec3_add_inplace(&mat, m->offset.x, m->offset.y, m->offset.z);
        func_80013c14(&mat, &m->world, &node->local);
        if (args != NULL) {
            Vec3f pt;
            pt.x = m->frame.pos.x + m->offset.x;
            pt.y = m->frame.pos.y + m->offset.y;
            pt.z = m->frame.pos.z + m->offset.z;
            if (frustum_sphere_test(args->view, NULL, &pt, 5.0f, NULL)) {
                node->drawNext = args->view->root;
                if (node->drawNext != NULL) {
                    node->drawNext->drawPrev = node;
                }
                args->view->root = node;
            }
        }
        break;
    }
    }
    return 1;
}

void SfxObj_GetWorldMatrix(Node_8006e510 *arg0, Mtx_8006e510 *arg1) {
    extern void c_memcpy(void *, void *, u32);
    extern void func_80013c14(Mtx_8006e510 *, Mtx_8006e510 *, Mtx_8006e510 *);

    Mtx_8006e510 buf[2];
    s32 n = 0;
    Mtx_8006e510 *acc;
    if (arg0->parent == NULL) {
        c_memcpy(arg1, &arg0->local, 0x30);
        return;
    }
    acc = &arg0->local;
    arg0 = arg0->parent;
    do {
        Mtx_8006e510 *t;
        if (arg0->parent != NULL) {
            n++;
            t = &buf[n & 1];
        } else {
            t = arg1;
        }
        func_80013c14(&arg0->local, acc, t);
        acc = t;
        arg0 = arg0->parent;
    } while (arg0 != NULL);
}

void fb_reinit_then_dc0_lock_sequence(void) {
    Sfx_Init();
    quad_particle_palettes_init();
}

static inline void rand_dir(f32 *arg0, s16 arg1) {
    Mat43 m;
    sincos_rotate_buffer_apply(&m, (f32)(func_80003b60() % arg1));
    rot_matrix_angle_neg_call(&m, (f32)func_80003b60());
    arg0[0] = -m.m[0][1];
    arg0[1] = -m.m[1][1];
    arg0[2] = -m.m[2][1];
}

void SfxObj_InitDetachParams(Unk6e5e4 *arg0) {
    rand_dir(arg0->vel, 45);
    arg0->f_0x14 = 8.0f;
    arg0->vel[0] *= 4.0f;
    arg0->vel[1] *= 4.0f;
    arg0->vel[2] *= 4.0f;
    arg0->f_0x2c = 360.0f;
    arg0->f_0x1c = 0.5f;
    arg0->f_0x18 = -2.0f;
    arg0->f_0x20 = 0;
    arg0->f_0x24 = -0.05f;
    arg0->f_0x28 = 0;
}

s32 SfxObj_Detach(void *arg0, void *arg1, s32 arg2) {
    (*(u16 *)(arg0)) = (*(u16 *)((s8 *)(arg1) + 0x16));
    (*(s32 *)((s8 *)(arg0) + 4)) = arg2;
    return actor_create(&SfxObj_DetachHandler, arg0, 2, ((*(u8 *)((s8 *)(arg1) + 0x19)) + 1) & 0xFF) & 0xFFFF;
}

void SfxObj_RandomDir(f32 *arg0, s16 arg1) {
    Mat43 m;
    sincos_rotate_buffer_apply(&m, (f32)(func_80003b60() % arg1));
    rot_matrix_angle_neg_call(&m, (f32)func_80003b60());
    arg0[0] = -m.m[0][1];
    arg0[1] = -m.m[1][1];
    arg0[2] = -m.m[2][1];
}
