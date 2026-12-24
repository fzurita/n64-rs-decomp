/* @rodata_f32 0x3f800000=ovl0_D_80099c3c */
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
} Vec3_800e2468;

typedef struct {
    Vec3_800e2468 pos;
    Vec3_800e2468 dir;
} Frame_800e2468;

typedef struct {
    u8 pad0[0x14];
    u16 flags;
} Node_800e2468;

typedef struct {
    f32 cosLimit;
    f32 range;
    u8 pad8[0x12];
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u8 unk20;
    u8 unk21;
} TargetInfo_800e2468;

typedef struct {
    u8 pad0[0x114];
    TargetInfo_800e2468 info;
    u8 pad138[0x60];
    u16 myId;
} Ai_800e2468;

extern f32 func_800188a4(Vec3_800e2468 *);
extern f32 func_80018960(Vec3_800e2468 *, Vec3_800e2468 *);
extern s32 func_80035ba0(u16, void *);
extern u16 func_80036ff8(u16, s32);
extern Node_800e2468 *func_8003750c(u16);
extern Frame_800e2468 *func_8003752c(u16);

static inline u8 Ai_InRangeXZ_800e2468(Frame_800e2468 *myFrame, f32 radius, f32 cosLimit, Frame_800e2468 *tgtFrame) {
    Vec3_800e2468 d;
    f32 dist2;
    f32 dot;
    f32 len;
    f32 cosA;

    d.x = tgtFrame->pos.x - myFrame->pos.x;
    d.y = tgtFrame->pos.y - myFrame->pos.y;
    d.z = tgtFrame->pos.z - myFrame->pos.z;
    dist2 = d.x * d.x + d.z * d.z;
    if (radius * radius < dist2) {
        return 0;
    }
    dot = func_80018960(&myFrame->dir, &d);
    len = func_800188a4(&myFrame->dir);
    cosA = dot / (len * func_800188a4(&d));
    if (dist2 < 1.0f && cosA >= 0.0f) {
        return 1;
    }
    if (cosA < cosLimit) {
        return 0;
    }
    return 1;
}

s32 ovl0_func_800e2468(Ai_800e2468 *arg0) {
    TargetInfo_800e2468 *s0 = &arg0->info;
    u16 id;

    if (s0->unk21 == 0 || s0->unk20 == 0 || s0->unk1C == 0xFFFF || s0->unk1E == 0xFFFF || s0->unk1A == 0xFFFF) {
        return 0;
    }
    id = func_80036ff8(s0->unk1C, 0);
    if (id == 0xFFFF || (func_8003750c(id)->flags & 0x10) != 0) {
        if (s0->unk20 == 1 && s0->unk1A != 0xFFFF) {
            if (func_80036ff8(s0->unk1C, 0) != 0xFFFF) {
                func_80035ba0(s0->unk1E, func_8003750c(s0->unk1E));
            }
            s0->unk1A = 0xFFFF;
            s0->unk1E = 0xFFFF;
            s0->unk20 = 0;
        }
        return 0;
    }
    {
        Frame_800e2468 *myFrame = func_8003752c(arg0->myId);
        Frame_800e2468 *tgtFrame = func_8003752c(id);

        return Ai_InRangeXZ_800e2468(myFrame, s0->range, s0->cosLimit, tgtFrame) == 1 ? 1 : 0;
    }
}
