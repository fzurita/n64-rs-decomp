/* @rodata_f32 0x3f800000=D_800339a0,D_800339b0,D_800339b8,D_800339c0,D_800339d0,D_800339d8 0x44200000=D_800339a4 0x437f0000=D_800339a8 0x4f000000=D_800339ac 0x41a00000=D_800339b4 0x40c00000=D_800339bc 0x40490fdb=D_800339c4,D_800339d4,D_800339dc 0x3f000000=D_800339c8,D_800339cc */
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
    f32 m[3][4];
} HalMatrix;

typedef struct {
    f32 f[9];
    Vec3f scale;
} ScaledFrame;

typedef struct {
    u8 c[4];
} Color4;

typedef struct {
    u8 pad00[0x28];
    HalMatrix local;
    u8 node1[0x0C];
    u32 flags;
} ModelInst;

typedef struct {
    ModelInst *inst;
    ScaledFrame frame;
    Color4 tint;
    u32 type;
    f32 size;
    f32 growth;
    f32 left;
    f32 rate;
    f32 spinSpeed;
    f32 spin;
} SfxShockwave;

typedef struct {
    ScaledFrame *frame;
    Color4 *colour;
    u32 type;
    f32 size;
    f32 endSize;
    f32 life;
} SfxShockwaveParams;

typedef struct {
    u32 f00;
    SfxShockwave *data;
    ScaledFrame *frame;
    u8 pad0C[0x0A];
    u16 id;
} GameObj;

extern void func_80013c14(HalMatrix *, HalMatrix *, HalMatrix *);
extern void func_800181b4(HalMatrix *, f32);
extern f32 __sinf(f32);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern ModelInst *func_8004eb9c(void *);
extern void func_8004edac(ModelInst *, Color4 *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, ScaledFrame *, f32);
extern void func_80050e04(void *, u16, u16);
extern void func_80051484(HalMatrix *, ScaledFrame *, Vec3f *);

extern void *D_80093c90[];
extern u16 D_8012a144;
extern u16 D_8012a440[];
extern u16 D_8012a4d0[];

s32 func_80064770(GameObj *obj, u16 msg, void *data) {
    SfxShockwave *m = obj->data;

    switch (msg) {
    case 1: {
        m->frame = *((SfxShockwaveParams *)data)->frame;
        obj->frame = &m->frame;
        m->type = ((SfxShockwaveParams *)data)->type;
        m->inst = func_8004eb9c(D_80093c90[m->type & 0xFF]);
        m->inst->flags = (m->inst->flags & 0xF03FFFFFU) | 0x09000000U;
        m->size = ((SfxShockwaveParams *)data)->size;
        m->growth = ((SfxShockwaveParams *)data)->endSize - ((SfxShockwaveParams *)data)->size;
        m->left = 1.0f;
        m->spinSpeed = 640.0f;
        m->spin = 0.0f;
        m->rate = 1.0f / ((SfxShockwaveParams *)data)->life;
        if (((SfxShockwaveParams *)data)->colour == NULL) {
            m->tint.c[0] = 0xFF;
            m->tint.c[1] = 0xFF;
            m->tint.c[2] = 0xFF;
        } else {
            m->tint = *((SfxShockwaveParams *)data)->colour;
        }
        func_80035a54(D_8012a144, obj);
        return 1;
    }
    case 2:
        func_8004f000(m->inst);
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;
        m->left -= dt * m->rate;
        if (m->left <= 0.0f) {
            func_80036144(obj->id);
            return 1;
        }
        m->spin += m->spinSpeed * dt;
        break;
    }
    case 4: {
        void **args = (void **)data;
        f32 s;
        Vec3f scale;
        HalMatrix rot;

        m->tint.c[3] = (u8)(u32)(m->left * 255.0f);
        func_8004edac(m->inst, &m->tint);
        if ((m->type & 0xFF) == 2) {
            func_80050e04(m->inst->node1, 0xFFFF, D_8012a440[(s32)((1.0f - m->left) * 20.0f)]);
        } else if ((m->type & 0xFF) == 3) {
            func_80050e04(m->inst->node1, 0xFFFF, D_8012a4d0[(s32)((1.0f - m->left) * 6.0f)]);
        }
        if (!(m->type & 0x8000)) {
            s = m->size + __sinf((1.0f - m->left) * 3.1415927f * 0.5f) * m->growth;
        } else if (m->left > 0.5f) {
            s = m->size + __sinf((1.0f - m->left) * 3.1415927f) * m->growth;
        } else {
            s = __sinf((1.0f - m->left) * 3.1415927f) * (m->size + m->growth);
        }
        scale.x = m->frame.scale.x * s;
        scale.y = m->frame.scale.y * s;
        scale.z = m->frame.scale.z * s;
        func_80051484(&m->inst->local, &m->frame, &scale);
        func_800181b4(&rot, m->spin);
        func_80013c14(&m->inst->local, &rot, &m->inst->local);
        func_8004f4f0(args[0], m->inst, &m->frame, s * 2.0f);
        break;
    }
    default:
        return 1;
    }
    return 1;
}
