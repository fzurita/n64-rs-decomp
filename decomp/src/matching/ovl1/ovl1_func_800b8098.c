/* @rodata_f32 0x3f800000=ovl1_D_80099ca4 0x404ccccd=ovl1_D_80099ca8 0x41f00000=ovl1_D_80099cac 0x3f000000=ovl1_D_80099cb0 0x3fc00000=ovl1_D_80099cb4 0x3d4ccccd=ovl1_D_80099cb8,ovl1_D_80099cc0 0xc3000000=ovl1_D_80099cbc */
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
    u8 pad0[0x14];
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} Sprite;

typedef struct {
    void *root;
    s32 f04;
    void *bitmaps;
    s32 f0C;
} HalView;

extern s32 func_80003724(void);
extern s32 func_80003b60(void);
extern s32 func_800097c4(void);
extern s32 func_80009e3c(void);
extern void func_8000a2a4(void);
extern s32 func_8000a3a8(void);
extern u32 func_80011394(HalView *);
extern s32 func_8001277c(void);
extern s32 func_800127ac(void);
extern void func_80058cc0(s32, Sprite *, s32);
extern void *func_80058ea8(s32);
extern void func_800590cc(s32, Sprite *, s32);
extern f32 func_8005ad34(f32);
extern void *func_8005b468(s32);
extern s32 func_8006e830(void);
extern void sndSeqVolume(s32, s32, s32, s32);
extern void func_8008da98(void);
extern u8 func_8008dae0(void);
extern s32 func_8008dfac(void);
extern s32 ovl1_func_800a3e80(void *, s32, s32, s32);
extern s32 ovl1_func_800a4c2c(void *, s32, s32, s32, s32, s32);
extern void ovl1_func_800a4e04(s32, s16, s16);
extern Sprite *ovl1_func_800a4e38(s32);
extern void ovl1_func_800a5030(void);
extern void ovl1_func_800a519c(s32, HalView *, f32);
extern u8 ovl1_func_800a52bc(s32, HalView *, f32);
extern u8 ovl1_func_800a53b8(void);
extern void ovl1_func_800a53c8(s32, HalView *);
extern void ovl1_func_800b8530(void);
extern s32 ovl1_func_800b85f4(void *, f32, f32);
extern s32 ovl1_func_800bb6a0(void);
extern void *ovl1_func_800bc084(void);
extern f32 ovl1_func_800bd404(void);
extern s32 func_800847e8(s32, s32, void *, s32);
extern s32 ovl1_D_80099bdc;
extern s32 ovl1_D_80099c9c;
extern s32 ovl1_D_800c0860;
extern f32 ovl1_D_800c0864;
extern s32 ovl1_D_800c0868;
extern s32 ovl1_D_800c086c;
extern HalView ovl1_D_800c0880;
extern s32 ovl1_D_800c08f8;
extern Sprite *ovl1_D_800c1620;
extern u8 ovl1_D_800c162c;
extern s32 D_801294f0;

void ovl1_func_800b8098(void) {
    u8 musicStarted;
    u8 done;
    u32 state;
    f32 dt;
    f32 alpha;
    f32 fade;
    f32 elapsed;
    void *ctx;

    ovl1_func_800b8530();
    ovl1_D_800c08f8 = ovl1_func_800a4c2c(&ovl1_D_80099c9c, 2, 0x40, 0x1E, 0, D_801294f0);
    ovl1_func_800bb6a0();
    alpha = 1.0f;
    func_80058cc0(ovl1_D_800c0868, ovl1_func_800a4e38(ovl1_D_800c08f8), 0xA);
    fade = 1.0f;
    func_800590cc(ovl1_D_800c0868, ovl1_func_800a4e38(ovl1_D_800c08f8), 1);
    ovl1_func_800a4e04(ovl1_D_800c08f8, -0x140, -0x96);
    ovl1_D_800c1620 = ovl1_func_800a4e38(ovl1_func_800a3e80(&ovl1_D_80099bdc, 0x40, 0x40, 1));
    ovl1_D_800c1620->flags |= 0x02400003;
    ovl1_D_800c1620->r = 0;
    ovl1_D_800c1620->g = 0;
    ovl1_D_800c1620->b = 0;
    ovl1_D_800c1620->a = 0xFF;
    func_80058cc0(ovl1_D_800c086c, ovl1_D_800c1620, 0xF);
    ctx = ovl1_func_800bc084();
    musicStarted = 0;
    done = 0;
    state = 0;
    ovl1_D_800c0864 = 0.0f;
    elapsed = 0.0f;
    ovl1_D_800c162c = 0;
    while (1) {
        dt = ovl1_func_800bd404();
        func_80003724();
        func_8006e830();
        elapsed += dt;
        ovl1_D_800c0864 += dt * 30.0f;
        func_80003b60();
        if ((elapsed > 0.5f) && !musicStarted) {
            ovl1_D_800c0860 = func_800847e8(0x20, 0x5E, func_8005b468(0x5E), 0);
            musicStarted = 1;
        }
        ovl1_D_800c0880.root = NULL;
        switch (state) {
        case 0:
            fade -= dt * 1.5f;
            if (fade < 0.0f) {
                fade = 0.0f;
            }
            ovl1_func_800b85f4(ctx, alpha, dt);
            if (ovl1_D_800c162c != 0) {
                state = 1;
            }
            break;
        case 1:
            alpha -= dt;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            ovl1_func_800b85f4(ctx, 1.0f, dt);
            if ((alpha == 0.0f) && !ovl1_func_800a53b8()) {
                ovl1_func_800a519c(ovl1_D_800c086c, &ovl1_D_800c0880, 16.0f);
                state = 2;
                sndSeqVolume(0, 0x190, ovl1_D_800c0860, 1);
            }
            break;
        case 2:
            if (ovl1_func_800a52bc(ovl1_D_800c086c, &ovl1_D_800c0880, dt)) {
                done = 1;
            }
            break;
        }
        if (fade > 0.05f) {
            ovl1_D_800c1620->scaleX = func_8005ad34(fade) * 3.2f;
            ovl1_D_800c1620->scaleY = func_8005ad34(fade) * 3.2f;
            ovl1_D_800c1620->x = ovl1_D_800c1620->scaleX * -128.0f;
            ovl1_D_800c1620->y = ovl1_D_800c1620->scaleY * -128.0f;
        }
        func_800590cc(ovl1_D_800c086c, ovl1_D_800c1620, fade > 0.05f);
        if (done == 1) {
            break;
        }
        func_8001277c();
        func_800097c4();
        ovl1_D_800c0880.bitmaps = func_80058ea8(ovl1_D_800c0868);
        func_80011394(&ovl1_D_800c0880);
        func_800127ac();
        ovl1_D_800c0880.bitmaps = func_80058ea8(ovl1_D_800c086c);
        func_80011394(&ovl1_D_800c0880);
        func_80009e3c();
        func_8000a3a8();
    }
    func_8000a2a4();
    ovl1_func_800a53c8(ovl1_D_800c086c, &ovl1_D_800c0880);
    ovl1_func_800a5030();
    func_8008da98();
    while (!func_8008dae0()) {
    }
    func_8008dfac();
}
