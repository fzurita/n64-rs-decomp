/* @rodata_base_mod8 4 */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define NULL ((void *)0)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;

typedef struct HudSprite {
    struct HudSprite *next; /* 0x00 */
    struct HudSprite *prev; /* 0x04 */
    u8 pad_8[0x10];         /* 0x08..0x17 */
    f32 x;                  /* 0x18 */
    f32 y;                  /* 0x1C */
    u8 pad_20[0x4];         /* 0x20 */
    f32 scaleX;             /* 0x24 */
    f32 scaleY;             /* 0x28 */
    u8 rgba[4];             /* 0x2C..0x2F */
} HudSprite;

typedef struct {
    u8 type;                /* 0x00 */
    u8 state;               /* 0x01 */
    u8 pad_2[0x3];          /* 0x02..0x04 */
    u8 cheat100;            /* 0x05 */
    u8 pad_6[0x2];          /* 0x06..0x07 */
    u8 gauge;               /* 0x08 */
    u8 pad_9[0x1B];         /* 0x09..0x23 */
    f32 power;              /* 0x24 */
    HudSprite hudSprites[10]; /* 0x28..0x207 */
    u16 lockTarget;         /* 0x208 */
    u8 pad_20a[0x6];        /* 0x20A..0x20F */
    u8 locked;              /* 0x210 */
    u8 pad_211;             /* 0x211 */
    u16 lockRef;            /* 0x212 */
    u8 pad_214[0x8];        /* 0x214..0x21B */
    Vec3 targetPos;         /* 0x21C */
    u8 launchPoint;         /* 0x228 */
    u8 pad_229[0x4F];       /* 0x229..0x277 */
} SecondarySlot;

typedef struct {
    u8 pad_0[0x8];
    HudSprite *bitmaps;     /* 0x08 */
    u8 pad_c[0x4];
    s32 width;              /* 0x10 */
    s32 height;             /* 0x14 */
    u8 pad_18[0x8];
    f32 fovDeg;             /* 0x20 */
    f32 zNear;              /* 0x24 */
    f32 zFar;               /* 0x28 */
    u8 matrix[0x30];        /* 0x2C */
} HalView;

typedef struct {
    HalView *view;
} DrawMsgArgs;

typedef struct {
    u8 pad_0[0x24];
    Vec3 eye;               /* 0x24..0x2F (cam + 0x4C) */
} CamView;

typedef struct {
    u8 pad_0[0x4];
    u16 mode;               /* 0x04 */
    u8 pad_6[0x22];
    CamView view;           /* 0x28 */
} Camera;

typedef struct {
    u8 active;              /* 0x00 */
    u8 pad_1[3];
    Camera *cam;            /* 0x04 */
    u8 pad_8[0x13C];
} Viewport;

typedef struct {
    u8 ax;
    u8 ay;
} MarkerAnchor;

typedef struct {
    f32 ox;
    f32 oy;
} MarkerOfs;

extern u32 ovl0_D_800fe60c;
extern SecondarySlot ovl0_D_800fe620[];
extern Viewport D_801298e8[];
extern MarkerAnchor ovl0_D_800fcfe0[];
extern MarkerOfs ovl0_D_800fcfec[];

