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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f t;
} Matrix;

typedef struct {
    u8 pad0[0x28];
    Matrix view;
} ViewCam;

typedef struct {
    u8 pad0[0x14];
    Vec3f origin;
} TerrainInfo;

typedef struct {
    u8 pad0[0x20];
    u8 patch;
} TileObj;

typedef struct {
    u8 pad0[0x14];
    TileObj *tile;
} VisibleTile;

extern void func_800406d4(void);
extern f32 __sinf(f32);
extern f32 __cosf(f32);
extern void func_800188d0(Vec3f *);
extern void func_80013e38(Matrix *, Vec3f *, Vec3f *);
extern void func_80039c3c(Vec3f *);
extern VisibleTile *func_80039f20(Vec3f *, Vec3f *);
extern void func_8003a54c(VisibleTile *, void **);

extern f32 D_80091f7c;
extern f32 D_80091f80;
extern Vec3f D_801217e0[5];
extern f32 D_80121820;
extern TerrainInfo D_80127990;
extern void *D_80128620;
extern s32 D_80128630;
extern void *D_80128638[2];
extern s32 D_80128644;
extern s32 D_8012946c;
extern ViewCam *D_801298ec;

void *func_8003ab80(Vec3f *centre, void **nearList, f32 fovDeg) {
    Matrix m;
    Vec3f v;
    Matrix *cam = &D_801298ec->view;
    f32 halfFov;
    f32 rad;
    VisibleTile *list;

    func_800406d4();
    D_80128644 = D_80128630;
    D_80128620 = D_80128638[D_8012946c & 1];

    D_801217e0[0].x = (cam->t.x - D_80127990.origin.x) * 0.5f;
    D_801217e0[0].y = (cam->t.y - D_80127990.origin.y) * 0.5f;
    D_801217e0[0].z = (cam->t.z - D_80127990.origin.z) * 0.5f;

    v.x = -4.0f * D_80121820;
    v.y = -3.0f;
    halfFov = (fovDeg + 4.0f) * 0.5f;
    rad = (halfFov * 3.1415927f) / 180.0f;
    rad = __sinf(rad) / __cosf(rad);
    v.z = 3.0f / rad;
    D_80091f80 = (D_80091f7c * D_80121820) / __sinf(((90.0f - halfFov) * 3.1415927f) / 180.0f);
    func_800188d0(&v);
    v.x *= D_80091f80;
    v.y *= D_80091f80;
    v.z *= D_80091f80;

    m = *cam;
    m.t.x = D_801217e0[0].x;
    m.t.y = D_801217e0[0].y;
    m.t.z = D_801217e0[0].z;
    func_80013e38(&m, &v, &D_801217e0[1]);
    v.x = -v.x;
    func_80013e38(&m, &v, &D_801217e0[2]);
    v.y = -v.y;
    func_80013e38(&m, &v, &D_801217e0[3]);
    v.x = -v.x;
    func_80013e38(&m, &v, &D_801217e0[4]);

    centre->x = (f32)(s32)(D_801217e0[0].x + D_80127990.origin.x * 0.5f) * 2.0f;
    centre->z = (f32)(s32)(D_801217e0[0].z + D_80127990.origin.z * 0.5f) * 2.0f;
    centre->y = D_80127990.origin.y;
    func_80039c3c(D_801217e0);
    list = func_80039f20(D_801217e0, centre);
    if (list == NULL) {
        return NULL;
    }
    func_8003a54c(list, nearList);
    return &list->tile->patch;
}
