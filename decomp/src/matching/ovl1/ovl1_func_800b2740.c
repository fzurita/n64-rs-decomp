/* @rodata_f32 0x40a00000=ovl1_D_800997d0,ovl1_D_80099800 0x3f800000=ovl1_D_800997d4,ovl1_D_800997e8,ovl1_D_800997f4 0x437e0000=ovl1_D_800997d8,ovl1_D_800997ec 0x4f000000=ovl1_D_800997dc,ovl1_D_800997e4,ovl1_D_800997f0,ovl1_D_800997fc 0x42aa0000=ovl1_D_800997e0,ovl1_D_800997f8 */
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

extern void func_800779e4();
extern f32 func_80077ca4(u16, u16, f32);
extern void * func_800799b0();
extern void * func_80079a70();
extern void func_80079bc8();
extern u8 ovl1_D_800bdc6c;
void ovl1_func_800b2740(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a2_4;
    void *temp_v0;
    void *temp_v0_2;

    if (((*(s32 *)((s8 *)(arg0) + (0xAC))) != 0) && ((*(f32 *)((s8 *)(arg0) + (0xA4))) == 0.0f)) {
        temp_v0 = func_800799b0(5, 9);
        func_80079a70(5, (*(s32 *)((s8 *)(arg0) + (0xAC))), 0xB, -0x100, (s32) (s16) (s32) (*(f32 *)((s8 *)(temp_v0) + (0x1C))));
        func_80079a70(5, (*(s32 *)((s8 *)(arg0) + (0xAC))), 0xC, -0xFB, (s32) (s16) (s32) ((*(f32 *)((s8 *)(temp_v0) + (0x1C))) + 5.0f));
        func_80077ca4(5, 0xB, 1.0f);
        func_80079bc8(5, 0xB, &ovl1_D_800bdc6c);
        (*(f32 *)((s8 *)(arg0) + (0xA4))) = 1.0f;
    }
    temp_f0 = (*(f32 *)((s8 *)(arg0) + (0xA4)));
    if (temp_f0 > 0.0f) {
        temp_f0_2 = temp_f0 - arg1;
        (*(f32 *)((s8 *)(arg0) + (0xA4))) = temp_f0_2;
        if (temp_f0_2 < 0.0f) {
            (*(f32 *)((s8 *)(arg0) + (0xA4))) = 0.0f;
        }
        temp_f0_3 = (*(f32 *)((s8 *)(arg0) + (0xA4))) * 254.0f;
        var_a2 = (u32) temp_f0_3;
        func_800779e4(5, 9, var_a2 & 0xFF);
        temp_f0_4 = (*(f32 *)((s8 *)(arg0) + (0xA4))) * 85.0f;
        var_a2_2 = (u32) temp_f0_4;
        func_800779e4(5, 0xA, var_a2_2 & 0xFF);
        temp_f0_5 = (1.0f - (*(f32 *)((s8 *)(arg0) + (0xA4)))) * 254.0f;
        var_a2_3 = (u32) temp_f0_5;
        func_800779e4(5, 0xB, var_a2_3 & 0xFF);
        temp_f0_6 = (1.0f - (*(f32 *)((s8 *)(arg0) + (0xA4)))) * 85.0f;
        var_a2_4 = (u32) temp_f0_6;
        func_800779e4(5, 0xC, var_a2_4 & 0xFF);
        if ((*(f32 *)((s8 *)(arg0) + (0xA4))) == 0.0f) {
            temp_v0_2 = func_800799b0(5, 9);
            func_80079a70(5, (*(s32 *)((s8 *)(arg0) + (0xAC))), 9, -0x100, (s32) (s16) (s32) (*(f32 *)((s8 *)(temp_v0_2) + (0x1C))));
            func_80079a70(5, (*(s32 *)((s8 *)(arg0) + (0xAC))), 0xA, -0xFB, (s32) (s16) (s32) ((*(f32 *)((s8 *)(temp_v0_2) + (0x1C))) + 5.0f));
            func_800779e4(5, 9, 0xFE);
            func_800779e4(5, 0xA, 0x55);
            func_800779e4(5, 0xB, 0);
            func_800779e4(5, 0xC, 0);
            (*(s32 *)((s8 *)(arg0) + (0xAC))) = 0;
        }
    }
}