extern void func_80013e38(void *, Vec3 *, Vec3 *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern void func_80036498(u16);
extern u16 func_800375e8(u16);
extern s32 func_80061370(s32);
extern u8 ovl0_func_8009f69c(void);
extern f64 fabs(f64);

static inline void Hud_SetColor(u8 *rgba, u8 gauge, u8 on, u8 armed, u8 bomb, f32 power) {
    if (on) {
        if (bomb) {
            rgba[0] = 0;
            rgba[1] = 0xFF;
            rgba[2] = 0;
            rgba[3] = (u8)(u32)((1.0f - (f32)gauge / 200.0f) * 100.0f);
        } else if (armed) {
            rgba[0] = 0;
            rgba[1] = 0xFF;
            rgba[2] = 0;
            rgba[3] = (u8)(u32)((1.0f - (f32)gauge / 190.0f) * 100.0f);
        } else {
            rgba[0] = 0;
            rgba[1] = 0xFF;
            rgba[2] = 0;
            rgba[3] = 100;
        }
    }
    rgba[3] = (u8)(u32)((f32)rgba[3] * power);
}



#define HUD_PUSH_OBJ(drawArgs, sprObj) \
    { \
        (sprObj).next = (drawArgs)->view->bitmaps; \
        if ((sprObj).next != NULL) { \
            (drawArgs)->view->bitmaps->prev = &(sprObj); \
        } \
        (sprObj).prev = NULL; \
        (drawArgs)->view->bitmaps = &(sprObj); \
    }

void ovl0_func_800eeedc(u8 slot, DrawMsgArgs *drawArgs, ObjFrame *frame) {
    Vec3 pt[2];
    Vec3 padVec;
    Vec3 tmp;
    SecondarySlot *s;
    f32 sx;
    f32 sy;
    CamView *camView;
    u32 i;

    (void)padVec;
    if (ovl0_D_800fe60c & 0x100) {
        return;
    }
    s = &ovl0_D_800fe620[slot];
    if (s->cheat100 && func_80061370(0) == 4 && !ovl0_func_8009f69c()) {
        return;
    }

    sx = (f32)drawArgs->view->width / 320.0f;
    sy = (f32)drawArgs->view->height / 240.0f;

    if (s->cheat100 || ((s->type == 3 || s->type == 8) && s->state != 0)) {
        if (func_80061370(0) == 4) {
            tmp.x = frame->up.x * 0.35f;
            tmp.y = frame->up.y * 0.35f;
            tmp.z = frame->up.z * 0.35f;
        } else if (func_80061370(0) == 7) {
            tmp.x = frame->up.x * 0.7f;
            tmp.y = frame->up.y * 0.7f;
            tmp.z = frame->up.z * 0.7f;
        } else {
            f32 z = 0.0f;
            tmp.z = z;
            tmp.y = z;
            tmp.x = z;
        }

        if (D_801298e8[0].cam->mode != 3) {
            pt[0].x = frame->pos.x + tmp.x * 0.3f + frame->fwd.x * 2.0f;
            pt[0].y = frame->pos.y + tmp.y * 0.3f + frame->fwd.y * 2.0f;
            pt[0].z = frame->pos.z + tmp.z * 0.3f + frame->fwd.z * 2.0f;
            pt[1].x = frame->pos.x + tmp.x + frame->fwd.x * 6.0f;
            pt[1].y = frame->pos.y + tmp.y + frame->fwd.y * 6.0f;
            pt[1].z = frame->pos.z + tmp.z + frame->fwd.z * 6.0f;
        } else {
            for (i = 0; i < 1; i++) {
                if (D_801298e8[i].active) {
                    camView = &D_801298e8[i].cam->view;
                    break;
                }
            }
            if (func_80061370(0) != 4) {
                pt[1].x = camView->eye.x + frame->fwd.x * 2.0f;
                pt[0].x = pt[1].x;
                pt[1].y = camView->eye.y + frame->fwd.y * 2.0f;
                pt[0].y = pt[1].y;
                pt[1].z = camView->eye.z + frame->fwd.z * 2.0f;
                pt[0].z = pt[1].z;
            } else {
                pt[1].x = camView->eye.x + frame->fwd.x * 2.0f;
                pt[0].x = pt[1].x;
                pt[1].y = camView->eye.y + frame->fwd.y * 2.0f + 0.2f;
                pt[0].y = pt[1].y;
                pt[1].z = camView->eye.z + frame->fwd.z * 2.0f;
                pt[0].z = pt[1].z;
            }
        }

        {
            f32 cot = drawArgs->view->fovDeg * 0.008726646f;
            cot = __cosf(cot) / __sinf(cot);
            for (i = 0; i < 2; i++) {
                func_80013e38(drawArgs->view->matrix, &pt[i], &tmp);
                pt[i].x = tmp.x * cot / tmp.z * 0.75f;
                pt[i].y = tmp.y * cot / tmp.z;
                pt[i].z = tmp.z;
            }
        }

        s->hudSprites[0].x = (f32)(drawArgs->view->width / 2) * pt[0].x - sx * 16.0f;
        s->hudSprites[0].y = (f32)(drawArgs->view->height / 2) * pt[0].y - sy * 16.0f;
        s->hudSprites[0].scaleX = (f32)drawArgs->view->width * 0.003125f;
        s->hudSprites[0].scaleY = (f32)drawArgs->view->height * 0.004166667f;
        Hud_SetColor(s->hudSprites[0].rgba, s->gauge, s->cheat100, s->state != 0, s->type == 4 && s->state != 0, s->power);
        HUD_PUSH_OBJ(drawArgs, s->hudSprites[0]);

        s->hudSprites[1].x = (f32)(drawArgs->view->width / 2) * pt[1].x - sx * 8.0f;
        s->hudSprites[1].y = (f32)(drawArgs->view->height / 2) * pt[1].y - sy * 8.0f;
        s->hudSprites[1].scaleX = (f32)drawArgs->view->width * 0.003125f;
        s->hudSprites[1].scaleY = (f32)drawArgs->view->height * 0.004166667f;
        Hud_SetColor(s->hudSprites[1].rgba, s->gauge, s->cheat100, s->state != 0, s->type == 4 && s->state != 0, s->power);
        HUD_PUSH_OBJ(drawArgs, s->hudSprites[1]);
    }

    switch (s->type) {
    case 3:
    case 8:
        if (s->state != 0) {
                if (D_801298e8[0].cam->mode != 3) {
                pt[0].x = frame->pos.x + frame->fwd.x * 2.0f;
                pt[0].y = frame->pos.y + frame->fwd.y * 2.0f;
                pt[0].z = frame->pos.z + frame->fwd.z * 2.0f;
                pt[1].x = frame->pos.x + frame->fwd.x * 6.0f;
                pt[1].y = frame->pos.y + frame->fwd.y * 6.0f;
                pt[1].z = frame->pos.z + frame->fwd.z * 6.0f;
            } else {
                for (i = 0; i < 1; i++) {
                    if (D_801298e8[i].active) {
                        camView = &D_801298e8[i].cam->view;
                        break;
                    }
                }
                if (func_80061370(0) != 4) {
                    pt[1].x = camView->eye.x + frame->fwd.x * 2.0f;
                    pt[0].x = pt[1].x;
                    pt[1].y = camView->eye.y + frame->fwd.y * 2.0f;
                    pt[0].y = pt[1].y;
                    pt[1].z = camView->eye.z + frame->fwd.z * 2.0f;
                    pt[0].z = pt[1].z;
                } else {
                    pt[1].x = camView->eye.x + frame->fwd.x * 2.0f;
                    pt[0].x = pt[1].x;
                    pt[1].y = camView->eye.y + frame->fwd.y * 2.0f + 0.2f;
                    pt[0].y = pt[1].y;
                    pt[1].z = camView->eye.z + frame->fwd.z * 2.0f;
                    pt[0].z = pt[1].z;
                }
            }

            {
                f32 cot = drawArgs->view->fovDeg * 0.008726646f;
            cot = __cosf(cot) / __sinf(cot);
                for (i = 0; i < 2; i++) {
                    func_80013e38(drawArgs->view->matrix, &pt[i], &tmp);
                    pt[i].x = tmp.x * cot / tmp.z * 0.75f;
                    pt[i].y = tmp.y * cot / tmp.z;
                    pt[i].z = tmp.z;
                }
            }

            s->hudSprites[8].x = (f32)(drawArgs->view->width / 2) * pt[0].x - sx * 16.0f;
            s->hudSprites[8].y = (f32)(drawArgs->view->height / 2) * pt[0].y - sy * 16.0f;
            s->hudSprites[8].scaleX = (f32)drawArgs->view->width * 0.003125f;
            s->hudSprites[8].scaleY = (f32)drawArgs->view->height * 0.004166667f;
            s->hudSprites[8].rgba[3] = (u8)(u32)((f32)s->gauge * s->power);
            HUD_PUSH_OBJ(drawArgs, s->hudSprites[8]);

            s->hudSprites[9].x = (f32)(drawArgs->view->width / 2) * pt[1].x - sx * 8.0f;
            s->hudSprites[9].y = (f32)(drawArgs->view->height / 2) * pt[1].y - sy * 8.0f;
            s->hudSprites[9].scaleX = (f32)drawArgs->view->width * 0.003125f;
            s->hudSprites[9].scaleY = (f32)drawArgs->view->height * 0.004166667f;
            s->hudSprites[9].rgba[3] = s->hudSprites[8].rgba[3];
            HUD_PUSH_OBJ(drawArgs, s->hudSprites[9]);

            if (s->locked && func_800375e8(s->lockRef) != 0xFFFF) {
                f32 cot;
                pt[0] = s->targetPos;
                cot = drawArgs->view->fovDeg * 0.008726646f;
                cot = __cosf(cot) / __sinf(cot);
                func_80013e38(drawArgs->view->matrix, &pt[0], &tmp);
                if (tmp.z < 0.1f ||
                    (pt[0].x = tmp.x * cot / tmp.z * 0.75f,
                     pt[0].y = tmp.y * cot / tmp.z,
                     pt[0].z = tmp.z,
                     fabs((f64)pt[0].x) > (f64)1.1f) ||
                    fabs((f64)pt[0].y) > (f64)1.1f) {
                    func_80036498(s->lockRef);
                    s->locked = 0;
                    s->lockTarget = 0xFFFF;
                    return;
                }
                {
                    f32 k = cot * 3.0f / tmp.z;
                    f32 ky;
                    HalView *v;
                    k = (k < 1.0f) ? 1.0f : ((k > 5.0f) ? 5.0f : k);
                    v = drawArgs->view;
                    ky = (k * (f32)v->height) / 240.0f;
                    k = k * ((f32)v->width / 320.0f);
                    for (i = 0; i < 5; i++) {
                        s->hudSprites[3 + i].x = (f32)(drawArgs->view->width / 2) * pt[0].x + ovl0_D_800fcfec[i].ox * k - (f32)ovl0_D_800fcfe0[i].ax * sx;
                        s->hudSprites[3 + i].y = (f32)(drawArgs->view->height / 2) * pt[0].y + ovl0_D_800fcfec[i].oy * ky - (f32)ovl0_D_800fcfe0[i].ay * sy;
                        s->hudSprites[3 + i].scaleX = (f32)drawArgs->view->width * 0.003125f;
                        s->hudSprites[3 + i].scaleY = (f32)drawArgs->view->height * 0.004166667f;
                        HUD_PUSH_OBJ(drawArgs, s->hudSprites[3 + i]);
                    }
                }
            }
        }
        break;
    case 4:
        if (s->state != 0 && s->launchPoint != 0) {
            f32 cot;
            HalView *v;
            cot = drawArgs->view->fovDeg * 0.008726646f;
            cot = __cosf(cot) / __sinf(cot);
            func_80013e38(drawArgs->view->matrix, &s->targetPos, &pt[0]);
            v = drawArgs->view;
            if (pt[0].z > v->zNear && pt[0].z < v->zFar) {
                pt[0].x = pt[0].x * cot / pt[0].z * 0.75f;
                pt[0].y = pt[0].y * cot / pt[0].z;
                if (fabs((f64)pt[0].x) < (f64)1.1f && fabs((f64)pt[0].y) < (f64)1.1f) {
                    s->hudSprites[2].x = (f32)(drawArgs->view->width / 2) * pt[0].x - sx * 10.0f;
                    s->hudSprites[2].y = (f32)(drawArgs->view->height / 2) * pt[0].y - sy * 10.0f;
                    s->hudSprites[2].scaleX = (f32)drawArgs->view->width * 0.003125f;
                    s->hudSprites[2].scaleY = (f32)drawArgs->view->height * 0.004166667f;
                    s->hudSprites[2].rgba[3] = s->gauge;
                    HUD_PUSH_OBJ(drawArgs, s->hudSprites[2]);
                }
            }
        }
        break;
    }
}
