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

typedef struct HalMatrix {
    f32 m[12];
} HalMatrix;
typedef struct Light {
    struct Light *next;
} Light;
typedef struct DrawObj {
    struct DrawObj *next;
} DrawObj;
typedef struct SceneNode {
    struct SceneNode *next;
    u8 pad4[8];
    struct SceneNode *child;
    DrawObj *objs;
    u8 pad14[8];
    HalMatrix mtx;
} SceneNode;
typedef struct ViewCtx {
    u32 f0;
    Light *lights;
} ViewCtx;
extern void func_8000b4c8(Light *, HalMatrix *);
extern u8 func_8000fee8(HalMatrix *, HalMatrix *, DrawObj *, ViewCtx *);
extern void func_800137d0(s32, HalMatrix *);
extern void func_80013c14(HalMatrix *, HalMatrix *, HalMatrix *);
extern void func_8001700c(HalMatrix *, HalMatrix *);
extern HalMatrix D_801046e0;
extern DrawObj *D_80104710;
extern Light *D_80104714;
extern s32 D_8010f854;
u8 func_80010234(SceneNode *node, HalMatrix *parent_mtx, HalMatrix *parent_inv, ViewCtx *view) {
    HalMatrix cur_mtx;
    HalMatrix cur_inv;
    u8 ok = 1;
    do {
        func_80013c14(parent_mtx, &node->mtx, &cur_mtx);
        if (parent_inv != NULL) {
            func_8001700c(&D_801046e0, &node->mtx);
            func_80013c14(&D_801046e0, parent_inv, &cur_inv);
        } else {
            func_8001700c(&cur_inv, &node->mtx);
        }
        if (node->objs != NULL) {
            func_800137d0(D_8010f854, &cur_mtx);
            D_80104714 = view->lights;
            while (D_80104714 != NULL) {
                func_8000b4c8(D_80104714, &cur_inv);
                D_80104714 = D_80104714->next;
            }
            D_80104710 = node->objs;
            while (D_80104710 != NULL && ok) {
                ok = func_8000fee8(&cur_mtx, &cur_inv, D_80104710, view);
                D_80104710 = D_80104710->next;
            }
            D_8010f854 += 0x40;
        }
        if (node->child != NULL && ok) {
            ok = func_80010234(node->child, &cur_mtx, &cur_inv, view);
        }
        node = node->next;
    } while (node != NULL && ok);
    return ok;
}
