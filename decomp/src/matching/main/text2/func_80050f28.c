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

typedef struct Node_80050f28 {
    struct Node_80050f28 *next;
    u32 unk4;
    u32 unk8;
    struct Node_80050f28 *child;
    s32 unk10;
} Node_80050f28;
extern void func_800503a4(s32, s32);
void func_80050f28(Node_80050f28 *arg0, s32 arg1) {
    while (arg0 != NULL) {
        if (arg0->unk10 != 0) {
            func_800503a4(arg0->unk10, arg1);
        }
        if (arg0->child != NULL) {
            func_80050f28(arg0->child, arg1);
        }
        arg0 = arg0->next;
    }
}
