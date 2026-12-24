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

typedef struct Color4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct HalView {
    Node *root;
    void *lights;
    void *bitmaps;
    void *backBitmaps;
} HalView;

typedef struct FontLayer {
    u8 pad00[0x08];
    u16 cols;
    u16 rows;
    u8 pad0C[0x08];
    u32 flags;
    u8 pad18[0x14];
    Color4 color;
} FontLayer;

typedef struct Backdrop {
    u8 pad00[0x30];
    u16 shadowW;
    u16 shadowH;
} Backdrop;

typedef struct SaveSlot {
    Backdrop *picture;
    u8 pad04[0x08];
    void *savedGame;
    char name[6];
    u8 isLoaded;
    u8 pad17;
    f32 fade;
    u8 pad1C[0x2C];
} SaveSlot;

typedef struct MenuOff {
    s16 x;
    s16 y;
} MenuOff;

typedef struct MenuPage {
    char *title;
    u8 pageId;
    u8 backPage;
    u8 pad06[2];
    char *items[8];
    u8 itemType[8];
    MenuOff offset[8];
    s16 titleOffX;
    s16 titleOffY;
    f32 scale[8];
    s32 itemParam[8];
    u8 selected;
    u8 count;
    s16 baseY;
    u16 activeMask;
    u8 pad9A[2];
    f32 shadow;
    f32 phase;
    u8 padA4[0x54];
} MenuPage;

typedef struct OptDef {
    u16 offText;
    u16 onText;
    u8 global;
    u8 pad05;
    u16 bit;
    u32 f08;
} OptDef;

typedef struct GalleryEntry {
    u16 textId;
    u8 pad02[2];
    char *picture;
    u16 width;
    u16 height;
    u16 x;
    u16 y;
    s16 titleOffX;
    u16 bioTextId;
    u8 pad14[4];
    u16 speech[6];
} GalleryEntry;

typedef struct GameInfo {
    u8 pad00[0x05];
    u8 controlScheme;
    u8 language;
    u8 pad07[0x05];
    u32 playerCtrlFlags[1];
    u32 flags;
    u32 pad14;
    u32 progress;
    u32 pad1C;
    u8 volume[4];
} GameInfo;

typedef struct WheelObj {
    u8 pad00[0x14EC];
    f32 speed;
    u8 pad14F0[4];
    f32 time;
} WheelObj;

typedef struct StarMesh {
    u8 pad00[0x04];
    Node node;
    u8 pad0C[0x14];
    f32 local[12];
} StarMesh;

typedef struct StarObj {
    u8 pad00[0x14];
    StarMesh *mesh;
} StarObj;

typedef struct HighScoreState {
    u8 phase;
} HighScoreState;

extern char *strcpy(char *, const char *);
extern void c_memcpy(void *, void *, s32);
extern int sprintf(char *, const char *, ...);
extern void sndSeqVolume(u8, u16, u32, u8);

extern s32 func_80003724(void);
extern s16 func_80003b60(void);
extern s32 func_800097c4(void);
extern s32 func_80009e3c(void);
extern void func_8000a2a4(void);
extern s32 func_8000a3a8(void);
extern void func_80011394(HalView *);
extern s32 func_8001277c(void);
extern s32 func_800127ac(void);
extern f32 func_80017dc0(f32, f32);
extern void func_80017e4c(f32 *, f32, f32, f32);
extern void func_800180f0(f32 *, f32, f32, f32);
extern s32 func_8004d080(char *);
extern char *func_8004d09c(u16);
extern void func_8004d0d4(void);
extern void func_80058cc0(void *, FontLayer *, u8);
extern void *func_80058ea8(void *);
extern u8 func_8005907c(void *, FontLayer *);
extern void func_800590cc(void *, FontLayer *, u8);
extern f32 func_8005ad34(f32);
extern void *func_8005b468(s32);
extern void func_800625ac(u8);
extern void func_8006274c(void);
extern void func_80062c48(void);
extern void func_80062ef4(void);
extern void func_80063358(char *, u8);
extern void *func_8006369c(void);
extern void func_800637a0(void);
extern void func_8006381c(void);
extern void func_8006e830(void);
extern u32 func_8006ea70(u8);
extern u32 func_8006eaa0(u8);
extern void func_8006eb28(u8, u32);
extern void func_800779e4(u16, u16, u8);
extern f32 func_80077ca4(u16, u16, f32);
extern void func_80078c4c(void *, char *, u8);
extern void func_80078de0(void *, f32);
extern FontLayer *func_800799b0(u16, u16);
extern void *func_80079a70(u16, char *, u16, s16, s16);
extern void func_80079ba0(u8, u16, s16);
extern void func_80079bc8(u16, u16, Color4 *);
extern void func_80079cf0(void *);
extern u8 func_80079d10(void *);
extern u32 func_800847e8(u16, u16, void *, void *);
extern void func_8008da98(void);
extern u8 func_8008dae0(void);
extern s32 func_8008db88(s32, s32, s32);
extern void func_8008dfac(void);

extern Backdrop *ovl1_func_800a3bc8(Backdrop *, u16, u16, s32, s16, s16);
extern Backdrop *ovl1_func_800a3e80(char *, u16, u16, u8);
extern Backdrop *ovl1_func_800a4c2c(char *, s32, s16, s16, s32, s32);
extern void ovl1_func_800a4e04(Backdrop *, s16, s16);
extern FontLayer *ovl1_func_800a4e38(Backdrop *);
extern u8 ovl1_func_800a5078(Backdrop *, char *);
extern u8 ovl1_func_800a512c(u8 *);
extern void ovl1_func_800a519c(void *, HalView *, f32);
extern u8 ovl1_func_800a52bc(void *, HalView *, f32);
extern u8 ovl1_func_800a53b8(void);
extern void ovl1_func_800a53c8(void *, HalView *);
extern Backdrop *ovl1_func_800a5428(s16, s16, s16, s32);
extern void ovl1_func_800a54e0(Backdrop *, Backdrop *, u16);
extern void ovl1_func_800a55e0(void *, Backdrop *, f32, u8);
extern void ovl1_func_800a5624(void *, void *, Backdrop *, f32);
extern u8 ovl1_func_800aad70(void *, f32);
extern void *ovl1_func_800aaed0(u16 *, f32, s8);
extern void ovl1_func_800aaf9c(void *);
extern void ovl1_func_800aecc8(MenuPage *, f32);
extern void ovl1_func_800aeeec(void);
extern void ovl1_func_800af1c8(void);
extern void ovl1_func_800af3d0(void);
extern void ovl1_func_800af450(u8, char *, f32);
extern void ovl1_func_800af81c(MenuPage *, f32);
extern void ovl1_func_800afb64(f32);
extern void ovl1_func_800aff68(void);
extern void ovl1_func_800b05a8(HalView *, f32, f32, f32);
extern void ovl1_func_800b0aac(HalView *, f32, f32);
extern MenuPage *ovl1_func_800b0d04(u8, u8, u8);
extern void ovl1_func_800b2078(MenuPage *, f32, f32, u8, u8);
extern void ovl1_func_800b2740(MenuPage *, f32);
extern void ovl1_func_800b2ab4(MenuPage *, u16, u8);
extern MenuPage *ovl1_func_800b2c64(MenuPage *);
extern void ovl1_func_800b2e30(MenuPage *);
extern void ovl1_func_800b2fac(MenuPage *, u8);
extern u8 ovl1_func_800b3150(StarObj *, f32);
extern void *ovl1_func_800b3b14(void);
extern void ovl1_func_800b3f5c(void *, u8);
extern void ovl1_func_800b42f4(HalView *, void *, f32);
extern WheelObj *ovl1_func_800b4514(void);
extern u8 ovl1_func_800b49e0(HalView *, WheelObj *, u8, f32, f32, u8, s32, u8);
extern u16 ovl1_func_800b50e0(u8, u16, f32, MenuPage *, f32, u8);
extern void ovl1_func_800b56f8(void *, HighScoreState *, u8, f32, f32, u8);
extern void ovl1_func_800b63dc(u8, f32);
extern void ovl1_func_800bb4a0(s32);
extern void ovl1_func_800bb4d8(void);
extern void ovl1_func_800bb740(char *);
extern void ovl1_func_800bb7c8(f32, u8, u8, u8, u8);
extern void ovl1_func_800bb914(HalView *);
extern void ovl1_func_800bba04(MenuPage *);
extern void ovl1_func_800bba10(MenuPage *, u32, u8);
extern StarObj *ovl1_func_800bbb3c(void);
extern void ovl1_func_800bbb74(StarObj *, u32, Backdrop *, Backdrop *);
extern void ovl1_func_800bbbd4(WheelObj *, f32, f32);
extern void ovl1_func_800bbbf0(char *);
extern HighScoreState *ovl1_func_800bbca4(void);
extern void ovl1_func_800bbcbc(void *, u8);
extern void ovl1_func_800bbe9c(void *, f32, f32, u8);
extern void ovl1_func_800bc394(f32);
extern void ovl1_func_800bc428(MenuPage *, char *);
extern void ovl1_func_800bc448(u8, char *);
extern f32 ovl1_func_800bd404(void);

