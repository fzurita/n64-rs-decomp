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

extern s32 D_8011aaf8;
extern s32 D_8011ab00;
s32 func_8001db30(u16 arg0) {
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v1;
    void *temp_v0_2;

    temp_a1 = D_8011aaf8;
    if (temp_a1 != 0) {
        temp_v0 = (*(s32 *)(temp_a1));
        D_8011aaf8 = temp_v0;
        if (temp_v0 != 0) {
            (*(s32 *)((s8 *)(temp_v0) + (4))) = 0;
        }
        temp_v1 = arg0 * 4;
        temp_v0_2 = (*(s32 **)((temp_v1 + D_8011ab00)));
        (*(s32 **)(temp_a1)) = temp_v0_2;
        if (temp_v0_2 != NULL) {
            (*(s32 *)((s8 *)(temp_v0_2) + (4))) = temp_a1;
        }
        (*(s32 *)((temp_v1 + D_8011ab00))) = temp_a1;
    }
    return temp_a1;
}
