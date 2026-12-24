/* @rodata_f32 0x3eb56ad6=ovl0_D_80099cb4 0x42800000=ovl0_D_80099cb8 */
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
} Vec3_800e48b4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat_800e48b4;

typedef struct {
    Vec3_800e48b4 pos;
    Vec3_800e48b4 dir;
    Vec3_800e48b4 up;
} Frame_800e48b4;

typedef struct {
    u8 pad0[0x162];
    s8 unk162;
} Obj_800e48b4;

extern s32 func_80003b60(void);
extern void func_80013f98(Vec3_800e48b4 *, Vec3_800e48b4 *, Vec3_800e48b4 *);
extern void func_8001721c(Quat_800e48b4 *, Vec3_800e48b4 *, Vec3_800e48b4 *);
extern void func_800184c0(Quat_800e48b4 *, Vec3_800e48b4 *, f32);
extern void func_8001853c(Quat_800e48b4 *, Quat_800e48b4 *, Quat_800e48b4 *);
extern f32 ovl0_D_800fe060;
extern f32 ovl0_D_800fe064;

void ovl0_func_800e48b4(Obj_800e48b4 *arg0, Frame_800e48b4 *arg1, u8 arg2) {
    Vec3_800e48b4 sp10;
    Quat_800e48b4 sp20;
    Quat_800e48b4 sp30;
    Quat_800e48b4 sp40;

    if (arg0->unk162 != 0) {
        func_80013f98(&sp10, &arg1->up, &arg1->dir);
        if (arg2 == 0) {
            f32 spread = (f32)arg0->unk162 * 0.35433072f;
            f32 r = (f32)(func_80003b60() & 0x7F);
            f32 div = 64.0f / spread;
            ovl0_D_800fe060 = (r - 64.0f) / div;
            ovl0_D_800fe064 = ((f32)(func_80003b60() & 0x7F) - 64.0f) / div;
        }
        func_800184c0(&sp30, &sp10, ovl0_D_800fe060);
        func_800184c0(&sp40, &arg1->up, ovl0_D_800fe064);
        func_8001853c(&sp40, &sp30, &sp20);
        func_8001721c(&sp20, &arg1->dir, &arg1->dir);
        func_8001721c(&sp20, &arg1->up, &arg1->up);
    }
}
