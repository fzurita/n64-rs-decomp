/* @rodata_f32 0x3f490fdb=D_80031f98 */
/* @rodata_f64 0x3fe6666660000000=D_80031f90 */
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

typedef struct Node_80052be4 {
    struct Node_80052be4 *next;
    struct Node_80052be4 *prev;
    u8 pad[0x54];
} Node_80052be4;

typedef struct {
    u8 pad[0x18];
    void *ptr18;
    Node_80052be4 a[8];
    Node_80052be4 b[8];
} S_80052be4;

extern f32 func_80016e8c(f32, f32);
extern f64 fabs(f64);

void func_80052be4(void *arg0, S_80052be4 *arg1) {
    s32 i, end, start;
    Node_80052be4 *a = arg1->a;

    if (fabs((f64)(*(f32 *)((s8 *)arg0 + 0x10))) > 0.699999988079071) {
        start = 0;
        end = 7;
    } else {
        s32 dir = (s32)(func_80016e8c(*(f32 *)((s8 *)arg0 + 0xC), *(f32 *)((s8 *)arg0 + 0x14)) / 0.7853982f) & 7;
        start = dir - 2;
        end = dir + 2;
    }
    for (i = start; i <= end; i++) {
        a[i & 7].prev = (i != start) ? &a[((i - 1) & 7) + 8] : NULL;
        a[i & 7].next = &a[(i & 7) + 8];
        a[(i & 7) + 8].prev = &a[i & 7];
        a[(i & 7) + 8].next = (i != end) ? &a[(i + 1) & 7] : NULL;
    }
    *(Node_80052be4 **)((u8 *)arg1->ptr18 + 0x1C) = &arg1->a[start & 7];
}
