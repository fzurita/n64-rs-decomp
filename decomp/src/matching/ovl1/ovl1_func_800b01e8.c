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
    s32 pad[3];
    s32 flags;
} SubNode;

extern void func_8004dcec(void *, s32, s32, s32);
extern s32 func_8004e714(void *);
extern SubNode **func_80050d5c(s32, void *);
extern void func_80050dc0(s32, s32, s32, s32);
extern void func_80050e04(SubNode *, u16, u16);
extern s32 ovl1_D_800995a0;
extern s32 ovl1_D_800995b8;
extern s32 ovl1_D_800995c4;
extern s32 ovl1_D_800c08e0[];
extern u16 ovl1_D_800c125c;
extern SubNode **ovl1_D_800c1600;

void ovl1_func_800b01e8(u8 arg0, u8 arg1) {
    u8 i;
    SubNode **node;

    func_8004dcec(&ovl1_D_800995a0, 0, 0, 0);
    for (i = 0; i < (arg0 ? 3 : 1); i++) {
        ovl1_D_800c08e0[i] = func_8004e714(&ovl1_D_800995b8);
        func_80050dc0(ovl1_D_800c08e0[i], 0, 0x460008, 0);
        if (arg0 != 0) {
            func_80050dc0(ovl1_D_800c08e0[i], 0, 0x200000, 0);
        }
    }
    if (arg1 != 0) {
        node = func_80050d5c(ovl1_D_800c08e0[0], &ovl1_D_800995c4);
        (*node)->flags &= ~8;
        (*node)->flags |= 0x01000000;
        {
            SubNode *tmp = *node;
            ovl1_D_800c1600 = node;
            func_80050e04(tmp, 0xFFFF, ovl1_D_800c125c);
        }
    } else {
        ovl1_D_800c1600 = NULL;
    }
}
