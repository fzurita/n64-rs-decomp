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

extern void func_8008f30c(s32);
extern u8 func_8008f39c(s32);
extern s32 D_8012a720[];
extern s16 D_8012a748;
extern u8 D_8012a749;
void func_8005c6f8(void) {
    u32 idx = D_8012a749;
    if (D_8012a720[idx] != -1) {
        if (func_8008f39c(D_8012a720[idx])) {
            func_8008f30c(D_8012a720[idx]);
        }
        D_8012a720[idx] = -1;
    }
    D_8012a748--;
    if (D_8012a748 < 0) {
        D_8012a748 += 8;
    }
}
