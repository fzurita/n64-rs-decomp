/* @rodata_f32 0x3f99999a=ovl0_D_80099824,ovl0_D_80099864 0x42800000=ovl0_D_80099828,ovl0_D_80099870 0x3e800000=ovl0_D_8009982c,ovl0_D_80099874 0x414ccccd=ovl0_D_80099830,ovl0_D_80099878 0x43555555=ovl0_D_80099840 0x43a00000=ovl0_D_80099850,ovl0_D_80099898 0x3fc00000=ovl0_D_80099860 0x3f19999a=ovl0_D_80099868 0x40a00000=ovl0_D_8009986c 0x41cccccd=ovl0_D_80099888 0x40c00000=ovl0_D_800998a8 0x41200000=ovl0_D_800998ac 0x40400000=ovl0_D_800998b0 */
/* @rodata_f64 0x4028000000000000=ovl0_D_80099838,ovl0_D_80099880 0x3fe3333340000000=ovl0_D_80099848 0x3fc99999a0000000=ovl0_D_80099858,ovl0_D_800998a0 0x4004000000000000=ovl0_D_80099890 */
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
} Vec3_800da4c0;

typedef struct {
    Vec3_800da4c0 pos;
    Vec3_800da4c0 dir;
    Vec3_800da4c0 up;
    Vec3_800da4c0 vel;
} Body_800da4c0;

typedef struct {
    u8 pad0[0x198];
    u16 myId;
} Ai_800da4c0;

typedef struct {
    Body_800da4c0 body;
    s32 inst;
    u8 pad34[4];
    Ai_800da4c0 *ai;
    s16 kind;
    u16 pad3E;
    f32 radius;
    f32 unk44;
} Obj_800da4c0;

extern double fabs(double);
extern s32 func_80003b60(void);
extern s32 func_80056438(Obj_800da4c0 *);
extern s32 func_80058ba0(Obj_800da4c0 *, f32);
extern void func_8005f6bc(s32, Vec3_800da4c0 *);
extern s32 func_80061124(Obj_800da4c0 *, f32, f32, s32);
extern s32 func_80066b2c(Vec3_800da4c0 *, Vec3_800da4c0 *, f32, s32, s32, s32);
extern s32 func_80066e00(Vec3_800da4c0 *, f32, f32);
extern s32 func_80066e84(Vec3_800da4c0 *, Vec3_800da4c0 *, f32, f32, f32);
extern s32 func_800672c0(s32, Body_800da4c0 *, s32, f32, f32, f32);
extern void func_80069674(u16, Vec3_800da4c0 *, s32);

void ovl0_func_800da4c0(Obj_800da4c0 *arg0) {
    Body_800da4c0 b;
    Vec3_800da4c0 hitDir;
    Vec3_800da4c0 center;
    Vec3_800da4c0 p;
    Vec3_800da4c0 v;
    s32 i;
    s32 count;

    func_80069674(arg0->ai->myId, &hitDir, 0);
    func_8005f6bc(arg0->inst, &center);
    switch (arg0->kind) {
    case 0:
        func_80056438(arg0);
        func_80058ba0(arg0, arg0->radius * 1.2f);
        count = ((s16)func_80003b60()) % 3 + 5;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 c;
            f32 d;
            func_80066b2c(&p, &v, arg0->radius * 0.25f, 70, 0, 0);
            p.x += arg0->body.pos.x;
            p.y += arg0->body.pos.y;
            p.z += arg0->body.pos.z;
            func_80066e00(&v, 1.0f, 2.0f);
            a = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f) + 0.6000000238418579;
            d = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            func_80066e84(&p, &v, a, c, d);
        }
        func_80061124(arg0, arg0->unk44, arg0->unk44 * 1.5f, 12);
        break;
    case 1:
        b.up = arg0->body.up;
        b.dir = arg0->body.dir;
        b.vel = hitDir;
        b.pos = center;
        func_800672c0(2, &b, 0, 0.8f, 1.2f, 0.6f);
        func_80058ba0(arg0, arg0->radius * 5.0f);
        func_80056438(arg0);
        for (i = 0; i < 15; i++) {
            f32 a;
            f32 c;
            f32 d;
            func_80066b2c(&p, &v, arg0->radius * 0.25f, 50, 0, 0);
            p.x += arg0->body.pos.x;
            p.y += arg0->body.pos.y;
            p.z += arg0->body.pos.z;
            func_80066e00(&v, 1.5f, 4.0f);
            a = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 25.6f) + 2.5;
            d = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            func_80066e84(&p, &v, a, c, d);
        }
        func_80061124(arg0, arg0->unk44 * 6.0f, arg0->unk44 * 10.0f, 12);
        break;
    case 2:
        func_80058ba0(arg0, arg0->radius * 3.0f);
        break;
    case 3:
        func_80058ba0(arg0, arg0->radius * 3.0f);
        break;
    case 4:
        func_80058ba0(arg0, arg0->radius * 3.0f);
        break;
    }
}
