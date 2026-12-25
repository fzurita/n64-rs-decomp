/* @rodata_f32 0x40000000=ovl1_D_80099764 0x40490fdb=ovl1_D_80099768 0x41a00000=ovl1_D_8009976c 0x425c0000=ovl1_D_80099770 0x41200000=ovl1_D_80099774 0x437e0000=ovl1_D_80099778 0x4f000000=ovl1_D_8009977c,ovl1_D_8009979c,ovl1_D_800997a0,ovl1_D_800997a4,ovl1_D_800997c4,ovl1_D_800997cc 0x437a0000=ovl1_D_80099780 0x3f800000=ovl1_D_80099784,ovl1_D_8009978c,ovl1_D_80099794,ovl1_D_800997a8,ovl1_D_800997b4 0x42480000=ovl1_D_80099788,ovl1_D_800997ac 0x3fe00000=ovl1_D_80099790 0x437f0000=ovl1_D_80099798,ovl1_D_800997c0 0x40a00000=ovl1_D_800997b0 0x41600000=ovl1_D_800997b8 0x42aa0000=ovl1_D_800997bc,ovl1_D_800997c8 */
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

typedef struct FontLayer {
    u8 pad00[0x14];
    u32 flags;
    f32 x;
    f32 y;
    u8 pad20[0xC];
    u8 rgba[4];
} FontLayer;

typedef struct Menu {
    u32 pad00;
    u8 screen;
    u8 pad05[0x23];
    u8 kind[0x6C];
    u8 selected;
    u8 count;
    u8 pad96[2];
    u16 mask;
    u16 pad9A;
    f32 shadow;
    f32 phase;
    u8 padA4[0xC];
    f32 itemX[16];
    f32 titleX;
} Menu;

extern void *memcpy(void *, const void *, u32);
extern void c_memcpy(void *, void *, u32);
extern f32 func_8002b2e0(f32);
extern f32 func_8005ad34(f32);
extern void func_800779e4(s32, u16, u8);
extern FontLayer *func_800799b0(s32, u16);
extern void func_80079bc8(s32, u16, u8 *);
extern FontLayer *ovl1_func_800a4e38(void *);

extern u8 ovl1_D_800bdc60[4];
extern u8 ovl1_D_800bdc6c[4];
extern u8 ovl1_D_800bdc70[4];
extern u8 ovl1_D_800c0837;
extern void *ovl1_D_800c08f8;



void ovl1_func_800b2078(Menu *m, f32 dt, f32 b, u8 c, u8 d) {
    u8 pulse[4];
    s16 r, g, bl;
    u8 flip;
    f32 slide;
    u8 alpha;
    u16 i;
    FontLayer *l;

    m->phase += 2.0f * dt;
    r = (s16)(s32)((f32)ovl1_D_800bdc6c[0] + b * func_8002b2e0(m->phase * 3.1415927f + 3.1415927f) * 20.0f - 20.0f);
    g = (s16)(s32)((f32)ovl1_D_800bdc6c[1] + b * func_8002b2e0(m->phase * 3.1415927f + 3.1415927f) * 55.0f - 55.0f);
    bl = (s16)(s32)((f32)ovl1_D_800bdc6c[2] + b * func_8002b2e0(m->phase * 3.1415927f + 3.1415927f) * 10.0f);
    r = (r < 0) ? 0 : ((r > 255) ? 255 : r);
    g = (g < 0) ? 0 : ((g > 255) ? 255 : g);
    bl = (bl < 0) ? 0 : ((bl > 255) ? 255 : bl);
    pulse[0] = r;
    pulse[1] = g;
    pulse[2] = bl;

    flip = 0;
    slide = 250.0f;
    alpha = (u8)(u32)(func_8005ad34(b) * 254.0f);

    if (d == 1) {
        f32 s;
        l = func_800799b0(5, 9);
        s = func_8005ad34(1.0f - b);
        l->x = m->titleX + (flip ? -s : s) * slide;
        flip ^= 1;
        slide += 50.0f;
        if (m->screen == 8) {
            f32 v;
            FontLayer *bl2;
            v = (1.0f - func_8005ad34((ovl1_D_800c0837 != 0) ? 1.0f : b) / 1.75f) * 255.0f;
            bl2 = ovl1_func_800a4e38(ovl1_D_800c08f8);
            bl2->flags |= 2;
            bl2->rgba[0] = (u8)(u32)v;
            bl2->rgba[1] = (u8)(u32)v;
            bl2->rgba[2] = (u8)(u32)v;
            bl2->rgba[3] = 0xFF;
        }
    }

    for (i = 0; i < m->count; i++) {
        if ((m->mask >> i) & 1) {
            u8 *col = ovl1_D_800bdc70;
            if (i == m->selected) {
                col = pulse;
            }
            if (m->kind[i] == 0) {
                col = ovl1_D_800bdc6c;
            }
            if (m->screen == 1 && m->selected == 0 && i == 1) {
                col = pulse;
            }
            func_80079bc8(5, i, col);
            if (c == 1) {
                func_800779e4(5, i, alpha);
                if (d == 1) {
                    f32 s;
                    l = func_800799b0(5, i);
                    s = func_8005ad34(1.0f - b);
                    l->x = m->itemX[i] + (flip ? -s : s) * slide;
                    flip ^= 1;
                    slide += 50.0f;
                }
            }
        }
    }

    if (m->shadow < 5.0f || b < 1.0f) {
        FontLayer *dst;
        FontLayer *src;
        f32 off;

        m->shadow += dt * 14.0f;
        if (m->shadow >= 5.0f) {
            m->shadow = 5.0f;
        }
        dst = func_800799b0(5, 10);
        src = func_800799b0(5, 9);
        c_memcpy(dst, src, sizeof(FontLayer));
        do { do { if (((u32)dst << 1) & 1U) dst = (FontLayer *)0; } while (0); } while (0);
        off = b * 5.0f;
        dst->x = src->x + off;
        dst->y = src->y + off;
        memcpy(dst->rgba, ovl1_D_800bdc60, 4);

        dst = func_800799b0(5, 8);
        src = func_800799b0(5, m->selected);
        c_memcpy(dst, src, sizeof(FontLayer));
        dst->x = src->x + m->shadow;
        dst->y = src->y + m->shadow;
        memcpy(dst->rgba, ovl1_D_800bdc60, 4);
    }

    func_800779e4(5, 8, (u8)(u32)(b * 85.0f * ((f32)func_800799b0(5, m->selected)->rgba[3] / 255.0f)));
    func_800779e4(5, 10, (u8)(u32)(b * 85.0f));
    func_800779e4(5, 9, alpha);
}
