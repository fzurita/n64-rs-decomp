/* @rodata_f32 0x43340000=ovl0_D_80096838 */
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
    u8 pad0[0xB4];
    u16 type;
    u8 padB6[0x0A];
    f32 cur;
    f32 max;
} CraftShield;

extern u8 ovl0_D_800fb2a8;
extern s32 D_801288b4;

void ovl0_func_800a5888(CraftShield *arg0, f32 arg1) {
    if (arg0->cur <= 0.0f) {
        return;
    }
    if (D_801288b4 == 3) {
        return;
    }
    if (arg0->cur == arg0->max) {
        return;
    }
    if (ovl0_D_800fb2a8 == 0) {
        return;
    }
    switch (arg0->type) {
        case 0:
        case 1:
        case 5:
        case 8:
            arg0->cur += (arg0->max / 180.0f) * arg1;
            if (arg0->cur > arg0->max) {
                arg0->cur = arg0->max;
            }
            break;
    }
}
