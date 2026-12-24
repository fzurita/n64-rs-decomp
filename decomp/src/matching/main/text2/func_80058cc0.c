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

typedef struct { void *layer; u8 priority; u8 visible; u16 pad; } Item_80058cc0;
typedef struct { Item_80058cc0 *items; u16 numLayers; u16 maxLayers; } Pool_80058cc0;
void func_80058cc0(Pool_80058cc0 *pool, void *layer, u8 priority) {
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
