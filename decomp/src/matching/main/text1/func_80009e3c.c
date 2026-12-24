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
extern Gfx *func_80008338(void);
extern void func_8000993c(void);
extern Gfx *func_8001df30(Gfx *, void *, s16, u8, u8, u8);
extern Gfx *func_8001e380(Gfx *);
extern Gfx *D_80107fc4;
extern u16 D_8010c508;
extern Gfx *D_8010f848;
extern Gfx *D_8010f850;
extern void *D_8011aadc;
extern void *D_8011aae8;
#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = func_80008338(); }
s32 func_80009e3c(void) {
    func_8000993c();
    D_8010f850 = D_8010f848;
    D_8010f850 = func_8001df30(D_8010f850, D_8011aadc, D_8010c508 - 0x2E, 0xFF, 0xFF, 0xFF);
    D_8010f850 = func_8001df30(D_8010f850, D_8011aae8, D_8010c508 - 0x26, 0xFF, 0, 0xFF);
    D_8010f850 = func_8001e380(D_8010f850);
    CHECK_DL(D_8010f850);
    {
        Gfx *g = D_8010f850++;
        g->w0 = 0xE9000000;
        g->w1 = 0;
    }
    CHECK_DL(D_8010f850);
    {
        Gfx *g = D_8010f850++;
        g->w0 = 0xB8000000;
        g->w1 = 0;
    }
    return 1;
}
