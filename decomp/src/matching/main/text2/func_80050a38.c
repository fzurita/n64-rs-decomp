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
    u16 next;
    u16 prev;
    s32 unk4;
    void *unk8;
} NodeC;

extern void func_8000227c(void *);
extern NodeC D_80129bf0[];
extern u16 D_8012a080[25];

void func_80050a38(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        s32 id = D_8012a080[i];
        while (id != 0xFFFF) {
            NodeC *node = &D_80129bf0[id];
            u16 next;
            if (node->unk8 != NULL) {
                func_8000227c(node->unk8);
            }
            next = node->next;
            D_8012a080[i] = next;
            id = next;
            if (((u32)node << 1) & 1U) {
                do {
                    D_8012a080[i] = next;
                } while (0);
            }
        }
    }
}
