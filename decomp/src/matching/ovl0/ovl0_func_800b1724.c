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
    u8 c[4];
} Rgba;

typedef struct HudSprite {
    struct HudSprite *next;
    struct HudSprite *prev;
    u16 cols;
    s16 rows;
    u16 *tiles;
    s16 (*positions)[2];
    s32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
    Rgba rgba;
} HudSprite;

typedef struct {
    u8 pad0[0x20];
    s32 flags;
    u32 unk24;
    u32 texShift;
    u8 pad2C[0x18];
    Rgba rgba;
} CockpitFace;

typedef struct DrawNode {
    struct DrawNode *next;
    struct DrawNode *prev;
} DrawNode;

typedef struct {
    u32 unk0;
    void *lights;
    HudSprite *bitmaps;
    u32 unkC;
    s32 width;
    s32 height;
} HalView;

typedef struct {
    HalView *view;
    void *unk4;
    void *unk8;
    DrawNode **drawListCockpit;
    DrawNode **drawListScreen;
} DrawMsgArgs;

typedef struct {
    u32 unk0;
    void *data;
} GameObj;

typedef struct {
    u8 pad0[4];
    u16 mode;
} Camera;

typedef struct {
    u16 radarTex[4];
    u16 playerIdTex;
    u16 padA[2];
    u16 craftTex;
    u16 secTex;
    u16 secLevelTex;
    u16 ammoTex[2];
    u16 font[16];
    u16 wipeTex[2];
    HudSprite spr[9];
    s16 ammoPos[2][2];
    s16 radarPos[4][2];
    Rgba colour[9];
    u16 introTime;
    u16 pad22A;
    DrawNode *radarNode;
    void *radar;
    s32 player;
    f32 pulse;
    f32 flash;
    f32 lastHealth;
    f32 unk244;
    f32 wipeRate;
    f32 wipe;
    void *logo;
    void *logoWnd;
    u8 menuState;
    u8 pad259[0xB2B];
    CockpitFace faces[7];
    u8 hasCockpit;
    u8 secIcon;
    u8 secLevel;
    u8 wipeRand;
} Hud;

typedef struct {
    s8 lives;
    u8 pad1;
    u8 profileSecondary;
} GoalState;

typedef struct {
    u8 pad0[0xC];
    s32 playerCtrlFlags[1];
    s32 flags;
    u8 pad14[0x1C];
    s32 level;
} GameInfo;

extern Rgba ovl0_D_800fdbc8;
extern f32 ovl0_D_800fdbcc;
extern s16 D_801288d0;
extern void *D_801288cc;
extern s32 D_8012171c;
extern s32 D_80121720;
extern s32 D_80121740;
extern const char *ovl0_D_800fb8a0[];
extern const char *ovl0_D_800fb8c4[];
extern Rgba ovl0_D_800fb8e0[];
extern Rgba ovl0_D_800fb8d4[];
extern u16 D_8012a146[1];
extern GoalState D_801216e0;
extern s32 ovl0_D_800fe60c;
extern Camera *D_801298ec;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern u16 func_8005fe50(void);
extern u16 func_8005fe60(void);
extern void func_80007d2c(u8 *, const char *);
extern s32 func_800057b0(void *, const u8 *);
extern void func_8004c6f0(const u8 *, s32, u16 *, s32, s32);
extern u16 func_8004ccd8(const void *, s32, s32);
extern void *ovl0_func_800b5d80(DrawNode **, void **);
extern void func_800180f0(void *, f32, f32, f32);
extern void func_80017e4c(void *, f32, f32, f32);
extern s32 func_80061370(s32);
extern void func_8004c9d8(const u8 *, const char *, s32, u16 *, s32, s32);
extern void ovl0_func_800b1464(Hud *);
extern s32 sprintf(u8 *, const char *, ...);
extern void *ovl0_func_800b8b04(const char *);
extern void ovl0_func_800b1540(CockpitFace *, void *, s32);
extern void func_8004dcec(const char *, s32, s32, s32);
extern void *func_8004e714(const char *);
extern void func_80050dc0(void *, s32, u32, u32);
extern void *func_80050d5c(void *, const char *);
extern void func_80035a54(u16, GameObj *);
extern s16 func_80003b60(void);
extern void func_8004f000(void *);
extern void ovl0_func_800b0e30(Hud *, f32);
extern void ovl0_func_800b35c8(Hud *, f32);
extern u8 ovl0_func_800f0ac0(void);
extern void ovl0_func_800b7d18(void *, f32);
extern void ovl0_func_800b7840(void *);
extern u8 ovl0_func_800b7d48(void *);
extern void ovl0_func_800b4218(DrawMsgArgs *, Hud *);

