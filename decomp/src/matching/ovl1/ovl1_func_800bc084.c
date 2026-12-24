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

extern void *func_800020c0(s32, s32);
extern s32 func_80007ff0(void *, s32, s32);
extern void func_80077130(s32, s32, s32, s32);
extern void *func_800799b0(s32, u8);
extern void func_800799e0(s32, s32);
extern void func_80079bc8(s32, u8, void *);
extern s32 ovl1_D_800bdc50;
extern s32 ovl1_D_800bdc74;
extern s32 ovl1_D_800c0868;

typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0xC];
    s8 f14;
    s8 f15;
    u8 pad16[0x4A];
    s8 f60;
} Unk800bc084;

Unk800bc084 *ovl1_func_800bc084(void) {
    u8 i;
    Unk800bc084 *obj;
    s32 v;

    obj = (Unk800bc084 *)func_800020c0(0x64, 0);
    func_80007ff0(obj, 0, 0x64);
    func_80077130(ovl1_D_800c0868, 9, 0x12, 0x1000);
    func_800799e0(9, 0x14);
    for (i = 0; i < 18; i++) {
        func_800799b0(9, i);
        func_80079bc8(9, i, &ovl1_D_800bdc74);
    }
    v = ovl1_D_800bdc50;
    obj->f15 = 0;
    obj->f14 = 0;
    obj->f60 = 0;
    obj->f04 = v;
    obj->f00 = v;
    return obj;
}
