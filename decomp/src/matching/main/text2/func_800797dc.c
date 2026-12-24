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
    s16 fixedWidth;
    u8 pad4[0x10];
    u8 isFixed;
    u8 pad15[3];
    u8 *widths;
    u8 pad1C[8];
    u16 *mat1;
    u16 *mat2;
} Font_800797dc;
extern s8 D_80094168[];
extern Font_800797dc *D_80094ff0[];
extern u16 D_8012b540[];
s16 func_800797dc(u16 arg0, u16 arg1) {
    Font_800797dc *f = D_80094ff0[arg0];
    u16 i, j;
    for (i = 0; i < f->count; i++) {
        if (f->mat1[i] == arg1 || f->mat2[i] == arg1) {
            if (f->isFixed != 0) {
                return f->fixedWidth;
            }
            return f->widths[i];
        }
    }
    for (j = 0; j < 6; j++) {
        if (D_8012b540[j] == arg1) {
            return D_80094168[j];
        }
    }
    return 0;
}
