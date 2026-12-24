/* @rodata_f32 0x3f800000=ovl1_D_80099ad8,ovl1_D_80099adc,ovl1_D_80099b28 0x41f00000=ovl1_D_80099ae0 0x437f0000=ovl1_D_80099b00,ovl1_D_80099b08 0x4f000000=ovl1_D_80099b04,ovl1_D_80099b0c 0x3fc00000=ovl1_D_80099b10 0x3f000000=ovl1_D_80099b14,ovl1_D_80099b2c 0x404ccccd=ovl1_D_80099b18 0x44000000=ovl1_D_80099b1c 0x44200000=ovl1_D_80099b20 0xc3000000=ovl1_D_80099b24 */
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
    u8 pad0[0x18];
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
    void *backBitmaps;
} HalView;

extern s32 func_80003724(void);
extern s16 func_80003b60(void);
extern s32 func_800097c4(void);
extern s32 func_80009e3c(void);
extern void func_8000a2a4(void);
extern s32 func_8000a3a8(void);
extern u32 func_80011394(HalView *);
extern s32 func_8001277c(void);
extern s32 func_800127ac(void);
extern s32 func_800166d8(s32);
extern s32 sprintf(char *, void *, ...);
extern void func_80058cc0(s32, Sprite *, s32);
extern void *func_80058ea8(s32);
extern s32 func_800590cc(s32, Sprite *, s32);
extern f32 func_8005ad34(f32);
extern void *func_8005b468(s32);
extern s32 func_8005c334(void);
extern s32 func_8006e830(void);
extern u32 func_8006eaa0(u8);
extern u8 sndSeqGetValid(s32);
extern void sndSeqVolume(s32, s32, s32, s32);
extern void func_8008da98(void);
extern u8 func_8008dae0(void);
extern s32 func_8008db88(s32, s32, s32);
extern s32 ovl1_func_800a4c2c(char *, s32, s32, s32, s32, s32);
extern void ovl1_func_800a4e04(s32, s16, s16);
extern Sprite *ovl1_func_800a4e38(s32);
extern void ovl1_func_800a5030(void);
extern u8 ovl1_func_800aad70(s32, f32);
extern void ovl1_func_800aaf9c(s32);
extern void ovl1_func_800aafb0(void);
extern void ovl1_func_800aff68(void);
extern s32 ovl1_func_800b07f8(HalView *, f32, f32);
extern s32 ovl1_func_800b6d0c(HalView *);
extern s32 ovl1_func_800b6e28(HalView *, f32, f32, f32);
extern void ovl1_func_800b71b0(s32, u8);
extern void ovl1_func_800b72f0(s32);
extern void ovl1_func_800b7420(u8);
extern u8 ovl1_func_800b75ec(s32, u8, u8);
extern void ovl1_func_800bb57c(void);
extern s32 ovl1_func_800bbfc8(f32, f32);
extern s32 ovl1_func_800bc268(f32, s32);
extern f32 ovl1_func_800bd404(void);
extern s32 func_800847e8(s32, u16, void *, s32);
extern s32 ovl1_D_80099218;
typedef struct {
    s32 a[4];
} Songs4;

extern Songs4 ovl1_D_80099ac8;
extern s32 ovl1_D_800c0860;
extern f32 ovl1_D_800c0864;
extern s32 ovl1_D_800c0868;
extern s32 ovl1_D_800c086c;
extern HalView ovl1_D_800c0880;
extern s32 ovl1_D_800c08ec;
extern s32 ovl1_D_800c08f8;
extern s32 ovl1_D_800c0944;
extern Sprite *ovl1_D_800c1620;
extern Sprite *ovl1_D_800c1624;
extern s32 D_801294f0;

