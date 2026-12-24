/* @rodata_f32 0x43800000=D_800006a8,D_800006ac 0x43ff8000=D_800006b0 0x42000000=D_800006b4 0x4f000000=D_800006b8 */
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
    f32 m[12];
} HalMatrix;

typedef struct LightNode {
    struct LightNode *next;
} LightNode;

typedef struct {
    u32 pad0;
    LightNode *lights;
    u8 pad8[0x24];
    HalMatrix matrix;
} HalView;

typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0xC];
    f32 fogDist;
} HalObject;

extern void func_8000b4c8(LightNode *, HalMatrix *);
extern u32 func_8000cab4(HalMatrix *, HalMatrix *, HalObject *, HalView *, s32);
extern void func_80013c14(HalMatrix *, HalMatrix *, HalMatrix *);
extern void func_8001700c(HalMatrix *, HalMatrix *);
extern void func_80017e0c(HalMatrix *);
extern f32 D_80107fb0;
extern f32 D_8010c3cc;
extern f32 D_8010c4c4;
extern f32 D_8010ec80;

static __inline__ void hal_SetFogDistance(f32 *out, f32 dist) {
    f32 z;
    u16 val;
    if (dist <= D_8010c4c4) {
        z = D_8010c4c4 * 256.0f;
    } else {
        z = dist * 256.0f;
    }
    val = (u16)((((((D_8010c3cc * z) + D_80107fb0) / z) * 511.0f) + 511.0f) * 32.0f);
    *out = (f32)val;
}

s32 func_8000fd2c(HalObject *obj, HalMatrix *parent, HalView *view) {
    HalMatrix modelView;
    HalMatrix viewToModel;

    if (obj->flags & 0x80000) {
        hal_SetFogDistance(&D_8010ec80, obj->fogDist);
    }
    if (obj->flags & 0xC0000000) {
        return 0;
    }
    obj->flags = (obj->flags | 8) & ~0x10;
    if (parent == NULL) {
        func_80017e0c(&modelView);
        func_8000cab4(&modelView, NULL, obj, NULL, 0);
    } else {
        LightNode *l;
        func_8001700c(&viewToModel, parent);
        func_8001700c(&modelView, &view->matrix);
        func_80013c14(&modelView, parent, &modelView);
        for (l = view->lights; l != NULL; l = l->next) {
            func_8000b4c8(l, &viewToModel);
        }
        func_8000cab4(&modelView, &viewToModel, obj, view, 0);
    }
    return 1;
}
