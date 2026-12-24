/* @rodata_f32 0x3f800000=ovl1_D_8009a0d4 0x3f8ccccd=ovl1_D_8009a0d8 0x40490fdb=ovl1_D_8009a0dc 0x43340000=ovl1_D_8009a0e0 0x3fa66666=ovl1_D_8009a0e4 0x3ecccccd=ovl1_D_8009a0e8 0x3dcccccd=ovl1_D_8009a0ec,ovl1_D_8009a118 0x41000000=ovl1_D_8009a0f0 0x41700000=ovl1_D_8009a0f4 0x42e60000=ovl1_D_8009a0f8 0x41f00000=ovl1_D_8009a0fc 0x3d4ccccd=ovl1_D_8009a100 0x3e4ccccd=ovl1_D_8009a104 0x41200000=ovl1_D_8009a108 0x40a00000=ovl1_D_8009a10c 0x3f000000=ovl1_D_8009a110 0x40200000=ovl1_D_8009a114 */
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
} Node;

typedef struct {
    u8 pad0[0xC];
    Node node;
    u8 pad14[0x14];
    HalMatrix mtx;
} ModelInst;

typedef struct {
    s16 f00;
    s16 count;
} GlowObj;

typedef struct {
    u8 state;
    u8 idx;
    u8 pad02[2];
    f32 timer;
    f32 alpha;
    f32 rot;
    ModelInst *inst;
    GlowObj *glow;
    u8 anim[8];
} EndingRec;

typedef struct {
    s32 f00;
    char *name;
    f32 scale;
    f32 y;
} EndingModel;

typedef struct {
    Node *root;
} HalView;

typedef struct {
    HalView *view;
    s32 *ptrs[4];
    u8 pad14[4];
    Vec3 camPos;
    u8 pad24[0x24];
    void *obj;
} EndingDraw;

typedef struct {
    void *f00;
    void *f04;
    void *f08;
    void *f0C;
    void *obj;
    s32 f14;
    s32 pad18;
    HalMatrix local;
} EndingNode;

typedef struct {
    void *f00;
    void *f04;
    void *f08;
    s32 flags;
    void *f10;
    s32 f14;
    s32 f18;
    s32 pad1C;
    s32 f20;
} EndingObj;

extern void func_8000227c(void *);
extern s32 func_80003b60(void);
extern s32 func_80007e08(void *, char *);
extern s32 func_80012900(EndingObj *);
extern void func_80017e0c(HalMatrix *);
extern s32 func_80017e4c(HalMatrix *, f32, f32, f32);
extern s32 func_80017edc(HalMatrix *, f32);
extern s32 func_80017f78(HalMatrix *, f32);
extern s32 func_80018014(HalMatrix *, f32);
extern s32 func_800180b0(HalMatrix *, f32, f32, f32);
extern s32 func_800180f0(HalMatrix *, f32, f32, f32);
extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
extern s32 func_8004b780(GlowObj *, Vec3 *, f32);
extern GlowObj *func_8004bd04(ModelInst *);
extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern s32 func_80050c98(ModelInst *, void *, s32 *);
extern void func_80051578(Vec3 *, HalMatrix *);
extern f32 func_8005ad34(f32);
extern s32 func_80065e08(void *, ModelInst *);
extern void func_80066428(void *, ModelInst *, EndingDraw *);
extern s32 func_800676e0(void *, ModelInst *, f32);
extern u32 func_8006eaa0(s32);
extern s32 ovl1_func_8009f89c(s32, s32, s32, s32, f32);
extern s32 ovl1_D_80099038;
extern s32 ovl1_D_8009a0bc;
extern s32 ovl1_D_8009a0c8;
extern EndingModel ovl1_D_800be598[];
extern f32 ovl1_D_800c0864;
extern EndingDraw ovl1_D_800c1630;
extern EndingObj ovl1_D_800c1680;
extern EndingNode ovl1_D_800c16e0;
extern s32 ovl1_D_800c1730[4];

