/* @rodata_f32 0x3f4ccccd=ovl0_D_80098374 */
/* @rodata_f32 0x3df5c28f=ovl0_D_80098378 */
/* @rodata_f32 0x3e4ccccd=ovl0_D_8009837c */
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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 raw[0x28];
} RayHit;

typedef struct {
    s32 a;
    s32 b;
} Iter;

typedef struct {
    u8 pad0[0xC];
    void *inst;
} ObjRef;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    u8 pad18[0x60 - 0x18];
    f32 speed;
    u8 pad64[0x72 - 0x64];
    u16 obj_id;
} VehicleObj;

extern u16 func_800362c4(Iter *);
extern u16 func_80036ff8(u16, Iter *);
extern ObjRef *func_8003750c(u16);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern s32 func_8005f388(void *, Vec3f *, Vec3f *, RayHit *);
extern s32 D_80128c28;
extern u16 D_8012a14c;

s32 ovl0_func_800c2ee0(VehicleObj *arg0) {
    RayHit hit;
    Vec3f p;
    Vec3f d;
    Iter iter;
    u16 id;
    void *inst;

    if (arg0->speed >= 0.0f) {
        p.x = arg0->pos.x + arg0->fwd.x;
        p.z = arg0->pos.z + arg0->fwd.z;
    } else {
        f32 nx = -arg0->fwd.x;
        p.x = arg0->pos.x + nx;
        { f32 nz = -arg0->fwd.z; p.z = arg0->pos.z + nz; }
    }
    if (func_8005c7e0(p.x, p.z, &D_80128c28, NULL) < 0.8f) {
        return 1;
    }
    p = arg0->pos;
    p.y -= 0.12f;
    d.x = arg0->fwd.x * 0.2f;
    d.y = arg0->fwd.y * 0.2f;
    d.z = arg0->fwd.z * 0.2f;
    if (arg0->speed < 0.0f) {
        d.x = -d.x;
        d.y = -d.y;
        d.z = -d.z;
    }
    for (id = func_80036ff8(D_8012a14c, &iter); id != 0xFFFF; id = func_800362c4(&iter)) {
        if (id != arg0->obj_id) {
            inst = func_8003750c(id)->inst;
            if (inst != NULL && func_8005f388(inst, &p, &d, &hit) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
