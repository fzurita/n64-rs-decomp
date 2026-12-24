/* @rodata_f32 0x44610000=D_80033fe8 0x3e4ccccd=D_80033fec 0x40800000=D_80033ff0 0x40200000=D_80033ff4 0x41400000=D_80033ff8 0x42800000=D_80033ffc,D_8003401c,D_80034030 0x42d55555=D_80034000 0x44200000=D_80034004 0x3a83126f=D_80034008 0x3ecccccd=D_8003400c 0x3fa66666=D_80034010 0x3f000000=D_80034014 0x3e99999a=D_80034018 0x3c800000=D_80034020,D_80034034 0x40400000=D_80034024,D_80034038 0x43a00000=D_80034028 0x3f4ccccd=D_8003402c */
/* @rodata_f64 0x3fe0000000000000=D_80034040 */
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
#include "f5_fpu_intrinsics.h"

extern f64 fabs(f64);

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u8 c[4];
} Color4;

typedef struct {
    f32 m[3][3];
    Vec3f t;
} CamMtx;

typedef struct {
    u8 pad00[0x28];
    CamMtx view;
} CamView;

typedef struct {
    u8 pad00[0x10];
    Vec3f pos;
} LevelActor;

typedef struct {
    u8 pad00[0x10];
    u32 numPoints;
    LevelActor **points;
} LevelActorTable;

typedef struct {
    Vec3f *pos;
    Color4 *colA;
    Color4 *colB;
    f32 size;
    u16 unk10;
} EmberParams;

extern s16 func_80003b60(void);
extern f32 func_800188a4(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_80058c7c(Vec3f *, f32, void *);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80067184(s32, Vec3f *, void *, Color4 *, f32, f32, f32, f32);
extern void func_8006894c(Vec3f *, f32, f32);
extern s32 func_80068c3c(void *, u16, void *);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);

extern s32 D_80121740;
extern f32 D_80121774;
extern LevelActorTable *D_801281a8;
extern s32 D_80128c28;
extern CamView *D_801298ec;
extern s32 D_8012a490;
extern f32 D_8012b454;

static inline f32 dist_to_cam(Vec3f *pos) {
    CamMtx *m = &D_801298ec->view;
    Vec3f diff;
    diff.x = pos->x - m->t.x;
    diff.y = pos->y - m->t.y;
    diff.z = pos->z - m->t.z;
    return func_800188a4(&diff);
}

void func_8006ae84(void) {
    Vec3f d;
    Vec3f camPos;
    Vec3f fwd;
    Vec3f vel;
    u8 cand[12];
    EmberParams prm;
    s32 count;
    u32 i;
    s32 cont;
    CamMtx *m;
    LevelActor *point;
    f32 dist;
    f32 size;
    s32 n;

    if (D_80121740 == 13 && D_80121774 > D_8012b454) {
        m = &D_801298ec->view;
        camPos.x = m->t.x;
        camPos.y = m->t.y;
        camPos.z = m->t.z;
        fwd.x = m->m[0][2];
        fwd.y = m->m[1][2];
        fwd.z = m->m[2][2];
        i = 0;
        count = 0;
        do {
            f32 distSq;
            if (i >= D_801281a8->numPoints) {
                break;
            }
            point = D_801281a8->points[i];
            d.x = point->pos.x - camPos.x;
            d.y = point->pos.y - camPos.y;
            d.z = point->pos.z - camPos.z;
            distSq = d.x * d.x + d.y * d.y + d.z * d.z;
            if (distSq < 900.0f) {
                f32 len = sqrtf(distSq);
                if (len > 0.0f && func_80018960(&fwd, &d) / len >= 0.0f) {
                    cand[count] = i;
                    count++;
                }
            }
            i++;
        } while ((1U ^ (((u32)cand << 1) & 1U)) != 0);
        if (count != 0) {
            Color4 colA = { { 0xF2, 0x90, 0x90, 0xFF } };
            Color4 colB = { { 0xA6, 0x39, 0x1C, 0xFF } };
            Vec3f pos;
            Vec3f epos;

            point = D_801281a8->points[cand[func_80003b60() % count]];
            size = 0.2f;
            dist = dist_to_cam(&point->pos);
            if (dist > 4.0f) {
                dist = 4.0f;
            }
            dist /= 2.5f;
            size *= dist;
            n = (dist > 0.0f) ? (s32)(12.0f / dist) : 1;
            if (n >= 8) {
                n = 12;
            }
            pos.x = point->pos.x;
            pos.z = point->pos.z;
            pos.y = func_8005c7e0(pos.x, pos.z, &D_80128c28, NULL);
            prm.unk10 = 0xFFFF;
            prm.colA = &colA;
            prm.colB = &colB;
            prm.pos = &epos;
            epos.y = pos.y;
            for (i = 0; (s32)i < n; i++) {
                epos.x = pos.x + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 106.666664f;
                epos.z = pos.z + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 106.666664f;
                prm.size = size + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 640.0f;
                if (prm.size <= 0.0f) {
                    prm.size = 0.001f;
                }
                func_800373bc(&func_80068c3c, &prm, 1, 10);
            }
            func_80067184(0x8002, &pos, NULL, &colA, 0.4f, 1.3f, 0.4f, 0.5f);
            pos.y -= 0.3f;
            func_8006894c(&pos, 0.2f, 0.4f);
            func_80058c7c(&pos, 2.5f, &D_8012a490);
            if (func_80003b60() & 3) {
                f32 life;
                f32 scale;
                func_80066b2c(&fwd, &vel, 0.6f, 40, 0, 0);
                pos.x += fwd.x;
                pos.y += fwd.y;
                pos.z += fwd.z;
                func_80066e00(&vel, 0.5f, 1.5f);
                life = -(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f + 3.0f);
                scale = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f + 0.8f;
                func_80066e84(&pos, &vel, 10.0f, life, scale);
            }
            fwd.x = fwd.y = fwd.z = 0.0f;
            func_800864bc(NULL, &pos, &fwd, 18.0f, 0.5f, 0, 124, 90, 20);
            D_8012b454 = (f32)((f64)D_80121774 + (fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f)) + 0.5) / (f64)((f32)count / 3.0f));
        } else {
            D_8012b454 = D_80121774;
        }
    }
}