extern GameInfo D_80121710;
extern u8 D_80121730[];
extern s32 D_801294f0;
extern Color4 ovl1_D_800bdc64;
extern Color4 ovl1_D_800bdc6c;
extern GalleryEntry ovl1_D_800bdc90[];
extern OptDef ovl1_D_800bdd68[];
extern u16 ovl1_D_800bddc8[];
extern char *ovl1_D_800bdfe4;
extern f32 ovl1_D_800be040;
extern f32 ovl1_D_800be044;
extern u8 ovl1_D_800be048;
extern u8 ovl1_D_800be049;
extern u8 ovl1_D_800be04a;
extern u8 ovl1_D_800be04b;
extern u16 ovl1_D_800be0fc[];
extern u8 ovl1_D_800c0836;
extern u8 ovl1_D_800c0837;
extern u8 ovl1_D_800c0838;
extern char ovl1_D_800c0840[];
extern u32 ovl1_D_800c0860;
extern f32 ovl1_D_800c0864;
extern void *ovl1_D_800c0868;
extern void *ovl1_D_800c086c;
extern void *ovl1_D_800c0870;
extern HalView ovl1_D_800c0880;
extern Backdrop *ovl1_D_800c08f4;
extern Backdrop *ovl1_D_800c08f8;
extern Backdrop *ovl1_D_800c08fc;
extern Backdrop *ovl1_D_800c0900;
extern Backdrop *ovl1_D_800c0904;
extern FontLayer ovl1_D_800c0910;
extern s8 ovl1_D_800c0940;
extern s8 ovl1_D_800c0941;
extern void *ovl1_D_800c0944;
extern void *ovl1_D_800c0948;
extern Backdrop *ovl1_D_800c094c;
extern u8 ovl1_D_800c0950;
extern s8 ovl1_D_800c0951;
extern s8 ovl1_D_800c0952;
extern f32 ovl1_D_800c0954;
extern f32 ovl1_D_800c0958;
extern f32 ovl1_D_800c095c;
extern f32 ovl1_D_800c0960;
extern Node *ovl1_D_800c0964;
extern SaveSlot ovl1_D_800c0970[3];
extern WheelObj *ovl1_D_800c0a48;
extern f32 ovl1_D_800c1250;
extern f32 ovl1_D_800c1254;

