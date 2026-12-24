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

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern s32 func_80039374(Vec3f *, Vec3f *, s32);
extern s32 func_800394e8(Vec3f *, Vec3f *, s32);

extern s16 D_80121840[];
extern s16 D_801218e0[];
extern s8 D_80121980[64][64];
extern s8 D_80122980[64][64];

void func_80039668(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, f32 arg3) {
    Vec3f e1;
    Vec3f e2;
    Vec3f n;
    Vec3f *v0 = arg0;
    Vec3f *v1 = arg1;
    Vec3f *v2 = arg2;
    f32 d;
    s32 zCount;
    s32 zStart;
    s32 zEnd;
    s32 z;

    while (v0->z > v1->z || v0->z > v2->z) {
        Vec3f *tmp = v0;
        v0 = v1;
        v1 = v2;
        v2 = tmp;
    }

    e1.x = v1->x - v0->x;
    e1.y = v1->y - v0->y;
    e1.z = v1->z - v0->z;
    e2.x = v2->x - v0->x;
    e2.y = v2->y - v0->y;
    e2.z = v2->z - v0->z;
    func_80013f98(&n, &e1, &e2);
    func_800188d0(&n);

    if ((f64)n.y < 0.2 && (f64)n.y > -0.2) {
        d = e1.z * e2.x - e1.x * e2.z;
        if (d < 0.0f) {
            d = -d;
        }
        if (d < 10.0f && d > -10.0f) {
            return;
        }
    }

    d = (-v0->x * n.x) + (-v0->y * n.y) + (-v0->z * n.z);

    if (v1->z > v2->z) {
        if (((v1->x - v0->x) / (v1->z - v0->z)) - ((v2->x - v0->x) / (v2->z - v0->z)) < 0.0f) {
            zCount = func_80039374(v0, v1, 0);
            func_800394e8(v2, v1, func_800394e8(v0, v2, 0));
        } else {
            zCount = func_80039374(v2, v1, func_80039374(v0, v2, 0));
            func_800394e8(v0, v1, 0);
        }
    } else {
        if (((v2->x - v0->x) / (v2->z - v0->z)) - ((v1->x - v0->x) / (v1->z - v0->z)) < 0.0f) {
            zCount = func_80039374(v0, v2, 0);
            func_800394e8(v1, v2, func_800394e8(v0, v1, 0));
        } else {
            zCount = func_80039374(v1, v2, func_80039374(v0, v1, 0));
            func_800394e8(v0, v2, 0);
        }
    }

    zStart = (s32)v0->z;
    zEnd = zStart + zCount;

    if (n.y > 0.0f) {
        s32 i = 0;
        for (z = zStart; z <= zEnd; z++, i++) {
            s32 x = D_80121840[i];
            s32 xEnd = D_801218e0[i];
            for (; x <= xEnd; x++) {
                f32 val = -d / n.y;
                if (n.x > 0.0f) val -= (n.x * (f32)(x + 1)) / n.y; else val -= (n.x * (f32)x) / n.y;
                if (n.z > 0.0f) val -= (n.z * (f32)(z + 1)) / n.y; else val -= (n.z * (f32)z) / n.y;
                val = (f32)(s32)(val * arg3);
                val = (val > 127.0f) ? 127.0f : ((val < -128.0f) ? -128.0f : val);
                D_80122980[z][x] = (s8)(s32)val;
            }
        }
    } else {
        s32 i = 0;
        for (z = zStart; z <= zEnd; z++, i++) {
            s32 x = D_80121840[i];
            s32 xEnd = D_801218e0[i];
            for (; x <= xEnd; x++) {
                f32 val = -d / n.y;
                if (n.x > 0.0f) val -= (n.x * (f32)(x + 1)) / n.y; else val -= (n.x * (f32)x) / n.y;
                if (n.z > 0.0f) val -= (n.z * (f32)(z + 1)) / n.y; else val -= (n.z * (f32)z) / n.y;
                val = (f32)(s32)(val * arg3);
                val = (val > 127.0f) ? 127.0f : ((val < -128.0f) ? -128.0f : val);
                D_80121980[z][x] = (s8)(s32)val;
            }
        }
    }
}
