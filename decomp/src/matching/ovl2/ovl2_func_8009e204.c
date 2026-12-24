/* @rodata_f32 0x3eae147b=ovl2_D_800969f4 0x3ef5c28f=ovl2_D_800969f8 0x43700000=ovl2_D_800969fc 0xc3800000=ovl2_D_80096a00 0xc2400000=ovl2_D_80096a04 0x40a00000=ovl2_D_80096a08 0x3ec28f5c=ovl2_D_80096a0c 0x3ef0a3d7=ovl2_D_80096a10 0xc2c00000=ovl2_D_80096a14 0xc3000000=ovl2_D_80096a18 0x3e8f5c29=ovl2_D_80096a1c 0x3ebd70a4=ovl2_D_80096a20 0x443a4000=ovl2_D_80096a30 0x41f00000=ovl2_D_80096a34 0x3f800000=ovl2_D_80096a38,ovl2_D_80096a50,ovl2_D_80096a68 0x437f0000=ovl2_D_80096a3c 0x4f000000=ovl2_D_80096a40,ovl2_D_80096a44,ovl2_D_80096a48 0x419e0000=ovl2_D_80096a4c 0x40000000=ovl2_D_80096a54,ovl2_D_80096a6c 0x42dc0000=ovl2_D_80096a60 0x41200000=ovl2_D_80096a64 */
/* @rodata_f64 0x41f0000000000000=ovl2_D_80096a28,ovl2_D_80096a58 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    u8 pad0[0x14];
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
} FontLayer;

extern void func_8003cb48(f32, f32);
extern void func_800590cc(void *, FontLayer *, s32);
extern f32 func_8005ad34(f32);
extern FontLayer *ovl2_func_800a0644(void *);

extern u8 ovl2_D_800a1990;
extern u16 ovl2_D_800a1992;
extern u16 ovl2_D_800a1996;
extern void *ovl2_D_800a1ae0;
extern void *ovl2_D_800a1ae4;
extern void *ovl2_D_800a1ae8;
extern void *ovl2_D_800a1aec;
extern s32 D_80121720;
extern u8 D_801279e8[3];
extern u32 D_80129468;
extern u32 D_801294f8;

f32 ovl2_func_8009e204(u32 a) {
    FontLayer *l;
    f32 speed;

    l = ovl2_func_800a0644(ovl2_D_800a1aec);
    l->scaleX = ((f32)ovl2_D_800a1992 * 0.34f) / 240.0f;
    l->scaleY = ((f32)ovl2_D_800a1996 * 0.48f) / 240.0f;
    l->x = l->scaleX * -256.0f;
    l->y = (l->scaleY * -48.0f) + 5.0f;
    l->flags |= 0x02400001;
    func_800590cc(ovl2_D_800a1ae0, l, a > 0x3E3);

    {
        FontLayer *l2 = ovl2_func_800a0644(ovl2_D_800a1ae8);
        l2->scaleX = ((f32)ovl2_D_800a1992 * 0.38f) / 240.0f;
        l2->scaleY = ((f32)ovl2_D_800a1996 * 0.47f) / 240.0f;
        l2->x = l2->scaleX * -96.0f;
        l2->y = l2->scaleY * -128.0f;
        l2->flags |= 0x02400001;
        func_800590cc(ovl2_D_800a1ae0, l2, a > 0x3E3);
    }

    l = ovl2_func_800a0644(ovl2_D_800a1ae4);
    l->scaleX = ((f32)ovl2_D_800a1992 * 0.28f) / 240.0f;
    l->scaleY = ((f32)ovl2_D_800a1996 * 0.37f) / 240.0f;
    l->x = l->scaleX * -128.0f;
    l->y = l->scaleY * -128.0f;
    l->flags |= 0x02400000;
    func_800590cc(ovl2_D_800a1ae0, l, a < 0x5F);

    if (a >= 0x2E9 && a <= 0x307) {
        f32 x;
        f32 v;
        v = ((f32)a - 745.0f) / 30.0f;
        x = 1.0f;
        x -= v;
        v = func_8005ad34(x) * 255.0f;
        D_801279e8[0] = (u8)v;
        D_801279e8[1] = (u8)v;
        D_801279e8[2] = (u8)v;
    }
    if (a > 0x12C && a < 0x140) {
        func_8003cb48(19.75f, 19.75f);
    }
    ovl2_D_800a1990 = 0;
    speed = 1.0f;
    if (a < 0x50) {
        speed = 2.0f;
    }
    if (a >= 0x6E && a <= 0x78) {
        speed = (((f32)a - 110.0f) / 10.0f) + 1.0f;
    }
    if (a > 0x78 && a < 0x302) {
        speed = 2.0f;
    }
    if (!(D_80121720 & 1)) {
        if (a >= 0x30C && a <= 0x3E3) {
            D_80129468 |= 0x11;
            D_801294f8 &= ~0x11;
        } else {
            D_80129468 &= ~0x11;
            D_801294f8 |= 0x11;
        }
    }
    return speed;
}
