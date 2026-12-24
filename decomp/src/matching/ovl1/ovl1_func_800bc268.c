/* @rodata_f32 0x3d4ccccd=ovl1_D_8009a148,ovl1_D_8009a16c 0x3fd66666=ovl1_D_8009a14c 0x44000000=ovl1_D_8009a150 0x44200000=ovl1_D_8009a154 0x3f89999a=ovl1_D_8009a158,ovl1_D_8009a15c 0xc3000000=ovl1_D_8009a160 0x41600000=ovl1_D_8009a164 0x41900000=ovl1_D_8009a168 */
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
    u8 pad0[0x24];
    f32 scaleX;
    f32 scaleY;
} Sprite;

extern void func_800590cc(s32, Sprite *, s32);
extern void ovl1_func_800a4e04(s32, s16, s16);
extern s32 ovl1_D_800c086c;
extern Sprite *ovl1_D_800c161c;
extern s32 ovl1_D_800c1628;

void ovl1_func_800bc268(f32 arg0, u8 arg1) {
    if (arg0 > 0.05f) {
        f32 s = arg0 * 1.675f;
        ovl1_D_800c161c->scaleX = (s * 512.0f) / 640.0f;
        if (arg1 != 0) {
            ovl1_D_800c161c->scaleX *= 1.075f;
        }
        ovl1_D_800c161c->scaleY = s;
        if (arg1 != 0) {
            ovl1_D_800c161c->scaleY *= 1.075f;
        }
        ovl1_func_800a4e04(ovl1_D_800c1628,
            (s16)(s32)((ovl1_D_800c161c->scaleX * -128.0f) + 14.0f),
            (s16)(s32)((ovl1_D_800c161c->scaleY * -128.0f) + 18.0f));
    }
    func_800590cc(ovl1_D_800c086c, ovl1_D_800c161c, (arg0 > 0.05f) ? 1 : 0);
}