void ovl1_func_800ab350(u8 a, u8 b) {
    char name[0x40];
    Color4 savedRgba;
    Color4 rgba;
    u8 clr1;
    u8 clr2;

    u8 slotOpened = 0;
    u8 leaveToMenu = 0;
    u8 bgDone;
    u8 slotVis;
    u8 quit = 0;
    u8 carTitleSet;
    u8 slotUsed = 1;
    u8 bgIndex;
    u8 nameLen = 0;
    u8 eraseStage = 0;
    u8 infoStage = 0;
    u8 infoKey = 0;
    u8 nextScreen = 0;
    u8 newStage = 2;
    u8 codeLen = 0;
    u8 lastMusicVol = 0;
    u8 lastSpeechVol = 0;
    u8 resetKind = 0;
    u8 optStage = 0;
    u8 volStage = 0;
    u8 volIdx = 0;
    u8 optItem = 0;

    f32 prevMenuT;
    f32 logoFade;
    f32 eraseFade;
    f32 volFade;
    f32 lb8;
    f32 carPos;
    f32 carVel;
    f32 passFade;
    f32 slotFade;
    f32 infoFade;
    f32 langTimer;
    f32 bgFade;
    f32 menuT;
    f32 optFade;
    f32 dt;
    f32 t;

    StarObj *star;
    MenuPage *menuCopy = NULL;
    void *ctrlBtns;
    HighScoreState *passState = NULL;
    MenuPage *menu;
    u32 state;
    u32 i;
    FontLayer *layer;

    ovl1_func_800aff68();
    ovl1_func_800bb4d8();
    ovl1_func_800bb914(&ovl1_D_800c0880);
    ovl1_func_800af3d0();
    ovl1_D_800c0a48 = ovl1_func_800b4514();
    logoFade = 0.0f;
    prevMenuT = 0.0f;
    eraseFade = 0.0f;
    optFade = 0.0f;
    volFade = 0.0f;
    passFade = 0.0f;
    slotFade = 0.0f;
    infoFade = 0.0f;
    ovl1_func_800bbcbc(ovl1_D_800c0868, 0xF);
    star = ovl1_func_800bbb3c();
    ctrlBtns = ovl1_func_800b3b14();
    bgIndex = func_80003b60() % 7;
    ovl1_D_800c08fc = ovl1_func_800a5428(2, 0x40, 0x20, 0);
    ovl1_D_800c094c = ovl1_func_800a3bc8(ovl1_D_800c08fc, 0xC0, 0xA0, 0, 0, 0);
    func_80058cc0(ovl1_D_800c0868, ovl1_func_800a4e38(ovl1_D_800c094c), 0x14);
    ovl1_func_800a55e0(ovl1_D_800c0868, ovl1_D_800c094c, 8.0f, 0x14);
    for (i = 0; i < 3; i++) {
        FontLayer *l;
        ovl1_D_800c0970[i].picture = ovl1_func_800a3bc8(ovl1_D_800c08fc, 0x100, 0xA0, 0, 0x100, 0xA0);
        ovl1_func_800a55e0(ovl1_D_800c0868, ovl1_D_800c0970[i].picture, 12.0f, 0x14);
        l = ovl1_func_800a4e38(ovl1_D_800c0970[i].picture);
        l->flags |= 0x20;
        func_80058cc0(ovl1_D_800c0868, l, 0x14);
    }
    ovl1_D_800c0904 = ovl1_func_800a3e80("hilite", 0x80, 0x20, 1);
    func_80058cc0(ovl1_D_800c0868, ovl1_func_800a4e38(ovl1_D_800c0904), 0x2D);
    strcpy(name, "title");
    if (b != 0) {
        sprintf(name, "back%d", bgIndex + 1);
    }
    ovl1_D_800c08f8 = ovl1_func_800a4c2c(name, 2, 0x40, 0x20, 0, D_801294f0);
    ovl1_func_800a4e04(ovl1_D_800c08f8, -0x100, -0xE0);
    ovl1_func_800aeeec();
    if (b != 0xB) {
        ovl1_D_800c0860 = func_800847e8(1, 1, func_8005b468(1), NULL);
    }
    state = 0;
    menu = ovl1_func_800b0d04(0, a, b);
    menuT = 0.0f;
    carPos = 0.0f;
    carVel = 0.0f;
    ovl1_D_800c0954 = 0.0f;
    ovl1_D_800c0958 = 0.0f;
    ovl1_D_800c0952 = 0;
    ovl1_D_800c0951 = 0;
    ovl1_D_800c0864 = 0.0f;
    carTitleSet = 0;
    ovl1_D_800c095c = 1.0f;
    ovl1_D_800c1250 = 0.0f;
    ovl1_D_800c1254 = 0.0f;
    langTimer = 30.0f;
    dt = 0.0f;
    lb8 = 23.2717f;
    ovl1_D_800c0836 = 0;
    ovl1_D_800c0837 = 0;
    ovl1_D_800c0838 = 0;
    ovl1_D_800c0960 = 0.0f;
    bgFade = 0.0f;
    bgDone = 0;
    slotVis = 0;
    if (b & 4) {
        passState = ovl1_func_800bbca4();
        ovl1_D_800c1250 = 0.0f;
        ovl1_D_800c1254 = 1.0f;
        ovl1_func_800bba04(menu);
        ovl1_func_800b0d04(4, a, b);
        ovl1_func_800b2078(menu, dt, 0.0f, 1, 1);
        menu->backPage = 1;
        state = 0xF;
    }
    if (b & 8) {
        ovl1_func_800bba04(menu);
        ovl1_func_800b0d04(9, a, b);
        ovl1_func_800b2078(menu, dt, 0.0f, 1, 1);
        state = 0;
    }
    for (;;) {
        dt = ovl1_func_800bd404();
        func_80003724();
        func_8006e830();
        ovl1_D_800c0864 += dt * 30.0f;
        func_80003b60();
        if (bgDone == 0) {
            bgFade += dt * 3.0f;
            if (bgFade > 1.0f) {
                bgFade = 1.0f;
            }
            layer = ovl1_func_800a4e38(ovl1_D_800c08f8);
            layer->flags |= 2;
            layer->color.r = (u8)(u32)(bgFade * 255.0f);
            layer->color.g = (u8)(u32)(bgFade * 255.0f);
            layer->color.b = (u8)(u32)(bgFade * 255.0f);
            layer->color.a = 0xFF;
            if (bgFade == 1.0f) {
                bgDone = 1;
            }
        }
        ovl1_D_800c0964 = NULL;
        ovl1_D_800c0880.root = NULL;
        ovl1_D_800c0880.lights = NULL;
        ovl1_D_800c0880.bitmaps = NULL;
        func_8001277c();
        func_800097c4();
        ovl1_D_800c0880.backBitmaps = ovl1_func_800a4e38(ovl1_D_800c08f8);
        func_80011394(&ovl1_D_800c0880);
        func_800127ac();
        ovl1_D_800c0880.backBitmaps = NULL;

        switch (state) {
        case 0:
            if (menu->pageId == 0) {
                lb8 -= dt;
                if (lb8 < 0.0f) {
                    b |= 2;
                    D_80121710.flags |= 0x20;
                    goto L_switch_screen;
                }
                if (func_8006ea70(a) != 0) {
                    lb8 = 23.2717f;
                }
            }
            if (b & 1) {
                langTimer -= dt;
                if (langTimer < 0.0f) {
                    D_80121710.language = 0;
                    goto L_cancel;
                }
            }
        L_menu_nav:
            prevMenuT = menuT;
            menuT += dt;
            if (menuT > 1.0f) {
                u8 oldSel = menu->selected;
                menuT = 1.0f;
                if ((func_8006eaa0(a) & 0xC00300) && menu->itemType[menu->selected] == 5) {
                    goto L_toggle_opt;
                }
                if (func_8006eaa0(a) & 0x500500) {
                    do {
                        menu->selected++;
                        if (menu->selected == menu->count) {
                            menu->selected = 0;
                        }
                    } while ((ovl1_D_800c0838 != 0 && menu->itemType[menu->selected] == 5 &&
                              ovl1_D_800bdd68[menu->itemParam[menu->selected]].global != 0 &&
                              ovl1_D_800bdd68[menu->itemParam[menu->selected]].bit == 4) ||
                             !((menu->activeMask & (1 << menu->selected)) &&
                               menu->itemType[menu->selected] != 0 &&
                               menu->itemType[menu->selected] != 0xD));
                }
                if (func_8006eaa0(a) & 0xA00A00) {
                    do {
                        menu->selected--;
                        if (menu->selected == 0xFF) {
                            menu->selected = menu->count - 1;
                        }
                    } while ((ovl1_D_800c0838 != 0 && menu->itemType[menu->selected] == 5 &&
                              ovl1_D_800bdd68[menu->itemParam[menu->selected]].global != 0 &&
                              ovl1_D_800bdd68[menu->itemParam[menu->selected]].bit == 4) ||
                             !((menu->activeMask & (1 << menu->selected)) &&
                               menu->itemType[menu->selected] != 0 &&
                               menu->itemType[menu->selected] != 0xD));
                }
                if (menu->selected != oldSel) {
                    func_8008db88(0x16, 0x7F, 0x40);
                    menu->shadow = 0.0f;
                    menu->phase = 0.5f;
                }
                if (b & 8) {
                    func_8006eb28(a, 0x4000);
                }
                if ((func_8006eaa0(a) & 0x4000) && menu->backPage != menu->pageId) {
                L_cancel:
                    func_8008db88(0x6C, 0x64, 0x40);
                    func_80062c48();
                    if (menu->pageId == 7) {
                        passFade = 1.0f;
                        state = 0xE;
                        goto L_frame_end;
                    }
                L_back_screen:
                    nextScreen = menu->backPage;
                    goto L_switch_screen;
                }
                if (func_8006eaa0(a) & 0x9000) {
                    switch (menu->itemType[menu->selected]) {
                    case 25:
                        func_8008db88(0x6C, 0x64, 0x40);
                        nextScreen = menu->backPage;
                        func_80062c48();
                        goto L_switch_screen;
                    case 6:
                    case 7:
                    case 8:
                        infoKey = menu->itemType[menu->selected];
                        break;
                    case 1:
                        func_8008db88(0x17, 0x6E, 0x40);
                        nextScreen = menu->itemParam[menu->selected];
                        if (nextScreen == 8) {
                            ovl1_D_800c0941 = -1;
                            ovl1_D_800c0940 = 0;
                        }
                    L_switch_screen:
                        if (ovl1_D_800c0836 == 0) {
                            bgIndex = (bgIndex + (func_80003b60() & 3) + 1) % 7;
                        }
                        sprintf(name, "back%d", bgIndex + 1);
                        if (nextScreen == 0) {
                            strcpy(name, "title");
                        }
                        if (b & 2) {
                            strcpy(name, "black");
                        }
                        if (ovl1_D_800c0836 == 0) {
                            ovl1_func_800a5078(ovl1_D_800c08fc, name);
                        }
                        state = 1;
                        break;
                    case 26:
                    L_ending:
                        func_8008db88(0x17, 0x5F, 0x40);
                        b |= 2;
                        D_80121710.flags |= 0x200;
                        goto L_switch_screen;
                    case 3:
                        if (ovl1_D_800c0970[ovl1_D_800c0952].savedGame == NULL) {
                            func_8008db88(0x7A, 0x3C, 0x40);
                            nameLen = 0;
                            ovl1_D_800be040 = 1.0f;
                            newStage = 0;
                            ovl1_func_800bbbd4(ovl1_D_800c0a48, 0.65f, -14.0f);
                            ovl1_func_800bc428(menu, func_8004d09c(0xBF));
                            ovl1_D_800c0960 = 0.0f;
                            state = 7;
                        } else {
                            func_8008db88(0x17, 0x5F, 0x40);
                            func_800625ac(ovl1_D_800c0952);
                            slotUsed = 1;
                        L_slot_out:
                            slotFade = 1.0f;
                            slotOpened = 1;
                            state = 0xA;
                        }
                        break;
                    case 2:
                    L_fade_game:
                        if (!(ovl1_func_800a53b8() & 0xFF)) {
                            ovl1_func_800a519c(ovl1_D_800c086c, &ovl1_D_800c0880, 16.0f);
                            sndSeqVolume(0, 0x190, ovl1_D_800c0860, 1);
                            state = 3;
                        }
                        break;
                    case 5:
                    L_toggle_opt: {
                        u16 row = (u16)menu->itemParam[menu->selected];
                        if (ovl1_D_800bdd68[row].global == 1) {
                            D_80121710.flags ^= 1 << ovl1_D_800bdd68[row].bit;
                        } else {
                            D_80121710.playerCtrlFlags[a] ^= 1 << ovl1_D_800bdd68[row].bit;
                        }
                        func_8008db88(0x69, 0x64, 0x40);
                        ovl1_func_800b2fac(menu, a);
                        menu->shadow = 4.99f;
                        func_80062ef4();
                        break;
                    }
                    case 11:
                        func_8008db88(0x17, 0x5F, 0x40);
                        func_80063358(menu->items[0], ovl1_D_800c0952);
                        slotUsed = 0;
                        goto L_slot_out;
                    case 12:
                        func_8008db88(0x18, 0x64, 0x40);
                        strcpy(ovl1_D_800c0970[ovl1_D_800c0952].name, "---");
                        ovl1_D_800be048 = 0;
                        eraseStage = 1;
                        eraseFade = 0.0f;
                        state = 9;
                        break;
                    case 9:
                        if (ovl1_D_800c0970[ovl1_D_800c0952].savedGame != NULL) {
                            func_8008db88(0x69, 0x64, 0x40);
                            ovl1_func_800bc428(menu, func_8004d09c(0xBD));
                            ovl1_func_800b50e0(1, state, dt, menu, menuT, a);
                            state = 0xB;
                        } else {
                            func_8008db88(0x18, 0x64, 0x40);
                        }
                        break;
                    case 14:
                        func_8008db88(0x17, 0x6E, 0x40);
                        optFade = 0.0f;
                        resetKind = 0;
                        optStage = 0;
                        optItem = menu->selected;
                        layer = func_800799b0(5, optItem);
                        savedRgba = layer->color;
                        state = 0x10;
                        break;
                    case 15:
                        func_8008db88(0x17, 0x6E, 0x40);
                        optFade = 0.0f;
                        resetKind = 1;
                        optStage = 0;
                        optItem = menu->selected;
                        layer = func_800799b0(5, optItem);
                        savedRgba = layer->color;
                        state = 0x10;
                        break;
                    case 18:
                        ovl1_func_800bbbf0(menu->items[0]);
                        strcpy(menu->items[0], "--------");
                        ovl1_func_800bba10(menu, 1, 0);
                        codeLen = 0;
                        if (D_80121710.progress & 0x20) {
                            goto L_ending;
                        }
                        if (D_80121710.progress & 0x200000) {
                            func_8008db88(0x17, 0x5F, 0x40);
                            b |= 2;
                            goto L_switch_screen;
                        }
                        if (D_80121710.progress & 0x02000000) {
                            func_8008db88(0x17, 0x5F, 0x40);
                            b |= 2;
                            goto L_switch_screen;
                        }
                        break;
                    case 21:
                        func_8008db88(0x69, 0x64, 0x40);
                        volIdx = 0;
                        volStage = 0;
                        state = 0x11;
                        break;
                    case 22:
                        func_8008db88(0x69, 0x64, 0x40);
                        volIdx = 1;
                        volStage = 0;
                        state = 0x11;
                        break;
                    case 23:
                        func_8008db88(0x69, 0x64, 0x40);
                        volIdx = 2;
                        volStage = 0;
                        state = 0x11;
                        break;
                    case 24:
                        func_8008db88(0x17, 0x6E, 0x40);
                        func_8004d0d4();
                        D_80121710.language = menu->itemParam[menu->selected];
                        func_8004d080("front_TXT");
                        if (D_80121710.language != 0) {
                            D_80121710.flags &= ~0x10;
                        }
                        goto L_back_screen;
                    case 16:
                        switch (resetKind) {
                        case 0: {
                            u8 keep = D_80121710.flags & 0x80;
                            func_800637a0();
                            func_80062c48();
                            if (keep != 0) {
                                D_80121710.flags |= 0x80;
                            }
                            func_80062ef4();
                            break;
                        }
                        case 1:
                            func_8006381c();
                            func_80062c48();
                            func_80062ef4();
                            break;
                        }
                        func_8008db88(0x17, 0x5F, 0x40);
                        optStage = 3;
                        break;
                    case 17:
                        func_8008db88(0x18, 0x64, 0x40);
                        optStage = 3;
                        break;
                    case 19:
                        func_8008db88(0x6C, 0x64, 0x40);
                        passFade = 1.0f;
                        state = 0xE;
                        break;
                    case 27:
                        func_8008db88(0x17, 0x5F, 0x40);
                        func_8006274c();
                        nextScreen = menu->backPage;
                        goto L_switch_screen;
                    }
                }
            }
            ovl1_func_800b2078(menu, dt, menuT, menuT != prevMenuT, 1);
            break;

        case 1:
            if (menuT > 0.0f) {
                menuT -= dt;
                if (menuT < 0.0f) {
                    menuT = 0.0f;
                }
                ovl1_func_800b2078(menu, dt, menuT, 1, 1);
                break;
            }
            if ((ovl1_func_800a512c(&clr1) & 0xFF) || ovl1_D_800c0836 != 0) {
                ovl1_func_800bbb74(star, func_80003b60() & 3, ovl1_D_800c08f8, ovl1_D_800c08fc);
                if (b & 2) {
                    sndSeqVolume(0, 0x1F4, ovl1_D_800c0860, 1);
                }
                state = 2;
            }
            break;

        case 2:
            if ((ovl1_func_800b3150(star, dt) & 0xFF) || ovl1_D_800c0836 != 0) {
                if (b & 2) {
                    quit = 1;
                } else {
                    ovl1_D_800c0836 = 0;
                    switch (nextScreen) {
                    case 0:
                        lb8 = 23.2717f;
                        state = 0;
                        break;
                    case 5:
                        carVel = 0.0f;
                        carPos = carVel;
                        logoFade = carPos;
                        ovl1_func_800b3f5c(ctrlBtns, D_80121710.controlScheme);
                        state = 4;
                        break;
                    case 8:
                        leaveToMenu = 0;
                        infoStage = 0;
                        state = 5;
                        break;
                    case 1:
                        ovl1_func_800af1c8();
                        ovl1_D_800c0954 = 0.0f;
                        state = 6;
                        break;
                    case 7:
                        func_8008db88(0x7A, 0x3C, 0x40);
                        ovl1_func_800bbbd4(ovl1_D_800c0a48, 0.14f, -2.7f);
                        passFade = 0.0f;
                        codeLen = 0;
                        state = 0xD;
                        break;
                    case 4:
                        passState = ovl1_func_800bbca4();
                        ovl1_D_800c1250 = 0.0f;
                        ovl1_D_800c1254 = 1.0f;
                        state = 0xF;
                        break;
                    default:
                        state = 0;
                        break;
                    }
                    ovl1_func_800bba04(menu);
                    ovl1_func_800b0d04(nextScreen, a, b);
                    menuT = 0.0f;
                }
            }
            break;

        case 3:
            menuT -= dt;
            if (menuT < 0.0f) {
                menuT = 0.0f;
                if (ovl1_func_800a52bc(ovl1_D_800c086c, &ovl1_D_800c0880, dt) & 0xFF) {
                    quit = 1;
                }
            }
            ovl1_func_800b2078(menu, dt, menuT, 1, 1);
            break;

        case 4:
            if (carVel != 0.0f) {
                carPos += carVel * dt;
                if (carPos <= 0.0f) {
                    carVel = 0.0f;
                    carPos = 0.0f;
                } else if (carPos >= 1.0f) {
                    carVel = 0.0f;
                    carPos = 0.0f;
                }
                if (carTitleSet == 0) {
                    if ((carPos > 0.5f && carVel > 0.0f) || (carPos < 0.5f && carVel < 0.0f)) {
                        ovl1_func_800bb740(ovl1_D_800c0840);
                        menu->title = ovl1_D_800c0840;
                        func_80079a70(5, menu->title, 9, menu->titleOffX - 0x100,
                                      (s16)(-0x48 - (s32)(menu->count * 0x24) / 2 + menu->baseY + menu->titleOffY));
                        menu->shadow = 0.0f;
                        ovl1_func_800b3f5c(ctrlBtns, D_80121710.controlScheme);
                        carTitleSet = 1;
                    }
                }
            }
            if (carVel == 0.0f) {
                if (func_8006eaa0(a) & 0x800200) {
                    D_80121710.controlScheme = (D_80121710.controlScheme == 0) ? 3 : D_80121710.controlScheme - 1;
                    func_8008db88(0x7A, 0x41, 0x40);
                    carPos = 1.0f;
                    carVel = -1.0f;
                    carTitleSet = 0;
                }
                if (func_8006eaa0(a) & 0x400100) {
                    D_80121710.controlScheme = (D_80121710.controlScheme == 3) ? 0 : D_80121710.controlScheme + 1;
                    func_8008db88(0x7A, 0x41, 0x40);
                    carVel = 1.0f;
                    carTitleSet = 0;
                }
            }
            goto L_menu_nav;

        case 5:
            layer = ovl1_func_800a4e38(ovl1_D_800c094c);
            ovl1_func_800a5624(ovl1_D_800c0868, ovl1_D_800c0868, ovl1_D_800c094c, 0.0f);
            func_80078de0(ovl1_D_800c0948, dt);
            switch (infoStage) {
            case 0:
                layer = ovl1_func_800a4e38(ovl1_D_800c094c);
                layer->cols = ovl1_D_800bdc90[ovl1_D_800c0940].width / 64;
                layer->rows = ovl1_D_800bdc90[ovl1_D_800c0940].height / 32;
                ovl1_D_800c094c->shadowW = ovl1_D_800bdc90[ovl1_D_800c0940].width;
                ovl1_D_800c094c->shadowH = ovl1_D_800bdc90[ovl1_D_800c0940].height;
                ovl1_func_800a54e0(ovl1_D_800c094c, ovl1_D_800c08fc, 0);
                infoStage = 1;
                ovl1_func_800a5078(ovl1_D_800c094c, ovl1_D_800bdc90[ovl1_D_800c0940].picture);
                ovl1_func_800a4e04(ovl1_D_800c094c, (s16)(ovl1_D_800bdc90[ovl1_D_800c0940].x + (u16)-0x100),
                                   (s16)(ovl1_D_800bdc90[ovl1_D_800c0940].y + (u16)-0xE0));
                sndSeqVolume(0x3C, 0x1F4, ovl1_D_800c0860, 0);
                break;
            case 1:
                if (ovl1_func_800a512c(&clr2) & 0xFF) {
                    ovl1_D_800c0944 = ovl1_func_800aaed0(ovl1_D_800bdc90[ovl1_D_800c0940].speech, 0.7f, 0x7D);
                    func_80079ba0(0xD, 0, 0x1A1);
                    func_80078c4c(ovl1_D_800c0948, func_8004d09c(ovl1_D_800bdc90[ovl1_D_800c0940].bioTextId), 8);
                    func_80079ba0(2, 0x200, 0);
                    func_800590cc(ovl1_D_800c0868, layer, 1);
                    layer->flags |= 3;
                    layer->color.a = 0;
                    infoFade = 0.0f;
                    infoStage = 2;
                }
                break;
            case 2:
                infoFade += dt;
                if (infoFade > 1.0f) {
                    infoFade = 1.0f;
                }
                layer->color.a = (u8)(u32)(infoFade * 255.0f);
                if (infoFade == 1.0f) {
                    layer->flags &= ~3;
                    infoKey = 0;
                    infoStage = 3;
                }
                break;
            case 3:
                if (func_8006eaa0(a) & 0x4000) {
                    infoKey = 6;
                }
                switch (infoKey) {
                case 6:
                    leaveToMenu = 1;
                    infoKey = 0;
                    ovl1_D_800c0837 = 0;
                    func_8008db88(0x6C, 0x64, 0x40);
                    goto L_info_erase;
                case 8:
                    ovl1_D_800c0836 = 1;
                    ovl1_D_800c0837 = 1;
                    ovl1_D_800c0941 = 2;
                    ovl1_D_800c0940++;
                    func_8008db88(0x17, 0x6E, 0x40);
                    goto L_info_erase;
                case 7:
                    ovl1_D_800c0836 = 1;
                    ovl1_D_800c0837 = 1;
                    ovl1_D_800c0941 = 0;
                    ovl1_D_800c0940--;
                    func_8008db88(0x17, 0x6E, 0x40);
                L_info_erase:
                    func_80079cf0(ovl1_D_800c0948);
                    layer->flags |= 3;
                    if (ovl1_D_800c0944 != NULL) {
                        ovl1_func_800aaf9c(ovl1_D_800c0944);
                    }
                    infoFade = 0.0f;
                    infoStage = 4;
                    infoKey = 0;
                    break;
                }
                func_8006eb28(a, 0x4000);
                goto L_menu_nav;
            case 4:
                infoFade += dt;
                if (infoFade > 1.0f) {
                    infoFade = 1.0f;
                }
                layer->color.a = (u8)(u32)((1.0f - infoFade) * 255.0f);
                if (infoFade == 1.0f && (func_80079d10(ovl1_D_800c0948) & 0xFF)) {
                    func_800590cc(ovl1_D_800c0868, layer, 0);
                    if (leaveToMenu != 0) {
                        nextScreen = menu->backPage;
                    }
                    goto L_switch_screen;
                }
                break;
            }
            break;

        case 6:
            ovl1_func_800af81c(menu, dt);
            if (ovl1_D_800c0958 == 0.0f) {
                if (func_8006eaa0(a) & 0x400100) {
                    func_8008db88(0x16, 0x7F, 0x40);
                    ovl1_D_800c0954 = 1.0f - dt;
                    ovl1_D_800c0958 = -1.0f;
                    ovl1_D_800c0951--;
                    if (ovl1_D_800c0951 < 0) {
                        ovl1_D_800c0951 = 2;
                    }
                    ovl1_D_800c0950 = 0;
                }
                if (func_8006eaa0(a) & 0x800200) {
                    func_8008db88(0x16, 0x7F, 0x40);
                    ovl1_D_800c0958 = 1.0f;
                    ovl1_D_800c0951++;
                    if (ovl1_D_800c0951 == 3) {
                        ovl1_D_800c0951 = 0;
                    }
                    ovl1_D_800c0950 = 0;
                }
            }
            ovl1_func_800afb64(func_8005ad34(func_80017dc0(ovl1_D_800c0954, 1.0f)) / 3.0f + (f32)ovl1_D_800c0951 / 3.0f);
            func_8006eb28(a, 0xC00300);
            if (ovl1_D_800c0954 != 0.0f && ovl1_D_800c0954 != 1.0f) {
                func_8006eb28(a, 0x9000);
                func_8006eb28(a, 0xF00);
                func_8006eb28(a, 0xF00000);
            }
            if (ovl1_D_800c0970[0].isLoaded == 0 || ovl1_D_800c0970[1].isLoaded == 0 || ovl1_D_800c0970[2].isLoaded == 0) {
                func_8006eb28(a, 0x4000);
                goto L_menu_nav;
            }
            if (func_8006eaa0(a) & 0x4000) {
                func_8008db88(0x6C, 0x64, 0x40);
                slotFade = 1.0f;
                slotOpened = 0;
                state = 0xA;
                break;
            }
            goto L_menu_nav;

        case 7: {
            u8 letter;
            if (ovl1_D_800be040 > 0.0f) {
                ovl1_D_800be040 -= dt;
                if (ovl1_D_800be040 < 0.0f) {
                    ovl1_D_800be040 = 0.0f;
                }
            }
            t = (ovl1_D_800be040 < 0.5f) ? 0.5f : ovl1_D_800be040;
            ovl1_func_800bb7c8((t - 0.5f) * 2.0f, 1, 1, 0, 0);
            layer = ovl1_func_800a4e38(ovl1_D_800c0970[ovl1_D_800c0952].picture);
            switch (newStage) {
            case 0:
                layer->flags |= 1;
                layer->color.a = (u8)(u32)(ovl1_D_800be040 * 255.0f);
                if (ovl1_D_800be040 == 0.0f) {
                    func_800590cc(ovl1_D_800c0868, layer, 0);
                    ovl1_func_800bc448(ovl1_D_800c0952, "level0");
                    newStage = 1;
                }
                break;
            case 1:
                if (ovl1_D_800c0970[ovl1_D_800c0952].isLoaded != 0 &&
                    ovl1_D_800c0970[ovl1_D_800c0952].fade == 1.0f) {
                    newStage = 2;
                }
                break;
            case 2:
                if (nameLen == 3) {
                    ovl1_func_800b2ab4(menu, 0, 1);
                    ovl1_func_800b2078(menu, dt, menuT, 0, 1);
                    ovl1_func_800bc428(menu, func_8004d09c(0xBC));
                    state = 8;
                }
                break;
            }
            if (ovl1_D_800be040 <= 0.0f) {
                ovl1_D_800c0960 += dt;
                if (ovl1_D_800c0960 > 1.0f) {
                    ovl1_D_800c0960 = 1.0f;
                }
                letter = ovl1_func_800b49e0(&ovl1_D_800c0880, ovl1_D_800c0a48, a, func_8005ad34(ovl1_D_800c0960), dt, 1, state, 1);
                if (ovl1_D_800c0a48->speed == 0.0f) {
                    if (func_8006eaa0(a) & 0x9000) {
                        if (nameLen < 3) {
                            menu->items[0][nameLen++] = ovl1_D_800bdfe4[letter];
                            func_8008db88(0x30, 0x50, 0x40);
                            ovl1_func_800bba10(menu, 1, 0);
                        } else {
                            func_8008db88(0x18, 0x64, 0x40);
                        }
                    }
                    if (func_8006eaa0(a) & 0x4000) {
                        if (nameLen > 0) {
                            func_8008db88(0x7B, 0x7F, 0x40);
                            menu->items[0][--nameLen] = '-';
                            ovl1_func_800bba10(menu, 1, 0);
                        } else {
                            func_8008db88(0x18, 0x64, 0x40);
                        }
                    }
                }
            }
            break;
        }

        case 8:
            if (ovl1_D_800be040 < 1.0f) {
                ovl1_D_800be040 += dt;
                if (ovl1_D_800be040 > 1.0f) {
                    ovl1_D_800be040 = 1.0f;
                }
                ovl1_func_800b49e0(&ovl1_D_800c0880, ovl1_D_800c0a48, a, func_8005ad34(1.0f - ovl1_D_800be040), dt, 0, state, 0);
                ovl1_func_800bb7c8(ovl1_D_800be040, 0, 1, 0, 0);
            } else {
                goto L_menu_nav;
            }
            break;

        case 9:
            layer = ovl1_func_800a4e38(ovl1_D_800c0970[ovl1_D_800c0952].picture);
            switch (eraseStage) {
            case 1:
                eraseFade += dt * 2.0f;
                if (eraseFade > 1.0f) {
                    eraseFade = 1.0f;
                    ovl1_func_800bc448(ovl1_D_800c0952, "empty");
                    eraseStage = 2;
                }
                break;
            case 2:
                if (ovl1_D_800c0970[ovl1_D_800c0952].isLoaded != 0 &&
                    ovl1_D_800c0970[ovl1_D_800c0952].fade == 1.0f) {
                    eraseStage = 3;
                }
                break;
            }
            if (ovl1_D_800be040 > 0.0f) {
                u16 j;
                ovl1_D_800be040 -= dt;
                if (ovl1_D_800be040 < 0.0f) {
                    ovl1_D_800be040 = 0.0f;
                }
                t = (ovl1_D_800be040 > 0.5f) ? (1.0f - ovl1_D_800be040) : ovl1_D_800be040;
                t = 1.0f - t * 2.0f;
                for (j = (ovl1_D_800be04a != 0) ? 2 : 0; j < 5; j++) {
                    func_800779e4(5, j, (u8)(u32)(t * 254.0f));
                }
                ovl1_func_800bb7c8(1.0f - ovl1_D_800be040, 1, 0, 0, 0);
                layer = func_800799b0(5, menu->selected);
                func_800779e4(5, 8, (u8)(u32)(menuT * 85.0f * ((f32)layer->color.a / 255.0f)));
                if (ovl1_D_800be040 < 0.5f && ovl1_D_800be048 == 0) {
                    ovl1_func_800b2e30(menu);
                    ovl1_func_800b2078(menu, dt, menuT, 0, 1);
                    ovl1_D_800be048 = 1;
                }
            }
            if (ovl1_D_800be040 == 0.0f && (eraseStage == 0 || eraseStage == 3)) {
                ovl1_D_800be04a = 0;
                eraseStage = 0;
                state = (ovl1_D_800be049 != 0) ? 0xC : 6;
                ovl1_D_800be049 = 0;
            }
            break;

        case 10:
            slotFade -= dt * 3.0f;
            if (slotFade < 0.0f) {
                slotFade = 0.0f;
            }
            ovl1_func_800bb7c8(slotFade, 1, 0, 1, slotUsed == 0);
            if (slotFade == 0.0f) {
                if (slotOpened == 0) {
                    menu->backPage = 0;
                    goto L_back_screen;
                }
                goto L_fade_game;
            }
            break;

        case 11: {
            u16 r = ovl1_func_800b50e0(0, state, dt, menu, menuT, a);
            if (r == 0xFFFF) {
                goto L_menu_nav;
            }
            state = r;
            break;
        }

        case 12:
            switch (ovl1_D_800be04b) {
            case 0:
                ovl1_D_800be044 += dt * 2.0;
                if (ovl1_D_800be044 > 1.0f) {
                    ovl1_D_800be044 = 1.0f;
                }
                layer = ovl1_func_800a4e38(ovl1_D_800c0970[ovl1_D_800c0952].picture);
                layer->flags |= 1;
                layer->color.a = (u8)(u32)((1.0f - ovl1_D_800be044) * 255.0f);
                if (ovl1_D_800be044 == 1.0f) {
                    ovl1_func_800bc448(ovl1_D_800c0952, "empty");
                    ovl1_D_800be04b = 1;
                }
                break;
            case 1:
                if (ovl1_D_800c0970[ovl1_D_800c0952].isLoaded != 0 &&
                    ovl1_D_800c0970[ovl1_D_800c0952].fade == 1.0f) {
                    state = 6;
                }
                break;
            }
            break;

        case 13:
            passFade += dt;
            if (passFade > 1.0f) {
                passFade = 1.0f;
            }
            if (menu->selected == 0) {
                u8 letter = ovl1_func_800b49e0(&ovl1_D_800c0880, ovl1_D_800c0a48, a, func_8005ad34(passFade), dt, 1, state, 1);
                if (ovl1_D_800c0a48->speed == 0.0f) {
                    if (func_8006eaa0(a) & 0x9000) {
                        if (codeLen < 8) {
                            menu->items[0][codeLen++] = ovl1_D_800bdfe4[letter];
                            func_8008db88(0x30, 0x50, 0x40);
                            ovl1_func_800bba10(menu, 1, 0);
                        } else {
                            func_8008db88(0x18, 0x64, 0x40);
                        }
                    }
                    if (func_8006eaa0(a) & 0x4000) {
                        if (codeLen > 0) {
                            func_8008db88(0x7B, 0x7F, 0x40);
                            menu->items[0][--codeLen] = '-';
                            ovl1_func_800bba10(menu, 1, 0);
                        } else {
                            func_8008db88(0x18, 0x64, 0x40);
                        }
                    }
                }
                func_8006eb28(a, 0xC04300);
            } else {
                func_8006eb28(a, 0xC00300);
                ovl1_func_800b49e0(&ovl1_D_800c0880, ovl1_D_800c0a48, a, func_8005ad34(passFade), dt, 0, state, 0);
                ovl1_D_800c0a48->time = 0.0f;
            }
            goto L_menu_nav;

        case 14:
            passFade -= dt;
            if (passFade < 0.0f) {
                passFade = 0.0f;
            }
            ovl1_func_800b49e0(&ovl1_D_800c0880, ovl1_D_800c0a48, a, func_8005ad34(passFade), dt, 0, state, 0);
            if (passFade == 0.0f) {
                nextScreen = menu->backPage;
                goto L_switch_screen;
            }
            break;

        case 15:
            ovl1_D_800c1250 += ovl1_D_800c1254 * dt;
            if (ovl1_D_800c1250 > 1.0f) {
                ovl1_D_800c1250 = 1.0f;
            }
            if (ovl1_D_800c1250 < 0.0f) {
                ovl1_D_800c1250 = 0.0f;
            }
            ovl1_func_800b56f8(func_8006369c(), passState, a, dt, ovl1_D_800c1250, menuT == 1.0f);
            if (passState->phase != 2) {
                break;
            }
            if (menuT == 1.0f && (func_8006eaa0(a) & 0xD000) && ovl1_D_800c1250 == 1.0f) {
                ovl1_D_800c1254 = -1.0f;
                func_8008db88(0x6C, 0x64, 0x40);
            }
            if (ovl1_D_800c1250 == 0.0f && ovl1_D_800c1254 < 0.0f) {
                func_800590cc(ovl1_D_800c0868, ovl1_func_800a4e38(ovl1_D_800c0904), 0);
                nextScreen = menu->backPage;
                goto L_switch_screen;
            }
            func_8006eb28(a, 0xD000);
            if (ovl1_D_800c1254 < 0.0f) {
                menuT = ovl1_D_800c1250;
            }
            goto L_menu_nav;

        case 16:
            switch (optStage) {
            case 0:
                optFade += dt;
                if (optFade > 1.0f) {
                    optFade = 1.0f;
                }
                ovl1_func_800b2078(menu, dt, 1.0f - optFade, 1, 0);
                rgba.r = (u8)(u32)((f32)savedRgba.r * (1.0f - optFade) + (f32)ovl1_D_800bdc6c.r * optFade);
                rgba.g = (u8)(u32)((f32)savedRgba.g * (1.0f - optFade) + (f32)ovl1_D_800bdc6c.g * optFade);
                rgba.b = (u8)(u32)((f32)savedRgba.b * (1.0f - optFade) + (f32)ovl1_D_800bdc6c.b * optFade);
                rgba.a = (u8)(u32)((f32)savedRgba.a * (1.0f - optFade) + (f32)ovl1_D_800bdc6c.a * optFade);
                func_80079bc8(5, optItem, &rgba);
                func_800779e4(5, optItem, rgba.a);
                func_800779e4(5, 0xA, 0x55);
                func_800779e4(5, 9, 0xFE);
                if (optFade == 1.0f) {
                    menuCopy = ovl1_func_800b2c64(menu);
                    menu->activeMask |= (u16)(1 << optItem);
                    menu->itemType[optItem] = 0;
                    optStage = 1;
                }
                break;
            case 1:
                optFade -= dt;
                if (optFade < 0.0f) {
                    optFade = 0.0f;
                }
                ovl1_func_800b2078(menu, dt, 1.0f - optFade, 1, 0);
                func_800779e4(5, optItem, 0xFE);
                func_800779e4(5, 0xA, 0x55);
                func_800779e4(5, 9, 0xFE);
                if (optFade == 0.0f) {
                    optFade = 0.0f;
                    optStage = 2;
                }
                break;
            case 2:
                goto L_menu_nav;
            case 3:
                optFade += dt;
                if (optFade > 1.0f) {
                    optFade = 1.0f;
                }
                ovl1_func_800b2078(menu, dt, 1.0f - optFade, 1, 0);
                func_800779e4(5, optItem, 0xFE);
                func_800779e4(5, 0xA, 0x55);
                func_800779e4(5, 9, 0xFE);
                if (optFade == 1.0f) {
                    c_memcpy(menu, menuCopy, 0xF8);
                    ovl1_func_800bba10(menu, menu->activeMask, 0);
                    ovl1_func_800b2fac(menu, a);
                    optFade = 0.0f;
                    optStage = 4;
                }
                break;
            case 4:
                optFade += dt;
                if (optFade > 1.0f) {
                    optFade = 1.0f;
                }
                ovl1_func_800b2078(menu, dt, optFade, 1, 0);
                func_800779e4(5, optItem, 0xFE);
                func_800779e4(5, 0xA, 0x55);
                func_800779e4(5, 9, 0xFE);
                if (optFade == 1.0f) {
                    menu->phase = 0.0f;
                    state = 0;
                }
                break;
            }
            break;

        case 17: {
            u8 *vol = D_80121730;
            f32 yF = (f32)((menu->selected * 0x24 - (menu->count * 0x24) / 2) + menu->baseY + menu->offset[menu->selected].y + 7);
            switch (volStage) {
            case 0:
                volFade = 0.0f;
                lastMusicVol = D_80121710.volume[1];
                lastSpeechVol = D_80121710.volume[2];
                func_80079a70(8, func_8004d09c(0xCD), 1, -0x155, (s16)(yF + 2.0f));
                func_80079a70(8, func_8004d09c(0xCE), 2, -0xA8, (s16)(yF + 2.0f));
                func_80079bc8(8, 1, &ovl1_D_800bdc64);
                func_80077ca4(8, 1, 1.0f);
                func_80079bc8(8, 2, &ovl1_D_800bdc64);
                func_80077ca4(8, 2, 1.0f);
                volStage = 1;
                /* fallthrough */
            case 1:
                volFade += dt * 3.0f;
                if (volFade > 1.0f) {
                    volFade = 1.0f;
                }
                ovl1_func_800bbe9c(ovl1_D_800c0868, volFade, yF, vol[volIdx]);
                func_800779e4(5, menu->selected, (u8)(u32)((1.0f - volFade * 0.75f) * 254.0f));
                func_800779e4(8, 1, (u8)(u32)(volFade * 254.0f));
                func_800779e4(8, 2, (u8)(u32)(volFade * 254.0f));
                if (volFade == 1.0f) {
                    volStage = 2;
                }
                break;
            case 2:
                if (lastMusicVol != vol[1] && !(func_8006ea70(a) & 0xC00300)) {
                    func_8008db88((func_80003b60() & 1) ? 0x19 : 0xA, 0x7F, 0x40);
                    lastMusicVol = vol[1];
                }
                if (lastSpeechVol != vol[2] && !(func_8006ea70(a) & 0xC00300) && ovl1_D_800c0944 == NULL) {
                    ovl1_D_800bddc8[0] = ovl1_D_800be0fc[func_80003b60() & 3];
                    ovl1_D_800c0944 = ovl1_func_800aaed0(ovl1_D_800bddc8, 0.7f, 0x7F);
                    lastSpeechVol = vol[2];
                }
                if (func_8006ea70(a) & 0x800200) {
                    if (vol[volIdx] != 0) {
                        vol[volIdx]--;
                        func_80062ef4();
                    }
                }
                if (func_8006ea70(a) & 0x400100) {
                    if (vol[volIdx] < 0x80) {
                        vol[volIdx]++;
                        func_80062ef4();
                    }
                }
                ovl1_func_800bbe9c(ovl1_D_800c0868, volFade, yF, vol[volIdx]);
                ovl1_D_800c0838 = (vol[2] == 0);
                ovl1_func_800b2fac(menu, a);
                if (func_8006eaa0(a) & 0xD000) {
                    func_8008db88(0x17, 0x6E, 0x40);
                    volFade = 0.0f;
                    volStage = 3;
                }
                break;
            case 3:
                volFade += dt * 3.0f;
                if (volFade > 1.0f) {
                    volFade = 1.0f;
                }
                ovl1_func_800bbe9c(ovl1_D_800c0868, 1.0f - volFade, yF, vol[volIdx]);
                func_800779e4(5, menu->selected, (u8)(u32)((1.0f - (1.0f - volFade) * 0.75f) * 254.0f));
                func_800779e4(8, 1, (u8)(u32)((1.0f - volFade) * 254.0f));
                func_800779e4(8, 2, (u8)(u32)((1.0f - volFade) * 254.0f));
                if (volFade == 1.0f) {
                    state = 0;
                }
                break;
            }
            func_8006eb28(a, 0xD000);
            func_8006eb28(a, 0xC00300);
            func_8006eb28(a, 0x300C00);
            goto L_menu_nav;
        }
        }

    L_frame_end:
        ovl1_func_800af450(0, NULL, dt);
        ovl1_func_800b0aac(&ovl1_D_800c0880, 1.0f, ovl1_D_800c0864);
        ovl1_func_800b63dc(0, 1.0f);
        ovl1_func_800b2740(menu, dt);
        layer = ovl1_func_800a4e38(ovl1_D_800c0970[ovl1_D_800c0952].picture);
        if (func_8005907c(ovl1_D_800c0868, layer) & 0xFF) {
            ovl1_func_800bc394(((f32)layer->color.a / 255.0f) * ovl1_D_800c095c);
            slotVis = 1;
        } else if (slotVis != 0) {
            ovl1_func_800bc394(0.0f);
            slotVis = 0;
        }
        {
            u16 j;
            for (j = 0; j < 3; j++) {
                ovl1_func_800a5624(ovl1_D_800c0868, ovl1_D_800c0868, ovl1_D_800c0970[j].picture, -2.0f);
            }
        }
        if (ovl1_D_800c0944 != NULL) {
            if ((ovl1_func_800aad70(ovl1_D_800c0944, dt) & 0xFF) == 1) {
                sndSeqVolume(0x78, 0x1F4, ovl1_D_800c0860, 0);
                ovl1_D_800c0944 = NULL;
            }
        }
        if (state == 2) {
            StarMesh *mesh = star->mesh;
            void *p = mesh->local;
            func_800180f0(p, 0.35664f, 0.14275f, 1.0f);
            func_80017e4c(p, -0.00168f, -0.00081f, 2.41421f);
            do {
                p = &mesh->node;
                mesh->node.next = ovl1_D_800c0880.root;
                if (mesh->node.next != NULL) {
                    mesh->node.next->prev = p;
                }
                ((Node *)p)->prev = NULL;
                ovl1_D_800c0880.root = p;
            } while (0);
        }
        if (!(b & 2) || lb8 < 0.0f) {
            layer = ovl1_func_800a4e38(ovl1_D_800c08f4);
            layer->color.a = (u8)(u32)(menuT * 255.0f);
            func_800590cc(ovl1_D_800c0868, layer, menu->pageId == 0);
            ovl1_D_800c0910.color.a = (u8)(u32)(menuT * 128.0f);
            func_800590cc(ovl1_D_800c0868, &ovl1_D_800c0910, menu->pageId == 0);
            layer = ovl1_func_800a4e38(ovl1_D_800c0900);
            layer->color.a = (u8)(u32)(menuT * 255.0f);
            func_800590cc(ovl1_D_800c0868, layer, menu->pageId == 0);
            ovl1_func_800aecc8(menu, menuT);
        }
        if (state == 4) {
            logoFade += dt;
            if (logoFade > 1.0f) {
                logoFade = 1.0f;
            }
        } else {
            logoFade -= dt;
            if (logoFade < 0.0f) {
                logoFade = 0.0f;
            }
        }
        t = carPos;
        if (t > 0.5f) {
            t = 1.0f - t;
        }
        if (logoFade > 0.025f) {
            ovl1_func_800b05a8(&ovl1_D_800c0880, logoFade, ovl1_D_800c0864, carPos);
            ovl1_func_800b42f4(&ovl1_D_800c0880, ctrlBtns, logoFade * (1.0f - t * 2.0f));
        } else {
            func_800779e4(8, 0, 0);
        }
        if (quit == 1) {
            break;
        }
        ovl1_D_800c0880.bitmaps = func_80058ea8(ovl1_D_800c086c);
        ovl1_D_800c0880.backBitmaps = func_80058ea8(ovl1_D_800c0868);
        func_80011394(&ovl1_D_800c0880);
        if (ovl1_D_800c0964 != NULL) {
            func_800127ac();
            ovl1_D_800c0880.bitmaps = NULL;
            ovl1_D_800c0880.backBitmaps = NULL;
            ovl1_D_800c0880.root = ovl1_D_800c0964;
            func_80011394(&ovl1_D_800c0880);
        }
        func_800127ac();
        ovl1_D_800c0880.bitmaps = func_80058ea8(ovl1_D_800c0870);
        ovl1_D_800c0880.backBitmaps = NULL;
        ovl1_D_800c0880.root = NULL;
        func_80011394(&ovl1_D_800c0880);
        func_80009e3c();
        func_8000a3a8();
    }
    ovl1_func_800bb4a0(1);
    func_8000a2a4();
    ovl1_func_800a53c8(ovl1_D_800c086c, &ovl1_D_800c0880);
    func_8008da98();
    while (!(func_8008dae0() & 0xFF)) {
    }
    func_8008dfac();
}
