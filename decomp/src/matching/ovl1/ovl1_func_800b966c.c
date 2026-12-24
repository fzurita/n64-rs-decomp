/* @rodata_f32 0x3f800000=ovl1_D_80099f08,ovl1_D_80099f18,ovl1_D_80099f20,ovl1_D_80099f30,ovl1_D_80099f38 0x40000000=ovl1_D_80099f0c 0x40400000=ovl1_D_80099f10 0x4f000000=ovl1_D_80099f14 0x437e0000=ovl1_D_80099f1c,ovl1_D_80099f24 0x41200000=ovl1_D_80099f28 0x3e99999a=ovl1_D_80099f2c 0x3f000000=ovl1_D_80099f34 0x3f733333=ovl1_D_80099f3c 0x3d4ccccd=ovl1_D_80099f40 0x3c9374bc=ovl1_D_80099f44 0x3ba3d70a=ovl1_D_80099f48 0x3f99999a=ovl1_D_80099f4c 0x42340000=ovl1_D_80099f50 0x43340000=ovl1_D_80099f54 */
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

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    u8 pad0[0xC];
    Node node;
    u8 pad14[0x14];
    s32 mtx[16];
} ModelInst;

typedef struct {
    Node *root;
    s32 f04;
    void *bitmaps;
    s32 f0C;
} HalView;

extern s32 func_80003724(void);
extern s32 func_800097c4(void);
extern s32 func_80009e3c(void);
extern void func_8000a2a4(void);
extern s32 func_8000a3a8(void);
extern u32 func_80011394(HalView *);
extern s32 func_8001277c(void);
extern void func_800166c8(s32);
extern s32 func_80017e4c(void *, f32, f32, f32);
extern s32 func_80017edc(void *, f32);
extern s32 func_80017f78(void *, f32);
extern s32 func_800180f0(void *, f32, f32, f32);
extern f32 func_8002b2e0(f32);
extern s32 func_8004dbe0(void);
extern void func_8004dcec(void *, s32, s32, s32);
extern ModelInst *func_8004e714(void *);
extern void func_80050dc0(ModelInst *, s32, s32, s32);
extern void *func_80058ea8(s32);
extern f32 func_8005ad34(f32);
extern s32 func_8006e830(void);
extern void func_800779e4(s32, u8, u8);
extern void func_8008da98(void);
extern u8 func_8008dae0(void);
extern s32 ovl1_func_800b63dc(s32, f32);
extern void ovl1_func_800b9b6c(void);
extern s32 ovl1_func_800b9c60(void);
extern f32 ovl1_func_800bd404(void);
extern s32 ovl1_D_80099ee8;
extern s32 ovl1_D_80099f00;
extern f32 ovl1_D_800c0864;
extern s32 ovl1_D_800c0868;
extern HalView ovl1_D_800c0880;
extern u8 D_80121733;

void ovl1_func_800b966c(void) {
    f32 holdTime;
    f32 alpha;
    f32 wobble;
    f32 timer;
    f32 dt;
    ModelInst *inst;
    u8 state;
    u8 done;
    u8 i;

    ovl1_func_800b9b6c();
    ovl1_func_800b9c60();
    func_8004dbe0();
    func_8004dcec(&ovl1_D_80099ee8, 0, 0, 0);
    inst = func_8004e714(&ovl1_D_80099f00);
    func_80050dc0(inst, 0, 0x30800000, 0);
    func_800166c8(0x11);
    done = 0;
    state = 0;
    alpha = 0.0f;
    wobble = 1.0f;
    timer = 0.0f;
    holdTime = 2.0f;
    ovl1_D_800c0864 = 0.0f;
    if (D_80121733 != 0) {
        holdTime = 3.0f;
    }
    while (1) {
        dt = ovl1_func_800bd404();
        func_80003724();
        func_8006e830();
        ovl1_D_800c0880.root = NULL;
        ovl1_D_800c0864 += dt;
        switch (state) {
        case 0:
            alpha += 2.0f * dt;
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
            for (i = 0; i < 14; i++) {
                func_800779e4(9, i, (u8)(u32)(alpha * 254.0f));
            }
            if (alpha == 1.0f) {
                state = 1;
            }
            break;
        case 1:
            timer += dt;
            if (timer > holdTime) {
                timer = holdTime;
                state = 2;
            }
            break;
        case 2:
            alpha -= 2.0f * dt;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            for (i = 0; i < 14; i++) {
                func_800779e4(9, i, (u8)(u32)(alpha * 254.0f));
            }
            if (alpha == 0.0f) {
                done = 1;
            }
            break;
        }
        ovl1_func_800b63dc(1, alpha);
        if ((state != 0) && (D_80121733 != 0)) {
            f32 sc = (func_8002b2e0(ovl1_D_800c0864 * 10.0f) * wobble * 0.3f) + 1.0f;
            if (ovl1_D_800c0864 > 1.0f) {
                wobble -= 2.0f * dt;
                if (wobble < 0.0f) {
                    wobble = 0.0f;
                }
            }
            if ((ovl1_D_800c0864 >= 0.5f) && (ovl1_D_800c0864 <= 1.0f)) {
                sc *= (func_8005ad34(2.0f * (ovl1_D_800c0864 - 0.5f)) * 0.95f) + 0.05f;
            }
            if (state == 2) {
                sc *= alpha;
            }
            sc *= 0.018f;
            if (sc > 0.005f) {
                Node *n;
                Node *root;
                func_800180f0(inst->mtx, sc, sc, sc);
                func_80017edc(inst->mtx, -5.0f);
                func_80017f78(inst->mtx, (func_8002b2e0(ovl1_D_800c0864 * 1.2f) * 45.0f) + 180.0f);
                func_80017e4c(inst->mtx, 0.0f, 0.56f, 2.41421008f);
                do {
                n = &inst->node;
                root = ovl1_D_800c0880.root;
                inst->node.next = root;
                if (root != NULL) {
                    root->prev = n;
                }
                inst->node.prev = NULL;
                ovl1_D_800c0880.root = n;
                } while (0);
            }
        }
        if (done == 1) {
            break;
        }
        func_8001277c();
        func_800097c4();
        ovl1_D_800c0880.bitmaps = func_80058ea8(ovl1_D_800c0868);
        ovl1_D_800c0880.f0C = 0;
        func_80011394(&ovl1_D_800c0880);
        func_80009e3c();
        func_8000a3a8();
    }
    func_8000a2a4();
    func_8008da98();
    while (!func_8008dae0()) {
    }
}
