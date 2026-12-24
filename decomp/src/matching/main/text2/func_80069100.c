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

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[3][3]; Vec3 t; } Mat43;
typedef struct { u8 pad_0[0x28]; Mat43 view; } Viewport;
typedef struct {
    Vec3 *pos;
    u8 *colA;
    u8 *colB;
    f32 size;
    u16 id;
    u16 pad;
} EmberParams;

extern Viewport *D_801298ec;
extern s32 D_80128c28;
extern f32 func_800188a4(Vec3 *);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern s16 func_80003b60(void);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_80068c3c(void);
extern void func_80067184(u16, Vec3 *, void *, u8 *, f32, f32, f32, f32);
extern void func_8006894c(Vec3 *, f32, f32);

void func_80069100(Vec3 *pos, f32 size) {
    EmberParams prm;
    u8 colA[4] = { 0x80, 0x30, 0x30, 0xFF };
    u8 colB[4] = { 0x7C, 0x22, 0x06, 0xFF };
    Vec3 p;
    Vec3 diff;
    Mat43 *v = &D_801298ec->view;
    f32 d;
    s32 n, i;

    diff.x = pos->x - v->t.x;
    diff.y = pos->y - v->t.y;
    diff.z = pos->z - v->t.z;
    d = func_800188a4(&diff) / 2.5f;
    size *= d;
    n = (d > 0.0f) ? (s32)(7.0f / d) : 1;
    if (n > 7) {
        n = 7;
    }
    p.x = pos->x;
    p.z = pos->z;
    p.y = func_8005c7e0(p.x, p.z, &D_80128c28, 0);
    prm.pos = &p;
    prm.id = 0xFFFF;
    prm.colA = colA;
    prm.colB = colB;
    for (i = 0; i < n; i++) {
        prm.size = size + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 1280.0f;
        if (prm.size <= 0.0f) {
            prm.size = 0.001f;
        }
        func_800373bc(func_80068c3c, &prm, 1, 10);
    }
    func_80067184(0x8002, &p, NULL, colA, 0.05f, 0.18f, 0.4f, 0.5f);
    func_8006894c(&p, 0.1f, 0.4f);
}
