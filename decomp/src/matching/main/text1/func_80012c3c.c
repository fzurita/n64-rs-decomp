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
typedef struct SegPool { s32 *buf; u8 cnt; } SegPool;
extern s32 *func_80008634(void);
extern SegPool D_8010ec88;
void func_80012c3c(s32 arg0, s32 arg1, u8 arg2) {
    if (arg1 & 0x40000000) {
        if (D_8010ec88.cnt >= 0x40) {
            D_8010ec88.buf = func_80008634();
            D_8010ec88.cnt = 0;
        }
        D_8010ec88.buf[D_8010ec88.cnt++] = (arg0 & 0xFFFFFF) | (arg2 << 0x18);
    }
}
