/* @rodata_f32 0x40f00000=ovl1_D_800998b8,ovl1_D_800998c0,ovl1_D_80099950 0x43160000=ovl1_D_800998bc 0xc3160000=ovl1_D_800998c4 0xc1a00000=ovl1_D_800998d8 0x41a00000=ovl1_D_800998f0,ovl1_D_80099954 0x41469ee6=ovl1_D_800998f4 0x41200000=ovl1_D_800998f8 0x3f000000=ovl1_D_80099908,ovl1_D_8009990c 0x43b40000=ovl1_D_80099910,ovl1_D_80099914,ovl1_D_80099968 0x3d4ccccd=ovl1_D_80099918 0x3eae147b=ovl1_D_8009991c 0x41f00000=ovl1_D_80099920 0x404ccccd=ovl1_D_80099924 0x3f800000=ovl1_D_80099928,ovl1_D_80099984,ovl1_D_80099988 0x428b6148=ovl1_D_8009992c 0x3f513405=ovl1_D_80099930 0x401a826b=ovl1_D_80099934 0x3ed41358=ovl1_D_80099938 0x3eb33333=ovl1_D_8009993c 0x3f8ccccd=ovl1_D_80099940 0x3e99999a=ovl1_D_80099944 0x40e66666=ovl1_D_80099948 0x3e800000=ovl1_D_8009994c 0x437f0000=ovl1_D_80099958 0x4f000000=ovl1_D_8009995c,ovl1_D_80099974 0x43870000=ovl1_D_80099960 0x3d24fa50=ovl1_D_80099964 0x41e80000=ovl1_D_8009996c 0x3f400000=ovl1_D_80099970 0x40c66666=ovl1_D_80099978 0x3e4ccccd=ovl1_D_8009997c 0x3dcccccd=ovl1_D_80099980 */
/* @rodata_f64 0x4014000000000000=ovl1_D_800998c8,ovl1_D_800998e0 0x4039000000000000=ovl1_D_800998d0,ovl1_D_800998e8,ovl1_D_80099900 */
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
    f32 m[12];
} HalMatrix;

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    u8 pad0[0xC];
    f32 x;
    f32 y;
    f32 z;
    u8 pad18[0xC];
    f32 r;
    f32 g;
    f32 b;
    f32 range;
} HalLight;

typedef struct {
    Node *root;
    HalLight *lights;
} HalView;

typedef struct {
    u8 pad0[0x27];
    u8 a0;
    u8 pad28[3];
    u8 a1;
    u8 pad2C[3];
    u8 a2;
    u8 pad30[3];
    u8 a3;
    u8 pad34[4];
} WheelQuad;

typedef struct {
    Node node0;
    u8 pad08[0x14];
    HalMatrix mtx0;
    Node node1;
    u8 pad54[0x14];
    HalMatrix mtx1;
    u8 pad98[0xC];
    u32 flagsA4;
    u8 padA8[0x58];
    u32 flags100;
    u8 pad104[0x6C];
    WheelQuad quads[2][29];
    u8 padE20[0x6CC];
    f32 vel;
    f32 angle;
    f32 pulseT;
    f32 posY;
    f32 tiltX;
    u8 sel;
} WheelObj;

extern void c_memcpy(void *, void *, s32);
extern f32 func_80017dc0(f32, f32);
extern s32 func_80017e4c(HalMatrix *, f32, f32, f32);
extern s32 func_80017edc(HalMatrix *, f32);
extern s32 func_80017f78(HalMatrix *, f32);
extern s32 func_800180f0(HalMatrix *, f32, f32, f32);
extern f32 func_8002b2e0(f32);
extern u32 func_8006ea70(u8);
extern s32 func_8008db88(s32, s32, s32);
extern s32 ovl1_func_800b033c(HalView *, f32);
extern s32 ovl1_func_800b47d4(WheelObj *, u8, f32);
extern double fabs(double);
extern HalLight ovl1_D_800bdfe8;
extern f32 ovl1_D_800c0864;

