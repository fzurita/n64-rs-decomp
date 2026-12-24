/* @rodata_f32 0x3f800000=ovl1_D_80099fc8,ovl1_D_80099fd0,ovl1_D_80099ff0,ovl1_D_80099ff8,ovl1_D_8009a07c,ovl1_D_8009a098 0x40400000=ovl1_D_80099fcc 0x437f0000=ovl1_D_80099fd4,ovl1_D_80099fe0,ovl1_D_80099fe8 0x4f000000=ovl1_D_80099fd8,ovl1_D_80099fdc,ovl1_D_80099fe4,ovl1_D_80099fec 0x3f000000=ovl1_D_80099ff4,ovl1_D_80099ffc,ovl1_D_8009a078 0x40490fdb=ovl1_D_8009a080 0x41200000=ovl1_D_8009a084 0x41c80000=ovl1_D_8009a088 0x3d4ccccd=ovl1_D_8009a08c 0x404ccccd=ovl1_D_8009a090 0xc3000000=ovl1_D_8009a094 */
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

typedef struct HalNode {
    struct HalNode *next;
    struct HalNode *prev;
} HalNode;

typedef struct {
    HalNode *root;
    void *lights;
    void *bitmaps;
    void *backBitmaps;
} HalView;

typedef struct {
    u8 pad00[0x14];
    u32 flags;
    f32 x;
    f32 y;
    u8 pad20[4];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer;

typedef struct {
    s16 x;
    s16 y;
} MenuPos;

typedef struct {
    u32 unk00;
    u8 screen;
    u8 back;
    u8 pad06[2];
    char *items[8];
    u8 kind[8];
    MenuPos pos[8];
    u8 pad50[4];
    f32 scale[8];
    s32 value[8];
    u8 selected;
    u8 count;
    s16 baseY;
    u16 mask;
    u8 pad9A[2];
    f32 shadow;
    f32 phase;
    u8 padA4[0x0C];
    f32 layerX[8];
    f32 layerY[8];
} Menu;

typedef struct {
    u8 *name;
    s32 song;
} SongEntry;

typedef struct {
    u16 song;
    u16 group;
} SongGroup;

typedef struct {
    u8 pad00[0x14];
    s32 group;
    s32 song;
    s32 threadId;
} AudioMsg;

typedef struct {
    u8 pad00[0x10];
    u32 flags;
    u32 unk14;
    u32 progressFlags;
} GameInfo;

extern void *func_800020c0(s32, s32);
extern void func_80003724(void);
extern void func_80003b90(s32);
extern void *func_800075f4(s32);
extern void func_800076a8(s32, s32, void *, s32);
extern void func_80007d2c(char *, u8 *);
extern void func_80007ff0(void *, s32, s32);
extern void func_800097c4(void);
extern void func_80009e3c(void);
extern void func_8000a2a4(void);
extern void func_8000a3a8(void);
extern void func_80011394(HalView *);
extern void func_8001277c(void);
extern void func_800127ac(void);
extern void func_800166d8(s32);
extern f32 func_8002b2e0(f32);
extern void func_80058cc0(void *, FontLayer *, s32);
extern void *func_80058ea8(void *);
extern void func_800590cc(void *, FontLayer *, s32);
extern f32 func_8005ad34(f32);
extern void func_8005b3b0(s32);
extern void *func_8005b468(s32);
extern void func_8005c334(void);
extern void func_8006e830(void);
extern u32 func_8006eaa0(u8);
extern void func_80077ca4(s32, u16, f32);
extern FontLayer *func_800799b0(s32, u16);
extern void *func_80079a70(s32, char *, u16, s16, s16);
extern void func_80079bc8(s32, s32, u8 *);
extern void func_8007dc6c(s32);
extern u8 sndSeqGetValid(s32);
extern void sndSeqVolume(s32, s32, s32, s32);
extern void func_80084624(void);
extern s32 func_800847e8(u16, u16, void *, void *);
extern void func_8008da98(void);
extern u8 func_8008dae0(void);
extern void func_8008db88(s32, s32, s32);
extern void *ovl1_func_800a3e80(char *, s32, s32, s32);
extern void *ovl1_func_800a4c2c(char *, s32, s32, s32, void *, s32);
extern void ovl1_func_800a4e04(void *, s16, s16);
extern FontLayer *ovl1_func_800a4e38(void *);
extern void ovl1_func_800a5030(void);
extern Menu *ovl1_func_800b0d04(u8, u8, s32);
extern void ovl1_func_800b2078(Menu *, f32, f32, s32, s32);
extern void ovl1_func_800bad64(void);
extern void ovl1_func_800baf08(HalView *, void *, f32, f32);
extern void ovl1_func_800bb5fc(void);
extern void *ovl1_func_800bc468(void);
extern void ovl1_func_800bc550(s32);
extern void ovl1_func_800bc58c(void);
extern f32 ovl1_func_800bd404(void);

extern char ovl1_D_80099bdc[];
extern char ovl1_D_80099fb8[];
extern char ovl1_D_80099fc0[];
extern u8 ovl1_D_800bdc64[3];
extern s32 ovl1_D_800be22c;
extern SongEntry ovl1_D_800be230[];
extern SongGroup ovl1_D_800be420[0x5E];
extern s32 ovl1_D_800c0860;
extern f32 ovl1_D_800c0864;
extern void *ovl1_D_800c0868;
extern void *ovl1_D_800c086c;
extern HalView ovl1_D_800c0880;
extern void *ovl1_D_800c08f8;
extern FontLayer *ovl1_D_800c1620;
extern u8 ovl1_D_800c162d;
extern u8 ovl1_D_800c162e;
extern HalNode ovl1_D_800c16e0;
extern GameInfo D_80121710;
extern s32 D_801294f0;

void ovl1_func_800b9ea0(u8 pad) {
    u8 done;
    u8 songArmed;
    u8 bgDone;
    u32 nextMenu;
    s32 group;
    s32 song;
    f32 delay;
    f32 prevT;
    void *shuttle;
    Menu *menu;
    s32 pending;
    u32 songState;
    f32 t;
    f32 fade;
    f32 bgFade;
    u32 state;

    group = 0;
    song = 0;
    prevT = 0.0f;
    ovl1_D_800c162e = 0;
    ovl1_D_800c162d = 0;
    func_80003b90(0xA234);
    ovl1_func_800bad64();
    ovl1_func_800bb5fc();
    ovl1_D_800c08f8 = ovl1_func_800a4c2c((D_80121710.progressFlags & 0x20) ? ovl1_D_80099fb8 : ovl1_D_80099fc0, 2, 0x40, 0x1E, NULL, D_801294f0);
    func_80058cc0(ovl1_D_800c086c, ovl1_func_800a4e38(ovl1_D_800c08f8), 0xA);
    func_800590cc(ovl1_D_800c086c, ovl1_func_800a4e38(ovl1_D_800c08f8), 1);
    ovl1_func_800a4e04(ovl1_D_800c08f8, -0x100, -0x96);
    ovl1_D_800c1620 = ovl1_func_800a4e38(ovl1_func_800a3e80(ovl1_D_80099bdc, 0x40, 0x40, 1));
    ovl1_D_800c1620->flags |= 0x02400003;
    ovl1_D_800c1620->rgba[0] = 0;
    ovl1_D_800c1620->rgba[1] = 0;
    ovl1_D_800c1620->rgba[2] = 0;
    ovl1_D_800c1620->rgba[3] = 0xFF;
    func_80058cc0(ovl1_D_800c0868, ovl1_D_800c1620, 0xF);
    menu = ovl1_func_800b0d04(0xB, pad, 0);
    shuttle = ovl1_func_800bc468();
    ovl1_D_800c0860 = func_800847e8(0x1D, 0x3B, func_8005b468(0x3B), NULL);
    ovl1_func_800bc550(5);
    pending = -1;
    songState = 0;
    t = 0.0f;
    ovl1_D_800c0864 = 0.0f;
    fade = 1.0f;
    delay = 1.0f;
    songArmed = 0;
    done = 0;
    nextMenu = 0;
    bgDone = 0;
    bgFade = 0.0f;
    state = 0;

    while (1) {
        f32 dt = ovl1_func_800bd404();
        HalNode *saved;
        func_80003724();
        func_8006e830();
        ovl1_D_800c0864 += dt;
        if (!bgDone) {
            FontLayer *bg;
            bgFade += dt * 3.0f;
            if (bgFade > 1.0f) {
                bgFade = 1.0f;
            }
            bg = ovl1_func_800a4e38(ovl1_D_800c08f8);
            bg->flags |= 2;
            bg->rgba[0] = (u8)(u32)(bgFade * 255.0f);
            bg->rgba[1] = (u8)(u32)(bgFade * 255.0f);
            bg->rgba[2] = (u8)(u32)(bgFade * 255.0f);
            bg->rgba[3] = 0xFF;
            if (bgFade == 1.0f) {
                bgDone = 1;
            }
        }
        ovl1_D_800c0880.root = NULL;
        switch (state) {
        case 0:
            fade -= dt * 0.5f;
            if (fade < 0.0f) {
                fade = 0.0f;
                state = 1;
            }
            break;
        case 1:
            if (D_80121710.progressFlags & 0x20) {
                if (func_8006eaa0(pad) & 0xD000) {
                    func_8008db88(0x17, 0x6E, 0x40);
                    state = 3;
                }
                break;
            }
            prevT = t;
            t += dt;
            if (t > 1.0f) {
                u8 oldSel = menu->selected;
                t = 1.0f;
                if (func_8006eaa0(pad) & 0x500500) {
                    do {
                        menu->selected++;
                        if (menu->selected == menu->count) {
                            menu->selected = 0;
                        }
                    } while (!(((menu->mask >> menu->selected) & 1) && (menu->kind[menu->selected] != 0) && (menu->kind[menu->selected] != 0xD)));
                }
                if (func_8006eaa0(pad) & 0xA00A00) {
                    do {
                        menu->selected--;
                        if (menu->selected == 0xFF) {
                            menu->selected = menu->count - 1;
                        }
                    } while (!(((menu->mask >> menu->selected) & 1) && (menu->kind[menu->selected] != 0) && (menu->kind[menu->selected] != 0xD)));
                }
                if (menu->selected != oldSel) {
                    func_8008db88(0x16, 0x3F, 0x40);
                    menu->shadow = 0.0f;
                    menu->phase = 0.5f;
                }
                if (func_8006eaa0(pad) & 0x4000) {
                    if (menu->screen != 0xB) {
                        func_8008db88(0x17, 0x6E, 0x40);
                        nextMenu = menu->back;
                        state = 2;
                    } else {
                        goto do_exit;
                    }
                }
                if (func_8006eaa0(pad) & 0x9000) {
                    switch (menu->kind[menu->selected]) {
                    case 1:
                        nextMenu = menu->value[menu->selected];
                        if (((nextMenu == 0xC) && !(D_80121710.progressFlags & 0x80000)) || ((nextMenu == 0xD) && !(D_80121710.progressFlags & 0x100000))) {
                            func_8008db88(0x18, 0x64, 0x40);
                        } else if (nextMenu == 0xD) {
                            func_8008db88(0x17, 0x6E, 0x40);
                            D_80121710.flags |= 0x400;
                            state = 3;
                        } else {
                            func_8008db88(0x17, 0x6E, 0x40);
                            state = 2;
                        }
                        break;
                    case 2:
                        func_8008db88(0x43, 0x6E, 0x40);
                        sndSeqVolume(0, 0x6D6, ovl1_D_800c0860, 1);
                        func_800166d8(8);
                        state = 3;
                        break;
                    case 0x19:
                    do_exit:
                        func_8008db88(0x17, 0x6E, 0x40);
                        sndSeqVolume(0, 0x3E8, ovl1_D_800c0860, 1);
                        state = 3;
                        break;
                    case 0x1D:
                        func_8008db88(0x6C, 0x37, 0x40);
                        ovl1_D_800c162d++;
                        if (ovl1_D_800be230[ovl1_D_800c162d].name[0] == 0) {
                            ovl1_D_800c162d = 0;
                        }
                        goto update_song_name;
                    case 0x1C:
                        func_8008db88(0x6C, 0x37, 0x40);
                        if (ovl1_D_800c162d == 0) {
                            do {
                                ovl1_D_800c162d++;
                            } while (ovl1_D_800be230[ovl1_D_800c162d].name[0] != 0);
                            ovl1_D_800c162d--;
                        } else {
                            ovl1_D_800c162d--;
                        }
                    update_song_name: {
                        u32 i;
                        func_80007d2c(menu->items[1], ovl1_D_800be230[ovl1_D_800c162d].name);
                        for (i = 0; i < menu->count; i++) {
                            if (((u8)(1 << i)) & 2) {
                                FontLayer *l;
                                func_80079a70(5, menu->items[i], (u16)i, (s16)(menu->pos[i].x - 0x100), (s16)(menu->pos[i].y + (menu->baseY + ((i * 0x24) - (menu->count * 0x12)))));
                                func_80077ca4(5, (u16)i, menu->scale[i]);
                                l = func_800799b0(5, (u16)i);
                                menu->layerX[i] = l->x;
                                menu->layerY[i] = l->y;
                            }
                        }
                        break;
                    }
                    case 0x1E:
                        func_8008db88(0x6C, 0x37, 0x40);
                        if (songState == 0) {
                            pending = ovl1_D_800c162d;
                            ovl1_D_800c162e = pending;
                        }
                        break;
                    }
                }
            }
            break;
        case 2:
            t -= dt;
            if (t < 0.0f) {
                t = 0.0f;
                ovl1_func_800b0d04((u8)nextMenu, pad, 0);
                state = 1;
            }
            break;
        case 3:
            fade += dt * 0.5f;
            if (fade > 1.0f) {
                fade = 1.0f;
                done = 1;
            }
            break;
        }
        switch (songState) {
        case 0:
            if (pending != -1) {
                sndSeqVolume(0, 0x7D0, ovl1_D_800c0860, 1);
                songState = 2;
            }
            break;
        case 2:
            if (!sndSeqGetValid(ovl1_D_800c0860)) {
                u32 i;
                AudioMsg *msg;
                func_8007dc6c(ovl1_D_800c0860);
                group = -1;
                song = ovl1_D_800be230[pending].song;
                for (i = 0; i < 0x5E; i++) {
                    if (ovl1_D_800be420[i].song == song) {
                        group = ovl1_D_800be420[i].group;
                        break;
                    }
                }
                func_8005b3b0(-1);
                func_80084624();
                msg = (AudioMsg *)func_800020c0(0x20, 0);
                func_80007ff0(msg, 0, 0x20);
                msg->group = group;
                msg->song = song;
                msg->threadId = D_801294f0;
                func_800076a8(D_801294f0, ovl1_D_800be22c, msg, 0);
                songState = 1;
            }
            break;
        case 1:
            if (func_800075f4(D_801294f0) != NULL) {
                ovl1_D_800c0860 = func_800847e8((u16)group, (u16)song, func_8005b468(song), NULL);
                sndSeqVolume(0x78, 0xA, ovl1_D_800c0860, 0);
                pending = -1;
                songState = 0;
            }
            break;
        }
        ovl1_func_800b2078(menu, dt, (D_80121710.progressFlags & 0x20) ? 0.0f : t, (t == prevT) ? 0 : 1, 1);
        if ((menu->screen == 0xC) && (menu->selected != 1) && (ovl1_D_800c162e == ovl1_D_800c162d)) {
            s16 c0 = (s16)(s32)((((f32)ovl1_D_800bdc64[0] - 10.0f) + (func_8002b2e0((menu->phase * 3.1415927f) + 3.1415927f) * 10.0f)) - 10.0f);
            s16 c1 = (s16)(s32)((((f32)ovl1_D_800bdc64[1] - 10.0f) + (func_8002b2e0((menu->phase * 3.1415927f) + 3.1415927f) * 10.0f)) - 10.0f);
            s16 c2 = (s16)(s32)((((f32)ovl1_D_800bdc64[2] - 10.0f) + (func_8002b2e0((menu->phase * 3.1415927f) + 3.1415927f) * 25.0f)) - 25.0f);
            u8 col[3];
            c0 = (c0 < 0) ? 0 : ((c0 > 0xFF) ? 0xFF : c0);
            c1 = (c1 < 0) ? 0 : ((c1 > 0xFF) ? 0xFF : c1);
            c2 = (c2 < 0) ? 0 : ((c2 > 0xFF) ? 0xFF : c2);
            col[0] = (u8)c0;
            col[1] = (u8)c1;
            col[2] = (u8)c2;
            func_80079bc8(5, 1, col);
        }
        if (fade > 0.05f) {
            ovl1_D_800c1620->scaleX = func_8005ad34(fade) * 3.2f;
            ovl1_D_800c1620->scaleY = func_8005ad34(fade) * 3.2f;
            ovl1_D_800c1620->x = ovl1_D_800c1620->scaleX * -128.0f;
            ovl1_D_800c1620->y = ovl1_D_800c1620->scaleY * -128.0f;
        }
        func_800590cc(ovl1_D_800c0868, ovl1_D_800c1620, fade > 0.05f);
        if (!songArmed && !sndSeqGetValid(ovl1_D_800c0860)) {
            delay -= dt;
            if (delay < 0.0f) {
                pending = 0;
                if (D_80121710.progressFlags & 0x20) {
                    pending = 0x12;
                }
                songArmed = 1;
            }
        }
        if (!(D_80121710.progressFlags & 0x20)) {
            do { ovl1_func_800baf08(&ovl1_D_800c0880, shuttle, 1.0f - fade, dt); } while (0);
            ovl1_D_800c16e0.next = ovl1_D_800c0880.root;
            if (ovl1_D_800c16e0.next != NULL) {
                ovl1_D_800c16e0.next->prev = &ovl1_D_800c16e0;
            }
            ovl1_D_800c16e0.prev = NULL;
            ovl1_D_800c0880.root = &ovl1_D_800c16e0;
        }
        if (done == 1) {
            break;
        }
        func_8001277c();
        func_800097c4();
        saved = ovl1_D_800c0880.root;
        ovl1_D_800c0880.root = NULL;
        ovl1_D_800c0880.backBitmaps = func_80058ea8(ovl1_D_800c086c);
        ovl1_D_800c0880.bitmaps = NULL;
        func_80011394(&ovl1_D_800c0880);
        func_800127ac();
        ovl1_D_800c0880.bitmaps = func_80058ea8(ovl1_D_800c0868);
        ovl1_D_800c0880.backBitmaps = NULL;
        ovl1_D_800c0880.root = saved;
        func_80011394(&ovl1_D_800c0880);
        func_80009e3c();
        func_8000a3a8();
    }
    func_8008da98();
    while (!func_8008dae0()) {
    }
    func_8000a2a4();
    ovl1_func_800a5030();
    func_8005c334();
    ovl1_func_800bc58c();
}
