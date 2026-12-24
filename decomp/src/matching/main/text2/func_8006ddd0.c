/* @rodata_f32 0x3f800000=D_800342a0,D_800342b0,D_800342b4 0x3e800000=D_800342a4 0x3d23d70b=D_800342a8 0x3c23d70a=D_800342ac */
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

extern void c_memcpy(void *, void *, s32);
extern void func_80013c14(Mtx *, Mtx *, Mtx *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern u8 func_8001780c(HalView *, void *, Vec3f *, f32, void *);
extern void func_80017e4c(Mtx *, f32, f32, f32);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018918(Vec3f *, Vec3f *);
extern void func_80035a54(u16, GameObj *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern void func_80036498(u16);
extern GameObj *func_8003750c(u16);
extern u16 func_80037558(u16, u16);
extern u16 func_800375e8(u16);
extern ModelNode *func_80050c98(void *, char *, void *);
extern void func_800513b0(Mtx *, Frame *, f32);
extern void func_80051770(Frame *);
extern f32 func_8005c7e0(f32, f32, void *, f32 *);

extern s32 D_80128c28;
extern u16 D_8012a144[1];

static inline void get_world_mtx(ModelNode *node, Mtx *out) {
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

s32 func_8006ddd0(GameObj *obj, u16 msg, void *data) {
    SfxDetach *m = obj->data;
    Vec3f tmp;

    switch (msg) {
    case 1: {
        m->node = func_80050c98(func_8003750c(((SfxDetachParams *)data)->objId)->inst, ((SfxDetachParams *)data)->nodeName, NULL);
        m->ref = func_80037558(obj->id, ((SfxDetachParams *)data)->objId);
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
        func_800188d0(&m->axis);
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
        func_80035a54(D_8012a144[0], obj);
        func_80035cac(obj->id, 14, NULL);
        break;
    }
    case 2:
        func_80036498(m->ref);
        break;
    case 3: {
        f32 dt = *(f32 *)data;
        f32 hit[10];
        Quat qt;
        u16 ref;

        if (func_800375e8(m->ref) == 0xFFFF) {
            func_80036144(obj->id);
            break;
        }
        if (obj->frame == NULL) {
            break;
        }
        if (m->life >= 0.0f) {
            m->life -= dt;
            if (m->life < 0.0f) {
                ref = func_800375e8(m->ref);
                if (ref != 0xFFFF) {
                    DetachLandedMsg q;
                    q.id = obj->id;
                    q.pos.x = m->frame.pos.x + m->offset.x;
                    q.pos.y = m->frame.pos.y + m->offset.y;
                    q.pos.z = m->frame.pos.z + m->offset.z;
                    func_80035cac(ref, 15, &q);
                    if (q.id == 0xFFFF) {
                        obj->frame = NULL;
                    }
                }
                if (obj->frame != NULL) {
                    func_80036144(obj->id);
                }
                break;
            }
        }
        m->age += dt;
        if (func_8005c7e0(m->frame.pos.x + m->offset.x, m->frame.pos.z + m->offset.z, &D_80128c28, hit) < m->frame.pos.y + m->offset.y + 0.0f) {
            f32 len = func_80018918(&tmp, &m->vel);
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
                    func_800188d0(&m->axis);
                    m->spin *= m->bounce;
                }
            }
        }
        m->frame.pos.x += m->vel.x * dt;
        m->frame.pos.y += m->vel.y * dt;
        m->frame.pos.z += m->vel.z * dt;
        m->vel.y += m->gravity * dt;
        func_800184c0(&qt, &m->axis, m->spin * dt);
        tmp = m->frame.fwd;
        func_8001721c(&qt, &tmp, &m->frame.fwd);
        tmp = m->frame.up;
        func_8001721c(&qt, &tmp, &m->frame.up);
        func_80051770(&m->frame);
        break;
    }
    case 14: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        ModelNode *node = m->node;
        Mtx mat;

        func_800513b0(&mat, &m->frame, 1.0f);
        func_80017e4c(&mat, m->offset.x, m->offset.y, m->offset.z);
        func_80013c14(&mat, &m->world, &node->local);
        if (args != NULL) {
            Vec3f pt;
            pt.x = m->frame.pos.x + m->offset.x;
            pt.y = m->frame.pos.y + m->offset.y;
            pt.z = m->frame.pos.z + m->offset.z;
            if (func_8001780c(args->view, NULL, &pt, 5.0f, NULL)) {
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
