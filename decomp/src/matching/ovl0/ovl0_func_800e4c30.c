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

extern s16 func_80003b60(void);

s32 ovl0_func_800e4c30(u8 *arg0, u8 *arg1) {
    if (*arg0 != 0) {
        s32 r;
        u8 *dst;
        u8 *p;
        u8 ch;
        s32 idx;
        s32 count;
        s32 ret;
        r = func_80003b60();
        dst = arg1;
        p = arg0;
        p++;
        ch = *p;
        idx = r % *arg0;
        count = 0;

        while (ch != 0) {
            if (ch == '|') {
                p++;
                count++;
            } else if (p[1] == 0) {
                count++;
            }
            if (count == idx) {
                while (*p != 0 && *p != '|') {
                    *dst++ = *p++;
                }
                *dst = 0;
                if (*p == 0) {
                    ret = 0;
                } else {
                    ret = idx + 1;
                }
                goto done;
            }
            p++;
            ch = *p;
        }
        ret = 0;
done:
        return ret;
    }
    *arg1 = 0;
    return 0;
}