void ovl1_func_800b6588(u8 pad, s32 stats, u8 level, u8 mode) {
    char buf[16];
    Songs4 songs;
    u8 done;
    f32 fadeOut;
    f32 songDelay;
    f32 waitT;
    f32 alpha1;
    f32 alpha2;
    f32 alpha3;
    f32 dt;
    f32 spinDir;
    u8 speechDone;
    u8 songDone;
    u32 state;
    s32 medal;

    done = 0;
    songs = ovl1_D_80099ac8;
    alpha1 = 0.0f;
    ovl1_func_800aff68();
    ovl1_func_800bb57c();
    ovl1_func_800b6d0c(&ovl1_D_800c0880);
    sprintf(buf, &ovl1_D_80099218, (s16)(func_80003b60() % 7) + 1);
    ovl1_D_800c08f8 = ovl1_func_800a4c2c(buf, 2, 0x40, 0x20, 0, D_801294f0);
    func_80058cc0(ovl1_D_800c086c, ovl1_func_800a4e38(ovl1_D_800c08f8), 0xA);
    func_800590cc(ovl1_D_800c086c, ovl1_func_800a4e38(ovl1_D_800c08f8), 1);
    ovl1_func_800a4e04(ovl1_D_800c08f8, -0x100, -0xE0);
    ovl1_func_800b7420(mode);
    ovl1_func_800aafb0();
    medal = ovl1_func_800b75ec(stats, level, mode);
    ovl1_func_800b71b0(ovl1_D_800c08ec, medal);
    spinDir = 1.0f;
    ovl1_func_800b72f0(medal == 0);
    ovl1_func_800bbfc8(0.0f, 0.0f);
    ovl1_D_800c0860 = func_800847e8(0x1D, (u16)songs.a[mode], func_8005b468(songs.a[mode]), 0);
    ovl1_D_800c0864 = 0.0f;
    alpha2 = 0.0f;
    speechDone = 0;
    fadeOut = 0.0f;
    songDelay = 1.0f;
    alpha3 = 0.0f;
    waitT = 0.0f;
    songDone = 0;
    state = 0;
    do {
        void *savedRoot;
        dt = ovl1_func_800bd404();
        func_80003724();
        func_8006e830();
        ovl1_D_800c0864 += dt * 30.0f;
        func_80003b60();
        func_8001277c();
        func_800097c4();
        ovl1_D_800c0880.root = NULL;
        switch (state) {
        case 0:
            if (alpha1 == 1.0f) {
                alpha3 += dt;
                if (alpha3 > 1.0f) {
                    alpha3 = 1.0f;
                }
                ovl1_D_800c1624->a = (u8)(u32)(alpha3 * 255.0f);
                if (alpha3 == 1.0f) {
                    state = 1;
                }
            }
            break;
        case 1:
            if (func_8006eaa0(pad) & 0x9000) {
                state = 2;
            } else if (songDone) {
                state = 2;
            }
            break;
        case 2:
            alpha2 += dt;
            if (alpha2 > 1.0f) {
                alpha2 = 1.0f;
            }
            ovl1_func_800bbfc8(alpha2, dt);
            ovl1_D_800c1624->a = (u8)(u32)((1.0f - alpha2) * 255.0f);
            if (alpha2 == 1.0f) {
                func_800590cc(ovl1_D_800c0868, ovl1_D_800c1624, 0);
                state = 3;
            }
            break;
        case 3:
            waitT += dt;
            if (!speechDone && (waitT > 1.5f) && (mode == 0)) {
                speechDone = 1;
            }
            if (func_8006eaa0(pad) & 0x9000) {
                if (ovl1_D_800c0944 != 0) {
                    ovl1_func_800aaf9c(ovl1_D_800c0944);
                }
                func_8008db88(0x43, 0x6E, 0x40);
                sndSeqVolume(0, 0x6D6, ovl1_D_800c0860, 1);
                state = 5;
                func_800166d8(8);
            }
            ovl1_func_800bbfc8(alpha2, dt);
            break;
        case 5:
            fadeOut += dt * 0.5f;
            if (fadeOut > 1.0f) {
                fadeOut = 1.0f;
                done = 1;
            }
            ovl1_D_800c1620->scaleX = (func_8005ad34(fadeOut) * 3.2f * 512.0f) / 640.0f;
            ovl1_D_800c1620->scaleY = func_8005ad34(fadeOut) * 3.2f;
            ovl1_D_800c1620->x = ovl1_D_800c1620->scaleX * -128.0f;
            ovl1_D_800c1620->y = ovl1_D_800c1620->scaleY * -128.0f;
            func_800590cc(ovl1_D_800c0868, ovl1_D_800c1620, 1);
            break;
        }
        if (!sndSeqGetValid(ovl1_D_800c0860)) {
            songDelay -= dt;
            if (songDelay < 0.0f) {
                ovl1_D_800c0860 = func_800847e8(0xC, 0x1C, func_8005b468(0x1C), 0);
                songDone = 1;
            }
        }
        if ((ovl1_D_800c0944 != 0) && (ovl1_func_800aad70(ovl1_D_800c0944, dt) == 1)) {
            sndSeqVolume(0x78, 0x1F4, ovl1_D_800c0860, 0);
            ovl1_D_800c0944 = 0;
        }
        if (spinDir > 0.0f) {
            alpha1 += dt * 0.5f;
            if (alpha1 > 1.0f) {
                alpha1 = 1.0f;
            }
        } else {
            alpha1 -= dt;
            if (alpha1 < 0.0f) {
                alpha1 = 0.0f;
            }
        }
        if (medal != 0) {
            f32 sc = func_8005ad34(alpha1);
            ovl1_func_800b6e28(&ovl1_D_800c0880, sc, ovl1_D_800c0864, 0.0f);
            ovl1_func_800bc268(sc, 0);
        } else {
            f32 sc = func_8005ad34(alpha1);
            ovl1_func_800b07f8(&ovl1_D_800c0880, sc, ovl1_D_800c0864);
            ovl1_func_800bc268(sc, 1);
        }
        savedRoot = ovl1_D_800c0880.root;
        ovl1_D_800c0880.root = NULL;
        ovl1_D_800c0880.backBitmaps = func_80058ea8(ovl1_D_800c086c);
        ovl1_D_800c0880.bitmaps = NULL;
        func_80011394(&ovl1_D_800c0880);
        func_800127ac();
        ovl1_D_800c0880.bitmaps = func_80058ea8(ovl1_D_800c0868);
        ovl1_D_800c0880.backBitmaps = NULL;
        ovl1_D_800c0880.root = savedRoot;
        func_80011394(&ovl1_D_800c0880);
        func_80009e3c();
        func_8000a3a8();
    } while (done != 1);
    func_8000a2a4();
    ovl1_func_800a5030();
    func_8005c334();
    func_8008da98();
    while (!func_8008dae0()) {
    }
}
