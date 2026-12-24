/* @rodata_f32 0x3f800000=ovl0_D_8009a6ac */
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
    u8 f0;
    s8 f1;
    u8 pad2[0x22];
    f32 f24;
    u8 pad28[0x1E8];
    s8 f210;
    s8 f211;
    u8 pad212[0x66];
} ElemF0;
extern s32 func_80061370(s32);
extern u8 ovl0_func_800a6eec(s32);
extern ElemF0 ovl0_D_800fe620[];
void ovl0_func_800f090c(void) {
    u8 i;
    for (i = 0; i < 2; i++) {
        ElemF0 *e = &ovl0_D_800fe620[i];
        switch (e->f0) {
        case 3:
        case 8:
            e->f1 = 0;
            e->f210 = 0;
            e->f211 = 0;
            break;
        case 1:
        case 2:
        case 4:
        case 5:
            e->f1 = 0;
            break;
        }
        if (func_80061370(0) == 0 && ovl0_func_800a6eec(0) == 0) {
            e->f24 = 0.0f;
        } else {
            e->f24 = 1.0f;
        }
    }
}
