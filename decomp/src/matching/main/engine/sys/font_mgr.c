/* Merged Pure-C TU: main/engine/sys/font_mgr (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { void *layer; u8 priority; u8 visible; u16 pad; } Item_80058cc0;
typedef struct { Item_80058cc0 *items; u16 numLayers; u16 maxLayers; } Pool_80058cc0;
typedef struct { void *layer; u8 priority; u8 visible; u16 pad; } Item_80058de4;
typedef struct { Item_80058de4 *items; u16 numLayers; u16 maxLayers; } Pool_80058de4;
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
typedef struct { void *arr; s16 count; s16 cap; } Pool_80058fec;
typedef struct {
    s32 f_0x0;
    u8 f_0x4;
    u8 f_0x5;
    u8 pad_6[2];
} UnkEntry;
typedef struct {
    UnkEntry *entries;
    u16 count;
} UnkTable;
typedef struct { s32 id; u8 unk4; s8 unk5; u16 unk6; } Entry_800590cc;
typedef struct { Entry_800590cc *arr; u16 count; } List_800590cc;
typedef struct { s32 id; u8 unk4; u8 vis; u16 unk6; } Entry_80059118;
typedef struct { Entry_80059118 *arr; u16 count; } Pool_80059118;

extern void *heap_alloc(u32, s32);

void ui_layer_list_insert_sorted(Pool_80058cc0 *pool, void *layer, u8 priority) {
    u8 i, j;
    for (i = 0; i < pool->numLayers; i++) {
        if (pool->items[i].layer == layer) return;
    }
    i = 0;
    while (i < pool->numLayers && pool->items[i].priority < priority) {
        i++;
    }
    for (j = (u8)pool->numLayers; i < j; j--) {
        pool->items[j].layer = pool->items[j - 1].layer;
        pool->items[j].priority = pool->items[j - 1].priority;
        pool->items[j].visible = pool->items[j - 1].visible;
    }
    pool->items[i].layer = layer;
    pool->items[i].priority = priority;
    pool->items[i].visible = 0;
    pool->numLayers++;
}

void ui_layer_list_remove(Pool_80058de4 *pool, void *layer) {
    u8 i;
    if (pool->numLayers == 0) return;
    i = 0;
    while (i < pool->numLayers && pool->items[i].layer != layer) {
        i++;
    }
    if (i != pool->numLayers) {
        u8 j;
        for (j = i; (s32)j < (s32)pool->numLayers - 1; j++) {
            pool->items[j].layer = pool->items[j + 1].layer;
            pool->items[j].priority = pool->items[j + 1].priority;
            pool->items[j].visible = pool->items[j + 1].visible;
        }
    }
    pool->numLayers--;
}

FontLayer_80058ea8 *LayerPool_BuildDrawList(Pool_80058ea8 *pool) {
    extern void heap_free(void *);

    FontLayer_80058ea8 **layers = heap_alloc(0x400, 0);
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
    heap_free(layers);
    return l;
}

Pool_80058fec *LayerPool_Create(s16 arg0) {
    Pool_80058fec *p = heap_alloc(8, 0);
    p->arr = heap_alloc((u16)arg0 * 8, 0);
    p->count = 0;
    p->cap = arg0;
    return p;
}

void ui_layer_list_destroy(s32 *arg0) {
    extern s32 heap_free();

    heap_free(*arg0);
    heap_free(arg0);
}

u8 ui_layer_list_is_visible(UnkTable *arg0, s32 arg1) {
    u8 i;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->entries[i].f_0x0 == arg1) {
            return arg0->entries[i].f_0x5;
        }
    }
    return 0;
}

void LayerPool_SetVisible(List_800590cc *arg0, s32 arg1, s8 arg2) {
    u8 i;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->arr[i].id == arg1) {
            arg0->arr[i].unk5 = arg2;
            return;
        }
    }
}

void LayerPool_SetPriority(Pool_80059118 *arg0, s32 arg1, u8 arg2) {
    u8 i;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->arr[i].id == arg1) {
            u8 vis = arg0->arr[i].vis;
            ui_layer_list_remove(arg0, arg1);
            ui_layer_list_insert_sorted(arg0, arg1, arg2);
            for (i = 0; i < arg0->count; i++) {
                if (arg0->arr[i].id == arg1) {
                    arg0->arr[i].vis = vis;
                    return;
                }
            }
            return;
        }
    }
}
