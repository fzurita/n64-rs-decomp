/* @rodata_base_mod8 4 */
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
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    u8 pad24[0x27C];
} Slot2A0;

typedef struct {
    u8 pad0[4];
    Vec3f pos;
    Vec3f fwd;
    u8 pad1C[0x9C];
    s32 unkB8;
    u8 padBC[0x1C];
    f32 unkD8;
    u8 padDC[0xA4];
    u16 unk180;
} CraftF8A4;

extern f32 ovl0_D_800fd380;
extern f32 ovl0_D_800fd384;
extern f32 ovl0_D_800fd388;
extern f32 ovl0_D_800fd38c;
extern Slot2A0 D_80128bdc[];
extern Vec3f D_801288b8;

extern f32 func_80018960(Vec3f *, Vec3f *);
extern f32 func_80016ce0(f32);
extern f32 fabsf(f32);
extern void ovl0_func_8009b62c(Vec3f *);

void ovl0_func_8009f8a4(CraftF8A4 *arg0, f32 arg1) {
    Vec3f v1;
    Vec3f v2;
    Vec3f *pos;
    Slot2A0 *slot;
    f32 dist;
    f32 dot;
    f32 ang;
    f32 cross;

    pos = &arg0->pos;
    dist = 0.0f;
    if (pos->x < ovl0_D_800fd380) {
        dist = ovl0_D_800fd380 - pos->x;
    }
    if (pos->x > ovl0_D_800fd384) {
        dist = pos->x - ovl0_D_800fd384;
    }
    if (pos->z < ovl0_D_800fd388) {
        dist = ovl0_D_800fd388 - pos->z;
    }
    if (pos->z > ovl0_D_800fd38c) {
        dist = pos->z - ovl0_D_800fd38c;
    }

    slot = &D_80128bdc[arg0->unkB8];
    v1.x = slot->unk0[0];
    v1.y = slot->unkC[0];
    v1.z = slot->unk18[0];

    v2.x = 0.0f;
    v2.z = 0.0f;
    v2.y = -1.0f;

    dot = func_80018960(&v1, &v2);
    {
        f32 tmp = func_80016ce0(dot) * 57.295780181884766f;
        do {
            do {
                ang = fabsf(tmp);
            } while (0);
        } while (0);
    }

    if (dist > 0.0f) {
        arg0->unk180 |= 2;
        v1.x = D_801288b8.x - pos->x;
        v1.y = D_801288b8.y - pos->y;
        v1.z = D_801288b8.z - pos->z;
        v1.y = 0.0f;
        ovl0_func_8009b62c(&v1);
        v2 = arg0->fwd;
        v2.y = 0.0f;
        ovl0_func_8009b62c(&v2);
        dot = func_80018960(&v2, &v1);
        cross = v1.x * v2.z - v1.z * v2.x;
        if (dot < 0.9961946f && ang < 10.0f) {
            f32 diff = 90.0f - func_80016ce0(dot) * 57.295780181884766f;
            if (cross < 0.0f) {
                arg0->unkD8 = diff * arg1;
            } else {
                arg0->unkD8 = -(diff * arg1);
            }
        }
    } else {
        arg0->unk180 &= ~2;
    }
}
