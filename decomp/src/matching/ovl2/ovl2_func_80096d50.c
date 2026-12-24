/* @rodata_f32 0x3f800000=ovl2_D_80096108,ovl2_D_8009610c 0x3f7ffcb9=ovl2_D_80096110 0x41800000=ovl2_D_80096114 0x40c00000=ovl2_D_80096118 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 level;
    u8 pad1[0xF];
    u32 flags;
    u8 pad14[0xC];
    u8 volume[3];
    u8 expansionPak;
} GameInfo;

typedef struct {
    s32 pos[3];
    s32 padC[5];
} CsCamera;

typedef struct {
    u8 pad0[0x44];
    u32 numFrames;
    u8 pad48[8];
    f32 seconds;
    f32 fps;
    u8 pad58[0x12C0];
    CsCamera cameras[6];
} CsScript;

typedef struct {
    void *root;
    u8 pad4[0x5C];
} HalView;

extern void func_80003724(void);
extern void func_800097c4(void);
extern void func_80009e3c(void);
extern void func_8000a2a4(void);
extern void func_8000a3a8(void);
extern void func_8001277c(void);
extern void func_800352e8(void);
extern void func_80035cac(u16, s32, f32 *);
extern void func_8003cef0(f32);
extern void func_8003d814(f32);
extern void func_8003e6f8(void *);
extern void func_8004be50(f32);
extern void func_8004d544(f32);
extern void func_8005b300(void);
extern void func_8005b7dc(f32);
extern void func_8005bd50(f32);
extern void func_80062dec(u8);
extern void func_80062ef4(void);
extern u8 func_8006385c(u8);
extern void func_8006e830(void);
extern u32 func_8006eaa0(u8);
extern void func_8008d91c(s32, s32, s32);

extern CsScript *ovl2_func_800975f0(u8, u8);
extern void ovl2_func_80097cb4(u16, u8);
extern void ovl2_func_80097f90(HalView *, void *);
extern void ovl2_func_800980b4(HalView *, u8);
extern void ovl2_func_80098188(HalView *, u8);
extern void *ovl2_func_800983b4(HalView *, CsScript *, u8, void *, f32);
extern void ovl2_func_800993f0(HalView *, CsScript *, f32, f32);
extern u8 ovl2_func_80099980(CsScript *, s32, u8, f32, s32);
extern void ovl2_func_8009aa8c(HalView *, u8, u8);
extern void ovl2_func_8009ad4c(CsScript *, void *);
extern void ovl2_func_8009b184(CsScript *, void *, f32);
extern void ovl2_func_8009b620(f32);
extern void ovl2_func_8009ccec(HalView *, f32);
extern f32 ovl2_func_8009e204(u32);
extern void ovl2_func_8009e670(u32, f32);
extern u8 ovl2_func_8009f908(u8, u8);
extern void ovl2_func_8009fb10(CsScript *);
extern void ovl2_func_8009fb18(void);
extern void ovl2_func_8009fb5c(void);
extern void ovl2_func_8009fdf4(CsScript *, f32);
extern void ovl2_func_8009ffa8(void);
extern void ovl2_func_800a00cc(u8, u8);
extern void ovl2_func_800a0240(void);
extern f32 ovl2_func_800a0348(void);
extern void ovl2_func_800a03f0(void *, HalView *, f32);
extern u8 ovl2_func_800a0528(void);
extern u8 ovl2_func_800a0538(void *, HalView *, f32);
extern void ovl2_func_800a05f4(void *, HalView *);
extern f32 ovl2_func_800a0650(void);

extern u8 ovl2_D_800a1990;
extern void *ovl2_D_800a19a0[4];
extern void *ovl2_D_800a1adc;
extern u8 ovl2_D_800a1af4;
extern u8 ovl2_D_800a1afc;
extern u8 ovl2_D_800a1afd;
extern u8 ovl2_D_800a1afe;
extern u8 ovl2_D_800a1aff;
extern u16 ovl2_D_800a1b02;
extern u16 ovl2_D_800a1b04;
extern s32 ovl2_D_800a1b08;
extern f32 ovl2_D_800a1b0c;
extern CsScript *ovl2_D_800a28e4;
extern u8 ovl2_D_800a2918[];
extern void *ovl2_D_800a29e8;

extern u8 D_80121708;
extern u8 D_80121709;
extern GameInfo D_80121710;
extern u32 D_80121740;
extern u8 D_80121770;
extern f32 D_80121774;
extern s32 D_801288b4;
extern s32 D_8012946c;
extern u16 D_8012a130[];

void ovl2_func_80096d50(u16 level, u8 type, u8 flag) {
    HalView view;
    f32 msgDt;
    u8 wasEnhanced;
    u8 savedMaster;
    u8 savedMusic;
    u8 savedSpeech;
    s8 cam;
    s32 k;
    f32 speed;
    f32 t;

    if (!ovl2_func_8009f908((u8)level, type)) {
        return;
    }
    wasEnhanced = D_80121710.flags & 1;
    savedMaster = D_80121710.volume[0];
    savedMusic = D_80121710.volume[1];
    savedSpeech = D_80121710.volume[2];
    if (type == 2 || (D_80121710.flags & 0x20)) {
        D_80121710.volume[0] = 0x7F;
        D_80121710.volume[1] = 0x7F;
        D_80121710.volume[2] = 0x7F;
        if (D_80121710.expansionPak != 0) {
            D_80121710.flags |= 1;
        }
        func_80062ef4();
    }
    D_80121710.level = (u8)(D_80121740 = level);
    D_801288b4 = 0;
    ovl2_D_800a1b02 = 0;
    ovl2_D_800a1b0c = 0.0f;
    ovl2_D_800a1aff = 0;
    D_8012946c = 0;
    ovl2_D_800a1990 = 3;
    D_80121709 = 1;
    D_80121770 = (type == 1);
    D_80121708 = (type == 2 && level == 3);
    ovl2_D_800a1afc = 0;
    ovl2_D_800a1b04 = 0;
    ovl2_D_800a1af4 = 0;
    ovl2_D_800a1afd = 0;
    D_80121774 = 0.0f;
    ovl2_func_8009aa8c(&view, (u8)level, type);
    ovl2_func_80097cb4(level, type);
    ovl2_func_800a00cc((u8)level, type);
    ovl2_D_800a28e4 = ovl2_func_800975f0((u8)level, type);
    ovl2_func_8009fb5c();
    ovl2_func_8009ffa8();
    speed = 1.0f;
    t = 0.0f;
    ovl2_D_800a1b08 = 0;
    for (cam = 0; cam < 6; cam++) {
        if (ovl2_D_800a28e4->cameras[cam].pos[0] != 0) {
            break;
        }
    }
    view.root = NULL;
    for (k = 0; k < 4; k++) {
        ovl2_D_800a19a0[k] = NULL;
    }
    ovl2_D_800a29e8 = ovl2_func_800983b4(&view, ovl2_D_800a28e4, (u8)cam, ovl2_D_800a2918, 0.0f);
    ovl2_func_8009ad4c(ovl2_D_800a28e4, ovl2_D_800a2918);

    for (;;) {
        f32 dt = ovl2_func_800a0348();
        f32 fade;
        u8 skip;

        func_80003724();
        func_8006e830();
        ovl2_D_800a1b0c += dt;
        D_80121774 += dt;
        if (ovl2_func_800a0538(ovl2_D_800a1adc, &view, dt)) {
            break;
        }
        fade = ovl2_func_800a0650();
        if (fade != 1.0f) {
            func_8005b7dc(fade);
        }
        t += (dt * speed) / ovl2_D_800a28e4->seconds;
        t = (t < 0.99995f) ? t : 0.99995f;
        ovl2_D_800a1b08 = (s32)(t * ovl2_D_800a28e4->fps * ovl2_D_800a28e4->seconds);

        if (type != 2) {
            if (D_80121710.flags & 0x20) {
                skip = 1;
            } else {
                skip = func_8006385c((u8)(level + (type == 0 ? 6 : 0x16)));
            }
        } else if (level == 0x13) {
            skip = (ovl2_D_800a1b08 < 0x5F) ? 0 : func_8006385c(0);
        } else {
            skip = 0;
        }
        if (D_80121708 != 0) {
            switch (ovl2_D_800a1afe) {
            case 0:
                if (ovl2_D_800a1b08 >= 0x222) {
                    ovl2_D_800a1afc = 1;
                }
                break;
            case 1:
                if (ovl2_D_800a1b08 >= 0x222) {
                    ovl2_D_800a1afc = 1;
                }
                break;
            case 2:
                if (ovl2_D_800a1b08 >= 0x47F) {
                    ovl2_D_800a1afc = 1;
                }
                break;
            }
        }
        if (D_80121710.flags & 0x400) {
            skip = 1;
        }
        if (D_80121710.flags & 0x20) {
            skip = 1;
        }
        {
            u8 pressed = 0;
            if (skip) {
                pressed = (func_8006eaa0(flag) & 0x9000) != 0;
            }
            skip = pressed;
            if (((D_80121710.flags & 0x400) || (D_80121710.flags & 0x20)) && skip) {
                D_80121710.flags |= 0x800;
            }
            skip = (skip || ovl2_D_800a1afc != 0);
        }
        if ((u32)ovl2_D_800a1b08 >= ovl2_D_800a28e4->numFrames - 0xA || skip) {
            if (!ovl2_func_800a0528()) {
                ovl2_func_800a03f0(ovl2_D_800a1adc, &view, D_80121708 ? 6.0f : 16.0f);
                func_8008d91c(0, D_80121708 ? 0x546 : 0x12C, 0xFD);
                func_8008d91c(0, 0x12C, 0xFE);
            }
        }
        func_8001277c();
        cam = ovl2_func_80099980(ovl2_D_800a28e4, ovl2_D_800a1b08, (u8)cam, t, 0);
        ovl2_D_800a29e8 = ovl2_func_800983b4(&view, ovl2_D_800a28e4, (u8)cam, ovl2_D_800a2918, t);
        ovl2_func_80097f90(&view, ovl2_D_800a2918);
        ovl2_func_800993f0(&view, ovl2_D_800a28e4, t, dt);
        ovl2_func_8009b620(t);
        ovl2_func_8009ccec(&view, dt);
        ovl2_func_8009fdf4(ovl2_D_800a28e4, dt);
        msgDt = dt;
        func_80035cac(D_8012a130[6], 3, &msgDt);
        func_80035cac(D_8012a130[8], 3, &msgDt);
        func_80035cac(D_8012a130[10], 3, &msgDt);
        func_80035cac(D_8012a130[3], 3, &msgDt);
        func_80035cac(D_8012a130[4], 3, &msgDt);
        func_80035cac(D_8012a130[7], 3, &msgDt);
        func_80035cac(D_8012a130[27], 3, &msgDt);
        func_8003cef0(dt);
        func_8004be50(dt);
        func_8003d814(dt);
        if (type == 2) {
            if (level != 3) {
                if (level == 0x13) {
                    speed = ovl2_func_8009e204(ovl2_D_800a1b08);
                }
            } else {
                ovl2_func_8009e670(ovl2_D_800a1b08, dt);
            }
        }
        func_8003e6f8(ovl2_D_800a29e8);
        ovl2_func_800980b4(&view, (u8)level);
        func_8005bd50(dt);
        func_8004d544(dt);
        ovl2_func_8009b184(ovl2_D_800a28e4, ovl2_D_800a2918, dt);
        func_800097c4();
        ovl2_func_80098188(&view, (u8)level);
        func_80009e3c();
        func_8000a3a8();
    }

    func_8000a2a4();
    ovl2_func_800a05f4(ovl2_D_800a1adc, &view);
    func_8005b300();
    ovl2_func_8009fb10(ovl2_D_800a28e4);
    ovl2_func_800a0240();
    ovl2_func_8009fb18();
    if (type == 2 || (D_80121710.flags & 0x20)) {
        D_80121710.volume[0] = savedMaster;
        D_80121710.volume[1] = savedMusic;
        D_80121710.volume[2] = savedSpeech;
        func_80062ef4();
        D_80121710.flags &= ~1;
        if (wasEnhanced != 0) {
            D_80121710.flags |= 1;
        }
    }
    D_80121709 = 0;
    D_80121770 = 0;
    D_80121708 = 0;
    if (type == 2 && level == 0x13) {
        func_80062dec(0);
    }
    if (!(D_80121710.flags & 0x20) && type != 2) {
        func_80062dec((u8)(level + (type == 0 ? 6 : 0x16)));
    }
    func_800352e8();
}
