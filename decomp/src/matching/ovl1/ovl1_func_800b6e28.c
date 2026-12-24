/* @rodata_f32 0x3d4ccccd=ovl1_D_80099b50 0x42340000=ovl1_D_80099b54 0x3f000000=ovl1_D_80099b58 0x3f8ccccd=ovl1_D_80099b5c 0x40490fdb=ovl1_D_80099b60 0x43340000=ovl1_D_80099b64 0x3fa66666=ovl1_D_80099b68 0x3f666666=ovl1_D_80099b6c 0x3f4ccccd=ovl1_D_80099b70 0x40c00000=ovl1_D_80099b74 0x40200000=ovl1_D_80099b78 0x3f800000=ovl1_D_80099b7c 0x3fc51eb8=ovl1_D_80099b80 0x3fb33333=ovl1_D_80099b84 0x41e80000=ovl1_D_80099b88 0x42140000=ovl1_D_80099b8c 0x43b40000=ovl1_D_80099b90 */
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
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 m[12];
} HalMatrix;

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u8 pad08[0x14];
    HalMatrix mtx;
} Node;

typedef struct {
    u8 pad0[0x18];
    Vec3 dir;
    u8 pad24[0x34];
} HalLight;

typedef struct {
    Node *root;
    HalLight *lights;
} HalView;

typedef struct {
    u8 pad0[0x28];
    HalMatrix mtx;
} ModelInst;

extern s32 func_80017e4c(HalMatrix *, f32, f32, f32);
extern s32 func_80017e80(HalMatrix *, f32, f32, f32);
extern s32 func_80017edc(HalMatrix *, f32);
extern s32 func_80017f78(HalMatrix *, f32);
extern s32 func_80018014(HalMatrix *, f32);
extern s32 func_800180f0(HalMatrix *, f32, f32, f32);
extern f32 func_800188d0(Vec3 *);
extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
extern s32 sprintf(char *, void *, ...);
extern Node *func_80050c98(ModelInst *, char *, s32);
extern void func_80050dc0(ModelInst *, s32, s32, s32);
extern f32 func_8005ad34(f32);
extern s32 ovl1_func_800b92f0(s32, HalMatrix *, Vec3 *, f32);
extern s32 ovl1_D_800995f4;
extern HalLight ovl1_D_800be104[2];
extern ModelInst *ovl1_D_800c08ec;
extern s32 ovl1_D_800c1610[3];

void ovl1_func_800b6e28(HalView *view, f32 alpha, f32 t, f32 phase) {
    char name[16];
    Vec3 pos;
    HalMatrix mtx;
    f32 s;
    u8 i;

    if (alpha > 0.05f) {
        ovl1_D_800be104[0].dir.z = 0.5f;
        ovl1_D_800be104[1].dir.x = func_8002b2e0(t / 45.0f);
        ovl1_D_800be104[1].dir.y = func_80025000(t / 45.0f);
        ovl1_D_800be104[1].dir.z = 0.5f;
        func_800188d0(&ovl1_D_800be104[0].dir);
        func_800188d0(&ovl1_D_800be104[1].dir);
        view->lights = ovl1_D_800be104;
        func_80050dc0(ovl1_D_800c08ec, 0, 0x20, 0x100000);
        pos.x = func_80025000((t * 1.1f * 3.1415927f) / 180.0f) * 0.9f;
        pos.y = func_8002b2e0((t * 1.3f * 3.1415927f) / 180.0f) * 0.8f;
        pos.z = (func_8002b2e0((t * 3.1415927f) / 180.0f) * 0.5f) + 6.0f;
        ovl1_func_800b92f0(ovl1_D_800c1610[0], &ovl1_D_800c08ec->mtx, &pos, 0.5f);
        ovl1_func_800b92f0(ovl1_D_800c1610[1], &ovl1_D_800c08ec->mtx, &pos, 2.5f);
        ovl1_func_800b92f0(ovl1_D_800c1610[2], &ovl1_D_800c08ec->mtx, &pos, 1.0f);
        func_800180f0(&mtx, alpha * 1.54f, alpha * 1.54f, alpha * 1.54f);
        s = func_8005ad34(phase);
        if (s > 0.5f) {
            s = 1.0f - s;
        }
        s = 1.0f - (s / 1.4f);
        func_80017e80(&mtx, s, s, s);
        func_80017edc(&mtx, (func_8002b2e0(t / 29.0f) * 2.5f) + 180.0f);
        func_80017f78(&mtx, func_8002b2e0(t / 37.0f) * 2.5f);
        func_80018014(&mtx, (func_8005ad34(alpha) * 360.0f) + 180.0f);
        func_80018014(&mtx, func_8005ad34(phase) * 360.0f);
        func_80017e4c(&mtx, 0.0f, 0.0f, 15.0f);
        for (i = 0; i < 3; i++) {
            Node *node;
            sprintf(name, &ovl1_D_800995f4, 2 - i);
            node = func_80050c98(ovl1_D_800c08ec, name, 0);
            node->mtx = mtx;
            do {
            node->next = view->root;
            if (node->next != NULL) {
                node->next->prev = node;
            }
            node->prev = NULL;
            view->root = node;
            } while (0);
        }
    }
}
