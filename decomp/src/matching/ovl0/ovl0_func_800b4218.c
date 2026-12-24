/* @rodata_base_mod8 4 */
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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjFrame;

typedef struct {
    f32 m[12];
} Matrix3x4;

typedef struct {
    u16 flags;
    s16 text;
    s16 arg;
} HudMenuItem;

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
    u8 rgba[4];
} HudSprite;

typedef struct {
    u32 unk0;
    void *lights;
    HudSprite *bitmaps;
    u32 unkC;
    u32 unk10;
    s32 height;
    u8 pad18[0xC];
    f32 zNear;
} HalView;

typedef struct DrawNode {
    struct DrawNode *next;
    struct DrawNode *prev;
    u8 pad8[0x14];
    Matrix3x4 local;
} DrawNode;

typedef struct {
    u8 pad0[0xC];
    DrawNode node;
} LogoModelInst;

typedef struct {
    u8 pad0[0x10];
    void *lights;
} LogoWndFn;

typedef struct {
    LogoWndFn *fn;
} LogoWnd;

typedef struct {
    HalView *view;
    void *unk4;
    void *unk8;
    DrawNode **drawListCockpit;
    DrawNode **drawListScreen;
} DrawMsgArgs;

typedef struct {
    u8 pad0[0xC];
    s32 playerCtrlFlags[1];
    s32 flags;
    u8 pad14[0xC];
    u8 volume[3];
} GameInfo;

typedef struct {
    u8 pad0[0x28];
    Matrix3x4 view;
} Camera;

typedef struct {
    u32 unk0;
    Camera *cam0;
} Viewport;

typedef struct {
    u8 pad0[0x70];
    Vec3f dir;
} LogoLights;

typedef struct {
    u8 pad0[0x38];
    u16 wipeTex[1];
    u8 pad3A[0x1FA];
    s32 player;
    u8 pad238[0x18];
    LogoModelInst *logo;
    LogoWnd *logoWnd;
    u8 menuState;
    u8 pad259[3];
    f32 menuFade;
    f32 logoSpin;
    HudSprite menuSpr[16];
    u16 menuTex[304];
    u8 pad7C4;
    u8 speakingGoal;
    s16 menuPos[300][2];
    u8 padC76[2];
    DrawNode menuNode;
    u8 padCC4[0x83];
    u8 menuRgba3;
    u8 padD48[0x20];
    s16 cursor;
    u8 menuId;
    u8 padD6B[5];
    f32 blink;
    f32 time;
} Hud;

typedef struct {
    u8 pad0[5];
    u8 goalsDone;
    u8 goalsHidden;
} GoalState;

extern u8 D_80129408;
extern GameInfo D_80121710;
extern HudMenuItem ovl0_D_800fb9c4[];
extern HudMenuItem ovl0_D_800fba14[];
extern HudMenuItem ovl0_D_800fba58[];
extern HudMenuItem ovl0_D_800fbadc[];
extern u8 ovl0_D_800fb91c[];
extern const s32 D_80121740;
extern GoalState D_801216e0;
extern u16 D_80129be4;
extern s32 ovl0_D_800fe60c;
extern Viewport D_801298e8;
extern LogoLights ovl0_D_800fbb14;

extern void func_80077e78(u16, HudSprite *, s32, const void *, s32, s32);
extern s32 sprintf(void *, const char *, ...);
extern const char *func_8004d09c(s32);
extern f32 __sinf(f32);
extern f32 __cosf(f32);
extern u16 func_8005fe50(void);
extern void func_80051578(ObjFrame *, Matrix3x4 *);
extern void func_800513b0(Matrix3x4 *, ObjFrame *, f32);
extern void func_80013944(void *, void *, s32);
extern void func_80017e4c(Matrix3x4 *, f32, f32, f32);
extern void func_800188d0(Vec3f *);
extern void func_800180f0(Matrix3x4 *, f32, f32, f32);
extern void func_80017edc(Matrix3x4 *, f32);
extern void func_80017f78(Matrix3x4 *, f32);
extern void func_8004ada0(LogoWndFn *, Matrix3x4 *, Vec3f *);

