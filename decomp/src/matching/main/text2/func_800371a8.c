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
    u8 pad[0x48];
    struct Node *next;
} Node;

extern void func_8000227c(void *);
extern s32 func_8003765c(void);
extern void *D_80121788;
extern void *D_8012178c;
extern Node *D_80121790;
extern Node *D_80121794;
extern s32 D_80121798;

void func_800371a8(void) {
    Node *p;

    while (D_80121798 < 0xBF) {
        func_8003765c();
    }
    while ((p = D_80121790) != NULL) {
        D_80121790 = p->next;
        func_8000227c(p);
    }
    while ((p = D_80121794) != NULL) {
        D_80121794 = p->next;
        func_8000227c(p);
    }
    func_8000227c(D_8012178c);
    func_8000227c(D_80121788);
    D_8012178c = NULL;
    D_80121788 = NULL;
}
