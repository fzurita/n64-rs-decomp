/* @rodata_f32 0x44000000=ovl1_D_80099c38 0x44200000=ovl1_D_80099c3c 0xc3600000=ovl1_D_80099c40 0xc2c00000=ovl1_D_80099c44 */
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
    u8 r, g, b, a;
} Color4;

typedef struct {
    u8 pad0[0x14];
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    Color4 color;
} Sprite;

typedef struct {
    u8 pad0[6];
    u8 f06;
} Unk80121710;

typedef struct {
    const char *v[4];
} StrArr4;

typedef struct {
    f32 v[4];
} F32Arr4;

extern s32 func_80007d2c(char *, const char *);
extern s32 sprintf(char *, void *, ...);
extern void func_80058cc0(s32, Sprite *, s32);
extern void func_800590cc(s32, Sprite *, s32);
extern s32 ovl1_func_800a3e80(char *, s32, s32, s32);
extern Sprite *ovl1_func_800a4e38(s32);
extern StrArr4 ovl1_D_80099c08;
extern F32Arr4 ovl1_D_80099c18;
extern s32 ovl1_D_80099c28;
extern s32 ovl1_D_80099c30;
extern Color4 ovl1_D_800bdc84;
extern s32 ovl1_D_800c0868;
extern Sprite *ovl1_D_800c1624;
extern Unk80121710 D_80121710;

void ovl1_func_800b7420(u8 arg0) {
    char buf[32];
    StrArr4 names = ovl1_D_80099c08;
    F32Arr4 scales = ovl1_D_80099c18;

    func_80007d2c(buf, names.v[arg0]);
    if (arg0 != 3) {
        if (D_80121710.f06 == 1) {
            sprintf(buf, &ovl1_D_80099c28, names.v[arg0]);
        }
        if (D_80121710.f06 == 2) {
            sprintf(buf, &ovl1_D_80099c30, names.v[arg0]);
        }
    }
    ovl1_D_800c1624 = ovl1_func_800a4e38(ovl1_func_800a3e80(buf, 0x40, 0x40, 1));
    ovl1_D_800c1624->flags |= 0x06C00003;
    ovl1_D_800c1624->color = ovl1_D_800bdc84;
    ovl1_D_800c1624->color.a = 0;
    ovl1_D_800c1624->scaleX = (scales.v[arg0] * 512.0f) / 640.0f;
    ovl1_D_800c1624->scaleY = scales.v[arg0];
    ovl1_D_800c1624->x = ovl1_D_800c1624->scaleX * -224.0f;
    ovl1_D_800c1624->y = ovl1_D_800c1624->scaleY * -96.0f;
    func_80058cc0(ovl1_D_800c0868, ovl1_D_800c1624, 0xF);
    func_800590cc(ovl1_D_800c0868, ovl1_D_800c1624, 1);
}
