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
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot;

typedef struct {
    s16 x;
    s16 y;
    u8 ch;
} DbgChar;

extern Gfx *func_80008338(void);
extern Gfx *func_8001c8c4(Gfx *, u16, s32);
extern char *func_8002bcc4(const char *, s32);

extern char *D_8002fc80;
extern Gfx *D_80107fc4;
extern MatSlot *D_8010c034;
extern u16 D_8011ab22;
extern DbgChar g_dbg_font_chars[];
extern s16 g_dbg_font_char_count;
extern u16 D_8011db2a;
extern u16 D_8011db2c;

#define DL_CHECK(dl) \
    if ((dl) >= D_80107fc4) { \
        (dl)->w0 = 0xB5000000; \
        (dl)->w1 = 0; \
        (dl) = func_80008338(); \
    }

#define DL_EMIT(dl, a, b) \
    { \
        Gfx *_g = (dl)++; \
        _g->w0 = (a); \
        _g->w1 = (b); \
    }

Gfx *func_8001e380(Gfx *dl) {
    if (g_dbg_font_char_count != 0) {
        s16 i;

        DL_CHECK(dl);
        DL_EMIT(dl, 0xE7000000, 0);
        dl = func_8001c8c4(dl, D_8010c034[D_8011ab22].texIdx, 2);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xB900031D, 0);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xBA001402, 0x200000);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xBA000C02, 0);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xBA001301, 0);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xB9000002, 1);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xF9000000, 0);

        for (i = 0; i < g_dbg_font_char_count; i++) {
            DbgChar *dc = &g_dbg_font_chars[i];
            u8 ch = dc->ch;
            char *found;
            if (ch >= 'a' && ch <= 'z') {
                ch -= 0x20;
            }
            found = func_8002bcc4(D_8002fc80, ch);
            if (found != NULL) {
                u8 row;
                s32 col, ty;
                ch = found - D_8002fc80;
                col = (u8)(ch % 21);
                row = ch / 21;
                ty = row * 7;
                if (dl + 1 >= D_80107fc4) {
                    dl->w0 = 0xB5000000;
                    dl->w1 = 0;
                    dl = func_80008338();
                }
                dl[0].w0 = 0xE4000000 | ((((dc->x + 7) * 4) & 0xFFF) << 12) | (((dc->y + 6) * 4) & 0xFFF);
                dl[0].w1 = (((dc->x * 4) & 0xFFF) << 12) | ((dc->y * 4) & 0xFFF);
                dl[1].w0 = ((u32)col << 24) | ((ty << 5) & 0xFFFF);
                dl[1].w1 = 0x10000400;
                dl += 2;
            }
        }
        g_dbg_font_char_count = 0;
    }
    D_8011db2a = 0x28;
    D_8011db2c = 0x10;
    return dl;
}
