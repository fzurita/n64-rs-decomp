/* @rodata_f32 0x42820000=D_80031b00 0x3df00000=D_80031b04 0x42bb8000=D_80031b08 */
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

typedef struct { s32 w, h, cx, cy; } Rect_8004745c;
typedef struct { u8 pad[0x5D0]; } Target_8004745c;
typedef struct {
    s32 f0, f4, f8, fC;
    s32 w, h, cx, cy;
    f32 fov, nearP, farP;
    u8 mtx[0x110];
} View_8004745c;
typedef struct {
    u8 active;
    u8 pad[3];
    Target_8004745c *target;
    View_8004745c view;
} Cam_8004745c;
extern void func_80017e0c(void *);
extern void func_80047f7c(s32);
extern u16 func_8005fe50(void);
extern u16 func_8005fe60(void);
extern Rect_8004745c D_80091fb0[];
extern s32 D_80128e30;
extern Target_8004745c D_80128e38[];
extern Cam_8004745c *D_80129464;
extern Cam_8004745c D_801298e8[];
void func_8004745c(void) {
    s32 i;
    View_8004745c *v;
    D_80128e30 = 1;
    for (i = 0; i < 1; i++) {
        Cam_8004745c *c;
        func_80047f7c(i);
        c = &D_801298e8[i];
        c->active = 0;
        c->target = &D_80128e38[i];
        v = &c->view;
        v->f0 = 0;
        v->f4 = 0;
        v->fC = 0;
        v->f8 = 0;
        v->w = D_80091fb0[i].w;
        v->h = D_80091fb0[i].h;
        v->cx = D_80091fb0[i].cx;
        v->cy = D_80091fb0[i].cy;
        v->fov = 65.0f;
        v->nearP = 0.1171875f;
        v->farP = 93.75f;
        func_80017e0c(c->view.mtx);
    }
    D_80129464 = &D_801298e8[0];
    if (D_80128e30 == 1) {
        D_801298e8[0].active = 1;
        v = &D_801298e8[0].view;
        v->w = func_8005fe50();
        v->h = func_8005fe60();
        v->cy = (u32)v->h >> 1;
        v->cx = v->w / 2;
    } else {
        for (i = 0; i < 1; i++) {
            D_801298e8[i].active = 1;
        }
    }
}
