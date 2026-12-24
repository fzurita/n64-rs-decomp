/* @rodata_f32 0x40c90fdb=ovl1_D_8009989c 0x3ddddc88=ovl1_D_800998a0 0x41e80000=ovl1_D_800998a4 0x3f800000=ovl1_D_800998a8 0x42a00000=ovl1_D_800998ac 0xbf000000=ovl1_D_800998b0 0x3f000000=ovl1_D_800998b4 */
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

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct RingObj {
    u8 pad00[0xA4];
    u32 flags;
    u8 padA8[0xD78];
    Vec3 verts[116];
    Vec3 norms[29];
} RingObj;

extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern void func_800188d0(Vec3 *);
extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
extern s16 func_80079e58(s32, u8);
extern u8 *ovl1_D_800bdfe4;

void ovl1_func_800b47d4(RingObj *obj, u8 idx, f32 scale) {
    Vec3 fwd;
    Vec3 up;
    Vec3 right;
    f32 angle;
    f32 w;
    f32 cx;
    f32 sz;
    s32 i;
    s32 j;
    s32 vi;

    angle = ((f32)idx * 6.2831855f) / 29.0f - 0.108330786f;
    w = (f32)func_80079e58(5, ovl1_D_800bdfe4[idx]);
    cx = 2.0f * func_80025000(angle);
    sz = 2.0f * func_8002b2e0(angle);

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fwd.x = cx;
    fwd.y = 0.0f;
    fwd.z = sz;
    func_800188d0(&fwd);
    func_80013f98(&right, &fwd, &up);
    w /= 80.0f;
    right.x *= w;
    right.y *= w;
    right.z *= w;

    vi = idx * 4;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 2; i++) {
            f32 rx = right.x;
            f32 rz;
            if (i == 0) {
                rx = -rx;
            }
            obj->verts[vi].x = cx + (rx * scale);
            do { obj->verts[vi].y = (((f32)j + -0.5f) * 0.5f) * scale; } while (0);
            rz = right.z;
            if (i == 0) {
                rz = -rz;
            }
            obj->verts[vi].z = sz + (rz * scale);
            do { vi += 1; } while (0);
        }
    }

    obj->norms[idx].x = -cx;
    obj->norms[idx].y = 0.0f;
    obj->norms[idx].z = -sz;
    func_800188d0(&obj->norms[idx]);
    obj->flags |= 0x40;
}