void ovl1_func_800baf08(HalView *view, EndingRec *rec, f32 fade, f32 dt) {
    HalMatrix mtx;
    u8 i;

    for (i = 0; i < 4; i++) {
        ovl1_D_800c1730[i] = 0;
        ovl1_D_800c1630.ptrs[i] = &ovl1_D_800c1730[i];
    }
    ovl1_D_800c1630.view = view;
    ovl1_D_800c1630.obj = &ovl1_D_800c1680;
    func_80017e0c(&mtx);
    func_80051578(&ovl1_D_800c1630.camPos, &mtx);
    ovl1_D_800c16e0.f0C = NULL;
    ovl1_D_800c16e0.f08 = NULL;
    ovl1_D_800c16e0.f04 = NULL;
    ovl1_D_800c16e0.f00 = NULL;
    ovl1_D_800c16e0.f14 = 0;
    ovl1_D_800c16e0.obj = &ovl1_D_800c1680;
    func_800180b0(&ovl1_D_800c16e0.local, ovl1_D_800c1630.camPos.x, ovl1_D_800c1630.camPos.y, ovl1_D_800c1630.camPos.z);
    ovl1_D_800c1680.f08 = NULL;
    ovl1_D_800c1680.f04 = NULL;
    ovl1_D_800c1680.f00 = NULL;
    ovl1_D_800c1680.flags = 0x49000000;
    ovl1_D_800c1680.f10 = NULL;
    ovl1_D_800c1680.f18 = 0;
    ovl1_D_800c1680.f14 = 0;
    ovl1_D_800c1680.f20 = 0;
    func_80012900(&ovl1_D_800c1680);
    switch (rec->state) {
    case 0:
        rec->alpha += dt;
        if (rec->alpha > 1.0f) {
            rec->alpha = 1.0f;
            rec->state = 1;
        }
        break;
    case 1:
        if (rec->glow != NULL) {
            Vec3 pos;
            pos.x = func_80025000((ovl1_D_800c0864 * 1.1f * 3.1415927f) / 180.0f) * 0.4f;
            pos.y = func_8002b2e0((ovl1_D_800c0864 * 1.3f * 3.1415927f) / 180.0f) * 0.4f;
            pos.z = (func_8002b2e0((ovl1_D_800c0864 * 3.1415927f) / 180.0f) * 0.1f) + 8.0f;
            func_8004b780(rec->glow, &pos, 3.0f);
        }
        if (rec->anim[0] != 0xFF) {
            func_800676e0(rec->anim, rec->inst, dt);
            func_80066428(rec->anim, rec->inst, &ovl1_D_800c1630);
        }
        rec->timer += dt;
        if ((rec->timer > 15.0f) || (func_8006eaa0(0) & 0x2000)) {
            rec->state = 2;
        }
        break;
    case 2:
        rec->alpha -= dt;
        if (rec->alpha < 0.0f) {
            if (rec->inst != NULL) {
                func_8004f000(rec->inst);
            }
            if (rec->glow != NULL) {
                func_8000227c(rec->glow);
                rec->glow = NULL;
            }
            rec->idx += (func_80003b60() & 1) + 1;
            rec->idx %= 18;
            rec->inst = func_8004e714(ovl1_D_800be598[rec->idx].name);
            rec->glow = func_8004bd04(rec->inst);
            if (rec->glow->count < 0) {
                func_8000227c(rec->glow);
                rec->glow = NULL;
            }
            func_80065e08(rec->anim, rec->inst);
            if (func_80007e08(&ovl1_D_80099038, ovl1_D_800be598[rec->idx].name) == 0) {
                s32 sp58, sp5C;
                s32 a = func_80050c98(rec->inst, &ovl1_D_8009a0bc, &sp58);
                s32 b = func_80050c98(rec->inst, &ovl1_D_8009a0c8, &sp5C);
                ovl1_func_8009f89c(a, b, sp58, sp5C, 115.0f);
            }
            rec->alpha = 0.0f;
            rec->timer = 0.0f;
            rec->state = 0;
        }
        break;
    }
    rec->rot += dt * 30.0f;
    if ((rec->alpha * fade) > 0.05f) {
        f32 sc = ovl1_D_800be598[rec->idx].scale * func_8005ad34(rec->alpha) * 0.2f * fade;
        HalMatrix *m = &rec->inst->mtx;
        func_800180f0(m, sc, sc, sc);
        func_80017f78(m, rec->rot);
        func_80017edc(m, (func_8002b2e0(ovl1_D_800c0864) * 10.0f) + 5.0f);
        func_80018014(m, func_8002b2e0(ovl1_D_800c0864 * 0.5f) * 2.5f);
        func_80017e4c(m, 0.0f, ovl1_D_800be598[rec->idx].y + 0.1f, 7.0f);
        if ((rec->inst->node.next = view->root) != NULL) {
            rec->inst->node.next->prev = &rec->inst->node;
        }
        rec->inst->node.prev = NULL;
        view->root = &rec->inst->node;
    }
}
