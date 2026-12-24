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
    u8 pad_0[8];
    u16 cols;
    u8 pad_a[2];
    u16 *tiles;
    void *positions;
    s32 flags;
    u8 pad_18[0x14];
    u8 rgba[4];
} FontLayer;

typedef struct {
    u16 numGlyphs;
    u8 pad_2[0x1c];
    u8 hasAlpha;
    u8 hasSolid;
    u8 pad_20[4];
    u16 *matAlpha;
    u16 *matSolid;
    u8 pad_2c[4];
    u32 visibleMask;
    FontLayer *layers[20];
    u8 solidState[20];
    u8 pad_98[0x5c];
    void *pool;
} Font;

extern Font *D_80094ff0[];
extern u16 D_8012b540[];
extern u16 D_8012b550[];
extern FontLayer *func_800799b0(u16, u16);
extern void func_800590cc(void *, FontLayer *, s32);

void func_800779e4(u16 font_id, u16 layer, u8 alpha) {
    Font *f = D_80094ff0[font_id];
    FontLayer *l;
    u32 i, j;
    if ((f->visibleMask & (1u << layer)) == 0) {
        return;
    }
    l = func_800799b0(font_id, layer);
    if (alpha == 0xFF && f->hasSolid == 0) {
        alpha = 0xFE;
    }
    if (alpha == 0xFF) {
        if (f->solidState[layer] == 0) {
            for (i = 0; i < l->cols; i++) {
                for (j = 0; j < f->numGlyphs; j++) {
                    if (l->tiles[i] == f->matAlpha[j]) {
                        l->tiles[i] = f->matSolid[j];
                        break;
                    }
                }
                for (j = 0; j < 6; j++) {
                    if (l->tiles[i] == D_8012b550[j]) {
                        l->tiles[i] = D_8012b540[j];
                        break;
                    }
                }
            }
            f->solidState[layer] = 1;
        }
        l->flags &= ~1;
    } else {
        if (f->solidState[layer] != 0) {
            for (i = 0; i < l->cols; i++) {
                for (j = 0; j < f->numGlyphs; j++) {
                    if (l->tiles[i] == f->matSolid[j]) {
                        l->tiles[i] = f->matAlpha[j];
                        break;
                    }
                }
                for (j = 0; j < 6; j++) {
                    if (l->tiles[i] == D_8012b540[j]) {
                        l->tiles[i] = D_8012b550[j];
                        break;
                    }
                }
            }
            f->solidState[layer] = 0;
        }
        l->flags |= 1;
    }
    l->rgba[3] = alpha;
    if (f->pool != NULL) {
        func_800590cc(f->pool, l, (alpha != 0 && l->cols != 0));
    }
}
