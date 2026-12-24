/* @rodata_f32 0x3d4ccccd=ovl1_D_80099648 0x42340000=ovl1_D_8009964c 0x3f8ccccd=ovl1_D_80099650 0x40490fdb=ovl1_D_80099654 0x43340000=ovl1_D_80099658 0x3fa66666=ovl1_D_8009965c 0x3ecccccd=ovl1_D_80099660 0x3dcccccd=ovl1_D_80099664 0x41000000=ovl1_D_80099668 0x3fd33333=ovl1_D_8009966c 0x3f89999a=ovl1_D_80099670 0x421c0000=ovl1_D_80099674 0x42860000=ovl1_D_80099678 0x40200000=ovl1_D_8009967c 0x3f99999a=ovl1_D_80099680 0x423c0000=ovl1_D_80099684 0x42540000=ovl1_D_80099688 0x43b40000=ovl1_D_8009968c */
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

typedef struct View {
    ListNode *root;
    void *light;
} View;

typedef struct ModelInst {
    u8 pad00[0xC];
    ListNode node;
    u8 pad14[0x14];
    u8 mtx[0x30];
} ModelInst;

typedef struct LightDef {
    u8 pad00[0x70];
    Vec3 dir;
} LightDef;

extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017edc(void *, f32);
extern void func_80017f78(void *, f32);
extern void func_80018014(void *, f32);
extern void func_800180f0(void *, f32, f32, f32);
extern void func_800188d0(Vec3 *);
extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
extern void func_8004ada0(void *, void *, Vec3 *);
extern void func_80050dc0(ModelInst *, s32, s32, s32);
extern f32 func_8005ad34(f32);

extern LightDef ovl1_D_800be04c;
extern ModelInst *ovl1_D_800c08e0[];
extern void **ovl1_D_800c1600;

void ovl1_func_800b07f8(View *view, f32 fade, f32 t) {
    Vec3 pos;

    if (fade > 0.05f) {
        f32 a = t / 45.0f;
        f32 sc;

        ovl1_D_800be04c.dir.x = func_8002b2e0(a);
        ovl1_D_800be04c.dir.y = func_80025000(a);
        ovl1_D_800be04c.dir.z = 0.0f;
        func_800188d0(&ovl1_D_800be04c.dir);

        pos.x = func_80025000(((t * 1.1f) * 3.1415927f) / 180.0f) * 0.4f;
        pos.y = func_8002b2e0(((t * 1.3f) * 3.1415927f) / 180.0f) * 0.4f;
        pos.z = (func_8002b2e0((t * 3.1415927f) / 180.0f) * 0.1f) + 8.0f;
        func_8004ada0(*ovl1_D_800c1600, ovl1_D_800c08e0[0]->mtx, &pos);

        sc = (fade * 1.65f) * 1.075f;
        func_800180f0(ovl1_D_800c08e0[0]->mtx, sc, sc, sc);
        func_80017edc(ovl1_D_800c08e0[0]->mtx, ((func_8002b2e0(t / 39.0f) * 2.5f) + 180.0f) + (func_8002b2e0(t / 67.0f) * 1.2f));
        func_80017f78(ovl1_D_800c08e0[0]->mtx, (func_8002b2e0(t / 47.0f) * 2.5f) + (func_8002b2e0(t / 53.0f) * 1.1f));
        func_80018014(ovl1_D_800c08e0[0]->mtx, (func_8005ad34(fade) * 360.0f) + 180.0f);
        func_80017e4c(ovl1_D_800c08e0[0]->mtx, 0.0f, -0.099999994f, 15.0f);
        view->light = &ovl1_D_800be04c;
        func_80050dc0(ovl1_D_800c08e0[0], 0, 0x20, 0x100000);

        if ((ovl1_D_800c08e0[0]->node.next = view->root) != NULL) {
            ovl1_D_800c08e0[0]->node.next->prev = &ovl1_D_800c08e0[0]->node;
        }
        ovl1_D_800c08e0[0]->node.prev = NULL;
        view->root = &ovl1_D_800c08e0[0]->node;
    }
}
