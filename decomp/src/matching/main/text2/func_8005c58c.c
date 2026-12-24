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

extern u8 func_8008f39c(s32);
extern s32 D_8012a720[];
s32 func_8005c58c(u8 arg0) {
    if (arg0 != 0) {
        s32 ch = D_8012a720[(s32)arg0 - 1];
        if (ch != -1) {
            return func_8008f39c(ch);
        }
    }
    return 0;
}
