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

typedef struct Light {
    u8 pad_0[0x8];
    u8 type;
    u8 pad_9[3];
    f32 pos[3];
    f32 dir[3];
    u8 pad_24[0xC];
    f32 radius;
    f32 cone_angle;
    f32 xform_pos[3];
    f32 xform_dir[3];
    f32 xform_radius;
    f32 cos_half_cone;
} Light;

extern void func_80013e38(void *, f32 *, f32 *);
extern void func_80013ef4(void *, f32 *, f32 *);
extern f32 func_800188a4(f32 *);
extern f32 func_800188d0(f32 *);
extern f32 func_80025000(f32);

void func_8000b4c8(Light *arg0, void *arg1) {
    f32 sp10[3];
    f32 sp20[3];
    switch (arg0->type) {
    case 1:
        func_80013ef4(arg1, arg0->dir, arg0->xform_dir);
        func_800188d0(arg0->xform_dir);
        return;
    case 2:
        func_80013e38(arg1, arg0->pos, arg0->xform_pos);
        if (arg0->radius != 0.0f) {
            sp10[0] = arg0->radius;
            sp10[2] = 0.0f;
            sp10[1] = 0.0f;
            func_80013ef4(arg1, sp10, sp20);
            arg0->xform_radius = func_800188a4(sp20);
        }
        return;
    case 3:
        func_80013e38(arg1, arg0->pos, arg0->xform_pos);
        func_80013ef4(arg1, arg0->dir, arg0->xform_dir);
        func_800188d0(arg0->xform_dir);
        if (arg0->radius != 0.0f) {
            sp10[0] = arg0->radius;
            sp10[2] = 0.0f;
            sp10[1] = 0.0f;
            func_80013ef4(arg1, sp10, sp20);
            arg0->xform_radius = func_800188a4(sp20);
        }
        arg0->cos_half_cone = func_80025000(arg0->cone_angle * 0.017453292f * 0.5f);
        break;
    }
}
