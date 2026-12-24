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
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 x, y, z, w;
} Quat;

typedef struct {
    f32 m[3][4];
} Mat34;

typedef struct {
    u8 pad_0[0xC];
    Vec3 v_0xC;
    Vec3 v_0x18;
    u8 pad_1[0x38];
    f32 f_0x5C;
    f32 f_0x60;
    f32 f_0x64;
    f32 f_0x68;
    f32 f_0x6C;
    Quat q_0x70;
    Quat q_0x80;
    Vec3 v_0x90;
    u8 pad_2[0xC];
    Vec3 v_0xA8;
    Vec3 v_0xB4;
    Vec3 v_0xC0;
    Vec3 v_0xCC;
    u8 f_0xD8;
    u8 f_0xD9;
    u8 pad_3[0x1F];
    u8 f_0xF9;
    s16 f_0xFA;
} Obj_8007236c;

extern void func_80013e38(Mat34 *, Vec3 *, Vec3 *);
extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern void func_80017578(Quat *, Quat *, f32, Quat *);
extern void func_800183d4(Quat *, Vec3 *, f32);
extern f32 func_8002b2e0(f32);
extern void func_800513b0(Mat34 *, Obj_8007236c *, f32);
extern void func_80051770(Obj_8007236c *);

void func_8007236c(Obj_8007236c *arg0, f32 arg1) {
    Mat34 sp10;
    Quat sp40;
    Vec3 sp50;
    Vec3 sp60;
    Vec3 sp70;

    func_800513b0(&sp10, arg0, 1.0f);
    switch (arg0->f_0xFA) {
    case 0:
        break;
    case 1: {
        arg0->f_0xD8 = arg0->f_0xF9;
        if (arg0->f_0xF9 & 5) {
            if (arg0->f_0xF9 & 1) {
                func_80013e38(&sp10, &arg0->v_0xB4, &sp60);
                func_80013e38(&sp10, &arg0->v_0xCC, &sp70);
            } else {
                func_80013e38(&sp10, &arg0->v_0xB4, &sp70);
                func_80013e38(&sp10, &arg0->v_0xCC, &sp60);
            }
        } else if (arg0->f_0xF9 & 2) {
            func_80013e38(&sp10, &arg0->v_0xA8, &sp70);
            func_80013e38(&sp10, &arg0->v_0xC0, &sp60);
        } else {
            func_80013e38(&sp10, &arg0->v_0xA8, &sp60);
            func_80013e38(&sp10, &arg0->v_0xC0, &sp70);
        }
        arg0->v_0x90.x = sp70.x - sp60.x;
        arg0->v_0x90.y = sp70.y - sp60.y;
        arg0->v_0x90.z = sp70.z - sp60.z;
        arg0->f_0x60 += arg1 * arg0->f_0x64;
        if (arg0->f_0x60 > 0.5f) {
            arg0->f_0x60 = 0.5f;
        }
        arg0->f_0x5C = func_8002b2e0(arg0->f_0x60 * 3.1415927f) * arg0->f_0x68;
        func_800183d4(&arg0->q_0x70, &arg0->v_0x90, arg0->f_0x5C);
        func_8001721c(&arg0->q_0x70, &arg0->v_0xC, &sp50);
        arg0->v_0xC = sp50;
        func_8001721c(&arg0->q_0x70, &arg0->v_0x18, &sp50);
        arg0->v_0x18 = sp50;
        break;
    }
    case 2: {
        switch (arg0->f_0xF9) {
        case 3:
            func_80013e38(&sp10, &arg0->v_0xA8, &sp70);
            func_80013e38(&sp10, &arg0->v_0xB4, &sp60);
            arg0->f_0xD9 = 1;
            break;
        case 12:
            func_80013e38(&sp10, &arg0->v_0xA8, &sp60);
            func_80013e38(&sp10, &arg0->v_0xB4, &sp70);
            arg0->f_0xD9 = 1;
            break;
        case 6:
            func_80013e38(&sp10, &arg0->v_0xB4, &sp60);
            func_80013e38(&sp10, &arg0->v_0xC0, &sp70);
            arg0->f_0xD9 = 1;
            break;
        case 9:
            func_80013e38(&sp10, &arg0->v_0xB4, &sp70);
            func_80013e38(&sp10, &arg0->v_0xC0, &sp60);
            arg0->f_0xD9 = 1;
            break;
        case 5:
            if (arg0->f_0xD8 & 1) {
                func_80013e38(&sp10, &arg0->v_0xA8, &sp60);
                func_80013e38(&sp10, &arg0->v_0xC0, &sp70);
            } else {
                func_80013e38(&sp10, &arg0->v_0xA8, &sp70);
                func_80013e38(&sp10, &arg0->v_0xC0, &sp60);
            }
            break;
        case 10:
            if (arg0->f_0xD8 & 2) {
                func_80013e38(&sp10, &arg0->v_0xB4, &sp70);
                func_80013e38(&sp10, &arg0->v_0xCC, &sp60);
            } else {
                func_80013e38(&sp10, &arg0->v_0xB4, &sp60);
                func_80013e38(&sp10, &arg0->v_0xCC, &sp70);
            }
            break;
        }
        arg0->v_0x90.x = sp70.x - sp60.x;
        arg0->v_0x90.y = sp70.y - sp60.y;
        arg0->v_0x90.z = sp70.z - sp60.z;
        arg0->f_0x60 += arg1 * arg0->f_0x64;
        if (arg0->f_0x60 > 0.5f) {
            if (arg0->f_0xD9 != 0) {
                arg0->f_0x60 = 0.5f;
            } else {
                arg0->f_0x60 -= 2.0f;
            }
        }
        {
            f32 angle = func_8002b2e0(arg0->f_0x60 * 3.1415927f) * arg0->f_0x68;
            arg0->f_0x5C = angle;
            arg0->f_0x6C += arg1 * arg0->f_0x64;
            if (arg0->f_0x6C < 1.0f) {
                func_800183d4(&arg0->q_0x80, &arg0->v_0x90, angle);
                func_80017578(&arg0->q_0x70, &arg0->q_0x80, arg0->f_0x6C, &sp40);
                func_8001721c(&sp40, &arg0->v_0xC, &sp50);
                arg0->v_0xC = sp50;
                func_8001721c(&sp40, &arg0->v_0x18, &sp50);
                arg0->v_0x18 = sp50;
            } else {
                func_800183d4(&arg0->q_0x70, &arg0->v_0x90, arg0->f_0x5C);
                func_8001721c(&arg0->q_0x70, &arg0->v_0xC, &sp50);
                arg0->v_0xC = sp50;
                func_8001721c(&arg0->q_0x70, &arg0->v_0x18, &sp50);
                arg0->v_0x18 = sp50;
            }
        }
        break;
    }
    case 3:
    case 4: {
        f32 angle;
        arg0->f_0xD9 = 1;
        arg0->f_0x60 += arg1 * arg0->f_0x64;
        if (arg0->f_0x60 > 0.5f) {
            arg0->f_0x60 = 0.5f;
        }
        angle = func_8002b2e0(arg0->f_0x60 * 3.1415927f) * arg0->f_0x68;
        arg0->f_0x5C = angle;
        arg0->f_0x6C += arg1 * arg0->f_0x64;
        if (arg0->f_0x6C < 1.0f) {
            func_800183d4(&arg0->q_0x80, &arg0->v_0x90, angle);
            func_80017578(&arg0->q_0x70, &arg0->q_0x80, arg0->f_0x6C, &sp40);
            func_8001721c(&sp40, &arg0->v_0xC, &sp50);
            arg0->v_0xC = sp50;
            func_8001721c(&sp40, &arg0->v_0x18, &sp50);
            arg0->v_0x18 = sp50;
            func_80051770(arg0);
        } else {
            func_800183d4(&arg0->q_0x70, &arg0->v_0x90, arg0->f_0x5C);
            func_8001721c(&arg0->q_0x70, &arg0->v_0xC, &sp50);
            arg0->v_0xC = sp50;
            func_8001721c(&arg0->q_0x70, &arg0->v_0x18, &sp50);
            arg0->v_0x18 = sp50;
            func_80051770(arg0);
        }
        break;
    }
    }
}
