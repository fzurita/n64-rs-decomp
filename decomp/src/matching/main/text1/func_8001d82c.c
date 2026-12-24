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

typedef struct M2cAutoStruct_func_8001d82c_var_s0 { void *f_0x0; void **f_0x4; u8 pad_0[0xC]; s32 f_0x14; } M2cAutoStruct_func_8001d82c_var_s0;
typedef struct M2cAutoElem_func_8001d82c_D_8011ab00 { void *f_0x0; } M2cAutoElem_func_8001d82c_D_8011ab00;

extern s32 func_80012b40();
extern s32 D_8011aaf8;
extern s32 D_8011ab00;
s32 func_8001d82c(u16 arg0) {
    s32 temp_a0;
    void **temp_v1;
    void *temp_s1;
    void *temp_v1_2;
    M2cAutoStruct_func_8001d82c_var_s0 *var_s0;

    temp_a0 = arg0 * 4;
    var_s0 = ((M2cAutoElem_func_8001d82c_D_8011ab00 *)D_8011ab00)[arg0].f_0x0;
    if (var_s0 != NULL) {
        do {
            temp_s1 = var_s0->f_0x0;
            func_80012b40(var_s0->f_0x14);
            temp_v1 = var_s0->f_0x4;
            if (temp_v1 != NULL) {
                *temp_v1 = var_s0->f_0x0;
            } else {
                ((M2cAutoElem_func_8001d82c_D_8011ab00 *)D_8011ab00)[arg0].f_0x0 = var_s0->f_0x0;
            }
            temp_v1_2 = var_s0->f_0x0;
            if (temp_v1_2 != NULL) {
                (*(s32 ***)((s8 *)(temp_v1_2) + (4))) = (void **) var_s0->f_0x4;
            }
            var_s0->f_0x0 = (void *) D_8011aaf8;
            if (D_8011aaf8 != 0) {
                (*(s32 **)((s8 *)(D_8011aaf8) + (4))) = var_s0;
            }
            var_s0->f_0x4 = NULL;
            D_8011aaf8 = (s32) var_s0;
            var_s0 = temp_s1;
        } while (var_s0 != NULL);
    }
    return 1;
}