static __inline__ void Hud_Layout(Hud *h, s32 slot, u16 *tex, s16 (*pos)[2], s16 x, s16 y, f64 scale, u32 flags) {
    u32 sflags = 0;
    HudSprite *s = &h->spr[slot];
    f32 sx = (f32)func_8005fe50() / 320.0f;
    f32 sy = (f32)func_8005fe60() / 224.0f;

    s->prev = NULL;
    s->next = NULL;
    s->rows = 1;
    s->cols = 1;
    s->tiles = tex;
    s->positions = pos;
    if (pos != NULL) {
        sflags |= 0x10;
    }
    s->flags = sflags;
    s->x = x;
    s->y = y;
    s->fog = 0.0f;
    s->scaleY = scale;
    s->scaleX = scale;
    if (!(flags & 1)) {
        s->scaleX *= sx;
        s->scaleY *= sy;
    } else {
        s->scaleX *= (f32)func_8005fe50() / 512.0f;
    }
    if (!(flags & 2)) {
        s->x *= sx;
        s->y *= sy;
    }
    h->colour[slot].c[3] = 0xFF;
    h->colour[slot].c[2] = 0xFF;
    h->colour[slot].c[1] = 0xFF;
    h->colour[slot].c[0] = 0xFF;
}

static __inline__ s32 Hud_Resolve(u8 *name, const char *src, s32 lang) {
    s32 i;
    u8 *p;
    u8 saved;
    if (src != NULL) {
        func_80007d2c(name, src);
    }
    i = 0;
    p = name;
    for (; name[i] != 0; i++) {
        if (name[i] == '/') {
            p = &name[i + 1];
        }
    }
    saved = *p;
    *p = (u8)(lang + '0');
    if (func_800057b0(D_801288cc, name) != 1) {
        *p = saved;
        return 0;
    }
    return 1;
}

static __inline__ void Hud_SetText(CockpitFace *f, u16 tex, Rgba *rgba) {
    if (tex != 0xFFFF) {
        f->texShift = (u32)tex << 16;
        f->flags &= ~0x100;
        f->rgba = *rgba;
    } else {
        f->flags |= 0x100;
    }
}

