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
    u8 pad0[8];
    s32 f8;
    u32 padC;
    s32 f10;
    s32 f14;
    u8 pad18[0x4C];
    s32 f64, f68, f6C, f70;
    u8 pad74[0xD0];
} Slot_8004ab7c;
extern s32 D_80128e30;
extern Slot_8004ab7c *D_80129464;
extern Slot_8004ab7c D_801298e8[];
void func_8004ab7c(void) {
    s32 i;
    if (D_80128e30 == 1) {
        D_80129464->f8 = 0;
        D_80129464->f14 = 0;
        D_80129464->f10 = 0;
        D_80129464->f70 = 0;
        D_80129464->f6C = 0;
        D_80129464->f68 = 0;
        D_80129464->f64 = 0;
    } else {
        for (i = 0; i < 1; i++) {
            D_801298e8[i].f8 = 0;
            D_801298e8[i].f14 = 0;
            D_801298e8[i].f10 = 0;
            D_801298e8[i].f70 = 0;
            D_801298e8[i].f6C = 0;
            D_801298e8[i].f68 = 0;
            D_801298e8[i].f64 = 0;
        }
    }
}
