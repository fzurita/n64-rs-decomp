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
static inline void stop_slot(u32 slot) {
    if (D_8012a720[slot & 0xFF] != -1) {
        if (func_8008f39c(D_8012a720[slot & 0xFF])) {
            func_8008f30c(D_8012a720[slot & 0xFF]);
        }
        D_8012a720[slot & 0xFF] = -1;
    }
}
void func_8005c5e0(u32 arg0) {
    arg0 -= 1;
    if ((u8)arg0 < 8) {
        stop_slot(arg0);
    }
}
