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

typedef struct {
    s32 a[8];
    s32 b[8];
    s32 c[8];
    s32 count;
    void *buf;
    s32 buf_len;
} Struct3AD0;

extern void func_80005930(s32, s32, s32);
extern void func_80007ff0(void *, s32, s32);

s32 func_80003ad0(Struct3AD0 *arg0) {
    s32 i;
    for (i = 0; i < arg0->count; i++) {
        func_80005930(arg0->a[i], arg0->b[i], arg0->c[i]);
    }
    if (arg0->buf != NULL) {
        func_80007ff0(arg0->buf, 0, arg0->buf_len);
    }
    return 1;
}
