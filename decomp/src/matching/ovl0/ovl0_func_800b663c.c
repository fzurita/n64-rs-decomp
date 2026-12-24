/* @rodata_f32 0x3f000000=ovl0_D_800977d4,ovl0_D_800977e4 0x45800000=ovl0_D_800977d8,ovl0_D_800977e8,ovl0_D_800977fc,ovl0_D_80097808,ovl0_D_80097814 0x3c800000=ovl0_D_800977dc,ovl0_D_800977ec 0x4f000000=ovl0_D_800977e0,ovl0_D_800977f0,ovl0_D_80097800,ovl0_D_8009780c,ovl0_D_80097818 0xbec90fdb=ovl0_D_800977f4 0x3ee66666=ovl0_D_800977f8,ovl0_D_80097804,ovl0_D_80097810 0x40490fdb=ovl0_D_8009781c 0x3e000000=ovl0_D_80097820 0x3ec90fdb=ovl0_D_80097824 0x43520000=ovl0_D_80097828 */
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
    u8 pad0[0x14];
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    u8 pad20[3];
    u8 alpha;
} RadarTri;

typedef struct {
    u8 pad0[0x85C];
    s16 tile_x;
    s16 tile_z;
    u8 pad860[0xB18 - 0x860];
    RadarTri tris[8];
} RadarObj;

extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);

void ovl0_func_800b663c(RadarObj *arg0, Vec3f *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 fx;
    s32 cx;
    s32 cz;
    f32 s;
    f32 c;
    s16 px;
    s16 pz;
    s32 i;
    RadarTri *tris = arg0->tris;

    fx = arg1->x * 0.5f;
    fx = 2.0f * (fx - (f32)(s32)fx);
    cx = (((u32)(fx * 4096.0f * 0.015625f) + ((s16)(arg0->tile_x % 32) << 7)) & 0xFFF) | 0x1000;

    fx = arg1->z * 0.5f;
    fx = 2.0f * (fx - (f32)(s32)fx);
    cz = (((u32)(fx * 4096.0f * 0.015625f) + ((s16)(arg0->tile_z % 32) << 7)) & 0xFFF) | 0x1000;

    s = func_8002b2e0(-0.3926991f);
    c = func_80025000(-0.3926991f);
    px = (u32)((f32)cx + (s * arg3 + c * arg2) * 0.45f * 4096.0f);
    pz = (u32)((f32)cz - (-(c * arg3 - s * arg2) * 0.45f * 4096.0f));

    { u8 *tp = (u8 *)tris + 35;
    for (i = 0; i < 8; i++) {
        f32 ang;
        u32 nx;
        u32 nz;
        *(s16 *)(tp + i * 36 - 15) = cx;
        *(s16 *)(tp + i * 36 - 13) = cz;
        *(s16 *)(tp + i * 36 - 11) = px;
        *(s16 *)(tp + i * 36 - 9) = pz;
        ang = (2.0f * ((f32)(i + 1) * 3.1415927f) * 0.125f) - 0.3926991f;
        s = func_8002b2e0(ang);
        c = func_80025000(ang);
        nx = (u32)((f32)cx + (s * arg3 + c * arg2) * 0.45f * 4096.0f);
        px = nx;
        *(s16 *)(tp + i * 36 - 7) = nx;
        nz = (u32)((f32)cz - (-(c * arg3 - s * arg2) * 0.45f * 4096.0f));
        pz = nz;
        *(s16 *)(tp + i * 36 - 5) = nz;
        { u8 a = (u8)(u32)(arg4 * 210.0f); *(u8 *)(tp + i * 36) = a; }
    } }
}
