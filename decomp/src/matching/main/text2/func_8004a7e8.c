/* @rodata_f32 0x38d1b717=D_80031d0c 0x3f800000=D_80031d10 0x42652ee1=D_80031d14 */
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

typedef struct { u8 pad[0x24]; f32 x, y, z; } Obj_8004a7e8;
typedef struct { f32 x, y, z; } Vec3_8004a7e8;
extern f32 func_80016ce0(f32);
extern f32 func_80016e8c(f32, f32);
extern f32 func_800188a4(f32 *);
void func_8004a7e8(Obj_8004a7e8 *arg0, Obj_8004a7e8 *arg1, Vec3_8004a7e8 *arg2, f32 arg3) {
    f32 sp10[3];
    f32 len;
    f32 inv;
    sp10[0] = arg1->x - arg0->x;
    sp10[1] = arg1->y - arg0->y;
    sp10[2] = arg1->z - arg0->z;
    len = func_800188a4(sp10);
    arg2->z = arg3;
    if (len > 0.0001f) {
        inv = 1.0f / len;
        sp10[0] = inv * sp10[0];
        sp10[1] = inv * sp10[1];
        sp10[2] = inv * sp10[2];
        arg2->y = func_80016ce0(sp10[1]) * 57.29578f;
        arg2->x = func_80016e8c(-sp10[0], sp10[2]) * 57.29578f;
    }
}
