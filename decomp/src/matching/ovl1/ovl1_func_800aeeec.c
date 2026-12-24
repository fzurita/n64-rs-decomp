/* @rodata_f32 0x3f89999a=ovl1_D_80099468 0x40a00000=ovl1_D_8009946c 0x3f4ccccd=ovl1_D_80099470 */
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
    u8 pad0[8];
    u16 cols;
    u16 rows;
    u16 *mats;
    s32 f10;
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} Sprite;

typedef struct {
    u8 pad0[0x18];
    u32 f18;
} Unk80121710;

extern void *func_800020c0(s32, s32);
extern void c_memcpy(void *, void *, s32);
extern s32 sprintf(char *, void *, ...);
extern void func_80058cc0(s32, Sprite *, s32);
extern s32 ovl1_func_800a3e80(void *, s32, s32, s32);
extern void ovl1_func_800a4e04(s32, s16, s16);
extern Sprite *ovl1_func_800a4e38(s32);
extern s32 ovl1_D_80099454;
extern s32 ovl1_D_8009945c;
extern s32 ovl1_D_800c0868;
extern s32 ovl1_D_800c08f4;
extern s32 ovl1_D_800c0900;
extern Sprite ovl1_D_800c0910;
extern Unk80121710 D_80121710;

void ovl1_func_800aeeec(void) {
    char buf[16];
    Sprite *s;
    u16 x, y;
    s32 rank;

    ovl1_D_800c08f4 = ovl1_func_800a3e80(&ovl1_D_80099454, 0x40, 0x20, 0);
    s = ovl1_func_800a4e38(ovl1_D_800c08f4);
    s->flags |= 3;
    s->scaleY = 1.075f;
    s->scaleX = 1.075f;
    ovl1_func_800a4e04(ovl1_D_800c08f4, -0xD0, -0xC5);
    func_80058cc0(ovl1_D_800c0868, s, 0x23);
    c_memcpy(&ovl1_D_800c0910, s, 0x30);
    ovl1_D_800c0910.x = s->x + 5.0f;
    ovl1_D_800c0910.y = s->y + 5.0f;
    ovl1_D_800c0910.r = 0;
    ovl1_D_800c0910.g = 0;
    ovl1_D_800c0910.b = 0;
    ovl1_D_800c0910.a = 0;
    ovl1_D_800c0910.mats = (u16 *)func_800020c0(s->cols * (s->rows << 1), 0);
    c_memcpy(ovl1_D_800c0910.mats, s->mats, s->cols * (s->rows << 1));
    for (y = 0; y < s->rows - 1; y++) {
        for (x = 0; x < s->cols - 1; x++) {
            ovl1_D_800c0910.mats[y * s->cols + x] = 0xFFFF;
        }
    }
    func_80058cc0(ovl1_D_800c0868, &ovl1_D_800c0910, 0x25);
    rank = (D_80121710.f18 >> 7) & 1;
    if (D_80121710.f18 & 0x100) rank = 2;
    if (D_80121710.f18 & 0x200) rank = 3;
    if (D_80121710.f18 & 0x400) rank = 4;
    if (D_80121710.f18 & 0x800) rank = 5;
    if (D_80121710.f18 & 0x1000) rank = 6;
    if (D_80121710.f18 & 0x2000) rank = 7;
    if (D_80121710.f18 & 0x4000) rank = 8;
    if (D_80121710.f18 & 0x8000) rank = 9;
    if (D_80121710.f18 & 0x10000) rank = 10;
    if (D_80121710.f18 & 0x20000) rank = 11;
    if (D_80121710.f18 & 0x40000) rank = 12;
    sprintf(buf, &ovl1_D_8009945c, rank);
    ovl1_D_800c0900 = ovl1_func_800a3e80(buf, 0x20, 0x20, 0);
    s = ovl1_func_800a4e38(ovl1_D_800c0900);
    s->flags |= 3;
    ovl1_func_800a4e04(ovl1_D_800c0900, 0x83, -0x86);
    s->scaleX = 0.8f;
    func_80058cc0(ovl1_D_800c0868, s, 0x22);
}
