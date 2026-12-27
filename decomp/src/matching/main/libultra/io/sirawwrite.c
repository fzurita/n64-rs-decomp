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

extern void __assert();
extern s32 __osSiDeviceBusy();
extern s32 k_sirawwrite_assert_expr;
extern s32 k_sirawwrite_assert_file;
s32 __osSiRawWriteIo(s32 devAddr, s32 data) {
    if (devAddr & 3) {
        __assert(&k_sirawwrite_assert_expr, &k_sirawwrite_assert_file, 0x34);
    }
    if (__osSiDeviceBusy() != 0) {
        return -1;
    }
    (*(s32 *)((devAddr | 0xA0000000))) = data;
    return 0;
}
