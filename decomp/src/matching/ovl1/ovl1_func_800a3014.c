/* @rodata_f32 0x4f000000=ovl1_D_80096ba4,ovl1_D_80096bac,ovl1_D_80096bb8,ovl1_D_80096bc4,ovl1_D_80096bc8,ovl1_D_80096bd0,ovl1_D_80096bdc,ovl1_D_80096be8 0x437e0000=ovl1_D_80096ba8,ovl1_D_80096bcc 0x41100000=ovl1_D_80096bb0,ovl1_D_80096bbc,ovl1_D_80096bd4,ovl1_D_80096be0 0x3f000000=ovl1_D_80096bb4,ovl1_D_80096bc0,ovl1_D_80096bd8,ovl1_D_80096be4 */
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
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    s16 *positions;
    u8 pad14[0x1B];
    u8 alpha;
} FontLayer;

extern f32 func_8002b2e0(f32);
extern void func_800590cc(void *, FontLayer *, s32);
extern void func_800779e4(s32, u16, u8);
extern FontLayer *func_800799b0(s32, u16);
extern FontLayer *func_80079c64(void *);
extern FontLayer *func_80079c9c(void *);
extern u16 func_80079d9c(s32, u8);

extern u8 D_801216e0[];
extern u32 ovl1_D_800bee30;
extern f32 ovl1_D_800bee74;
extern void *ovl1_D_800bf03c;
extern void *ovl1_D_800bf304;

#define BRIDGE_PLACE_HIGHLIGHT(text_expr, base, markIndex, arrowL, arrowR, alpha) \
    { \
        text = (text_expr); \
        left = text->positions[0] - 0x22; \
        right = text->positions[text->cols * 2 - 2] + 0x1C; \
        func_800799b0(0, (base))->positions[0] = left + 2; \
        func_800799b0(0, (base) + 1)->positions[0] = right - 2; \
        mark = func_800799b0(0, (base) + 2); \
        { \
            u8 medal = D_801216e0[(markIndex) + 0xC]; \
            u16 *t0 = mark->tiles; u16 *t = (u16 *)((u32)t0 | (((u32)medal << 1) & 1U)); t0[0] = (medal != 0) ? (t[1] = func_80079d9c(0, medal + 1)) : (t[1] = 0xFFFF); \
        } \
        do { do { do { do { do { do { if (((u32)mark << 1) & 1U) mark = (FontLayer *)0; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); \
        mark->positions[0] = left - 2; \
        mark->positions[2] = right - 7; \
        if (text->alpha < 0xFF) { \
            a = (u8)(u32)((f32)text->alpha * (alpha)); \
        } else { \
            a = (u8)(u32)((alpha) * 254.0f); \
        } \
        func_800779e4(0, (base) + 2, a); \
        func_800590cc(ovl1_D_800bf03c, mark, mark->tiles[0] != 0xFFFF); \
        func_800779e4(0, (base), (arrowL) ? (u8)(u32)((f32)a * (func_8002b2e0(ovl1_D_800bee74 / 9.0f) * 0.5f + 0.5f)) : 0); \
        func_800779e4(0, (base) + 1, (arrowR) ? (u8)(u32)((f32)a * (func_8002b2e0(ovl1_D_800bee74 / 9.0f) * 0.5f + 0.5f)) : 0); \
    }

void ovl1_func_800a3014(u8 index, u8 slot, f32 alpha) {
    FontLayer *text;
    s16 left;
    s16 right;
    FontLayer *mark;
    u8 a;
    u8 arrowL = index != 0;
    u8 arrowR = (ovl1_D_800bee30 & (1 << (index + 1))) != 0;
    BRIDGE_PLACE_HIGHLIGHT(func_80079c64(ovl1_D_800bf304), 4, index, arrowL, arrowR, alpha)
    BRIDGE_PLACE_HIGHLIGHT(func_80079c9c(ovl1_D_800bf304), 7, (u8)slot, arrowL, arrowR, alpha)
}
