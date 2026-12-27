/* Merged Pure-C TU: main/engine/sys/font_mgr (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct FontLayer {
    F5_PTR_CELL(struct FontLayer) next;
    F5_PTR_CELL(struct FontLayer) prev;
    u16 cols;
    u16 rows;
    u8 padC[8];
    u32 flags;
    u8 pad18[0x14];
    u8 rgba[4];
} FontLayer;
typedef struct {
    F5_PTR_CELL(void) layer;
    u8 priority;
    u8 visible;
    u16 pad;
} LayerPoolItem;
typedef struct {
    F5_PTR_CELL(LayerPoolItem) items;
    u16 numLayers;
    u16 maxLayers;
} LayerPool;
typedef struct {
    F5_PTR_CELL(FontLayer) layer;
    u8 priority;
    u8 visible;
    u16 pad;
} FontLayerItem;
typedef struct {
    F5_PTR_CELL(FontLayerItem) items;
    u16 numLayers;
    u16 maxLayers;
} FontLayerPool;
typedef struct {
    F5_PTR_CELL(void) arr;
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
    F5_PTR_CELL(LayerIdItem) entries;
    u16 count;
} LayerIdTable;

extern void *heap_alloc(u32, s32);
extern void heap_free(void *);

void ui_layer_list_insert_sorted(LayerPool *pool, void *layer, u8 priority) {
    u8 i, j;
    for (i = 0; i < pool->numLayers; i++) {
        if (F5_PTR_GET(F5_PTR_GET(pool->items, LayerPoolItem)[i].layer, void) == layer) return;
    }
    i = 0;
    while (i < pool->numLayers && F5_PTR_GET(pool->items, LayerPoolItem)[i].priority < priority) {
        i++;
    }
    for (j = (u8)pool->numLayers; i < j; j--) {
        F5_PTR_SET(F5_PTR_GET(pool->items, LayerPoolItem)[j].layer, void, F5_PTR_GET(F5_PTR_GET(pool->items, LayerPoolItem)[j - 1].layer, void));
        F5_PTR_GET(pool->items, LayerPoolItem)[j].priority = F5_PTR_GET(pool->items, LayerPoolItem)[j - 1].priority;
        F5_PTR_GET(pool->items, LayerPoolItem)[j].visible = F5_PTR_GET(pool->items, LayerPoolItem)[j - 1].visible;
    }
    F5_PTR_SET(F5_PTR_GET(pool->items, LayerPoolItem)[i].layer, void, layer);
    F5_PTR_GET(pool->items, LayerPoolItem)[i].priority = priority;
    F5_PTR_GET(pool->items, LayerPoolItem)[i].visible = 0;
    pool->numLayers++;
}

void ui_layer_list_remove(LayerPool *pool, void *layer) {
    u8 i;
    if (pool->numLayers == 0) return;
    i = 0;
    while (i < pool->numLayers && F5_PTR_GET(F5_PTR_GET(pool->items, LayerPoolItem)[i].layer, void) != layer) {
        i++;
    }
    if (i != pool->numLayers) {
        u8 j;
        for (j = i; (s32)j < (s32)pool->numLayers - 1; j++) {
            F5_PTR_SET(F5_PTR_GET(pool->items, LayerPoolItem)[j].layer, void, F5_PTR_GET(F5_PTR_GET(pool->items, LayerPoolItem)[j + 1].layer, void));
            F5_PTR_GET(pool->items, LayerPoolItem)[j].priority = F5_PTR_GET(pool->items, LayerPoolItem)[j + 1].priority;
            F5_PTR_GET(pool->items, LayerPoolItem)[j].visible = F5_PTR_GET(pool->items, LayerPoolItem)[j + 1].visible;
        }
    }
    pool->numLayers--;
}

FontLayer *LayerPool_BuildDrawList(FontLayerPool *pool) {
    FontLayer **layers = heap_alloc(0x400, 0);
    FontLayer *l;
    u8 n = 0;
    u8 i;
    layers[0] = NULL;
    for (i = 0; i < pool->numLayers; i++) {
        if (F5_PTR_GET(pool->items, FontLayerItem)[i].visible != 0) {
            l = F5_PTR_GET(F5_PTR_GET(pool->items, FontLayerItem)[i].layer, FontLayer);
            if (((l->flags & 1) == 0 || l->rgba[3] != 0) && l->cols != 0 && l->rows != 0) {
                layers[n++] = l;
            }
        }
    }
    for (i = 0; i < n; i++) {
        F5_PTR_SET(layers[i]->prev, FontLayer, (i == 0) ? NULL : layers[i - 1]);
        F5_PTR_SET(layers[i]->next, FontLayer, (i == n - 1) ? NULL : layers[i + 1]);
    }
    l = layers[0];
    heap_free(layers);
    return l;
}

LayerPoolAlloc *LayerPool_Create(s16 maxLayers) {
    LayerPoolAlloc *p = heap_alloc(8, 0);
    F5_PTR_SET(p->arr, void, heap_alloc((u16)maxLayers * 8, 0));
    p->count = 0;
    p->cap = maxLayers;
    return p;
}

void ui_layer_list_destroy(s32 *pool) {
    heap_free(F5_PTR(void, *pool));
    heap_free(pool);
}

u8 ui_layer_list_is_visible(LayerPool *pool, void *layer) {
    u8 i;
    for (i = 0; i < pool->numLayers; i++) {
        if (F5_PTR_GET(F5_PTR_GET(pool->items, LayerPoolItem)[i].layer, void) == layer) {
            return F5_PTR_GET(pool->items, LayerPoolItem)[i].visible;
        }
    }
    return 0;
}

void LayerPool_SetVisible(LayerPool *pool, void *layer, s8 visible) {
    u8 i;
    for (i = 0; i < pool->numLayers; i++) {
        if (F5_PTR_GET(F5_PTR_GET(pool->items, LayerPoolItem)[i].layer, void) == layer) {
            F5_PTR_GET(pool->items, LayerPoolItem)[i].visible = (u8)visible;
            return;
        }
    }
}

void LayerPool_SetPriority(LayerIdTable *table, s32 layerId, u8 priority) {
    u8 i;
    for (i = 0; i < table->count; i++) {
        if (F5_PTR_GET(table->entries, LayerIdItem)[i].id == layerId) {
            u8 vis = F5_PTR_GET(table->entries, LayerIdItem)[i].visible;
            ui_layer_list_remove((LayerPool *)table, F5_PTR(void, layerId));
            ui_layer_list_insert_sorted((LayerPool *)table, F5_PTR(void, layerId), priority);
            for (i = 0; i < table->count; i++) {
                if (F5_PTR_GET(table->entries, LayerIdItem)[i].id == layerId) {
                    F5_PTR_GET(table->entries, LayerIdItem)[i].visible = vis;
                    return;
                }
            }
            return;
        }
    }
}
