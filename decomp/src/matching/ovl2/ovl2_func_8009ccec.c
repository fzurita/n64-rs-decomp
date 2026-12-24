/* @rodata_f32 0x42800000=ovl2_D_80096800 0x3f800000=ovl2_D_80096804 0x40000000=ovl2_D_80096820 0x414ccccd=ovl2_D_80096824 0x41600000=ovl2_D_80096828 0x3b800000=ovl2_D_8009682c 0x3fa00000=ovl2_D_80096830 0x43a00000=ovl2_D_80096834 0x3f19999a=ovl2_D_80096838 0x3d99999a=ovl2_D_8009683c 0x3c000000=ovl2_D_80096840 0x41f00000=ovl2_D_80096844 0x422aaaab=ovl2_D_80096848 0x41cccccd=ovl2_D_8009684c 0x41e38e39=ovl2_D_80096850 0x40600000=ovl2_D_80096854 0x40800000=ovl2_D_80096858 0x3f000000=ovl2_D_8009685c 0x40400000=ovl2_D_80096860,ovl2_D_80096884 0x3eb33333=ovl2_D_80096864 0x3fc00000=ovl2_D_80096868,ovl2_D_80096878 0x3e4ccccd=ovl2_D_8009686c,ovl2_D_8009687c 0x3f8ccccd=ovl2_D_80096870 0x3fc90fdb=ovl2_D_80096874 0x3dcccccd=ovl2_D_80096880 0x3e99999a=ovl2_D_80096888 0x42c60000=ovl2_D_8009688c */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct CsNode {
    struct CsNode *next;
    struct CsNode *prev;
    struct CsNode *parent;
    struct CsNode *child;
    u8 pad10[0xC];
    u8 local[0x30];
} CsNode;

typedef struct {
    u8 pad0[0xC];
    CsNode nodes[1];
} ModelInst;

typedef struct {
    u16 state;
    u16 sub;
    Vec3 pos;
    Vec3 spread;
    f32 scaleBase;
    f32 scaleSpread;
    f32 life;
    f32 t;
    ModelInst *inst;
} CsMissile;

typedef struct {
    u8 r, g, b, a;
} Color4;

typedef struct {
    Color4 rgba;
    f32 intensity;
} CsFlashColor;

typedef struct {
    CsNode *root;
} HalView;

