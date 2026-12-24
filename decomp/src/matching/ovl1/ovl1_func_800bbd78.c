/* @rodata_f32 0x3f800000=ovl1_D_8009a12c */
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
    u8 pad0[8];
    s16 f08;
    s16 f0A;
    s32 f0C;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    u8 f2C;
    u8 f2D;
    u8 f2E;
    u8 f2F;
} Sprite;

typedef struct {
    u8 pad0[0xC];
    s32 f0C;
} TexObj;

extern void *func_800020c0(s32, s32);
extern s32 func_80007ff0(void *, s32, s32);
extern TexObj *ovl1_func_800a4e38(s32);

Sprite *ovl1_func_800bbd78(s32 arg0, s16 arg1, s16 arg2) {
    Sprite *s;
    Sprite *s1;
    TexObj *tex;

    s = (Sprite *)func_800020c0(0x78, 0);
    func_80007ff0(s, 0, 0x78);
    tex = ovl1_func_800a4e38(arg0);
    s1 = s + 1;
    s->f18 = s1->f18 = (f32)arg1;
    s->f1C = s1->f1C = (f32)arg2;
    s->f28 = s1->f28 = 1.0f;
    s->f24 = s1->f24 = 1.0f;
    s->f14 |= 3;
    s1->f14 |= 3;
    s->f0C = s1->f0C = tex->f0C;
    s->f08 = s1->f08 = 2;
    s->f0A = s1->f0A = 1;
    s->f2C = 0xFF;
    s->f2D = 0x8F;
    s->f2E = 0x20;
    s1->f2C = 0x18;
    s1->f2D = 0x28;
    s1->f2E = 0x48;
    return s;
}
