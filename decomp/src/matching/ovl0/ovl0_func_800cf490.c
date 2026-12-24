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
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} Mat3x4;

typedef struct {
    Mat3x4 frame;
    u8 pad30[8];
    void *unk38;
    u8 pad3C[0x64 - 0x3C];
    f32 yaw[2];
    f32 pitch[2];
} TurretObj;

extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018128(Mat3x4 *, f32);
extern u8 ovl0_func_800e217c(void *);
extern u8 ovl0_func_800e226c(void *);
extern void ovl0_func_800e4824(void *, f32, f32, s32);

void ovl0_func_800cf490(TurretObj *arg0, f32 arg1) {
    Mat3x4 saved;
    Mat3x4 rot;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (ovl0_func_800e217c(arg0->unk38) == 1) {
            saved = arg0->frame;
            func_80018128(&rot, arg0->pitch[i]);
            func_80017f78(&rot, arg0->yaw[i]);
            func_80013e38(&rot, &saved.fwd, &arg0->frame.fwd);
            func_80013e38(&rot, &saved.up, &arg0->frame.up);
            if (ovl0_func_800e226c(arg0->unk38) == 1) {
                switch (i) {
                    case 0:
                        ovl0_func_800e4824(arg0->unk38, arg1, 0.0f, 0);
                        break;
                    case 1:
                        ovl0_func_800e4824(arg0->unk38, arg1, 0.0f, 1);
                        break;
                }
            }
            arg0->frame = saved;
        }
    }
}
