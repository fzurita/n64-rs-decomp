typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mtx3x4;

typedef struct {
    u16 flags;
    u16 type;
    u16 mode;
    u16 pad6;
    s32 slot;
    s32 vp;
    Vec3f pos;
    Vec3f euler;
    Mtx3x4 view;
    u8 pad58[0x60];
    f32 groundClearance;
} ShipObj;

typedef struct {
    u8 pad0[4];
    ShipObj *cam;
    u8 pad8[0x10];
    s32 width;
    s32 height;
    u8 pad20[8];
    f32 fovDeg;
    f32 zNear;
    u8 pad30[0x114];
} Viewport;

typedef struct {
    Vec3f pos;
    u8 padC[0x1C];
} WorldHit;

extern void func_80013e38(Mtx3x4 *, Vec3f *, Vec3f *);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern f32 func_8005c7e0(f32, f32, void *, Vec3f *);
extern s32 func_8005d7a0(Vec3f *, Vec3f *, void *, WorldHit *);
extern void func_8009b62c(Vec3f *);
extern void func_8009b6bc(Vec3f *, Vec3f *, f32, Vec3f *);

extern s32 D_80121740;
extern s32 D_80128c28;
extern Viewport D_801298e8[];

void func_800440d0(ShipObj *arg0) {
    Viewport *v = &D_801298e8[arg0->vp];
    WorldHit hit;
    Vec3f c;
    Vec3f corner[4];
    WorldHit groundHit;
    Vec3f diff;
    f32 d;
    s32 i;
    f32 groundY;
    f32 dy;

    if (D_80121740 == 10 || v->cam->mode == 3) {
        return;
    }
    if (arg0->flags & 0x20) {
        if (arg0->mode == 3) {
            return;
        }
    } else {
        if (arg0 == v->cam) {

            c.x = (f32)((f64)(f32)(-v->width) * 0.5 * (240.0 / (f64)v->height));
            c.y = (f32)((f64)(f32)(-v->height) * 0.5 * (240.0 / (f64)v->height));
            d = ((v->fovDeg + 2.0f) * 0.5f * 3.1415927f) / 180.0f;
            c.z = 120.0f / (__sinf(d) / __cosf(d));
            d = 2.0f * v->zNear;
            func_800188d0(&c);
            c.x *= d;
            c.y *= d;
            c.z *= d;
            func_80013e38(&arg0->view, &c, &corner[0]);
            c.x = -c.x;
            func_80013e38(&arg0->view, &c, &corner[1]);
            c.y = -c.y;
            func_80013e38(&arg0->view, &c, &corner[2]);
            c.x = -c.x;
            func_80013e38(&arg0->view, &c, &corner[3]);
            for (i = 0; i < 3; i++) {
                c.x = (&corner[i])->x - arg0->pos.x;
                c.y = (&corner[i])->y - arg0->pos.y;
                c.z = (&corner[i])->z - arg0->pos.z;
                if (func_8005d7a0(&arg0->pos, &c, &D_80128c28, &hit) != 0) {
                    func_8009b62c(&c);
                    c.x = -c.x;
                    c.y = -c.y;
                    c.z = -c.z;
                    func_8009b6bc(&arg0->pos, &hit.pos, d, &c);
                    arg0->view.pos.x = arg0->pos.x;
                    arg0->view.pos.y = arg0->pos.y;
                    arg0->view.pos.z = arg0->pos.z;
                }
            }
        }
        if (D_80121740 == 10 || arg0->mode == 3) {
            return;
        }
    }

    {

        groundY = func_8005c7e0(arg0->view.pos.x, arg0->view.pos.z, &D_80128c28, &groundHit.pos);
        dy = groundY - arg0->view.pos.y;
        diff.x = arg0->pos.x - groundHit.pos.x;
        diff.y = arg0->pos.y - groundHit.pos.y;
        diff.z = arg0->pos.z - groundHit.pos.z;
        func_800188a4(&diff);
        if (dy < arg0->groundClearance) {
            f32 newY = groundHit.pos.y - arg0->groundClearance;
            arg0->view.pos.y = newY;
            arg0->pos.y = newY;
        }
    }
}
