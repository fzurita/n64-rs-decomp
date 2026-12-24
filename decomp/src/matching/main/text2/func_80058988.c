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

typedef struct { u8 r, g, b, a; } Rgba_80058988;
extern void func_8000227c(void *);
extern void func_8004c6f0(void *, void *, void *, s32, s32);
extern u8 *func_800592ac(void *);
extern s32 func_8005fc00(s32);
extern s32 D_800324e8;
extern s32 D_800324f4;
extern s32 D_80032500;
extern s32 D_80032510;
extern s32 D_8003251c;
extern s32 D_80032528;
extern s32 D_80032534;
extern s32 D_80032540;
extern s32 D_8003254c;
extern s32 D_80032558;
extern s32 D_80032564;
extern u8 D_80121733;
extern s32 D_80121740;
extern s32 D_8012a440;
extern s32 D_8012a468;
extern Rgba_80058988 D_8012a490[16];
extern u16 D_8012a4d0;
extern u16 D_8012a4dc;
extern u16 D_8012a4e0;
extern Rgba_80058988 D_8012a4f0[16];
void func_80058988(void) {
    u8 *pal;
    s32 i;
    if (D_80121733 == 0) {
        func_8004c6f0(&D_800324e8, &D_800324f4, &D_8012a440, 0, func_8005fc00(5) ? 0 : 3);
    } else {
        func_8004c6f0(&D_800324e8, &D_800324f4, &D_8012a440, 0, 0);
        func_8004c6f0(&D_80032500, &D_80032510, &D_8012a468, 0, 0);
    }
    func_8004c6f0(&D_8003251c, &D_80032528, &D_8012a4d0, 0, 0);
    func_8004c6f0(&D_80032534, &D_80032540, &D_8012a4e0, 0, 0);
    func_8004c6f0(&D_8003254c, &D_80032558, &D_8012a4dc, 0, 0);
    pal = func_800592ac(&D_80032564);
    for (i = 0; i < 16; i++) {
        D_8012a4f0[i].r = pal[D_80121740 * 4 + 0];
        D_8012a4f0[i].g = pal[D_80121740 * 4 + 1];
        D_8012a4f0[i].b = pal[D_80121740 * 4 + 2];
        D_8012a4f0[i].a = (u8)(0xFF - (i << 4));
        D_8012a490[i].r = pal[D_80121740 * 4 + 0x80];
        D_8012a490[i].g = pal[D_80121740 * 4 + 0x81];
        D_8012a490[i].b = pal[D_80121740 * 4 + 0x82];
        D_8012a490[i].a = (u8)(0xFF - (i << 4));
    }
    func_8000227c(pal);
}
