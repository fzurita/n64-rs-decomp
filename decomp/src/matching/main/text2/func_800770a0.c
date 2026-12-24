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

extern u32 *func_800020c0(u32, s32);
u32 *func_800770a0(void) {
    u32 *tbl = func_800020c0(0x400, 0);
    u32 i, j;
    for (i = 0; i < 256; i++) {
        u32 c = i;
        for (j = 0; j < 8; j++) {
            if (c & 1) {
                c = (c >> 1) ^ 0xEDB88320;
            } else {
                c >>= 1;
            }
        }
        tbl[i] = c;
    }
    return tbl;
}
