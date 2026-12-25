/* @rodata_f32 0x41300000=ovl1_D_800969a0 0x3f800000=ovl1_D_800969a4,ovl1_D_800969b8 0x3e000000=ovl1_D_800969a8,ovl1_D_800969e4 0x42c80000=ovl1_D_800969ac 0x431b0000=ovl1_D_800969b0 0x4f000000=ovl1_D_800969b4,ovl1_D_800969d8 0x40800000=ovl1_D_800969bc 0x3c800000=ovl1_D_800969c0 0x40200000=ovl1_D_800969c4 0x3f666666=ovl1_D_800969c8 0x3dcccccd=ovl1_D_800969cc,ovl1_D_800969e0 0x3fa66666=ovl1_D_800969d0 0x42200000=ovl1_D_800969d4 0x41000000=ovl1_D_800969dc 0x42be0000=ovl1_D_800969e8 */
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

typedef struct Quat {
    f32 x, y, z, w;
} Quat;

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct BridgeIcon {
    ListNode node;
    u8 pad08[0x14];
    u8 local[0x3C];
    u32 flags;
    u8 pad5C[0x7B];
    u8 alpha;
    u8 padD8[0x24];
} BridgeIcon;

typedef struct Angles3 {
    f32 v[3];
} Angles3;

typedef struct Spots3 {
    Vec3 v[3];
} Spots3;

extern s32 func_80003b60(void);
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017f78(void *, f32);
extern void func_80018014(void *, f32);
extern void func_800180f0(void *, f32, f32, f32);
extern void func_800183d4(Quat *, Vec3 *, f32);
extern void func_80018768(void *, Quat *);
extern f32 func_8002b2e0(f32);
extern f32 func_8005ad34(f32);

extern const Angles3 ovl1_D_80096964;
extern const Spots3 ovl1_D_80096970;
extern const Vec3 ovl1_D_80096994;

extern f32 ovl1_D_800bee40;
extern f32 ovl1_D_800bee50;
extern f32 ovl1_D_800bee78;
extern ListNode *ovl1_D_800befe0;
extern BridgeIcon ovl1_D_800bf320[7];

#define Bridge_QueueIcon(idx) \
    ovl1_D_800bf320[idx].flags |= 0x20; \
    do { \
        ListNode *n = &ovl1_D_800bf320[idx].node; \
        n->next = ovl1_D_800befe0; \
        if (n->next != NULL) { \
            n->next->prev = n; \
        } \
        n->prev = NULL; \
        ovl1_D_800befe0 = n; \
    } while (0)

void ovl1_func_800a11d0(void) {
    f32 angles[3] = {-67.0f, 9.37f, 82.82f};
    Vec3 spots[3] = {{-11.31f, 3.39f, 4.71f}, {-1.47f, 3.39f, -12.15f}, {12.27f, 3.39f, 1.59f}};
    Vec3 upv = {0.0f, 1.0f, 0.0f};
    Vec3 dir;
    Vec3 axis;
    Quat q;
    u8 i;

    func_800180f0(ovl1_D_800bf320[0].local, func_8005ad34(ovl1_D_800bee50) * 11.0f + 1.0f, 4.0f, 8.0f);
    func_80017f78(ovl1_D_800bf320[0].local, ovl1_D_800bee40);
    func_80017e4c(ovl1_D_800bf320[0].local, 0.0f, 5.8f, 0.0f);
    ovl1_D_800bf320[0].alpha = (u8)(u32)(func_8002b2e0(ovl1_D_800bee78 / 8.0f) * 100.0f + 155.0f);
    Bridge_QueueIcon(0);

    for (i = 1; i < 4; i++) {
        func_800180f0(ovl1_D_800bf320[i].local, 0.2f,
            ((1.0f - ovl1_D_800bee50) * 4.0f + 2.5f) + (f32)(func_80003b60() & 0x1F) / 64.0f, 8.0f);
        func_80018014(ovl1_D_800bf320[i].local,
            ((ovl1_D_800bee50 * 0.9f + 0.1f) * (f32)((func_80003b60() & 0x7F) - 0x40)) / 1.3f);
        func_80017f78(ovl1_D_800bf320[i].local, ovl1_D_800bee40);
        func_80017e4c(ovl1_D_800bf320[i].local, 0.0f, 5.8f, 0.0f);
        Bridge_QueueIcon(i);
    }

    for (i = 4; i < 7; i++) {
        f32 s = ovl1_D_800bee50 * 8.0f + 0.1f;
        s32 idx;

        func_800180f0(ovl1_D_800bf320[i].local, s, s, s);
        idx = i - 4;
        func_80017f78(ovl1_D_800bf320[i].local, angles[idx]);
        dir.x = -(spots - 4)[i].x;
        dir.y = -(spots - 4)[i].y;
        dir.z = -(spots - 4)[i].z;
        func_80013f98(&axis, &dir, &upv);
        func_800183d4(&q, &axis, 40.0f);
        func_80018768(ovl1_D_800bf320[i].local, &q);
        func_80017e4c(ovl1_D_800bf320[i].local, spots[idx].x, spots[idx].y, spots[idx].z);
        ovl1_D_800bf320[i].alpha = (u8)(u32)(func_8002b2e0(ovl1_D_800bee78 / 8.0f) * 40.0f + 95.0f);
        Bridge_QueueIcon(i);
    }
}