u8 ovl1_func_800b49e0(HalView *view, WheelObj *w, u8 pad, f32 alpha, f32 dt, u8 active, s16 menuId, u8 pulse) {
    u8 idx;
    f32 sc;

    if ((active != 0) && (func_8006ea70(pad) & 0x400100)) {
        w->vel += 7.5f;
        if (w->vel > 150.0f) {
            w->vel = 150.0f;
        }
    } else if ((active != 0) && (func_8006ea70(pad) & 0x800200)) {
        w->vel -= 7.5f;
        if (w->vel < -150.0f) {
            w->vel = -150.0f;
        }
    } else if (w->vel != 0.0f) {
        f32 snap;
        if (w->vel < 0.0f) {
            w->vel = (f32)(w->vel + ((fabs(w->vel) * 5.0) / 25.0));
            if (w->vel > -20.0f) {
                w->vel = -20.0f;
            }
        } else if (w->vel > 0.0f) {
            w->vel = (f32)(w->vel - ((fabs(w->vel) * 5.0) / 25.0));
            if (w->vel < 20.0f) {
                w->vel = 20.0f;
            }
        }
        snap = (w->angle - func_80017dc0(w->angle, 12.413794f)) + 10.0f;
        if (fabs(w->vel) < 25.0) {
            if ((w->angle < snap) ? ((snap - w->angle) < 0.5f) : ((w->angle - snap) < 0.5f)) {
                w->angle = snap;
                w->vel = 0.0f;
            }
        }
    }
    w->angle += dt * w->vel;
    if (w->angle < 0.0f) {
        w->angle += 360.0f;
    }
    if (w->angle >= 360.0f) {
        w->angle -= 360.0f;
    }
    if (alpha > 0.05f) {
        f32 t = (ovl1_D_800c0864 / 30.0f) * 3.2f;
        func_800180f0(&w->mtx0, 0.34f, 0.34f, 0.34f);
        func_80017f78(&w->mtx0, w->angle + ((1.0f - alpha) * 69.69f));
        func_80017edc(&w->mtx0, w->tiltX);
        func_80017e4c(&w->mtx0, 0.0f, w->posY, 2.41421f - ((1.0f - alpha) * 0.8172f));
        c_memcpy(&w->mtx1, &w->mtx0, 0x30);
        w->flagsA4 &= ~0x60;
        w->flags100 &= ~0x60;
        view->lights = &ovl1_D_800bdfe8;
        ovl1_D_800bdfe8.x = 0.0f;
        ovl1_D_800bdfe8.y = w->posY;
        ovl1_D_800bdfe8.z = 0.41421008f;
        ovl1_D_800bdfe8.r = (func_8002b2e0(t) * 0.35f) + 1.1f;
        ovl1_D_800bdfe8.g = (func_8002b2e0(t) * 0.3f) + 1.1f;
        ovl1_D_800bdfe8.b = (func_8002b2e0(t) * 0.25f) + 1.1f;
        ovl1_D_800bdfe8.range = (func_8002b2e0((ovl1_D_800c0864 / 30.0f) * 7.2f) * 7.5f) + 20.0f;
        w->flagsA4 |= 0x20;
        if (alpha < 1.0f) {
            s32 i;
            for (i = 0; i < 29; i++) {
                WheelQuad *q = &w->quads[0][i];
                u8 a = (u8)(u32)(alpha * 255.0f);
                q->a3 = a;
                q->a2 = a;
                q->a1 = a;
                q->a0 = a;
                q = &w->quads[1][i];
                a = (u8)(u32)(alpha * 255.0f);
                q->a3 = a;
                q->a2 = a;
                q->a1 = a;
                q->a0 = a;
            }
            w->flagsA4 |= 0x20;
            w->flags100 |= 0x20;
        }
        do {
            Node *n = &w->node1;
            if ((w->node1.next = view->root) != NULL) {
                w->node1.next->prev = n;
            }
            w->node1.prev = NULL;
            view->root = n;
        } while (0);
        if (((u16)menuId == 0xD) || ((u16)menuId == 0xE)) {
            ovl1_func_800b033c(view, alpha);
        }
        w->node0.next = view->root;
        if (w->node0.next != NULL) {
            w->node0.next->prev = &w->node0;
        }
        w->node0.prev = NULL;
        view->root = &w->node0;
    } else {
        w->sel = 0xFF;
        w->pulseT = 0.0f;
    }
    idx = (u8)(u32)(((func_80017dc0(w->angle + 270.0f + 0.04027778f, 360.0f) / 360.0f) * 29.0f) + 0.75f);
    if (idx >= 29) {
        idx -= 29;
    }
    if (idx != w->sel) {
        if (w->sel != 0xFF) {
            ovl1_func_800b47d4(w, w->sel, 1.0f);
            func_8008db88(0x79, 0x6E, 0x40);
        }
        w->sel = idx;
        w->pulseT = 0.0f;
    }
    if (pulse) {
        sc = (((func_8002b2e0(w->pulseT * 6.2f) * 0.2f) + 0.1f) * alpha) + 1.0f;
    } else {
        sc = 1.0f;
    }
    ovl1_func_800b47d4(w, idx, sc);
    w->pulseT += dt;
    return idx;
}
