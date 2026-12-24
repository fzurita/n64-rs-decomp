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
extern u8 D_8012a810;
extern u8 D_8012a811;
extern u8 D_8012a813;
s32 func_8005c4d0(void) {
    if (D_8012a811 == D_8012a810) {
        u8 playing;
        u8 idx = D_8012a813;
        if (idx == 0) {
            playing = 0;
        } else {
            s32 ch = D_8012a720[(s32)idx - 1];
            if (ch != -1) {
                playing = func_8008f39c(ch);
            } else {
                playing = 0;
            }
        }
        if (!playing) {
            return 1;
        }
    }
    return 0;
}
