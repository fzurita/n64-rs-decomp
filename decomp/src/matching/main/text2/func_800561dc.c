/* @rodata_f32 0x40000000=D_80032310 */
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
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Iter;

typedef struct {
    u8 pad0[0x24];
    Vec3f dir;
} RaySrc;

typedef struct {
    u8 pad0[0xC];
    void *unkC;
} Entity;

typedef struct {
    u8 pad0[0x18];
    f32 dist;
} HitInfo;

extern u16 func_800362c4(Iter *);
extern u16 func_80036ff8(u16, Iter *);
extern Entity *func_8003750c(u16);
extern s32 func_8005f388(void *, RaySrc *, Vec3f *, HitInfo *);

u16 func_800561dc(RaySrc *arg0, f32 arg1, u16 arg2, u16 arg3, HitInfo *arg4) {
    Iter iter;
    Vec3f scaled;
    u16 cur;
    u16 best;
    f32 bestDist;

    scaled.x = arg0->dir.x * arg1;
    scaled.y = arg0->dir.y * arg1;
    best = 0xFFFF;
    bestDist = 2.0f;
    scaled.z = arg0->dir.z * arg1;
    for (cur = func_80036ff8(arg3, &iter); cur != 0xFFFF; cur = func_800362c4(&iter)) {
        if (arg2 == 0xFFFF || arg2 != cur) {
            void *col = func_8003750c(cur)->unkC;
            if (col != NULL && func_8005f388(col, arg0, &scaled, arg4) != 0) {
                if (arg4->dist < bestDist) {
                    bestDist = arg4->dist;
                    best = cur;
                }
            }
        }
    }
    return best;
}
