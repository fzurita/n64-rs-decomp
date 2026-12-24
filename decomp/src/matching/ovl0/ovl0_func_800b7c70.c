/* @rodata_f32 0x3f000000=ovl0_D_800978cc */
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

extern u32 func_8001cc38();
extern s32 func_80061320();
extern void ovl0_func_800b5a60();
extern s32 ovl0_D_800fdbd0;
void ovl0_func_800b7c70(void) {
    s32 temp_s1;
    s32 var_s0;
    void *temp_v0;

    temp_s1 = ovl0_D_800fdbd0;
    temp_v0 = func_80061320(0);
    (*(s16 *)((s8 *)(temp_s1) + (0x85C))) = (s16) (s32) ((*(f32 *)(temp_v0)) * 0.5f);
    var_s0 = -0x10;
    (*(s16 *)((s8 *)(temp_s1) + (0x85E))) = (s16) (s32) ((*(f32 *)((s8 *)(temp_v0) + (8))) * 0.5f);
    do {
        ovl0_func_800b5a60(temp_s1, (*(s16 *)((s8 *)(temp_s1) + (0x85C))) + var_s0);
        var_s0 += 1;
    } while (var_s0 < 0x10);
    (*(s16 *)((s8 *)(temp_s1) + (0xDB8))) = 0;
    func_8001cc38((*(u16 *)((s8 *)(temp_s1) + (0x858))), temp_s1 + 0x800, temp_s1 + 0x824, 0);
    (*(s16 *)((s8 *)(temp_s1) + (0xDC8))) = -1;
    (*(s32 *)((s8 *)(temp_s1) + (0xDCC))) = 0;
}
