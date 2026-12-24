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

typedef struct Layer {
    u8 pad00[0x14];
    u32 flags;
    u8 pad18[0x14];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Layer;

extern void func_80058cc0(s32, Layer *, s32);
extern s32 ovl1_func_800a3e80(char *, s32, s32, s32);
extern Layer *ovl1_func_800a4e38(s32);
extern char ovl1_D_80099bd0[];
extern char ovl1_D_80099bdc[];
extern s32 ovl1_D_800c0868;
extern s32 ovl1_D_800c086c;
extern Layer *ovl1_D_800c161c;
extern Layer *ovl1_D_800c1620;
extern s32 ovl1_D_800c1628;

void ovl1_func_800b72f0(u8 arg0) {
    ovl1_D_800c1628 = ovl1_func_800a3e80(arg0 ? ovl1_D_80099bd0 : ovl1_D_80099bdc, 0x40, 0x40, 1);
    ovl1_D_800c161c = ovl1_func_800a4e38(ovl1_D_800c1628);
    ovl1_D_800c161c->flags |= 0x08C00003;
    ovl1_D_800c161c->r = 0xA;
    ovl1_D_800c161c->g = 0;
    ovl1_D_800c161c->b = 0;
    ovl1_D_800c161c->a = arg0 ? 0xFF : 0xC8;
    func_80058cc0(ovl1_D_800c086c, ovl1_D_800c161c, 0xF);

    ovl1_D_800c1620 = ovl1_func_800a4e38(ovl1_func_800a3e80(ovl1_D_80099bdc, 0x40, 0x40, 1));
    ovl1_D_800c1620->flags |= 0x02400003;
    ovl1_D_800c1620->r = 0;
    ovl1_D_800c1620->g = 0;
    ovl1_D_800c1620->b = 0;
    ovl1_D_800c1620->a = 0xFF;
    func_80058cc0(ovl1_D_800c0868, ovl1_D_800c1620, 0xF);
}
