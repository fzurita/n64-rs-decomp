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

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;
extern u16 D_800ff18c;
extern Gfx *D_800ffb40[];
extern u16 D_800ffbc6;
extern Gfx *D_800ffc00[];
void func_80012ce0(u32 arg0, u8 arg1) {
    s32 i;
    u32 mask;
    for (i = 0; i < D_800ffbc6; i++) {
        D_800ffc00[i]->w1 = arg0;
    }
    mask = arg1 ? 0x02000000 : 0x03000000;
    for (i = 0; i < D_800ff18c; i++) {
        D_800ffb40[i]->w1 &= 0xFCFFFFFF;
        D_800ffb40[i]->w1 |= mask;
    }
}
