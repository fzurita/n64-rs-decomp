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

static __inline__ u8 to_lower(u8 c) {
    if (c >= 'A' && c <= 'Z') {
        c += 0x20;
    }
    return c;
}

s32 func_80007f20(const u8 *s1, const u8 *s2, s32 n) {
    while (n > 0) {
        if (*s1 == 0 && *s2 == 0) {
            return 0;
        }
        if (to_lower(*s1) > to_lower(*s2)) {
            return 1;
        }
        if (to_lower(*s1) < to_lower(*s2)) {
            return -1;
        }
        s1++;
        s2++;
        n--;
    }
    return 0;
}