s32 ovl0_func_800b1724(GameObj *obj, u16 msg, void *data) {
    u8 name[20];
    void *mtx;
    s32 inCockpit;
    Hud *sv = obj->data;
    s32 i;

    switch (msg) {
        case 1: {
            void *o;

            sv = func_800020c0(0xF80, 0);
            obj->data = sv;
            Hud_Layout(sv, 0, &sv->wipeTex[1], NULL, 0, 0, 1.0f, 0);
            sv->spr[0].flags |= 0x02400003;
            ovl0_D_800fdbc8.c[0] = ovl0_D_800fdbc8.c[1] = ovl0_D_800fdbc8.c[2] = ovl0_D_800fdbc8.c[3] = 0;
            sv->wipe = 0.0f;
            sv->wipeRate = 0.0f;

            i = Hud_Resolve(name, "ov/radar", D_801288d0);
            func_8004c6f0(name, 0, sv->radarTex, 0, 0);
            if (i) {
                Hud_Layout(sv, 7, sv->radarTex, sv->radarPos, 76, -104, 1.0f, 1);
                sv->spr[7].rows = 4;
            } else {
                Hud_Layout(sv, 7, sv->radarTex, NULL, 76, -104, 1.0f, 0);
            }
            for (i = 0; i < 4; i++) {
                sv->radarPos[i][0] = 0;
                sv->radarPos[i][1] = (s16)(i << 5);
            }
            sv->colour[7].c[0] = 0xBE;
            sv->colour[7].c[1] = 5;
            sv->colour[7].c[2] = 0;
            sv->spr[7].flags |= 0x02400003;

            Hud_Layout(sv, 8, &sv->playerIdTex, NULL, 106, -73, 1.0f, 0);
            if (D_80121720 & 1) {
                sv->spr[8].x = (f32)func_8005fe50() * 177.0f / 512.0f;
            }
            sv->playerIdTex = func_8004ccd8("ov/ov_player_id", 0, 0);
            sv->colour[8].c[0] = 0x1F;
            sv->colour[8].c[1] = 0xA5;
            sv->colour[8].c[2] = 0xC;
            sv->spr[8].flags |= 0x02400003;

            sv->radar = ovl0_func_800b5d80(&sv->radarNode, &mtx);
            func_800180f0(mtx, 0.13f, 0.13f, 0.2f);
            func_80017e4c(mtx, 0.55f, -0.372f, 0.9f);

            func_80007d2c(name, ovl0_D_800fb8a0[func_80061370(0)]);
            i = Hud_Resolve(name, NULL, D_801288d0);
            sv->craftTex = func_8004ccd8(name, 0, 0);
            Hud_Layout(sv, 2, &sv->craftTex, NULL, -140, -100, 1.0f, i != 0);
            sv->spr[2].flags |= 0x02400003;
            Hud_Layout(sv, 3, &sv->craftTex, NULL, -142, -102, 1.125f, i != 0);
            sv->spr[3].flags |= 0x02400003;

            i = Hud_Resolve(name, "ov/ov_font", D_801288d0);
            func_8004c9d8(name, "o_fn", i ? 0x14 : 0xA, sv->font, 1000, 0);
            Hud_Layout(sv, 1, sv->font, NULL, -128, -88, 1.0f, i != 0);
            sv->colour[1].c[3] = 100;
            sv->spr[1].flags |= 0x02400003;
            Hud_Layout(sv, 4, sv->ammoTex, sv->ammoPos, -127, i ? 0x50 : 0x51, 1.0f, i != 0);
            sv->ammoPos[0][0] = 0;
            sv->ammoPos[1][0] = 8;
            sv->ammoPos[1][1] = 0;
            sv->ammoPos[0][1] = 0;
            sv->spr[4].flags |= 0x02400003;

            ovl0_func_800b1464(sv);
            sprintf(name, "ov/ov_2_%s", ovl0_D_800fb8c4[sv->secIcon]);
            i = Hud_Resolve(name, NULL, D_801288d0);
            Hud_Layout(sv, 5, &sv->secTex, NULL, -140, 70, 1.0f, i != 0);
            sv->secTex = func_8004ccd8(name, 0, 0);
            sv->spr[5].flags |= 0x02400003;
            sv->colour[5] = ovl0_D_800fb8e0[sv->secLevel];

            sprintf(name, "ov/ov_2_lv%c", sv->secLevel + '1');
            i = Hud_Resolve(name, NULL, D_801288d0);
            Hud_Layout(sv, 6, &sv->secLevelTex, NULL, -140, 70, 1.0f, i != 0);
            sv->secLevelTex = func_8004ccd8(name, 0, 0);
            sv->spr[6].flags |= 0x02400003;
            sv->colour[6] = ovl0_D_800fb8d4[sv->secLevel];

            sv->introTime = 0;
            sv->pulse = 0.0f;
            sv->unk244 = 1.0f;
            o = ovl0_func_800b8b04("ckp_sy");
            if (o != NULL) {
                ovl0_func_800b1540(&sv->faces[0], o, 1);
                o = ovl0_func_800b8b04("ckp_kr");
                if (o != NULL) {
                    ovl0_func_800b1540(&sv->faces[6], o, 1);
                    ovl0_func_800b1540(&sv->faces[1], ovl0_func_800b8b04("ckp_n0"), 1);
                    ovl0_func_800b1540(&sv->faces[2], ovl0_func_800b8b04("ckp_n1"), 1);
                    ovl0_func_800b1540(&sv->faces[3], ovl0_func_800b8b04("ckp_n3"), 1);
                    ovl0_func_800b1540(&sv->faces[4], ovl0_func_800b8b04("ckp_li"), 1);
                    ovl0_func_800b1540(&sv->faces[5], ovl0_func_800b8b04("ckp_sh"), 1);
                    sv->hasCockpit = 1;
                }
            } else {
                sv->hasCockpit = 0;
            }

            if (1) {
                func_8004dcec("gnrc_stuff/r_logo_ref", 0, 0, 0);
                sv->logo = func_8004e714("r_logo_ref");
                func_80050dc0(sv->logo, 0, 0x30440000, 0x100008);
                if (D_80121720 & 1) {
                    func_80050dc0(sv->logo, 0, 0x10420000, 0x31C00000);
                }
            } else {
                func_8004dcec("gnrc_stuff/r_logo", 0, 1, 0x30440000);
                sv->logo = func_8004e714("r_logo_ref");
            }
            sv->logoWnd = func_80050d5c(sv->logo, "wnd_a");
            sv->menuState = 0;
            sv->wipeTex[0] = func_8004ccd8("ov/ov_wb", 0, 0);
            sv->wipeTex[1] = func_8004ccd8("ov/ov_wp", 0, 0);
            ovl0_D_800fdbcc = 1.0f;
            func_80035a54(D_8012a146[0], obj);
            sv->player = 0;
            break;
        }
        case 12:
            sv->spr[1].tiles = &sv->font[D_801216e0.lives];
            sv->introTime = 0;
            sv->pulse = 0.0f;
            sv->flash = 0.0f;
            sv->lastHealth = 0.0f;
            break;
        case 5:
            sv->wipe = 1.0f;
            sv->wipeRate = *(f32 *)data;
            sv->wipeRand = (u8)(func_80003b60() & 1);
            break;
        case 2:
            func_8004f000(sv->logo);
            func_8000227c(sv->radar);
            break;
        case 3: {
            f32 *dtp = (f32 *)data;
            u16 step = (u16)(u32)(*dtp * 256.0f);

            if (ovl0_D_800fe60c & 0x180) {
                ovl0_D_800fdbcc -= *dtp / 0.5f;
                if (ovl0_D_800fdbcc < 0.0f) {
                    ovl0_D_800fdbcc = 0.0f;
                }
            } else {
                ovl0_D_800fdbcc += *dtp / 0.5f;
                if (ovl0_D_800fdbcc > 1.0f) {
                    ovl0_D_800fdbcc = 1.0f;
                }
            }
            if (sv->introTime < 0xFFFF) {
                sv->introTime += step;
                if (sv->introTime < 0x100) {
                    sv->colour[1].c[3] = 0;
                } else if (sv->introTime < 0x180) {
                    sv->colour[1].c[3] = (u8)((sv->introTime - 0x100) * 0xFF / 0x80);
                } else {
                    sv->introTime += step;
                    if (sv->introTime < 0x680) {
                        sv->colour[1].c[3] = 0xFF;
                    } else if (sv->introTime < 0x780) {
                        sv->colour[1].c[3] = (u8)((0x780 - sv->introTime) * 0xFF / 0x100);
                    } else {
                        sv->colour[1].c[3] = 0;
                        sv->introTime = 0xFFFF;
                    }
                }
            }
            ovl0_func_800b0e30(sv, *dtp);
            ovl0_func_800b35c8(sv, *dtp);
            i = ovl0_func_800f0ac0();
            if (i > 99) {
                i = 99;
            }
            sv->ammoTex[0] = sv->font[i / 10];
            sv->ammoTex[1] = sv->font[i % 10];
            sv->spr[4].tiles = (i >= 10) ? &sv->ammoTex[0] : &sv->ammoTex[1];
            if ((sv->spr[4].cols = (i >= 10) ? 2 : 1) == 1) {
                sv->spr[4].x = (f32)func_8005fe50() * -127.0f / 320.0f;
            } else if (D_80121720 & 1) {
                sv->spr[4].x = (f32)func_8005fe50() * -129.0f / 320.0f;
            } else {
                sv->spr[4].x = (f32)func_8005fe50() * -131.0f / 320.0f;
            }
            ovl0_func_800b7d18(sv->radar, *dtp);
            if (sv->wipe > 0.0f) {
                sv->wipe -= sv->wipeRate * *dtp;
                if (sv->wipe <= 0.0f) {
                    sv->wipe = ovl0_D_800fdbc8.c[3] ? 0.001f : 0.0f;
                }
            }
            break;
        }
        case 4: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            inCockpit = 0;
            if (D_80121740 != 0x14) {
                ovl0_func_800b7840(sv->radar);
                if (D_801298ec->mode == 3 && (D_8012171c & 0x10) && ovl0_func_800b7d48(sv->radar)) {
                    DrawNode *node = sv->radarNode;
                    if ((node->next = *args->drawListCockpit) != NULL) {
                        node->next->prev = node;
                    }
                    node->prev = NULL;
                    *args->drawListCockpit = node;
                    inCockpit = 1;
                }
                if (!(ovl0_D_800fe60c & 0x180) || !(ovl0_D_800fdbcc <= 0.0f) || D_801298ec->mode == 3) {
                    if (!inCockpit) {
                        DrawNode *node = sv->radarNode;
                        if ((node->next = *args->drawListScreen) != NULL) {
                            node->next->prev = node;
                        }
                        node->prev = NULL;
                        *args->drawListScreen = node;
                    }
                    for (i = 8; i >= 0; i--) {
                        s32 slot;
                        switch (i) {
                            case 1:
                                slot = (!inCockpit && sv->introTime < 0xFFFF) ? i : -1;
                                break;
                            case 4:
                            case 5:
                            case 6:
                                if (!((func_80061370(0) == 0 && D_801216e0.profileSecondary == 1) ||
                                    func_80061370(0) == 4 ||
                                    D_801216e0.profileSecondary == 0xFF) &&
                                    !inCockpit) {
                                    slot = i;
                                } else {
                                    slot = -1;
                                }
                                break;
                            case 2:
                            case 3:
                            case 7:
                            case 8:
                                slot = inCockpit ? -1 : i;
                                break;
                            case 0:
                                slot = -1;
                                break;
                            default:
                                slot = i;
                                break;
                        }
                        if (slot >= 0) {
                            sv->spr[i].rgba.c[0] = sv->colour[i].c[0];
                            sv->spr[i].rgba.c[1] = sv->colour[i].c[1];
                            sv->spr[i].rgba.c[2] = sv->colour[i].c[2];
                            sv->spr[i].rgba.c[3] = (u8)(u32)((f32)sv->colour[i].c[3] * ovl0_D_800fdbcc);
                            if ((sv->spr[slot].next = args->view->bitmaps) != NULL) {
                                sv->spr[slot].next->prev = &sv->spr[slot];
                            }
                            sv->spr[slot].prev = NULL;
                            args->view->bitmaps = &sv->spr[slot];
                        }
                        if (sv->hasCockpit && D_801298ec->mode == 3) {
                            switch (i) {
                                case 5:
                                    if (func_80061370(0) != 4 && D_801216e0.profileSecondary != 0xFF) {
                                        Hud_SetText(&sv->faces[0], sv->spr[i].tiles[0], &sv->colour[i]);
                                    } else {
                                        Hud_SetText(&sv->faces[0], 0xFFFF, &sv->colour[i]);
                                    }
                                    break;
                                case 4:
                                    if (func_80061370(0) != 4 && D_801216e0.profileSecondary != 0xFF) {
                                        if (sv->spr[i].cols > 1) {
                                            Hud_SetText(&sv->faces[1], sv->spr[i].tiles[0], &sv->colour[i]);
                                            Hud_SetText(&sv->faces[2], sv->spr[i].tiles[1], &sv->colour[i]);
                                            Hud_SetText(&sv->faces[3], 0xFFFF, &sv->colour[i]);
                                        } else {
                                            Hud_SetText(&sv->faces[1], 0xFFFF, &sv->colour[i]);
                                            Hud_SetText(&sv->faces[2], 0xFFFF, &sv->colour[i]);
                                            Hud_SetText(&sv->faces[3], sv->spr[i].tiles[0], &sv->colour[i]);
                                        }
                                    } else {
                                        Hud_SetText(&sv->faces[1], 0xFFFF, &sv->colour[i]);
                                        Hud_SetText(&sv->faces[2], 0xFFFF, &sv->colour[i]);
                                        Hud_SetText(&sv->faces[3], 0xFFFF, &sv->colour[i]);
                                    }
                                    break;
                                case 6:
                                    if (func_80061370(0) != 4 && D_801216e0.profileSecondary != 0xFF) {
                                        Hud_SetText(&sv->faces[6], sv->spr[i].tiles[0], &sv->colour[i]);
                                    } else {
                                        Hud_SetText(&sv->faces[6], 0xFFFF, &sv->colour[i]);
                                    }
                                    break;
                                case 1:
                                    Hud_SetText(&sv->faces[4], sv->spr[i].tiles[0], &sv->colour[i]);
                                    break;
                                case 2:
                                    Hud_SetText(&sv->faces[5], sv->spr[i].tiles[0], &sv->colour[i]);
                                    break;
                            }
                        }
                    }
                }
            }
            if (sv->menuState != 0) {
                ovl0_func_800b4218(args, sv);
            }
            if (sv->wipe > 0.0f) {
                sv->spr[0].rgba = ovl0_D_800fdbc8;
                sv->spr[0].rgba.c[3] = 0xFF;
                sv->spr[0].x = (f32)(-args->view->width / 2);
                sv->spr[0].y = (f32)(-args->view->height / 2);
                sv->spr[0].x = (f32)(args->view->width / 2) - (f32)args->view->width * ((ovl0_D_800fdbc8.c[3] == 0) ? sv->wipe : (1.0f - sv->wipe));
                if (sv->spr[0].x <= (f32)(-args->view->width / 2 + 1)) {
                    sv->spr[0].tiles = &sv->wipeTex[0];
                } else {
                    sv->spr[0].tiles = &sv->wipeTex[1];
                }
                sv->spr[0].scaleX = (f32)args->view->width / 14.0f;
                sv->spr[0].scaleY = (f32)args->view->height / 5.0f;
                if ((sv->spr[0].next = args->view->bitmaps) != NULL) {
                    sv->spr[0].next->prev = &sv->spr[0];
                }
                sv->spr[0].prev = NULL;
                args->view->bitmaps = &sv->spr[0];
            }
            break;
        }
    }
    return 1;
}
