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
} Vec3_800d2318;

typedef struct {
    Vec3_800d2318 pos;
    Vec3_800d2318 dir;
    Vec3_800d2318 up;
    Vec3_800d2318 vel;
} Transform_800d2318;

typedef struct {
    f32 m[12];
} Mat34_800d2318;

typedef struct {
    u8 pad0[0xD4];
    s32 unkD4;
    u8 padD8[4];
    s32 unkDC;
    f32 unkE0;
    u8 padE4[0x1C];
    f32 unk100;
    f32 unk104;
    u8 pad108[0x20];
    s32 unk128;
    s32 unk12C;
    s32 unk130;
} Param_800d2318;

typedef struct {
    u8 pad0[0xB3];
    u8 unkB3;
    u8 unkB4[1];
} AiSub_800d2318;

typedef struct {
    u8 pad0[0x1A8];
    AiSub_800d2318 *sub;
} Ai_800d2318;

typedef struct {
    Transform_800d2318 tf;
    u8 pad30[4];
    Param_800d2318 *param;
    Ai_800d2318 *ai;
    u8 pad3C[0x50];
    f32 unk8C[3];
    f32 unk98[3];
    u8 padA4[0xE];
    u8 unkB2;
    u8 padB3[0x14];
    u8 unkC7;
    u16 unkC8;
} Obj_800d2318;

extern void func_80013e38(Mat34_800d2318 *, Vec3_800d2318 *, Vec3_800d2318 *);
extern s32 func_80017f78(Mat34_800d2318 *, f32);
extern s32 func_80018128(Mat34_800d2318 *, f32);
extern void func_8004c30c(u16, f32, u16);
extern s32 func_8004c3a0(u16, s32);
extern u8 ovl0_func_800e217c(Ai_800d2318 *);
extern u8 ovl0_func_800e226c(Ai_800d2318 *);
extern u8 ovl0_func_800e2664(Ai_800d2318 *, f32, f32);
extern s32 ovl0_func_800e2884(Ai_800d2318 *, void *, f32, f32);
extern s32 ovl0_func_800e4374(Ai_800d2318 *, f32, s32, s32, f32);
extern s32 ovl0_func_800e4824(Ai_800d2318 *, f32, f32, s32);
extern s32 D_801288b4;
extern s32 D_80128c30[];
extern u8 D_80129470[];

void ovl0_func_800d2318(Obj_800d2318 *arg0, f32 arg1) {
    Transform_800d2318 saved;
    Mat34_800d2318 mat;
    Vec3_800d2318 savedDir;
    AiSub_800d2318 *s5;
    s32 i;
    u8 res;

    switch (arg0->unkB2) {
    case 2:
    case 3:
    case 4:
        return;
    }
    s5 = arg0->ai->sub;
    for (i = 0; (arg0->unkB2 == 0) ? (i < 2) : (i < 3); i++) {
        if (ovl0_func_800e217c(arg0->ai) == 1) {
            res = 0;
            saved = arg0->tf;
            func_80018128(&mat, arg0->unk98[i]);
            func_80017f78(&mat, arg0->unk8C[i]);
            func_80013e38(&mat, &saved.dir, &arg0->tf.dir);
            func_80013e38(&mat, &saved.up, &arg0->tf.up);
            switch (arg0->unkB2) {
            case 0:
                if (i == 0) {
                    res = ovl0_func_800e226c(arg0->ai);
                } else if (i == 1) {
                    Param_800d2318 *p = (Param_800d2318 *)((u32)(D_801288b4 * 4) + (u32)arg0->param);
                    res = ovl0_func_800e2664(arg0->ai, p->unk104, p->unk100);
                }
                break;
            case 1:
                if (i == 0) {
                    res = ovl0_func_800e226c(arg0->ai);
                } else {
                    Param_800d2318 *p;
                    savedDir = arg0->tf.dir;
                    p = (Param_800d2318 *)((u32)(D_801288b4 * 4) + (u32)arg0->param);
                    arg0->tf.dir.x = -arg0->tf.dir.x;
                    arg0->tf.dir.y = -arg0->tf.dir.y;
                    arg0->tf.dir.z = -arg0->tf.dir.z;
                    res = ovl0_func_800e2664(arg0->ai, p->unk104, p->unk100);
                    arg0->tf.dir = savedDir;
                }
                break;
            default:
                continue;
            }
            if (res == 1) {
                switch (i) {
                case 0:
                    ovl0_func_800e4824(arg0->ai, arg1, 0.0f, 0);
                    break;
                case 1:
                    ovl0_func_800e4824(arg0->ai, arg1, 0.0f, 1);
                    break;
                case 2:
                    ovl0_func_800e2884(arg0->ai, s5->unkB4, arg1, 0.0f);
                    break;
                }
            }
            arg0->tf = saved;
        }
    }
    if (arg0->unkB2 == 0) {
        Param_800d2318 *a0 = arg0->param;
        if (a0->unk128 != 0 && D_80129470[a0->unk128 - 1] == 0) {
            return;
        }
        if (a0->unk12C != 0 && D_80128c30[a0->unk12C - 1] < a0->unk130) {
            return;
        }
        if (s5->unkB3 == 0) {
            Param_800d2318 *p;
            s5->unkB3 = 1;
            p = (Param_800d2318 *)((u32)(D_801288b4 * 4) + (u32)arg0->param);
            ovl0_func_800e4374(arg0->ai, 180.0f, p->unkD4, p->unkDC, p->unkE0);
            func_8004c30c(arg0->unkC8, 5000.0f, 0);
            arg0->unkC7 = 0;
        }
        switch (arg0->unkC7) {
        case 3:
            func_8004c3a0(arg0->unkC8, 0);
            arg0->unkC7++;
            break;
        case 4:
            break;
        default:
            arg0->unkC7++;
            break;
        }
        ovl0_func_800e2884(arg0->ai, s5->unkB4, arg1, 0.0f);
    }
}
