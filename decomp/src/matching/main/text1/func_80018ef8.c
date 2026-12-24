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

extern u32 *D_8010c3c8;
extern u32 **D_8011aafc;
extern u16 D_8011ab04;

void func_80018ef8(u16 arg0, s32 arg1) {
    u32 count;
    u32 *base;
    u32 *src;
    u32 *dst;
    u16 i;

    count = 0x100;
    if ((arg1 & 0x1F) == 1) {
        count = 0x10;
    }
    base = D_8011aafc[arg0];
    src = base;
    dst = (u32 *)((u8 *)base + (count * 2));
    while (src != D_8010c3c8) {
        src--;
        dst--;
        *dst = *src;
    }
    D_8011aafc[arg0] = NULL;
    D_8010c3c8 = (u32 *)((u8 *)D_8010c3c8 + (count * 2));
    for (i = 0; i < D_8011ab04; i++) {
        u32 *p = D_8011aafc[i];
        if (p != NULL && p < base) {
            D_8011aafc[i] = (u32 *)((u8 *)p + (count * 2));
        }
    }
}
