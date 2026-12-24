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

typedef struct FontLayer_80058ea8 {
    struct FontLayer_80058ea8 *next;
    struct FontLayer_80058ea8 *prev;
    u16 cols;
    u16 rows;
    u8 padC[8];
    u32 flags;
    u8 pad18[0x14];
    u8 rgba[4];
} FontLayer_80058ea8;
typedef struct { FontLayer_80058ea8 *layer; u8 priority; u8 visible; u16 pad; } Item_80058ea8;
typedef struct { Item_80058ea8 *items; u16 numLayers; u16 maxLayers; } Pool_80058ea8;
extern void *func_800020c0(u32, s32);
extern void func_8000227c(void *);
FontLayer_80058ea8 *func_80058ea8(Pool_80058ea8 *pool) {
    FontLayer_80058ea8 **layers = func_800020c0(0x400, 0);
    FontLayer_80058ea8 *l;
    u8 n = 0;
    u8 i;
    layers[0] = NULL;
    for (i = 0; i < pool->numLayers; i++) {
        if (pool->items[i].visible != 0) {
            l = pool->items[i].layer;
            if (((l->flags & 1) == 0 || l->rgba[3] != 0) && l->cols != 0 && l->rows != 0) {
                layers[n++] = l;
            }
        }
    }
    for (i = 0; i < n; i++) {
        layers[i]->prev = (i == 0) ? NULL : layers[i - 1];
        layers[i]->next = (i == n - 1) ? NULL : layers[i + 1];
    }
    l = layers[0];
    func_8000227c(layers);
    return l;
}
