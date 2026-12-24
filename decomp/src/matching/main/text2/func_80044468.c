typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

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
    f32 x, y, z, w;
} Quat;

typedef struct {
    u8 pad0[0x10];
    Vec3f f10;
    u8 pad1C[0x30];
    Vec3f f4C;
    Vec3f f58;
    u8 pad64[0x10];
    Mtx3x4 *f74;
    u8 pad78[0x1C];
    f32 f94;
    u8 pad98[0x38];
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    f32 fE0;
} CamObj;

extern void func_80013e38(Mtx3x4 *, Vec3f *, Vec3f *);
extern void func_80013ef4(Mtx3x4 *, Vec3f *, Vec3f *);
extern f32 func_80017dc0(f32, f32);
extern void func_800182cc(Quat *, s32, f32);
extern void func_8001853c(Quat *, Quat *, Quat *);
extern void func_8001863c(Quat *, Mtx3x4 *);

void func_80044468(CamObj *arg0, f32 arg1) {
    Mtx3x4 mtx;
    Vec3f v40;
    Vec3f v50;
    Vec3f v60;
    Quat q1;
    Quat q2;
    Quat q3;

    mtx = *arg0->f74;
    v50 = arg0->f58;
    if (v50.x != 0.0f || v50.y != 0.0f || v50.z != 0.0f) {
        func_80013e38(&mtx, &v50, &v40);
        mtx.pos.x = v40.x;
        mtx.pos.y = v40.y;
        mtx.pos.z = v40.z;
    } else {
        v40.x = mtx.pos.x;
        v40.y = mtx.pos.y;
        v40.z = mtx.pos.z;
    }

    func_800182cc(&q1, 1, arg0->fD0);
    func_800182cc(&q2, 0, arg0->fE0);
    func_8001853c(&q1, &q2, &q3);
    func_8001863c(&q3, &mtx);

    arg0->f94 += arg0->fDC * arg1;
    if (arg0->f94 < 1.5f) {
        arg0->f94 = 1.5f;
        arg0->fDC = 0.0f;
    }

    v50.x = 0.0f;
    v50.y = 0.0f;
    v50.z = arg0->f94;
    func_80013ef4(&mtx, &v50, &v50);

    v60.x = arg0->f74->pos.x;
    v60.y = arg0->f74->pos.y;
    v60.z = arg0->f74->pos.z;
    v50.x += v60.x;
    v50.y += v60.y;
    v50.z += v60.z;

    arg0->f4C.x = v50.x;
    arg0->f4C.y = v50.y;
    arg0->f4C.z = v50.z;
    arg0->f10 = v50;

    arg0->fD0 += arg0->fD8 * arg1;
    arg0->fD0 = func_80017dc0(arg0->fD0 + 180.0f, 360.0f) - 180.0f;
}
