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
    u32 w;
    u32 h;
} HalDim;

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

extern Gfx *func_80008338(void);
extern Gfx *D_80107fc4;
extern HalDim D_8010c430;
extern Gfx *D_8010f850;

void func_800103c4(s32 arg0, s16 x0, s16 y0, s16 x1, s16 y1, u16 dsdx, u16 dtdy) {
    u32 s, t;
    if (y1 < 0 || x1 < 0) {
        return;
    }
    if (y0 >= (s16)(D_8010c430.h * 4) || x0 >= (s16)(D_8010c430.w * 4)) {
        return;
    }
    if (y0 < 0) {
        t = (u32)(-y0) >> 1;
        y0 = 0;
    } else {
        t = 0;
    }
    if (x0 < 0) {
        s = (u32)(-x0) >> 1;
        x0 = 0;
    } else {
        s = 0;
    }
    if (y1 > D_8010c430.h * 4) {
        y1 = D_8010c430.h * 4;
    }
    if (x1 > D_8010c430.w * 4) {
        x1 = D_8010c430.w * 4;
    }
    if (D_8010f850 + 1 >= D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = func_80008338();
    }
    {
        Gfx *dl = D_8010f850;
        dl[0].w0 = 0xE4000000 | ((x1 & 0xFFF) << 12) | (y1 & 0xFFF);
        dl[0].w1 = ((x0 & 0xFFF) << 12) | (y0 & 0xFFF);
        dl[1].w0 = (s << 21) | ((t << 5) & 0xFFE0);
        dl[1].w1 = (dsdx << 16) | dtdy;
        D_8010f850 = dl + 2;
    }
}
