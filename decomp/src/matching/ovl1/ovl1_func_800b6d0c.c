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

typedef struct {
    s32 pad[2];
    SubNode *node;
} NodeMid;

typedef struct {
    u8 pad[0x10];
    NodeMid *mid;
} NodeOuter;

extern s32 sprintf(char *, void *, ...);
extern void func_8004dcec(void *, s32, s32, s32);
extern s32 func_8004e714(void *);
extern NodeOuter *func_80050c98(s32, char *, s32);
extern void func_80050dc0(s32, s32, s32, s32);
extern void func_80050e04(SubNode *, u16, u16);
extern s32 ovl1_func_800b01e8(s32, s32);
extern s32 ovl1_D_800995f4;
extern s32 ovl1_D_80099b30;
extern s32 ovl1_D_80099b48;
extern s32 ovl1_D_800c08ec;
extern u16 ovl1_D_800c125c;
extern SubNode *ovl1_D_800c1610[];

void ovl1_func_800b6d0c(void) {
    char buf[16];
    u8 i;

    func_8004dcec(&ovl1_D_80099b30, 0, 0, 0);
    ovl1_D_800c08ec = func_8004e714(&ovl1_D_80099b48);
    func_80050dc0(ovl1_D_800c08ec, 0, 0x01060000, 0);
    for (i = 0; i < 3; i++) {
        sprintf(buf, &ovl1_D_800995f4, i);
        ovl1_D_800c1610[i] = func_80050c98(ovl1_D_800c08ec, buf, 0)->mid->node;
        ovl1_D_800c1610[i]->flags &= ~8;
        func_80050e04(ovl1_D_800c1610[i], 0xFFFF, ovl1_D_800c125c);
    }
    ovl1_func_800b01e8(0, 1);
}
