/* @rodata_f32 0x3a83126f=ovl0_D_800960f0 */
/* @rodata_f32 0x42652ee1=ovl0_D_800960f4 */
/* @rodata_f32 0x42b40000=ovl0_D_800960f8 */
/* @rodata_f32 0x42652ee1=ovl0_D_800960fc */
/* @rodata_f32 0x42b40000=ovl0_D_80096100 */
/* @rodata_f32 0x3a83126f=ovl0_D_80096104 */
/* @rodata_f32 0x42b40000=ovl0_D_80096108 */
/* @rodata_f32 0x3f800000=ovl0_D_8009610c */
/* @rodata_f32 0x42652ee1=ovl0_D_80096110 */
/* @rodata_f32 0x42b40000=ovl0_D_80096114 */
/* @rodata_f64 0x3f50624dd2f1a9fc=ovl0_D_80096118 */
/* @rodata_f32 0x3f800000=ovl0_D_80096120 */
/* @rodata_f32 0xbf800000=ovl0_D_80096124 */
/* @rodata_f32 0x43340000=ovl0_D_80096128 */
/* @rodata_f32 0x42652ee1=ovl0_D_8009612c */
/* @rodata_f32 0x42b40000=ovl0_D_80096130 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 func_800188a4(Vec3f *);
extern f32 func_80016ce0(f32);
extern f32 func_80018960(Vec3f *, Vec3f *);

void ovl0_func_8009ae20(f32 *mtx, Vec3f *pos, Vec3f *rot) {
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
    Vec3f proj;
    Vec3f perp;
    f32 len;
    f32 len2;
    f32 dot;

    pos->x = mtx[9];
    pos->y = mtx[10];
    pos->z = mtx[11];

    fwd.x = mtx[2];
    fwd.y = mtx[5];
    fwd.z = mtx[8];

    up.x = mtx[1];
    up.y = mtx[4];
    up.z = mtx[7];

    right.x = mtx[0];
    right.y = mtx[3];
    right.z = mtx[6];

    proj.x = fwd.x;
    proj.y = 0.0f;
    proj.z = fwd.z;
    len = func_800188a4(&proj);

    if (len < 0.001f) {
        dot = 90.0f - func_80016ce0(-right.x) * 57.29578f;
        if ((right.z > 0.0f) == (fwd.y > 0.0f)) {
            dot = -dot;
        }
        rot->z = dot;
        rot->x = 0.0f;
    } else {
        dot = 90.0f - func_80016ce0(proj.z / len) * 57.29578f;
        if (fwd.x > 0.0f) {
            dot = -dot;
        }
        rot->x = dot;
    }

    if (len < 0.001f) {
        rot->y = 90.0f;
    } else {
        dot = func_80018960(&proj, &fwd) / len;
        if (dot >= 1.0f) {
            rot->y = 0.0f;
        } else {
            dot = 90.0f - func_80016ce0(dot) * 57.29578f;
            rot->y = dot;
        }
    }

    if (fwd.y < 0.0f) {
        rot->y = -rot->y;
    }

    perp.x = proj.z;
    perp.y = 0.0f;
    perp.z = -proj.x;
    len2 = func_800188a4(&perp);

    if ((f64)len >= 0.001) {
        dot = func_80018960(&perp, &right) / len2;
        if (dot >= 1.0f) {
            rot->z = 0.0f;
        } else if (dot <= -1.0f) {
            rot->z = 180.0f;
        } else {
            rot->z = 90.0f - func_80016ce0(dot) * 57.29578f;
        }
        if (right.y > 0.0f) {
            rot->z = -rot->z;
        }
    }
}
