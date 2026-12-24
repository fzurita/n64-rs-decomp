/* @rodata_f32 0x400ccccd=ovl0_D_80098cf0 */
/* @rodata_f32 0x451c18fa=ovl0_D_80098cf4 */
/* @rodata_f32 0x4f000000=ovl0_D_80098cf8 */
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
    f32 q[4];
} Quat;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[8];
    void *unk38;
    u8 pad3C[0x84 - 0x3C];
    u16 unk84;
    u8 pad86;
    u8 state;
    u8 pad88[0x98 - 0x88];
    Vec3f axis;
    f32 ang_vel;
} FallingObj;

extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern s32 func_8005e338(f32, f32, void *);
extern u8 ovl0_func_800eb8f0(void *, f32, s32);
extern s32 D_80128c28;

void ovl0_func_800cc1a8(FallingObj *arg0, f32 arg1) {
    Quat q;
    Vec3f tmp;
    f32 ground_y;

    if (arg0->state == 2) {
        arg0->pos.x += arg0->vel.x * arg1;
        arg0->pos.y += arg0->vel.y * arg1;
        arg0->pos.z += arg0->vel.z * arg1;
        if (ovl0_func_800eb8f0(arg0->unk38, arg1, 100) == 1) {
            arg0->state = 3;
        }
        arg0->vel.y += arg1 * 2.2f;
        ground_y = func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, NULL);
        if (ground_y < arg0->pos.y) {
            arg0->pos.y = ground_y;
            arg0->state = (func_8005e338(arg0->pos.x, arg0->pos.z, &D_80128c28) == 0) ? 3 : 4;
        }
        func_800184c0(&q, &arg0->axis, -arg0->ang_vel);
        func_8001721c(&q, &arg0->fwd, &tmp);
        arg0->fwd = tmp;
        func_8001721c(&q, &arg0->up, &tmp);
        arg0->up = tmp;
        arg0->unk84 += (u32)(arg1 * 2497.561f);
        if (arg0->unk84 >= 0x4000) {
            arg0->unk84 = 0x3FFF;
        }
    }
}
