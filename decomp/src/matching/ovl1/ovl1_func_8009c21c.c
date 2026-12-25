/* @rodata_f32 0x4f000000=ovl1_D_800965c8 0x41d00000=ovl1_D_800965cc 0x40566668=ovl1_D_800965d0 0x43000000=ovl1_D_800965d4 0x43020000=ovl1_D_800965d8 0x41eacccd=ovl1_D_800965dc 0x43340000=ovl1_D_800965e0 0x40200000=ovl1_D_800965e4 0x3eb33333=ovl1_D_800965e8 */
extern float fabsf(float);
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

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct ModelDef {
    u8 pad00[0x5C];
    Vec3 minB;
    Vec3 maxB;
} ModelDef;

typedef struct ModelInst {
    ModelDef *def;
} ModelInst;

typedef struct HangarObj {
    u32 f00;
    ModelInst *inst;
    u32 f08;
    Vec3 pos;
    Vec3 rot;
    u8 pad24[0x1C];
    u16 flags;
    u16 pad42;
    u32 f44;
    ListNode node;
    u8 pad50[0x14];
    u8 mtx[0x8C];
    u8 shadow[0x188];
} HangarObj;

typedef struct View {
    ListNode *root;
} View;

extern u8 func_8001780c(View *, s32, Vec3 *, f32, void *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017edc(void *, f32);
extern void func_80017f78(void *, f32);
extern void func_80018014(void *, f32);
extern void func_800180f0(void *, f32, f32, f32);
extern u8 func_8005a8d4(View *, void *, Vec3 *, Vec3 *, s32, s32);
extern void ovl1_func_8009fb48(void *, u8);

extern u8 ovl1_D_800bd738[];
extern u8 ovl1_D_800bd858[8];
extern f32 ovl1_D_800bd86c[8][3];
extern View ovl1_D_800be9d0[];
extern u8 ovl1_D_800bea2e;
extern u8 ovl1_D_800bea2f;
extern f32 ovl1_D_800bed80[8];
extern u16 ovl1_D_800beda2;
extern HangarObj *ovl1_D_800bedbc;

void ovl1_func_8009c21c(void) {
    Vec3 pos;
    u8 scratch[8];
    f32 sx;
    f32 sz;
    u8 i;

    for (i = 0; i < 8; i++) {
        u8 idx = ovl1_D_800bd858[i];
        ListNode *n = &ovl1_D_800bedbc[idx].node;
        void *mtx;
        f32 rad;

        pos = ovl1_D_800bedbc[idx].pos;
        if (ovl1_D_800bed80[i] != pos.y) {
            ovl1_func_8009fb48(ovl1_D_800bedbc[idx].shadow, (u8)((((pos.y - 26.0f) / 3.3500004f) * 128.0f) + 130.0f));
            ovl1_D_800bed80[i] = pos.y;
        }
        sx = ovl1_D_800bd86c[i][0];
        sz = ovl1_D_800bd86c[i][2];
        pos.y = 29.35f;
        mtx = (u8 *)n + 0x1C;
        func_800180f0(mtx, sx, 1.0f, sz);
        func_80018014(mtx, -ovl1_D_800bedbc[idx].rot.z);
        func_80017f78(mtx, ovl1_D_800bedbc[idx].rot.y + 180.0f);
        func_80017e4c(mtx, pos.x, pos.y, pos.z);
        if (func_8001780c(ovl1_D_800be9d0, 0, &pos, (sx > sz) ? sx : sz, scratch)) {
            u8 kind = ovl1_D_800bd738[idx];
            if ((kind != 6 || ovl1_D_800bea2e != 0) && (kind != 8 || ovl1_D_800bea2f != 0)) {
                ListNode *prev = ovl1_D_800be9d0[0].root;
                n->next = prev;
                if (prev != NULL) {
                    prev->prev = n;
                }
                n->prev = NULL;
                ovl1_D_800be9d0[0].root = n;
            }
        }
    }

    for (i = 0; i < ovl1_D_800beda2; i++) {
        if (ovl1_D_800bedbc[i].flags & 0xC0) {
            HangarObj *obj;
            ModelDef *def;
            ListNode *n;
            void *mtx;

            pos = ovl1_D_800bedbc[i].pos;
            def = ovl1_D_800bedbc[i].inst->def;
            obj = &ovl1_D_800bedbc[i];
            sx = fabsf(def->maxB.x - def->minB.x);
            sz = fabsf(def->maxB.z - def->minB.z);
            n = &obj->node;
            if (obj->flags & 0x100) {
                sx *= 2.5f;
                sz *= 2.5f;
            }
            if (obj->flags & 0x1000) {
                sx *= 0.35f;
                sz *= 0.35f;
            }
            mtx = obj->mtx;
            func_800180f0(mtx, sx, 1.0f, sz);
            func_80017edc(mtx, ovl1_D_800bedbc[i].rot.x);
            func_80017f78(mtx, ovl1_D_800bedbc[i].rot.y);
            func_80018014(mtx, ovl1_D_800bedbc[i].rot.z);
            func_80017e4c(mtx, pos.x, 29.35f, pos.z);
            if (func_8005a8d4(ovl1_D_800be9d0, mtx, &ovl1_D_800bedbc[i].inst->def->minB, &ovl1_D_800bedbc[i].inst->def->maxB, 0, 0)) {
                ListNode *prev = ovl1_D_800be9d0[0].root;
                n->next = prev;
                if (prev != NULL) {
                    prev->prev = n;
                }
                n->prev = NULL;
                ovl1_D_800be9d0[0].root = n;
            }
        }
    }
}
