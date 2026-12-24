/* @rodata_f32 0x4b189680=ovl0_D_80096560 */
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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u16 type;
    u8 pad2[0x0E];
    Vec3f pos;
    u8 pad1C[0x60 - 0x1C];
    s32 f60;
    s32 f64;
    s32 f68;
} NodeA1148;

typedef struct {
    u32 count;
    NodeA1148 **items;
} NodeList;

extern f32 func_800188a4(Vec3f *);
extern NodeList *D_801281a8;
extern s32 D_80128c30[];
extern u8 D_80129470[];

NodeA1148 *ovl0_func_800a1148(Vec3f *arg0) {
    Vec3f diff;
    f32 best_dist = 10000000.0f;
    NodeA1148 *best = NULL;
    u32 i;
    NodeA1148 *node;
    f32 d;

    for (i = 0; i < D_801281a8->count; i++) {
        node = D_801281a8->items[i];
        if (node->type == 2) {
            if ((node->f60 == 0 || D_80129470[node->f60 - 1] != 0) &&
                (node->f64 == 0 || D_80128c30[node->f64 - 1] >= node->f68)) {
                diff.x = arg0->x - node->pos.x;
                diff.y = arg0->y - node->pos.y;
                diff.z = arg0->z - node->pos.z;
                d = func_800188a4(&diff);
                if (d < best_dist) {
                    best_dist = d;
                    best = node;
                }
            }
        }
    }
    return best;
}
