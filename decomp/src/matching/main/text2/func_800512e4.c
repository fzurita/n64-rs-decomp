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

typedef struct Node_800512e4 {
    struct Node_800512e4 *next;
    u32 f4;
    u32 f8;
    struct Node_800512e4 *child;
    struct Node_800512e4 *list;
} Node_800512e4;
typedef struct { void *key; u32 a; u32 b; } Entry_800512e4;
extern u32 func_8000fd2c(void *, s32, s32);
void func_800512e4(Node_800512e4 *arg0, Entry_800512e4 *arg1) {
    while (arg0 != NULL) {
        if (arg0->list != NULL) {
            Node_800512e4 *cur = arg0->list;
            do {
                s32 i = 0;
                while (arg1[i].key != NULL && cur != arg1[i].key) {
                    i++;
                }
                if (arg1[i].key == NULL) {
                    func_8000fd2c(cur, 0, 0);
                }
                cur = cur->next;
            } while (cur != NULL);
        }
        if (arg0->child != NULL) {
            func_800512e4(arg0->child, arg1);
        }
        arg0 = arg0->next;
    }
}
