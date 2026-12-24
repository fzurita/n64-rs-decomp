/* @rodata_f32 0x3d4ccccd=ovl1_D_80099600 0x3df5c28f=ovl1_D_80099604 0x3de147ae=ovl1_D_80099608 0x42340000=ovl1_D_8009960c 0x40200000=ovl1_D_80099610 0x420c0000=ovl1_D_80099614 0x40900000=ovl1_D_80099618 */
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

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u8 pad08[0x14];
    HalMatrix mtx;
} Node;

typedef struct {
    Node *root;
} HalView;

extern u32 func_80011394(HalView *);
extern s32 func_800127ac(void);
extern s32 func_80017e4c(HalMatrix *, f32, f32, f32);
extern s32 func_80017edc(HalMatrix *, f32);
extern s32 func_80017f78(HalMatrix *, f32);
extern s32 func_800180f0(HalMatrix *, f32, f32, f32);
extern f32 func_8002b2e0(f32);
extern s32 sprintf(char *, void *, ...);
extern Node *func_80050c98(s32, char *, s32);
extern s32 ovl1_D_800995f4;
extern f32 ovl1_D_800c0864;
extern s32 ovl1_D_800c08f0;

void ovl1_func_800b033c(HalView *view, f32 alpha) {
    char name[16];
    HalMatrix mtx;
    u8 i;

    func_80011394(view);
    func_800127ac();
    view->root = NULL;
    if (alpha > 0.05f) {
        func_800180f0(&mtx, alpha * 0.12f, alpha * 0.11f, alpha * 0.12f);
        func_80017edc(&mtx, (func_8002b2e0(ovl1_D_800c0864 / 45.0f) * 2.0f) + 2.5f);
        func_80017f78(&mtx, func_8002b2e0(ovl1_D_800c0864 / 35.0f) * 4.5f);
        func_80017e4c(&mtx, 0.0f, 0.1f, 2.41421008f);
        for (i = 0; i < 2; i++) {
            Node *node;
            sprintf(name, &ovl1_D_800995f4, 1 - i);
            node = func_80050c98(ovl1_D_800c08f0, name, 0);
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
        func_80011394(view);
        func_800127ac();
        view->root = NULL;
        for (i = 0; i < 2; i++) {
            Node *node;
            sprintf(name, &ovl1_D_800995f4, 3 - i);
            node = func_80050c98(ovl1_D_800c08f0, name, 0);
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
