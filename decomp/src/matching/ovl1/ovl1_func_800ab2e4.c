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

typedef struct StatRec {
    u32 f00;
    u32 denom;
    u32 num;
} StatRec;

u8 ovl1_func_800ab2e4(StatRec *s) {
    u8 pct;
    if (s->denom != 0) {
        pct = (u8)((s->num * 100U) / s->denom);
        if (pct > 100) {
            pct = 100;
        }
    } else {
        pct = 0;
    }
    return pct;
}
