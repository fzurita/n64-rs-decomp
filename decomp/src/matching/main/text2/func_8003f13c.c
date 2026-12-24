/* @rodata_f32 0x3e800000=D_800318d4 */
/* @rodata_f32 0x43100000=D_800318d8 */
/* @rodata_f32 0x425c0000=D_800318dc */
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

extern s32 D_80121740;
s32 func_8003f13c(void *arg0, void *arg1) {
    f32 temp_f2 = ((*(f32 *)(arg0)) - (*(f32 *)(arg1))) * 0.25f;
    f32 temp_f0 = ((*(f32 *)((s8 *)(arg0) + 8)) - (*(f32 *)((s8 *)(arg1) + 8))) * 0.25f;
    if (((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) > 144.0f) {
        return 0;
    }
    if (D_80121740 == 0xA) {
        if ((*(f32 *)((s8 *)(arg1) + 4)) > 55.0f) {
            return 0;
        }
    }
    return 1;
}
