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

extern s32 func_800020c0();
extern s32 D_80121788;
extern s32 D_8012178c;
extern s32 D_80121790;
extern s32 D_80121794;
extern s32 D_80121798;
void func_80037124(void) {
    s32 *var_a1;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a2;

    D_80121788 = func_800020c0(0x2D00, 0);
    temp_v0 = func_800020c0(0x300, 0);
    var_a2 = 0xBF;
    var_a1 = temp_v0 + 0x2FC;
    D_8012178c = temp_v0;
    var_a0 = D_80121788 + 0x2CC4;
    do {
        *var_a1 = var_a0;
        var_a1 -= 1;
        var_a2 -= 1;
        var_a0 -= 0x3C;
    } while (var_a2 >= 0);
    D_80121798 = 0xBF;
    D_80121794 = 0;
    D_80121790 = 0;
}
