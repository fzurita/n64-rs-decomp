/* @rodata_f32 0x3f800000=D_80033948,D_80033954,D_80033978 0x43b40000=D_8003394c,D_80033950 0x40800000=D_80033958 0x3f000000=D_8003395c 0x40000000=D_80033960 0x3d4ccccd=D_80033964 0x3f4ccccd=D_80033968 0x3e800000=D_8003396c 0x3d23d70b=D_80033970 0x3c23d70a=D_80033974 */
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
    ModelInst *inst;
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
    Vec3f *pos;
    Vec3f *vel;
    f32 smokeA;
    s32 smokeB;
    f32 scale;
} SfxDebrisParams;

typedef struct {
    u32 f00;
    SfxDebris *data;
    Frame *frame;
    u8 pad0C[0x0A];
    u16 id;
} GameObj;

typedef struct {
    void *view;
} DrawMsgArgs;

extern s32 func_80003b60(void);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018918(Vec3f *, Vec3f *);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, Frame *, f32);
extern void func_800513b0(void *, Frame *, f32);
extern void func_80051770(Frame *);
extern f32 func_8005c7e0(f32, f32, void *, f32 *);
extern s32 func_8005e338(f32, f32, void *);
extern s16 func_80063f90(u16, Frame *, f32, s32, f32);
extern void func_8006933c(Vec3f *, Vec3f *, u16, s32);

extern s32 D_80128c28;
extern u16 D_8012a144[1];

s32 func_80064180(GameObj *obj, u16 msg, void *data) {
    SfxDebris *m = obj->data;

    switch (msg) {
    case 1: {
        SfxDebrisParams *p = (SfxDebrisParams *)data;
        f32 a;

        m->frame.pos = *p->pos;
        m->vel = *p->vel;
        m->frame.fwd = m->vel;
        m->frame.fwd.z = 0.0f;
        if (m->frame.fwd.x == 0.0f && m->frame.fwd.z == 0.0f) {
            m->frame.fwd.x = 0.0f;
            m->frame.fwd.y = 0.0f;
            m->frame.fwd.z = 1.0f;
            m->spin = 360.0f;
        } else {
            m->spin = func_800188d0(&m->frame.fwd) * 360.0f;
        }
        m->frame.up.x = 0.0f;
        m->frame.up.z = 0.0f;
        m->frame.up.y = 1.0f;
        obj->frame = &m->frame;
        m->axis.x = -m->vel.z;
        m->axis.y = 0.0f;
        m->axis.z = m->vel.x;
        if (m->axis.x == 0.0f && m->axis.z == 0.0f) {
            m->axis.x = 1.0f;
        }
        func_800188d0(&m->axis);
        m->gravity = 4.0f;
        m->drag = 0.0f;
        m->bounce = 0.5f;
        m->life = 2.0f;
        m->age = 0.0f;
        m->scale = p->scale * 0.05f;
        if (m->scale < 0.0f || (func_80003b60() & 3) == 0) {
            if (m->scale < 0.0f) {
                p->scale = -p->scale;
            }
            m->gravity = 0.0f;
            m->drag = 0.8f;
            m->inst = NULL;
            m->life = m->life * 0.5f;
        } else {
            m->inst = func_8004e714("debris1");
        }
        func_80035a54(D_8012a144[0], obj);
        m->smoke = func_80063f90(obj->id, obj->frame, (m->inst != NULL) ? p->smokeA : -p->smokeA, p->smokeB, p->scale);
        break;
    }
    case 2:
        if (m->inst != NULL) {
            func_8004f000(m->inst);
        }
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;
        Vec3f tmp;
        f32 hit[10];
        Quat q;

        if (m->life >= 0.0f) {
            m->life -= dt;
            if (m->life < 0.0f) {
                func_80036144(obj->id);
                return 1;
            }
        }
        m->age += dt;
        if (func_8005c7e0(m->frame.pos.x, m->frame.pos.z, &D_80128c28, hit) < m->frame.pos.y) {
            if (func_8005e338(m->frame.pos.x, m->frame.pos.z, NULL) == 1) {
                func_8006933c(&m->frame.pos, &m->frame.fwd, 0xFFFF, 0);
                m->life = 0.0f;
                return 1;
            }
            {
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
                    } else {
                        if (m->life < 0.0f) {
                            m->life += 1.0f;
                            if (m->life >= 0.0f) {
                                m->life = 0.0f;
                                return 1;
                            }
                        }
                        m->vel.x = (tmp.x - dot * hit[3]) * len;
                        m->vel.y = (tmp.y - dot * hit[4]) * len;
                        m->vel.z = (tmp.z - dot * hit[5]) * len;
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
        func_800184c0(&q, &m->axis, m->spin * dt);
        tmp = m->frame.fwd;
        func_8001721c(&q, &tmp, &m->frame.fwd);
        tmp = m->frame.up;
        func_8001721c(&q, &tmp, &m->frame.up);
        func_80051770(&m->frame);
        return 1;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;

        if (m->inst != NULL) {
            func_800513b0(&m->inst->local, &m->frame, m->scale);
            func_8004f4f0(args->view, m->inst, &m->frame, 1.0f);
        }
        break;
    }
    default:
        break;
    }
    return 1;
}
