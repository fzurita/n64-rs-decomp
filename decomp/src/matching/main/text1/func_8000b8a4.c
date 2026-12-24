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

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct MatSlot {
    u16 flags;
    u16 idx;
} MatSlot;
extern Gfx *func_80008338(void);
extern Gfx *func_8001c8c4(Gfx *, u16, s32);
extern Gfx *func_8001dbe0(Gfx *, s32, s32);
extern u8 D_80105f98;
extern Gfx *D_80107fc4;
extern MatSlot *D_8010c034;
extern u8 D_8010c500;
extern Gfx *D_8010f850;
#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = func_80008338(); }
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
void func_8000b8a4(u16 arg0, s32 arg1, s32 arg2, u8 *arg3, u8 *arg4) {
    if ((D_8010c034[arg0].flags & 1) && !(arg2 & 8)) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xE7000000, 0);
        D_8010f850 = func_8001c8c4(D_8010f850, D_8010c034[arg0].idx, arg2);
        if (*arg3 != D_8010c500 || *arg4 != D_80105f98) {
            D_8010f850 = func_8001dbe0(D_8010f850, arg1, arg2);
            *arg3 = D_8010c500;
            *arg4 = D_80105f98;
        }
    } else {
        CHECK_DL(D_8010f850);
        D_80105f98 = 0;
        EMIT_GFX(D_8010f850, 0xE7000000, 0);
        if (*arg3 != D_8010c500 || *arg4 != D_80105f98) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xB9000002, 0);
            D_8010f850 = func_8001dbe0(D_8010f850, arg1, arg2);
            *arg3 = D_8010c500;
            *arg4 = D_80105f98;
        }
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xFCFFFFFF, 0xFFFE793C);
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xBB000000, 0);
    }
}
