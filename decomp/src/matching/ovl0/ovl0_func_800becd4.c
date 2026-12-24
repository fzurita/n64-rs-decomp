/* @rodata_f32 0x40a00000=ovl0_D_80097fa0 */
/* @rodata_f32 0x3fc00000=ovl0_D_80097fa4 */
/* @rodata_f32 0xc0000000=ovl0_D_80097fa8 */
/* @rodata_f32 0x3f800000=ovl0_D_80097fac */
/* @rodata_f32 0x3dcccccd=ovl0_D_80097fb0 */
/* @rodata_f32 0x41800000=ovl0_D_80097fb4 */
/* @rodata_f32 0x3f4ccccd=ovl0_D_80097fb8 */
/* @rodata_f32 0x43800000=ovl0_D_80097fbc */
/* @rodata_f32 0x4f000000=ovl0_D_80097fc0 */
/* @rodata_f32 0x43800000=ovl0_D_80097fc4 */
/* @rodata_f32 0x40100000=ovl0_D_80097fc8 */
/* @rodata_f32 0x4f000000=ovl0_D_80097fcc */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 f0;
    Vec3f pos;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    u8 pad60[4];
    void *f64;
    void *f68;
    u8 f6C;
    u8 f6D;
    u8 pad6E[2];
    u16 f70;
    u16 f72;
    u16 f74;
    u8 pad76[2];
    u32 f78;
    u16 f7C;
    u16 pad7E;
} FxDesc;

extern s32 func_8005e338(f32, f32, void *);
extern void func_8003908c(FxDesc *);

extern u8 *D_801217d8;
extern u8 D_80128c28[];
extern u8 D_8012a490[];
extern u8 D_8012a4f0[];

void ovl0_func_800becd4(Vec3f *pos) {
    FxDesc fx;
    f32 s = 1.5f;
    f32 s2 = 2.25f;

    fx.f0 = 5.0f;
    fx.pos = *pos;
    fx.f10 = 0.0f;
    fx.f14 = -2.0f;
    fx.f18 = 0.0f;
    fx.f1C = 0.0f;
    fx.f20 = 0.0f;
    fx.f24 = 0.0f;
    fx.f28 = 1.0f;
    fx.f2C = 1.0f;
    fx.f30 = 0.0f;
    fx.f34 = 0.0f;
    fx.f38 = 0.1f;
    fx.f3C = 0;
    fx.f3E = 0;
    fx.f40 = 16.0f;
    fx.f44 = 0.0f;
    fx.f48 = 0.0f;
    fx.f4C = s;
    fx.f50 = 0.0f;
    fx.f54 = 0.8f;
    fx.f58 = 1.0f;
    fx.f5C = 0.0f;
    fx.f64 = D_801217d8 + 0x1C;
    fx.f6C = 1;
    fx.f68 = (func_8005e338(pos->x, pos->z, D_80128c28) == 0) ? D_8012a4f0 : D_8012a490;
    fx.f6D = 0x10;
    fx.f70 = (u32)(s * 256.0f);
    fx.f72 = (u32)(s2 * 256.0f);
    fx.f74 = 8;
    fx.f78 = 0x09000000U;
    fx.f7C = 1;
    func_8003908c(&fx);
}
