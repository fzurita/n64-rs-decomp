/* @rodata_f32 0x437e0000=ovl1_D_8009a11c 0x4f000000=ovl1_D_8009a120 */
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

typedef struct Entry48 {
    u8 pad00[0x1C];
    f32 f1C;
    u8 pad20[0x28];
} Entry48;

extern void func_800779e4(s32, u8, u8);
extern s8 ovl1_D_800c0952;
extern Entry48 ovl1_D_800c0970[];

void ovl1_func_800bb7c8(f32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    u8 i;

    if (arg2) {
        for (i = 2; i < 5; i++) {
            func_800779e4(5, i, (u8)(arg0 * 254.0f));
        }
    }
    if (arg1) {
        for (i = 0; i < 3; i++) {
            if (i == ovl1_D_800c0952) {
                if (!arg3) {
                    continue;
                }
            } else {
                if (arg4) {
                    continue;
                }
            }
            ovl1_D_800c0970[i].f1C = arg0;
        }
    }
}
