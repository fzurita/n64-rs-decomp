/* @rodata_f32 0x40800000=ovl0_D_8009817c 0x3f333333=ovl0_D_80098180 0x3f400000=ovl0_D_80098184 0x3f99999a=ovl0_D_80098188 0x3f800000=ovl0_D_8009818c,ovl0_D_800981a0 0x3f19999a=ovl0_D_80098190 0x3f666666=ovl0_D_80098194 0x3ecccccd=ovl0_D_80098198 0x3f000000=ovl0_D_8009819c,ovl0_D_800981ac 0x3fc00000=ovl0_D_800981a4 0x42800000=ovl0_D_800981a8 0x414ccccd=ovl0_D_800981b0 0x3c000000=ovl0_D_800981c0 0x43a00000=ovl0_D_800981d0 0x3fe00000=ovl0_D_800981e0 0x40100000=ovl0_D_800981e4 */
/* @rodata_f64 0x4028000000000000=ovl0_D_800981b8 0x3ffcccccc0000000=ovl0_D_800981c8 0x3fc99999a0000000=ovl0_D_800981d8 */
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

extern f64 fabs(f64);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[0xA8];
    s32 kind;
} ObjCfg;

typedef struct {
    u8 pad0[0x198];
    u16 obj_id;
} ObjAI;

typedef struct {
    u8 pad0[0xC];
    s32 model;
} GameObj;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    ObjCfg *cfg;
    ObjAI *ai;
    u8 pad3C[0x50 - 0x3C];
    f32 radius;
    f32 scale;
    u8 pad58[0x80 - 0x58];
    s32 unk80;
    u8 pad84[8];
    s32 unk8C;
    s32 unk90;
    u8 pad94[0xFA - 0x94];
    s8 state;
} TargetObj;

extern s32 func_80003b60(void);
extern GameObj *func_8003750c(u16);
extern s32 func_8004e714(void *);
extern void func_8004f000(s32);
extern void func_800513b0(s32, TargetObj *, f32);
extern void func_80056438(TargetObj *);
extern void func_80058ba0(Vec3f *, f32);
extern void func_8005f6bc(s32, Vec3f *);
extern void func_80061124(TargetObj *, f32, f32, s32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80067184(s32, Vec3f *, void *, void *, f32, f32, f32, f32);
extern u16 func_80068250(Vec3f *, u16, f32, f32, f32, f32);
extern void func_8007a73c(s32);
extern void func_8007a8e0(s32);
extern void func_800864bc(void *, TargetObj *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800e3ae0(ObjAI *, ObjCfg *);

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;

extern Color4 ovl0_D_8009816c;
extern s32 ovl0_D_80098170;
extern u8 D_80121733;
extern s32 D_80121740;

void ovl0_func_800c11e8(TargetObj *arg0) {
    Vec3f p;
    Vec3f v;
    Vec3f center;
    Color4 color = ovl0_D_8009816c;
    f32 sz;
    s32 i;
    s32 count;

    if (arg0->unk80 != 0) {
        arg0->unk80 = 0;
        func_8007a8e0(arg0->unk90);
        func_8007a73c(arg0->unk8C);
    }
    center = arg0->pos;
    if (arg0->cfg->kind == 0) {
        func_8005f6bc(arg0->model, &center);
    }
    sz = arg0->scale * 2.0f;
    func_80058ba0(&center, arg0->radius * 4.0f);
    func_80056438(arg0);
    func_800864bc(NULL, arg0, &arg0->vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
    if (D_80121733 != 0) {
    do_fx:
        func_80067184(0x8002, &center, NULL, NULL, sz * 0.75f, sz * 1.2f, 1.0f, 0.6f);
        func_80067184(0x8001, &center, NULL, &color, sz * 0.75f, sz * 0.9f, 1.0f, 0.4f);
    } else {
        switch (D_80121740) {
        case 3:
        case 6:
        case 9:
        case 13:
            break;
        default:
            goto do_fx;
        }
    }
    func_80068250(&center, 0xFFFF, 1.6f, sz * 0.5f, 1.5f, 1.0f);
    count = ((s16)func_80003b60() % 3) + 5;
    for (i = 0; i < count; i++) {
        f32 a;
        f32 b;
        f32 c;
        func_80066b2c(&p, &v, arg0->radius * 0.5f, 0x3C, 0, 0);
        p.x += center.x;
        p.y += center.y;
        p.z += center.z;
        func_80066e00(&v, 3.0f, 4.0f);
        a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
        b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f)) + (f64)1.8f);
        c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.2f);
        func_80066e84(&p, &v, a, b, c);
    }
    switch (arg0->cfg->kind) {
    case 0:
        func_8004f000(arg0->model);
        arg0->model = func_8004e714(&ovl0_D_80098170);
        func_800513b0(arg0->model + 0x28, arg0, arg0->scale);
        func_8003750c(arg0->ai->obj_id)->model = arg0->model;
        arg0->state = 2;
        ovl0_func_800e3ae0(arg0->ai, arg0->cfg);
        break;
    case 1:
        func_80061124(arg0, arg0->scale * 1.75f, arg0->scale * 2.25f, 0xC);
    default:
        arg0->state = 3;
        break;
    }
}