static __inline__ HudMenuItem *Hud_MenuItems(s32 id) {
    if (id != 0) {
        if (id != 1) {
            if (id == 2) {
                return ovl0_D_800fba58;
            }
            return ovl0_D_800fbadc;
        }
        return ovl0_D_800fba14;
    }
    return ovl0_D_800fb9c4;
}

void ovl0_func_800b4218(DrawMsgArgs *args, Hud *h) {
    u8 buf[80];
    ObjFrame f;
    Vec3f v;
    s32 tmp = 0;
    s32 maxCol = 0x1B;
    s32 sel;
    s32 maxW;
    s32 lineH = 0;
    s32 barW = 0;
    s32 valW = 0;
    s32 goalEnd = 0;
    HudMenuItem *it;
    HudSprite *s;
    s32 y;
    s32 n;
    s32 j;
    f32 scale;
    f32 angle;

    if (D_80129408 != 0) {
        return;
    }

    if (D_80121710.volume[2] == 0) {
        ovl0_D_800fba58[17].flags = (ovl0_D_800fba58[17].flags & 0x1FFE) | 0x4000;
    } else {
        ovl0_D_800fba58[17].flags = (ovl0_D_800fba58[17].flags & 0x1FFF) | 0x4001;
    }

    it = Hud_MenuItems(h->menuId);

    y = 0;
    maxW = 0;
    sel = 0;
    for (n = 0; it->flags != 0xFFFF; n++, it++) {
        s = &h->menuSpr[n];
        s->prev = (n == 0) ? NULL : &h->menuSpr[n - 1];
        s->next = &h->menuSpr[n + 1];
        s->rows = 1;
        s->cols = 1;
        s->tiles = (n == 0) ? h->menuTex : s->prev->tiles + s->prev->cols;
        s->positions = (n == 0) ? h->menuPos : s->prev->positions + s->prev->cols;
        s->flags = 0x32;
        s->fog = args->view->zNear;
        s->rgba[0] = 0xE1;
        s->scaleY = 1.0f;
        s->scaleX = 1.0f;
        s->rgba[1] = 0xAF;
        s->rgba[2] = 0;
        s->rgba[3] = 0xFF;

        if (lineH == 0) {
            func_80077e78(D_80129be4, s, 0x50, "A\nA", 0, 0);
            lineH = s->positions[s->cols - 1][1];
        }
        if (valW == 0) {
            sprintf(buf, "%sA", func_8004d09c(0x2C));
            func_80077e78(D_80129be4, s, 0x50, buf, 0, 0);
            valW = s->positions[s->cols - 1][0];
            sprintf(buf, "%sA", func_8004d09c(0x2D));
            func_80077e78(D_80129be4, s, 0x50, buf, 0, 0);
            if (valW < s->positions[s->cols - 1][0]) {
                valW = s->positions[s->cols - 1][0];
            }
        }
        if (barW == 0) {
            barW = 100;
        }
        if (it->flags & 0x4000) {
            s->rgba[0] = 0xA0;
            s->rgba[1] = 0x7D;
            s->rgba[2] = 0;
        }
        if (it->flags & 0x8000) {
            s->rgba[0] = 0xFF;
            s->rgba[1] = 0xFF;
            s->rgba[2] = 0xFF;
        }
        if (it->flags & 1) {
            if (h->cursor == sel) {
                s->rgba[0] = (u8)((f32)s->rgba[0] + __sinf(h->blink * 3.1415927f * 2.0f) * 40.0f);
                s->rgba[1] = (u8)((f32)s->rgba[1] + __sinf(h->blink * 3.1415927f * 2.0f) * 40.0f);
            }
            sel++;
        }

        if (it->flags & 0x10) {
            u8 slot = ovl0_D_800fb91c[it->text + D_80121740 * 4];
            if (slot == 0 || ((D_801216e0.goalsHidden >> it->text) & 1)) {
                n--;
                continue;
            }
            if (h->speakingGoal == it->text) {
                s->rgba[0] = (u8)(__cosf(h->blink * 3.1415927f * 2.0f) * 30.0f + 160.0f);
                s->rgba[1] = (u8)(__cosf(h->blink * 3.1415927f * 2.0f) * 30.0f + 125.0f);
            }
            sprintf(buf, "# %s", func_8004d09c(ovl0_D_800fb91c[it->text + D_80121740 * 4]));
            {
                s32 col;
                for (j = 2, col = 0; buf[j] != 0; j++, col++) {
                    if (col > maxCol) {
                        for (col = j; col > 0; col--) {
                            if (buf[col] == ' ') {
                                for (tmp = col; buf[tmp] != 0; tmp++) {
                                }
                                for (; tmp > col; tmp--) {
                                    buf[tmp + 3] = buf[tmp];
                                }
                                buf[col++] = '\n';
                                buf[col++] = ' ';
                                buf[col++] = ' ';
                                buf[col] = ' ';
                                j += 3;
                                col = j - col;
                                break;
                            }
                        }
                    }
                }
                buf[j++] = 'A';
                buf[j++] = '\n';
                buf[j++] = 'A';
                buf[j++] = 0;
                if ((D_801216e0.goalsDone >> it->text) & 1) {
                    buf[0] = '$';
                    s->rgba[0] = 0x46;
                    s->rgba[1] = 0xE1;
                    s->rgba[2] = 0x46;
                }
                func_80077e78(D_80129be4, s, 0x50, buf, 0, 0);
                s->y = (f32)y;
                s->cols -= 2;
                for (j = 0; j <= s->cols; j++) {
                    if (maxW < s->positions[j][0]) {
                        maxW = s->positions[j][0];
                    }
                }
                goalEnd = y + s->positions[s->cols + 1][1];
                y += lineH / 3;
            }
        } else if (it->flags & 0x1000) {
            y += (it->text * lineH) / 2;
            n--;
            continue;
        } else if (it->flags & 0xE) {
            if (it->flags & 4) {
                tmp = D_80121710.playerCtrlFlags[h->player] & (1 << it->arg);
            } else if (it->flags & 8) {
                tmp = D_80121710.flags & (1 << it->arg);
            } else if (it->flags & 2) {
                tmp = ovl0_D_800fe60c & (1 << it->arg);
            } else {
                tmp = 1;
            }
            if (it->flags & 0x100) {
                tmp = (tmp == 0);
            }
            if ((it->flags & 8) && it->arg == 4 && D_80121710.volume[2] == 0) {
                tmp = 0;
            }
            sprintf(buf, "%s  A", func_8004d09c(it->text));
            func_80077e78(D_80129be4, s, 0x50, buf, 0, 0);
            if (maxW < s->positions[s->cols - 1][0] + valW) {
                maxW = s->positions[s->cols - 1][0] + valW;
            }
            sprintf(buf, "%s\n%sAAA", func_8004d09c(it->text), func_8004d09c(tmp != 0 ? 0x2C : 0x2D));
            func_80077e78(D_80129be4, s, 0x50, buf, 0, 0);
            s->y = (f32)y;
            s->cols -= 2;
        } else if (it->flags & 0x400) {
            sprintf(buf, "%sAA\nA%sAA", func_8004d09c(0x36), func_8004d09c(0x37));
            func_80077e78(D_80129be4, s, 0x50, buf, 0, 0);
            s->y = (f32)y;
            s->cols -= 2;
            y -= s->positions[s->cols + 1][1];
        } else if (it->flags & 0x800) {
            sprintf(buf, "O\nAA");
            func_80077e78(D_80129be4, s, 0x50, buf, 0, 0);
            s->y = (f32)y;
            s->tiles[0] = h->wipeTex[0];
            if (it->arg == 0) {
                if (it->text == 0) {
                    tmp = D_80121710.volume[0];
                } else if (it->text == 1) {
                    tmp = D_80121710.volume[1];
                } else {
                    tmp = D_80121710.volume[2];
                }
                s->rgba[3] = 0xFF;
                s->scaleX = ((f32)barW / 16.0f) / 127.0f * (f32)tmp;
                if (s->scaleX < 0.01f) {
                    s->scaleX = 1.0f;
                    s->rgba[3] = 0;
                }
                s->x = (f32)(-barW / 2);
                s->scaleY = 0.8f;
                s->flags |= 1;
                s->y += 1.0f;
                y -= s->positions[s->cols - 1][1];
            } else {
                s->scaleX = ((f32)barW + 2.0f) / 16.0f;
                s->scaleY = 1.0f;
                s->rgba[2] = 0;
                s->rgba[1] = 0;
                s->rgba[0] = 0;
                s->rgba[3] = 0x7F;
                s->flags |= 1;
                s->x = (f32)(-(barW + 2) / 2);
            }
            s->cols -= 2;
        } else {
            sprintf(buf, "%sA\nA", func_8004d09c(it->text));
            func_80077e78(D_80129be4, s, 0x50, buf, 0, 0);
            s->cols -= 2;
            if (it->text == 49) {
                s->x = (f32)(-(func_8005fe50() * 50) / 320);
            } else if (it->text == 50) {
                s->x = (f32)((func_8005fe50() * 50) / 320 - s->positions[s->cols][0]);
            } else {
                s->x = (f32)(-s->positions[s->cols][0] / 2);
            }
            s->y = (f32)y;
        }
        y += s->positions[s->cols + 1][1];
    }

    if (h->menuId == 0 && goalEnd == 0) {
        goalEnd = (s32)h->menuSpr[1].y;
    }
    if (goalEnd > 0) {
        y -= goalEnd;
        tmp = (args->view->height / 2 - goalEnd) / 2 + args->view->height / 10;
        if (tmp < 0x10) {
            tmp = 0x10;
        }
        tmp -= args->view->height / 2;
    }

    it = Hud_MenuItems(h->menuId);

    for (n = 0; it->flags != 0xFFFF; n++, it++) {
        s = &h->menuSpr[n];
        if (it->flags & 0x1000) {
            n--;
            continue;
        }
        if (it->flags & 0x10) {
            if (ovl0_D_800fb91c[it->text + D_80121740 * 4] == 0 || ((D_801216e0.goalsHidden >> it->text) & 1)) {
                n--;
                continue;
            }
            s->x = (f32)(-maxW / 2);
        } else if (it->flags & 0xE) {
            s->cols -= 1;
            for (j = 0; j < s->cols && s->positions[0][1] >= s->positions[j][1]; j++) {
            }
            for (; j < s->cols; j++) {
                s->positions[j][0] = maxW - (s->positions[s->cols][0] - s->positions[j][0]);
                s->positions[j][1] = s->positions[0][1];
            }
            s->x = (f32)(-maxW / 2);
        } else if (it->flags & 0x400) {
            for (j = 0; j < s->cols && s->positions[0][1] >= s->positions[j][1]; j++) {
            }
            s->tiles[j - 2] = s->tiles[j - 1] = s->tiles[j] = 0xFFFF;
            s->x = (f32)(-barW / 2 - s->positions[j - 1][0]);
            tmp = s->positions[j - 1][0] + barW;
            for (; j < s->cols; j++) {
                s->positions[j][0] += tmp;
                s->positions[j][1] = s->positions[0][1];
            }
        }
        if (goalEnd > 0 && s->y < (f32)goalEnd) {
            s->y = (f32)tmp + s->y;
        } else if (goalEnd > 0) {
            s->y = (f32)((args->view->height / 2 - y) / 2 - goalEnd) + s->y;
        } else {
            s->y = s->y + (f32)(-y / 2);
        }
    }

    if (n > 0 && h->menuState == 3) {
        h->menuSpr[n - 1].next = args->view->bitmaps;
        if (h->menuSpr[n - 1].next != NULL) {
            h->menuSpr[n - 1].next->prev = &h->menuSpr[n - 1];
        }
        h->menuSpr[0].prev = NULL;
        args->view->bitmaps = &h->menuSpr[0];
    }

    func_80051578(&f, &D_801298e8.cam0->view);
    f.pos.x += f.fwd.x;
    f.pos.y += f.fwd.y;
    f.pos.z += f.fwd.z;
    func_800513b0(&h->menuNode.local, &f, 1.0f);
    func_80013944(&h->menuNode.local, &D_801298e8.cam0->view, 0x30);
    func_80017e4c(&h->menuNode.local, h->menuNode.local.m[2], h->menuNode.local.m[5], h->menuNode.local.m[8]);
    scale = h->menuFade / 0.5f;
    if (scale > 1.0f) {
        scale = 1.0f;
    }
    h->menuRgba3 = (u8)(scale * 128.0f);

    h->menuNode.next = *args->drawListCockpit;
    if (h->menuNode.next != NULL) {
        h->menuNode.next->prev = &h->menuNode;
    }
    h->menuNode.prev = NULL;
    *args->drawListCockpit = &h->menuNode;

    scale = (1.0f - (__cosf(h->menuFade * 3.1415927f) + 1.0f) * 0.5f) * 0.18f;
    angle = (1.0f - (__cosf(h->menuFade * 3.1415927f) + 1.0f) * 0.5f) * 360.0f;
    if (scale > 0.01f) {
        DrawNode *node;

        ovl0_D_800fbb14.dir.x = __sinf(h->logoSpin);
        ovl0_D_800fbb14.dir.y = __cosf(h->logoSpin);
        ovl0_D_800fbb14.dir.z = 0.0f;
        func_800188d0(&ovl0_D_800fbb14.dir);
        n = 0;
        if (angle > 90.0f && angle < 270.0f) {
            n = 1;
        }
        v.x = (__sinf(h->time * 30.0f / 39.0f) * 2.5f + __sinf(h->time * 30.0f / 67.0f) * 1.2f) * 0.8f;
        v.y = angle + (__sinf(h->time * 30.0f / 47.0f) * 2.5f + __sinf(h->time * 30.0f / 53.0f) * 1.1f) * 0.8f;
        v.z = 0.0f;
        node = &h->logo->node;
        func_800180f0(&node->local, scale, scale, scale);
        func_80017edc(&node->local, v.x);
        func_80017f78(&node->local, v.y + (n ? 0.0f : 180.0f));
        func_80017e4c(&node->local, 0.0f, 0.0f, 1.0f);
        if ((h->logo->node.next = *args->drawListScreen) != NULL) {
            h->logo->node.next->prev = &h->logo->node;
        }
        *args->drawListScreen = &h->logo->node;
        h->logo->node.prev = NULL;
        if (h->logoWnd != NULL) {
            h->logoWnd->fn->lights = &ovl0_D_800fbb14;
            v.x = __cosf(h->time * 30.0f * 1.1f * 3.1415927f / 180.0f) * 0.1f;
            v.y = __sinf(h->time * 30.0f * 1.3f * 3.1415927f / 180.0f) * 0.1f;
            v.z = __sinf(h->time * 30.0f * 3.1415927f / 180.0f) * 0.1f - 0.0f;
            func_8004ada0(h->logoWnd->fn, &h->logo->node.local, &v);
        }
        args->view->lights = NULL;
    }
}
