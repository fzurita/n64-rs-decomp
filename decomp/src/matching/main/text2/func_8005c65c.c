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
extern s32 D_8012a720[8];
extern s16 D_8012a748;
void func_8005c65c(void) {
    u8 i;
    for (i = 0; i < 8; i++) {
        if (D_8012a720[i] != -1) {
            if (func_8008f39c(D_8012a720[i])) {
                func_8008f30c(D_8012a720[i]);
            }
            D_8012a720[i] = -1;
        }
    }
    D_8012a748 = 0;
}
