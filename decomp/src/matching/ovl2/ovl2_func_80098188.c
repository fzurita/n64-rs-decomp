/* @rodata_f32 0x3df00000=ovl2_D_80096250 0x41dac000=ovl2_D_80096254 */
#include "types.h"

typedef struct HalNode {
    struct HalNode *next;
    struct HalNode *prev;
} HalNode;

typedef struct {
    HalNode *root;
    s32 unk_4;
    void *bitmaps;
    void *backBitmaps;
    u8 pad[0x14];
    f32 zNear;
    f32 zFar;
} HalView;

typedef struct {
    u8 pad[0xC];
    HalNode draw;
} ModelInst;

typedef struct {
    ModelInst *p;
} ModelInstSlot;

extern u32 func_80011394();
extern s32 func_800127ac();
extern s32 func_80012998();
extern void func_800129b4();
extern s32 func_800129c4();
extern s32 func_800129d4();
extern s32 func_800129e4();
extern void func_8004d3c8();
extern void *func_80058ea8();
extern u8 ovl2_D_800a1990;
extern HalNode *ovl2_D_800a19a0[4];
extern s32 ovl2_D_800a19b0;
extern void *ovl2_D_800a1adc;
extern void *ovl2_D_800a1ae0;
extern u8 ovl2_D_800a1af4;
extern ModelInstSlot ovl2_D_800a1af8;
extern u8 ovl2_D_800a1afd;
extern u8 D_801279e8[];

void ovl2_func_80098188(HalView *v, u8 flag) {
    HalNode *savedList;

    if (ovl2_D_800a1990 > 0) {
        func_80012998(0, 0, 0);
        func_800129e4(NULL);
        func_800129b4(1);
        v->root = NULL;
        v->bitmaps = NULL;
        v->backBitmaps = NULL;
        func_8004d3c8(v);
        func_80011394(v);
        ovl2_D_800a1990--;
        return;
    }
    if (flag != 0x13) {
        if (flag == 10) {
            func_800129b4(0);
        } else if (ovl2_D_800a19b0 == 0) {
            func_800129b4(0);
        } else {
            func_800129e4(&ovl2_D_800a19b0);
            func_800129b4(1);
        }
    } else {
        func_800129b4(1);
    }
    savedList = v->root;
    v->root = ovl2_D_800a19a0[0];
    v->bitmaps = NULL;
    v->backBitmaps = func_80058ea8(ovl2_D_800a1ae0);
    func_80012998(D_801279e8[0], D_801279e8[1], D_801279e8[2]);
    func_80011394(v);
    func_800127ac();
    func_800129b4(0);
    v->backBitmaps = NULL;
    v->root = ovl2_D_800a19a0[1];
    if (ovl2_D_800a1afd != 0) {
        v->root = v->root->next;
    }
    func_80011394(v);
    func_800127ac();
    v->root = savedList;
    v->bitmaps = func_80058ea8(ovl2_D_800a1adc);
    func_8004d3c8(v);
    func_80011394(v);
    if (ovl2_D_800a1af8.p != NULL && ovl2_D_800a1af4 != 0) {
        f32 saveA;
        f32 saveB;
        ModelInst *ywing;

        func_800127ac();
        func_80011394(v);
        saveA = v->zNear;
        saveB = v->zFar;
        v->zNear = 0.1171875f;
        v->zFar = 27.34375f;
        func_800129b4(1);
        func_800129d4(0);
        func_800129c4(1);
        func_800129e4(NULL);
        v->root = NULL;
        ywing = ovl2_D_800a1af8.p;
        do {
            ywing->draw.next = v->root;
            if (ywing->draw.next != NULL) {
                ywing->draw.next->prev = &ywing->draw;
            }
            ywing->draw.prev = NULL;
            v->root = &ywing->draw;
        } while (0);
        func_80011394(v);
        func_800129d4(1);
        func_800129b4(0);
        v->zNear = saveA;
        v->zFar = saveB;
    }
}
