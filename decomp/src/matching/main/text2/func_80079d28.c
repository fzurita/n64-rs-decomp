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
    u16 count;
    u8 pad_2[0xa];
    u8 *chars;
    u8 pad_10[0x8];
    u8 *widths;
    u8 pad_1c[0xc];
    u16 *glyphs;
} FontData;

extern FontData *D_80094ff0[];

u16 func_80079d28(u16 arg0, u8 arg1) {
    FontData *f = D_80094ff0[arg0];
    u16 i;
    for (i = 0; i < f->count; i++) {
        if (f->chars[i] == arg1) {
            return f->glyphs[i];
        }
    }
    return 0xFFFF;
}