extern s16 func_80003b60(void);
extern void func_80007ff0(void *, s32, u32);
extern void c_memcpy(void *, const void *, u32);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017edc(void *, f32);
extern void func_800180f0(void *, f32, f32, f32);
extern f32 func_8002b2e0(f32);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern void func_80058ba0(Vec3 *, f32);
extern f32 func_8005ad34(f32);
extern void func_80066b2c(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void func_80066e00(Vec3 *, f32, f32);
extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
extern void func_80067184(s32, Vec3 *, Vec3 *, CsFlashColor *, f32, f32, f32, f32);
extern void func_800864bc(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void ovl2_func_8009d73c(u8, u8, Vec3 *, Vec3 *);

extern const Color4 ovl2_D_800962ac;
extern const char ovl2_D_800967e8[];
extern const Vec3 ovl2_D_800967f4;
extern CsMissile ovl2_D_800a1ce0[0x40];

static inline void find_free_missile(CsMissile *rec) {
    u32 k;
    for (k = 0; k < 0x40; k++) {
        if (ovl2_D_800a1ce0[k].state == 0) {
            c_memcpy(&ovl2_D_800a1ce0[k], rec, sizeof(CsMissile));
            return;
        }
    }
}

void ovl2_func_8009ccec(HalView *view, f32 dt) {
    Vec3 p;
    Vec3 at;
    Vec3 vel;
    Vec3 still;
    CsMissile rec;
    CsFlashColor color;
    Vec3 down;
    u32 i;

    func_80007ff0(&still, 0, sizeof(Vec3));
    for (i = 0; i < 0x40; i++) {
        CsMissile *m = &ovl2_D_800a1ce0[i];
        if (m->state != 0) {
            m->life -= dt;
            if (m->life < 0.0f) {
                m->life = 0.0f;
                m->state = 0;
            }
        }
        switch (m->state) {
        case 0:
            break;
        case 1:
            if ((func_80003b60() % (s32)m->sub) == 0) {
                p.x = m->pos.x + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.x));
                p.y = m->pos.y + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.y));
                p.z = m->pos.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.z));
                func_80058ba0(&p, m->scaleBase + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->scaleSpread)));
            }
            break;
        case 2: {
            u32 k;
            for (k = 0; k < 3; k++) {
                if (func_80003b60() & 1) {
                    f32 l = (m->life > 1.0f) ? 1.0f : m->life;
                    f32 spin, life, scale;
                    func_80066b2c(&at, &vel, 2.0f, 0x23, 0x60, -2);
                    func_80066e00(&vel, 2.0f, 8.0f);
                    spin = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f) + 14.0f;
                    life = ((((f32)(func_80003b60() & 0x7F) - 64.0f) / 256.0f) + 1.25f) * l;
                    scale = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f) + 0.6f;
                    func_80066e84(&m->pos, &vel, spin, life, scale);
                }
            }
            break;
        }
        case 3:
            m->spread.x += dt;
            if (m->spread.x > 0.075f) {
                u32 k;
                color.rgba = ovl2_D_800962ac;
                at.x = m->pos.x;
                at.y = m->pos.y;
                at.z = m->pos.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f * 30.0f);
                func_8005ad34(m->life / 3.5f);
                vel.x = 0.0f;
                vel.y = 1.0f;
                vel.z = 0.0f;
                func_80067184(2, &at, &vel, &color, 0.5f, 3.0f, 1.0f, 0.35f);
                for (k = 0; k < 8; k++) {
                    p.x = at.x + (((f32)(func_80003b60() & 0x7F) - 64.0f) / 42.666668f);
                    p.y = at.y;
                    p.z = at.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / 25.6f);
                    func_80058ba0(&p, (((f32)(func_80003b60() & 0x7F) - 64.0f) / 28.444445f) + 4.0f);
                }
                m->spread.x = 0.0f;
            }
            break;
        case 4:
            switch (m->sub) {
            case 0:
                m->inst = func_8004e714(ovl2_D_800967e8);
                m->t = 0.0f;
                m->sub = 1;
                at.x = m->pos.x;
                at.y = m->pos.y + 1.5f;
                at.z = m->pos.z;
                if (!(func_80003b60() & 1)) {
                    func_800864bc(NULL, &at, &still, 24.0f, 0.2f, 0, !(func_80003b60() & 1) ? 0x34 : 0x2F, 0x55, 0);
                }
                /* fallthrough */
            case 1:
                m->t += dt * 1.1f;
                at.x = m->pos.x;
                at.y = m->pos.y + func_8002b2e0((1.0f - m->t) * 1.5707964f) * 1.5f;
                at.z = m->pos.z;
                if (m->t > 1.0f) {
                    down = ovl2_D_800967f4;
                    ovl2_func_8009d73c(0, 6, &m->pos, &down);
                    if (!(func_80003b60() & 1)) {
                        func_800864bc(NULL, &at, &still, 24.0f, 0.2f, 0, 0xB, 0x78, 0);
                    }
                    m->t = 0.0f;
                    m->sub = 2;
                } else {
                    func_800180f0(m->inst->nodes[0].local, 0.1f, 0.1f, 0.1f);
                    func_80017edc(m->inst->nodes[0].local, 90.0f);
                    func_80017e4c(m->inst->nodes[0].local, at.x, at.y, at.z);
                    {
                        CsNode *n = &m->inst->nodes[0];
                        CsNode *oldRoot = view->root;
                        n->next = oldRoot;
                        if (oldRoot != NULL) {
                            m->inst->nodes[0].next->prev = &m->inst->nodes[0];
                        }
                        m->inst->nodes[0].prev = NULL;
                        view->root = &m->inst->nodes[0];
                    }
                }
                break;
            case 2:
                m->t += 1.0f;
                if (m->t > 3.0f) {
                    func_8004f000(m->inst);
                    m->life = 0.0f;
                }
                break;
            }
            break;
        case 5:
            m->t += dt;
            if (m->t > 0.3f) {
                rec.pos.x = m->pos.x + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.x));
                rec.pos.y = m->pos.y + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.y));
                rec.pos.z = m->pos.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.z));
                rec.sub = 0;
                rec.life = 99.0f;
                rec.t = 0.0f;
                rec.state = 4;
                find_free_missile(&rec);
                m->t = 0.0f;
            }
            break;
        }
    }
}
