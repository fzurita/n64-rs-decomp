/* @rodata_f32 0x40200000=ovl0_D_80099528,ovl0_D_80099574,ovl0_D_80099584 0x415553f8=ovl0_D_8009952c 0x3f000000=ovl0_D_80099530,ovl0_D_8009953c,ovl0_D_8009958c,ovl0_D_800995a4,ovl0_D_800995b4 0x3f333333=ovl0_D_80099534,ovl0_D_80099590,ovl0_D_800995a8 0x42800000=ovl0_D_80099538,ovl0_D_800995b0 0x414ccccd=ovl0_D_80099540,ovl0_D_800995b8 0x3c800000=ovl0_D_80099550 0x43a00000=ovl0_D_80099560,ovl0_D_800995d8 0x3fc00000=ovl0_D_80099570 0x40c00000=ovl0_D_80099578,ovl0_D_800995ec 0x40400000=ovl0_D_8009957c 0x3f800000=ovl0_D_80099580,ovl0_D_8009959c 0x42200000=ovl0_D_80099588 0x3f400000=ovl0_D_80099594 0x3f99999a=ovl0_D_80099598 0x3f19999a=ovl0_D_800995a0 0x3ecccccd=ovl0_D_800995ac 0x3d000000=ovl0_D_800995c8 0x40800000=ovl0_D_800995e8 0x41200000=ovl0_D_800995f0 0x40a00000=ovl0_D_800995f4 0x40000000=ovl0_D_800995f8 */
/* @rodata_f64 0x4028000000000000=ovl0_D_80099548,ovl0_D_800995c0 0x3ff0000000000000=ovl0_D_80099558 0x3fc99999a0000000=ovl0_D_80099568,ovl0_D_800995e0 0x4004000000000000=ovl0_D_800995d0 */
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
} Vec3_800d7588;

typedef struct {
    Vec3_800d7588 pos;
    Vec3_800d7588 dir;
    Vec3_800d7588 up;
    Vec3_800d7588 vel;
    s32 inst;
    u8 pad34[0x38];
    f32 radius;
    f32 scale;
    u8 pad74[0x25];
    u8 kind;
} Obj_800d7588;

extern double fabs(double);
extern s32 func_80003b60(void);
extern s32 func_80056438(Obj_800d7588 *);
extern s32 func_80058ba0(Vec3_800d7588 *, f32);
extern void func_8005f6bc(s32, Vec3_800d7588 *);
extern s32 func_80066b2c(Vec3_800d7588 *, Vec3_800d7588 *, f32, s32, s32, s32);
extern s32 func_80066e00(Vec3_800d7588 *, f32, f32);
extern s32 func_80066e84(Vec3_800d7588 *, Vec3_800d7588 *, f32, f32, f32);
extern void func_80067184(s32, Vec3_800d7588 *, s32, void *, f32, f32, f32, f32);
extern s32 func_8006c388(Obj_800d7588 *, f32, f32, f32, f32, f32);
extern s32 func_800864bc(s32, Obj_800d7588 *, Vec3_800d7588 *, f32, f32, s32, s32, s32, s32);

void ovl0_func_800d7588(Obj_800d7588 *arg0) {
    Vec3_800d7588 p;
    Vec3_800d7588 v;
    Vec3_800d7588 center;
    u8 color[4] = { 206, 254, 251, 255 };
    s32 i;
    s32 count;
    f32 s;

    switch (arg0->kind) {
    case 0:
        func_8005f6bc(arg0->inst, &center);
        s = arg0->scale * 13.333f;
        func_80058ba0(&center, arg0->radius * 2.5f);
        func_80056438(arg0);
        switch (arg0->kind) {
        case 0:
            func_800864bc(0, arg0, &arg0->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            break;
        case 1:
            func_800864bc(0, arg0, &arg0->vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
            break;
        }
        count = ((s16)func_80003b60()) % 3 + 4;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 c;
            f32 d;
            func_80066b2c(&p, &v, arg0->radius * 0.5f, 60, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            func_80066e00(&v, 2.0f, 3.0f);
            a = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f) + 1.0;
            d = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            func_80066e84(&p, &v, a, c, d);
        }
        func_8006c388(arg0, s * 1.5f, s * 2.5f, s * 3.0f, s * 6.0f, 1.0f);
        break;
    case 1:
        func_8005f6bc(arg0->inst, &center);
        s = arg0->scale * 40.0f;
        func_80058ba0(&center, arg0->radius * 2.5f);
        func_80056438(arg0);
        switch (arg0->kind) {
        case 0:
            func_800864bc(0, arg0, &arg0->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            break;
        case 1:
            func_800864bc(0, arg0, &arg0->vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
            break;
        }
        func_80067184(0x8002, &center, 0, NULL, s * 0.75f, s * 1.2f, 1.0f, 0.6f);
        func_80067184(0x8001, &center, 0, &color, s * 0.5f, s * 0.7f, 1.0f, 0.4f);
        count = ((s16)func_80003b60()) % 5 + 10;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 c;
            f32 d;
            func_80066b2c(&p, &v, arg0->radius * 0.5f, 60, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            func_80066e00(&v, 2.0f, 3.0f);
            a = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.03125f) + 2.5;
            d = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            func_80066e84(&p, &v, a, c, d);
        }
        func_8006c388(arg0, s * 4.0f, s * 6.0f, s * 5.0f, s * 10.0f, 2.0f);
        break;
    }
}
