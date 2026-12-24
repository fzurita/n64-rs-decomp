/* @rodata_f32 0x3f800000=D_80033e44 0x40a00000=D_80033e48,D_80033e5c 0x42652ee1=D_80033e4c 0x42340000=D_80033e50,D_80033e54 0x41200000=D_80033e58 0x3e4ccccd=D_80033e60 0x3d4ccccd=D_80033e64 0x40000000=D_80033e68 0x3e19999a=D_80033e6c 0x3ecccccd=D_80033e70 0x43800000=D_80033e74 */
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
    u8 c[4];
} Color4;

typedef struct SprPrim SprPrim;
struct SprPrim {
    SprPrim *next;
    SprPrim *prev;
    s16 pos[3];
    u16 pad0E;
    u16 flags;
    u16 material;
    u8 pad14[8];
    f32 angle;
    f32 width;
    f32 height;
    s16 pivotX;
    s16 pivotY;
    Color4 rgba;
};

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    SprPrim spr;
    Color4 splashColour;
    f32 unk64;
    f32 age;
} SfxEmber;

typedef struct {
    Vec3f *pos;
    Color4 *colour;
    Color4 *splashColour;
    f32 size;
} SfxEmberParams;

typedef struct {
    u32 f00;
    SfxEmber *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;

typedef struct {
    f32 m[3][3];
    Vec3f pos;
} CamMtx;

typedef struct {
    u8 pad00[0x28];
    CamMtx view;
} CamView;

typedef struct {
    u8 pad00[0x20];
    SprPrim *prims;
} HalObject;

typedef struct {
    void *view;
    u8 pad04[0x14];
    Vec3f camPos;
    u8 pad24[0x24];
    HalObject *overlay;
} DrawMsgArgs;

typedef struct {
    Vec3f *vel;
    Vec3f *pos;
    Color4 *colour;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    u16 f1C;
    u16 f1E;
} WaterColParams;

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern u8 func_8001780c(void *, void *, Vec3f *, f32, void *);
extern f32 func_80017de4(f32);
extern void func_80018918(Vec3f *, Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_80051770(SfxEmber *);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern s32 func_800679c4(void *, u16, void *);

extern u16 *D_801217d8;
extern s32 D_80128c28;
extern CamView *D_801298ec;
extern u16 D_8012a144[1];
extern u8 D_8012b4e4;

static inline void spawn_water_col(Vec3f *pos, Color4 *colour, f32 r0, f32 r1, f32 a, f32 b, f32 life) {
    WaterColParams prm;
    f32 dims[3];

    if (D_8012b4e4 != 0) {
        dims[1] = a;
        dims[0] = r0;
        dims[2] = r0;
        prm.f1C = 0xFFFF;
        prm.f1E = 3;
        prm.pos = pos;
        prm.vel = (Vec3f *)dims;
        prm.f18 = b;
        prm.f10 = 1.0f / life;
        prm.f0C = r1 - r0;
        prm.colour = colour;
        func_800373bc(&func_800679c4, &prm, 1, 0xF);
    }
}

s32 func_80068c3c(GameObj *obj, u16 msg, void *data) {
    SfxEmber *m = obj->data;

    switch (msg) {
    case 1: {
        m->spr.flags = 0x201;
        m->spr.rgba = *((SfxEmberParams *)data)->colour;
        m->spr.pivotY = 0;
        m->spr.pivotX = 0;
        m->spr.width = ((SfxEmberParams *)data)->size;
        m->spr.height = ((SfxEmberParams *)data)->size;
        m->spr.angle = 0.0f;
        m->pos = *((SfxEmberParams *)data)->pos;
        m->age = 0.0f;
        m->splashColour = *((SfxEmberParams *)data)->splashColour;
        func_80066b2c(&m->up, &m->fwd, 0.0f, 0x32, 0, 0);
        m->up.x = 1.0f - m->fwd.x;
        m->up.y = 1.0f - m->fwd.y;
        m->up.z = 1.0f - m->fwd.z;
        func_80051770(m);
        m->vel = m->fwd;
        func_80066e00(&m->vel, 0.8f, 3.5f);
        m->unk64 = 0.0f;
        func_80035a54(D_8012a144[0], obj);
        return 1;
    }
    case 2:
        return 1;
    case 3: {
        Vec3f cr;
        Vec3f v = { 0.0f, -1.0f, 0.0f };
        f32 dt = *(f32 *)data;
        f32 angle;
        CamMtx *cam;

        m->pos.x += m->vel.x * dt;
        m->pos.y += m->vel.y * dt;
        m->pos.z += m->vel.z * dt;
        m->vel.y += dt * 5.0f;
        func_80018918(&m->fwd, &m->vel);
        angle = func_80017de4(func_80018960(&v, &m->fwd)) * 57.29578f;
        cam = &D_801298ec->view;
        v.x = m->pos.x - cam->pos.x;
        v.y = m->pos.y - cam->pos.y;
        v.z = m->pos.z - cam->pos.z;
        func_80013f98(&cr, &v, &m->fwd);
        if (cr.y >= 0.0f) {
            m->spr.angle = -angle + 45.0f;
        } else {
            m->spr.angle = angle + 45.0f;
        }
        if (m->vel.y > 0.0f) {
            m->age += dt * 10.0f;
            if (m->age > 5.0f) {
                m->age = 5.0f;
            }
        }
        angle = func_8005c7e0(m->pos.x, m->pos.z, &D_80128c28, NULL);
        if (angle < m->pos.y) {
            v.x = m->pos.x;
            v.y = angle - 0.2f;
            v.z = m->pos.z;
            spawn_water_col(&v, &m->splashColour, 0.05f, 0.2f, 0.2f, 0.4f, 0.5f);
            func_80036144(obj->id);
            return 1;
        }
        return 1;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        if (!func_8001780c(args->view, NULL, &m->pos, 1.0f, NULL)) {
            return 1;
        }
        m->spr.material = D_801217d8[(s32)m->age + 6];
        m->spr.pos[0] = (s16)(s32)((m->pos.x - args->camPos.x) * 256.0f);
        m->spr.pos[1] = (s16)(s32)((m->pos.y - args->camPos.y) * 256.0f);
        m->spr.pos[2] = (s16)(s32)((m->pos.z - args->camPos.z) * 256.0f);
        m->spr.next = args->overlay->prims;
        if (m->spr.next != NULL) {
            m->spr.next->prev = &m->spr;
        }
        m->spr.prev = NULL;
        args->overlay->prims = &m->spr;
        break;
    }
    default:
        break;
    }
    return 1;
}
