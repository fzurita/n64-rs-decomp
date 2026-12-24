/* @rodata_f32 0x3e4ccccd=D_80033fb8,D_80033fdc */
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

typedef struct { s32 x, y, z; } Vec3i_8006ad68;
typedef struct { f32 x, y, z; } Vec3_8006ad68;
typedef struct { f32 x, y, z; f32 vx, vy, vz; } PosVel_8006ad68;
typedef struct { u32 f0; u16 type; u16 pad; PosVel_8006ad68 *pos; } Hit_8006ad68;
extern void func_80058ba0(void *, f32);
extern void func_80058c38(void *, f32, f32, s32);
extern void func_8006894c(void *, f32, f32);
extern s32 D_800fe610;
static inline void backtrack(PosVel_8006ad68 *src, Vec3_8006ad68 *out, f32 dt) {
    out->x = src->x - src->vx * dt;
    out->y = src->y - src->vy * dt;
    out->z = src->z - src->vz * dt;
}
void func_8006ad68(Hit_8006ad68 *arg0) {
    PosVel_8006ad68 *src = arg0->pos;
    if (src != NULL) {
        Vec3_8006ad68 pos;
        Vec3_8006ad68 unused;
        if (D_800fe610 == 0) {
            backtrack(src, &pos, 0.2f);
        } else {
            *(Vec3i_8006ad68 *)&pos = *(Vec3i_8006ad68 *)src;
        }
        switch (arg0->type) {
        case 8:
        case 9:
            break;
        case 12:
            func_80058c38(&pos, 0.4f, 0.8f, 0);
            break;
        case 10:
        case 11:
        case 13:
        case 14:
            func_80058ba0(&pos, 0.6f);
            break;
        default:
            func_8006894c(&pos, 0.05f, 0.2f);
            func_80058ba0(&pos, 0.2f);
            break;
        }
    }
}
