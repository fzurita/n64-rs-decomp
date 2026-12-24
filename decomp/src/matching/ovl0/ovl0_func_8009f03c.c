/* @rodata_f32 0x3f800000=ovl0_D_800963e8 0x41700000=ovl0_D_800963ec 0x3e28f5c3=ovl0_D_800963f0 0x3f99999a=ovl0_D_800963f4 0x40c66666=ovl0_D_800963f8 */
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
typedef struct { f32 m[3][4]; } Mat34;
typedef struct {
    Vec3 pos;
    f32 padC;
    u8 mat10[0x18];
    Vec3 vel;
    u8 pad34[0xC];
    u8 sub40[0x28];
    u8 mat68[0x8C];
    u8 active;
    u8 padF5[3];
} LinkF8;
typedef struct { u8 active; u8 head; u8 count; } CableState;
typedef struct { s32 f0; u8 *cam; } Vp8;
extern void func_80013c14(void *, Mat34 *, void *);
extern void func_800180f0(Mat34 *, f32, f32, f32);
extern f32 func_800188a4(Vec3 *);
extern void func_8004f4f0(s32, void *, Vec3 *, f32);
extern LinkF8 *ovl0_D_800fd2d0;
extern CableState ovl0_D_800fd2d8;
extern Vp8 D_801298e8;
void ovl0_func_8009f03c(s32 *arg0) {
    CableState *tc = &ovl0_D_800fd2d8;
    s32 i;
    if (tc->active == 0) {
        return;
    }
    for (i = 0; i < tc->count; i++) {
        s32 idx = tc->head - i;
        if (idx < 0) {
            idx += 0x3C;
        }
        if (ovl0_D_800fd2d0[idx].active != 0) {
            LinkF8 *link = &ovl0_D_800fd2d0[idx];
            Mat34 mat;
            Vec3 d;
            Vec3 p;
            f32 scale;
            d.x = link->pos.x - *(f32 *)(D_801298e8.cam + 0x10);
            d.y = link->pos.y - *(f32 *)(D_801298e8.cam + 0x14);
            d.z = link->pos.z - *(f32 *)(D_801298e8.cam + 0x18);
            scale = (func_800188a4(&d) - 1.2f) * 6.2f;
            if (scale < 1.0f) {
                scale = 1.0f;
            } else if (scale > 15.0f) {
                scale = 15.0f;
            }
            p.x = link->pos.x + link->vel.x * 0.165f;
            p.y = link->pos.y + link->vel.y * 0.165f;
            p.z = link->pos.z + link->vel.z * 0.165f;
            func_800180f0(&mat, scale, scale, 1.0f);
            func_80013c14(link->mat10, &mat, link->mat68);
            func_8004f4f0(*arg0, link->sub40, &p, 0.33f);
        }
    }
}
