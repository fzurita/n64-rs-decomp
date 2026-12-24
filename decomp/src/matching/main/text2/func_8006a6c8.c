/* @rodata_f32 0x3f000000=D_80033f84,D_80033f90,D_80033f9c,D_80033fa8,D_80033fac 0x42800000=D_80033f88,D_80033f94,D_80033fa0,D_80033fb0 0xbf000000=D_80033f8c,D_80033f98,D_80033fa4 */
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
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ObjFrame;

typedef struct {
    u8 pad00[0x4C];
    Vec3f pos;
} CamView;

extern s32 func_80003b60(void);
extern void func_80013e38(HalMatrix *, Vec3f *, Vec3f *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern f32 func_800188a4(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern ObjFrame *func_8003752c(u16);
extern void func_800513b0(HalMatrix *, ObjFrame *, f32);
extern void func_80069674(u16, Vec3f *, Vec3f *);

extern CamView *D_801298ec;

#define RAND_AXIS(half, sc) (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / ((half) * 0.5f * (sc))))

void func_8006a6c8(u16 objId, Vec3f *outWorld, Vec3f *outLocal, f32 scale) {
    Vec3f v;
    Vec3f p;
    Vec3f center;
    HalMatrix fm;
    CamView *cam = D_801298ec;
    ObjFrame *f = func_8003752c(objId);
    f32 dotFwd, dotUp, dotRight;

    v.x = f->pos.x - cam->pos.x;
    v.y = f->pos.y - cam->pos.y;
    v.z = f->pos.z - cam->pos.z;
    dotFwd = func_800188a4(&v);
    if (dotFwd == 0.0f) {
        *outWorld = f->pos;
        return;
    }
    v.x /= dotFwd;
    v.y /= dotFwd;
    v.z /= dotFwd;
    dotFwd = func_80018960(&f->fwd, &v);
    dotUp = func_80018960(&f->up, &v);
    func_80013f98(&p, &f->up, &f->fwd);
    dotRight = func_80018960(&p, &v);
    func_80069674(objId, &v, &center);
    switch ((s16)((s16)func_80003b60() % 3)) {
    case 0:
        p.x = RAND_AXIS(v.x, scale);
        p.y = RAND_AXIS(v.y, scale);
        if (dotFwd >= 0.0f) {
            p.z = v.z * -0.5f * scale;
        } else {
            p.z = v.z * 0.5f * scale;
        }
        break;
    case 1:
        p.x = RAND_AXIS(v.x, scale);
        if (dotUp >= 0.0f) {
            p.y = v.y * -0.5f * scale;
        } else {
            p.y = v.y * 0.5f * scale;
        }
        p.z = RAND_AXIS(v.z, scale);
        break;
    case 2:
        if (dotRight >= 0.0f) {
            p.x = v.x * -0.5f * scale;
        } else {
            p.x = v.x * 0.5f * scale;
        }
        p.y = RAND_AXIS(v.y, scale);
        p.z = RAND_AXIS(v.z, scale);
        break;
    }
    p.x = center.x + p.x;
    p.y = center.y + p.y;
    p.z = center.z + p.z;
    if (outLocal != NULL) {
        *outLocal = p;
    }
    func_800513b0(&fm, f, 1.0f);
    func_80013e38(&fm, &p, outWorld);
}
