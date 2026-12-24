#include "types.h"

typedef struct HalNode {
    struct HalNode *next;
    struct HalNode *prev;
} HalNode;

typedef struct HalView {
    HalNode *root;
} HalView;

extern s32 func_80035cac();
extern s32 ovl2_D_800a19e0;
extern HalNode ovl2_D_800a1a90;
extern u16 D_80121772;
extern u16 D_8012a130[];

void ovl2_func_800980b4(HalView *view) {
    func_80035cac(D_8012a130[3], 4, &ovl2_D_800a19e0);
    func_80035cac(D_8012a130[4], 4, &ovl2_D_800a19e0);
    func_80035cac(D_8012a130[6], 4, &ovl2_D_800a19e0);
    func_80035cac(D_8012a130[8], 4, &ovl2_D_800a19e0);
    func_80035cac(D_8012a130[10], 4, &ovl2_D_800a19e0);
    func_80035cac(D_8012a130[7], 4, &ovl2_D_800a19e0);
    func_80035cac(D_80121772, 4, &ovl2_D_800a19e0);
    do {
        ovl2_D_800a1a90.next = view->root;
        if (ovl2_D_800a1a90.next != NULL) {
            ovl2_D_800a1a90.next->prev = &ovl2_D_800a1a90;
        }
        ovl2_D_800a1a90.prev = NULL;
        view->root = &ovl2_D_800a1a90;
    } while (0);
}
