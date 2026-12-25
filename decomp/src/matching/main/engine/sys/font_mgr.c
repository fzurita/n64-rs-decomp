/* Merged Pure-C TU: main/engine/sys/font_mgr (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct FontLayer {
    struct FontLayer *next;
    struct FontLayer *prev;
    u16 cols;
    u16 rows;
    u8 padC[8];
    u32 flags;
    u8 pad18[0x14];
    u8 rgba[4];
} FontLayer;
typedef struct {
    void *layer;
    u8 priority;
    u8 visible;
    u16 pad;
} LayerPoolItem;
typedef struct {
    LayerPoolItem *items;
    u16 numLayers;
    u16 maxLayers;
} LayerPool;
typedef struct {
    FontLayer *layer;
    u8 priority;
    u8 visible;
    u16 pad;
} FontLayerItem;
typedef struct {
    FontLayerItem *items;
    u16 numLayers;
    u16 maxLayers;
} FontLayerPool;
typedef struct {
    void *arr;
    s16 count;
    s16 cap;
} LayerPoolAlloc;
typedef struct {
    s32 id;
    u8 priority;
    u8 visible;
    u16 pad;
} LayerIdItem;
typedef struct {
    LayerIdItem *entries;
    u16 count;
} LayerIdTable;

extern void *heap_alloc(u32, s32);

void ui_layer_list_insert_sorted(LayerPool *pool, void *layer, u8 priority) {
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

void ui_layer_list_remove(LayerPool *pool, void *layer) {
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

FontLayer *LayerPool_BuildDrawList(FontLayerPool *pool) {
    extern void heap_free(void *);

    FontLayer **layers = heap_alloc(0x400, 0);
    FontLayer *l;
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

LayerPoolAlloc *LayerPool_Create(s16 arg0) {
    LayerPoolAlloc *p = heap_alloc(8, 0);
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

u8 ui_layer_list_is_visible(LayerIdTable *arg0, s32 arg1) {
    u8 i;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->entries[i].id == arg1) {
            return arg0->entries[i].visible;
        }
    }
    return 0;
}

void LayerPool_SetVisible(LayerIdTable *arg0, s32 arg1, s8 arg2) {
    u8 i;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->entries[i].id == arg1) {
            arg0->entries[i].visible = (u8)arg2;
            return;
        }
    }
}

void LayerPool_SetPriority(LayerIdTable *arg0, s32 arg1, u8 arg2) {
    u8 i;
    for (i = 0; i < arg0->count; i++) {
        if (arg0->entries[i].id == arg1) {
            u8 vis = arg0->entries[i].visible;
            ui_layer_list_remove((LayerPool *)arg0, (void *)arg1);
            ui_layer_list_insert_sorted((LayerPool *)arg0, (void *)arg1, arg2);
            for (i = 0; i < arg0->count; i++) {
                if (arg0->entries[i].id == arg1) {
                    arg0->entries[i].visible = vis;
                    return;
                }
            }
            return;
        }
    }
}
