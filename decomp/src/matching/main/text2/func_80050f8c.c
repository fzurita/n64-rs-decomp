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

u8 func_80050f8c(void **arg0, u8 *arg1, s32 *arg2) {
    u8 *p = *(u8 **)((u8 *)(*arg0) + 0x30);
    s32 idx = 0;

    while (*p != 0) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (p[i] != arg1[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == arg1[i] && p[i] == 0) {
            if (arg2 != NULL) {
                *arg2 = idx;
            }
            return p[7];
        }
        idx++;
        p = p + p[7] * 0x24 + 8;
    }
    return 0;
}
