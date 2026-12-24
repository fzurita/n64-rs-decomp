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

typedef struct { void *layer; u8 priority; u8 visible; u16 pad; } Item_80058de4;
typedef struct { Item_80058de4 *items; u16 numLayers; u16 maxLayers; } Pool_80058de4;
void func_80058de4(Pool_80058de4 *pool, void *layer) {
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
