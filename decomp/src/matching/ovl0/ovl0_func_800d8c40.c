/* @rodata_f32 0x41200000=ovl0_D_80099710 0x41700000=ovl0_D_80099714 */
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
} Vec3_800d8c40;

typedef struct {
    Vec3_800d8c40 pos;
    Vec3_800d8c40 dir;
    Vec3_800d8c40 up;
    Vec3_800d8c40 right;
} Transform_800d8c40;

typedef struct {
    Transform_800d8c40 tf;
    u8 pad30[8];
    s32 unk38;
    u8 pad3C[0xC];
    f32 unk48;
    f32 unk4C;
    u8 pad50[0x14];
    s16 unk64;
} Obj_800d8c40;

typedef struct {
    f32 m[12];
} Mat34_800d8c40;

extern void func_80013e38(void *, void *, void *);
extern s32 func_80017f78(void *, f32);
extern s32 sincos_rotate_buffer_apply(void *, f32);
extern f32 ovl0_func_800da2b0();
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e226c(s32);
extern s32 ovl0_func_800e4674(s32, f32, f32, f32, f32, void *, s32, f32, f32, f32);
static __inline__ void call_4674(Obj_800d8c40 *obj, f32 a, f32 b, f32 c, f32 d, void *fn, s32 e, f32 f, f32 g, f32 k) {
    ovl0_func_800e4674(obj->unk38, a, b, c, d, fn, e, f, g, k);
}
extern s32 ovl0_func_800e4824(s32, f32, f32, s32);
static __inline__ void call_4824(Obj_800d8c40 *obj, f32 t, f32 x, s32 y) {
    ovl0_func_800e4824(obj->unk38, t, x, y);
}
extern u8 D_80121733;

void ovl0_func_800d8c40(Obj_800d8c40 *arg0, f32 arg1) {
    Transform_800d8c40 saved;
    Mat34_800d8c40 mat;

    if (ovl0_func_800e217c(arg0->unk38) == 1) {
        saved = arg0->tf;
        sincos_rotate_buffer_apply(&mat, arg0->unk4C);
        func_80017f78(&mat, arg0->unk48);
        func_80013e38(&mat, &saved.dir, &arg0->tf.dir);
        func_80013e38(&mat, &saved.up, &arg0->tf.up);
        if (ovl0_func_800e226c(arg0->unk38) == 1) {
            if (D_80121733 != 0) {
                arg0->unk64 = 3;
            } else if (ovl0_func_800e217c(arg0->unk38) == 1 && ovl0_func_800e226c(arg0->unk38) == 1) {
                call_4674(arg0, 1.0f, 0.0f, 1.0f, 0.0f, (void *)&ovl0_func_800da2b0, 0, 10.0f, 15.0f, 0.0f);
                call_4824(arg0, arg1, 0.0f, 0);
            }
        }
        arg0->tf = saved;
    }
}
