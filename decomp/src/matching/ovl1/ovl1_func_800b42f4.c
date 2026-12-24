/* @rodata_f32 0x3d4ccccd=ovl1_D_80099870,ovl1_D_80099890 0x3f800000=ovl1_D_80099874 0x3eb33333=ovl1_D_80099878 0x437f0000=ovl1_D_8009987c,ovl1_D_80099888 0x4f000000=ovl1_D_80099880,ovl1_D_8009988c,ovl1_D_80099898 0x3f266666=ovl1_D_80099884 0x437e0000=ovl1_D_80099894 */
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

typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;

typedef struct Quad34 {
    u8 pad00[0x27];
    u8 a0;
    u8 pad28[3];
    u8 a1;
    u8 pad2C[3];
    u8 a2;
    u8 pad30[3];
    u8 a3;
} Quad34;

typedef struct CtrlBtn {
    u8 pad00[0x38];
    ListNode node;
    u8 pad40[0x50];
    u32 flags;
    u8 pad94[0x5C];
    Quad34 q0;
    Quad34 q1;
    u8 pad158[0x60];
} CtrlBtn;

extern f32 func_8005ad34(f32);
extern void func_800779e4(s32, s32, u8);
extern s32 D_8012946c;

void ovl1_func_800b42f4(ListNode **head, CtrlBtn *btns, f32 t) {
    u32 i;

    if (t > 0.05f && t < 1.0f) {
        u8 alphaB = (u8)((func_8005ad34(t) * 0.35f) * 255.0f);
        u8 alphaA = (u8)((func_8005ad34(t) * 0.65f) * 255.0f);
        for (i = 0; i < 14; i++) {
            Quad34 *q = &btns[i].q1;
            q->a0 = q->a1 = q->a2 = q->a3 = alphaB;
            q = &btns[i].q0;
            q->a0 = q->a1 = q->a2 = q->a3 = alphaA;
            if ((D_8012946c + i) & 1) {
                btns[i].flags |= 0x20;
            }
        }
    }
    if (t > 0.05f) {
        for (i = 0; i < 14; i++) {
            ListNode *n = &btns[i].node;
            n->next = *head;
            if (n->next != NULL) {
                n->next->prev = n;
            }
            do { n->prev = NULL; } while (0);
            *head = n;
        }
    }
    func_800779e4(8, 0, (u8)(t * 254.0f));
}
