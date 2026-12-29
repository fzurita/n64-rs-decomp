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

u8 *memcpy(u8 *dst, u8 *src, s32 len) {
    s32 remaining;
    u8 *srcPtr;
    u8 *dstPtr;
    u8 byteVal;

    srcPtr = src;
    remaining = len;
    dstPtr = dst;
    if (remaining > 0) {
        do {
            byteVal = *srcPtr;
            srcPtr += 1;
            remaining -= 1;
            *dstPtr = byteVal;
            dstPtr += 1;
        } while (remaining > 0);
    }
    return dst;
}
