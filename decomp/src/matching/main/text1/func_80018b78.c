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

u16 *func_80018b78(u16 *dst, u16 flags, u8 *src, s16 count, u8 *key) {
    s16 i;
    if (flags & 0x8000) {
        for (i = 0; i < count; i++, dst++, src += 4) {
            if (src[3] != 0) {
                *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E) | 1;
            } else {
                *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E);
            }
        }
    } else if (flags & 0x4000) {
        u8 kr = key[0];
        u8 kg = key[1];
        u8 kb = key[2];
        for (i = 0; i < count; i++, dst++, src += 3) {
            if (kr != src[0] || kg != src[1] || kb != src[2]) {
                *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E) | 1;
            } else {
                *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | (u8)((kb >> 2) & 0x003E);
            }
        }
    } else {
        for (i = 0; i < count; i++, dst++, src += 3) {
            *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E) | 1;
        }
    }
    return dst;
}
