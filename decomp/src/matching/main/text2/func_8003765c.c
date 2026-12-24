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

typedef struct { u8 pad[0x1A]; u8 lock; } GameObj_8003765c;
typedef struct { GameObj_8003765c *obj; u16 next; u16 prev; } Node_8003765c;
extern void func_80036144(u16);
extern Node_8003765c *D_80121780;
void func_8003765c(void) {
    u16 n = D_80121780[1].prev;
    while (n != 0xFFFF) {
        if (D_80121780[n].obj != NULL && D_80121780[n].obj->lock == 0) {
            func_80036144(n);
            return;
        }
        n = D_80121780[n].prev;
    }
}
