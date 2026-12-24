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
} Vec3_800d6600;

typedef struct {
    Vec3_800d6600 pos;
    Vec3_800d6600 dir;
    Vec3_800d6600 up;
    Vec3_800d6600 right;
} Transform_800d6600;

typedef struct {
    f32 m[12];
} Mat34_800d6600;

typedef struct {
    Transform_800d6600 tf;
    u8 pad30[8];
    s32 unk38;
    u8 pad3C[0x38];
    f32 unk74[2];
    f32 unk7C[2];
    u8 pad84[0x15];
    u8 unk99;
} Obj_800d6600;

typedef struct {
    u8 pad0[0x30];
    f32 unk30[2];
    u8 pad38[0x28];
} Cfg_800d6600;

extern void func_80013e38(void *, void *, void *);
extern s32 func_80017f78(void *, f32);
extern s32 func_80018128(void *, f32);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e226c(s32);
extern s32 ovl0_func_800e4824(s32, f32, f32, s32);
extern Cfg_800d6600 ovl0_D_800fcbe0[];

void ovl0_func_800d6600(Obj_800d6600 *arg0, f32 arg1) {
    Transform_800d6600 saved;
    Mat34_800d6600 mat;
    s32 i;
    u8 res;

    for (i = 0; i < 2; i++) {
        if (ovl0_func_800e217c(arg0->unk38) == 1) {
            saved = arg0->tf;
            func_80018128(&mat, arg0->unk7C[i] + ovl0_D_800fcbe0[arg0->unk99].unk30[i]);
            func_80017f78(&mat, arg0->unk74[i]);
            func_80013e38(&mat, &saved.dir, &arg0->tf.dir);
            func_80013e38(&mat, &saved.up, &arg0->tf.up);
            switch (arg0->unk99) {
            case 0:
            case 1:
                res = ovl0_func_800e226c(arg0->unk38);
                break;
            default:
                arg0->tf = saved;
                continue;
            }
            if (res == 1) {
                switch (i) {
                case 0:
                    ovl0_func_800e4824(arg0->unk38, arg1, 0.0f, 0);
                    break;
                case 1:
                    ovl0_func_800e4824(arg0->unk38, arg1, 0.0f, 1);
                    break;
                }
            }
            arg0->tf = saved;
        }
    }
}
