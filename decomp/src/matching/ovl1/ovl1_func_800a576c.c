/* @rodata_f32 0x3c800000=ovl1_D_80096d84 0x3e000000=ovl1_D_80096d88 0x3fa00000=ovl1_D_80096d8c 0x3f000000=ovl1_D_80096d90 */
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

typedef struct Layer {
    u8 pad00[0x18];
    f32 x;
    f32 y;
    u8 pad20[0x04];
    f32 sx;
    f32 sy;
    u8 pad2C[0x03];
    u8 alpha;
} Layer;

typedef struct Shadow {
    Layer *l0;
    Layer *l1;
    Layer *src;
    f32 size;
    u16 w;
    u16 h;
} Shadow;

extern u8 func_8005907c(void *, Layer *);
extern void func_800590cc(void *, Layer *, u8);

void ovl1_func_800a576c(void *arg0, void *pool, Shadow *sh, f32 offset) {
    Layer *l0 = sh->l0;
    Layer *l1 = sh->l1;
    Layer *src = sh->src;
    u8 vis;

    l0->sx = ((f32)sh->w + sh->size) * 0.015625f;
    l0->sy = (sh->size * 0.125f) * 1.25f;
    l1->sx = sh->size * 0.125f;
    l1->sy = ((f32)sh->h + ((sh->size * 0.0f) * 0.5f)) * 0.015625f;

    l0->sx *= src->sx;
    l1->sx *= src->sx;
    l0->sy *= src->sy;
    l1->sy *= src->sy;

    l0->x = src->x + offset;
    l0->y = (src->y + offset) + ((f32)sh->h * src->sy);
    l1->x = (src->x + offset) + ((f32)sh->w * src->sx);
    l1->y = src->y + offset;

    l1->alpha = src->alpha;
    l0->alpha = l1->alpha;
    vis = (l0->alpha != 0) ? func_8005907c(arg0, src) : 0;
    func_800590cc(pool, l0, vis);
    func_800590cc(pool, l1, vis);
}
