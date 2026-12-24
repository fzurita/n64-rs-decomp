/* @rodata_f32 0x40400000=ovl0_D_80098d10,ovl0_D_80098d68 0xbf708fb2=ovl0_D_80098d14 0x40800000=ovl0_D_80098d18 0x3dcccccd=ovl0_D_80098d1c 0x3f333333=ovl0_D_80098d20 0x3e19999a=ovl0_D_80098d24 0x3f800000=ovl0_D_80098d28 0x42800000=ovl0_D_80098d2c,ovl0_D_80098d70,ovl0_D_80098d78 0x3f000000=ovl0_D_80098d30 0x414ccccd=ovl0_D_80098d34 0x42d55555=ovl0_D_80098d40 0x43555555=ovl0_D_80098d50 0x3f99999a=ovl0_D_80098d60 0x3fc00000=ovl0_D_80098d64 0x40a00000=ovl0_D_80098d6c 0x3c800000=ovl0_D_80098d74 0x40cccccd=ovl0_D_80098d7c 0x3f4ccccd=ovl0_D_80098d88 */
/* @rodata_f64 0x4030000000000000=ovl0_D_80098d38 0x3fecccccc0000000=ovl0_D_80098d48 0x3fd3333340000000=ovl0_D_80098d58 0x4020000000000000=ovl0_D_80098d80 */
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
    u8 pad0[0x198];
    u16 obj_id;
} ObjAI;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[8];
    ObjAI *ai;
    u8 pad3C[4];
    s32 snd_handle;
    u8 pad44[0x86 - 0x44];
    u8 unk86;
    s8 state;
    u8 pad88[2];
    s16 kind;
    f32 radius;
    u8 pad90[8];
    Vec3f spin_axis;
    f32 spin_speed;
    u8 padA8[0xBC - 0xA8];
    s8 unkBC;
} ShipObj;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
} ObjPosFwd;

extern s32 func_80003b60(void);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern ObjPosFwd *func_8003752c(u16);
extern void func_80058ba0(ShipObj *, f32);
extern Vec3f *func_80061320(s32);
extern u16 func_800613c4(s32);
extern void func_80063f90(u16, ShipObj *, f32, f32, f32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80067184(s32, ShipObj *, Vec3f *, void *, f32, f32, f32, f32);
extern u16 func_80068250(ShipObj *, u16, f32, f32, f32, f32);
extern void func_800686d8(ShipObj *, u16, f32, f32, s32, f32);
extern void func_80069d30(void *, Vec3f *, f32, s32, s32, u8);
extern s32 func_80086458(s32 *);
extern void func_800864bc(void *, ShipObj *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void sndFXVolume(s32, s32);

void ovl0_func_800cc568(ShipObj *arg0, u16 arg1, u16 arg2, s32 arg3) {
    Vec3f v;
    Vec3f p;
    s32 mode = 1;

    if (arg3 == 0) {
        if (arg2 == func_800613c4(0)) {
            Vec3f *ppos = func_80061320(0);
            v.x = ppos->x - arg0->pos.x;
            v.y = ppos->y - arg0->pos.y;
            v.z = ppos->z - arg0->pos.z;
            if (func_800188a4(&v) < 3.0f) {
                if (func_80018960(&func_8003752c(arg1)->fwd, &arg0->fwd) < -0.9396926f) {
                    mode = 0;
                }
            }
        }
    }
    if (arg3 == 0xC) {
        mode = 2;
    }
    switch (mode) {
    case 0:
        func_80058ba0(arg0, arg0->radius * 4.0f);
        func_80069d30(NULL, &v, 0.0f, 0, 5, 1);
        func_80067184(1, arg0, &v, NULL, 0.1f, 0.7f, 0.15f, 1.0f);
        arg0->state = 5;
        if ((func_80003b60() & 1) != 0) {
            s32 count = ((s16)func_80003b60() % 2) + 3;
            for (mode = 0; mode < count; mode++) {
                f32 a;
                f32 b;
                f32 c;
                func_80066b2c(&p, &v, arg0->radius * 0.5f, 0x87, 0, 0);
                p.x += arg0->pos.x;
                p.y += arg0->pos.y;
                p.z += arg0->pos.z;
                func_80066e00(&v, 3.0f, 4.0f);
                a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 16.0);
                b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 106.666664f)) + (f64)0.9f);
                c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
                func_80066e84(&p, &v, a, b, c);
            }
        }
        break;
    case 1:
        arg0->state = 2;
        arg0->unkBC = 1;
        switch ((s16)func_80003b60() % 3) {
        case 0:
            func_80068250(arg0, arg0->ai->obj_id, 2.0f, 0.7f, 1.2f, 1.5f);
            break;
        case 1:
            func_80063f90(arg0->ai->obj_id, arg0, 0.6f, 20.0f, 3.0f);
            break;
        case 2:
            func_800686d8(arg0, arg0->ai->obj_id, 1.0f, 0.5f, 0, 5.0f);
            break;
        }
        break;
    case 2:
    default:
        arg0->state = 2;
        arg0->unkBC = 1;
        break;
    }
    do {
        arg0->spin_axis.x = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.y = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
        arg0->spin_axis.z = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.0f;
    } while (func_800188a4(&arg0->spin_axis) == 0.0f);
    func_800188d0(&arg0->spin_axis);
    arg0->spin_speed = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 6.4f)) + 8.0);
    if (arg0->kind != 4 && arg0->unk86 != 0) {
        func_800864bc(NULL, arg0, &arg0->vel, 24.0f, 0.8f, 0, 0, 0x7F, 0x50);
        sndFXVolume(func_80086458(&arg0->snd_handle), 0x7F);
    }
}
