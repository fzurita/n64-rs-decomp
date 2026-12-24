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
    u8 pad_10[0x14];
    u16 *glyphs_24;
} FontData;

extern FontData *D_80094ff0[];
extern u16 D_8012b550[];

u16 func_80079d9c(u16 arg0, u8 arg1) {
    FontData *f = D_80094ff0[arg0];
    u16 i;
    for (i = 0; i < 6; i++) {
        if (arg1 == (u8)(i + 1)) {
            return D_8012b550[i];
        }
    }
    for (i = 0; i < f->count; i++) {
        if (f->chars[i] == arg1) {
            return f->glyphs_24[i];
        }
    }
    return 0xFFFF;
}
