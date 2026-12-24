/* @rodata_f32 0x43340000=ovl2_D_80096d08 */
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
    s32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s16 f10;
    u8 f12;
    u8 pad13;
} WingEntry;

extern WingEntry ovl2_D_800a1ba0[];

void ovl2_func_8009fbb0(s16 arg0, f32 arg1, f32 arg2, f32 arg3) {
    u16 i;

    for (i = 0; i < 16; i++) {
        if (ovl2_D_800a1ba0[i].f12 == 0) {
            ovl2_D_800a1ba0[i].f10 = arg0;
            ovl2_D_800a1ba0[i].f12 = 1;
            ovl2_D_800a1ba0[i].f8 = arg2;
            ovl2_D_800a1ba0[i].fC = arg3;
            ovl2_D_800a1ba0[i].f4 = arg1 - 180.0f;
            return;
        }
    }
}
