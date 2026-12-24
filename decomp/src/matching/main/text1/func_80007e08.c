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

extern s32 func_8002bca0(const u8 *);

static __inline__ s32 my_strncmp(const u8 *s1, const u8 *s2, s32 n) {
    while (n > 0) {
        if (*s1 == 0 && *s2 == 0) {
            return 0;
        }
        if (*s1 > *s2) {
            return 1;
        }
        if (*s1 < *s2) {
            return -1;
        }
        s1++;
        s2++;
        n--;
    }
    return 0;
}

s32 func_80007e08(const u8 *arg0, const u8 *arg1) {
    s32 len0 = func_8002bca0(arg0);
    s32 len1 = func_8002bca0(arg1);
    if (len1 < len0) {
        len1 = len0;
    }
    return my_strncmp(arg0, arg1, len1);
}
