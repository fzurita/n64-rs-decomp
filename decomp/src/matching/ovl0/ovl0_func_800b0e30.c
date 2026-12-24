/* @rodata_f32 0x3e800000=ovl0_D_80097318,ovl0_D_80097348 0x40800000=ovl0_D_8009731c,ovl0_D_80097328 0x3f800000=ovl0_D_80097320,ovl0_D_80097324,ovl0_D_8009732c,ovl0_D_80097350,ovl0_D_80097364,ovl0_D_8009737c 0x4f000000=ovl0_D_80097330,ovl0_D_80097334,ovl0_D_80097338,ovl0_D_8009733c,ovl0_D_80097340,ovl0_D_80097344,ovl0_D_80097358,ovl0_D_8009736c,ovl0_D_80097370,ovl0_D_80097374,ovl0_D_80097384 0x40490fdb=ovl0_D_8009734c,ovl0_D_8009735c,ovl0_D_80097378 0x3f000000=ovl0_D_80097354,ovl0_D_80097368,ovl0_D_80097380 0x3fc90fdb=ovl0_D_80097360 */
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

typedef struct { u8 pad0[0xCC]; f32 fCC; u8 pad1[0x2A0 - 0xD0]; } CraftB0;
extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
extern f32 ovl0_func_800b5938(s32);
extern s32 ovl0_D_800fb8ec;
extern s32 ovl0_D_800fb8f4;
extern s32 ovl0_D_800fb904;
extern CraftB0 D_80128988[];
void ovl0_func_800b0e30(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f12;
    f32 temp_f2;
    f32 var_f20;
    s32 *var_a1;
    s32 temp_f8;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_4;
    s32 var_v1_5;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 temp_v1_6;
    u8 temp_v1_7;
    u8 temp_v1_8;
    u8 temp_v1_9;

    temp_f0 = ovl0_func_800b5938((*(s32 *)((s8 *)(arg0) + (0x234))));
    if (temp_f0 < 0.25f) {
        var_f20 = (0.25f - temp_f0) * 4.0f;
        var_a1 = &ovl0_D_800fb904;
    } else {
        temp_f2 = D_80128988[*(s32 *)((s8 *)(arg0) + (0x234))].fCC;
        if (temp_f2 > 0.0f) {
            var_a1 = &ovl0_D_800fb8ec;
            (*(f32 *)((s8 *)(arg0) + (0x240))) = temp_f0;
            var_f20 = 1.0f - temp_f2;
        } else {
            var_f20 = (1.0f - temp_f0) * 4.0f;
            temp_f8 = (s32) var_f20;
            var_a1 = (s32 *)((unsigned char *)&ovl0_D_800fb8f4 + (temp_f8 * 8));
            var_f20 = var_f20 - (f32) temp_f8;
        }
    }
    if (temp_f0 < (*(f32 *)((s8 *)(arg0) + (0x240)))) {
        (*(f32 *)((s8 *)(arg0) + (0x23C))) = 1.0f;
    }
    (*(f32 *)((s8 *)(arg0) + (0x240))) = temp_f0;
    temp_v1 = (*(u8 *)(var_a1));
    temp_f0_2 = (f32) (s32) temp_v1 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (8))) - temp_v1) * var_f20);
    (*(u8 *)((s8 *)(arg0) + (0x20C))) = (u8) (u32) temp_f0_2;
    temp_v1_2 = (*(u8 *)((s8 *)(var_a1) + (1)));
    temp_f0_3 = (f32) (s32) temp_v1_2 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (9))) - temp_v1_2) * var_f20);
    (*(u8 *)((s8 *)(arg0) + (0x20D))) = (u8) (u32) temp_f0_3;
    temp_v1_3 = (*(u8 *)((s8 *)(var_a1) + (2)));
    temp_f0_4 = (f32) (s32) temp_v1_3 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (0xA))) - temp_v1_3) * var_f20);
    var_v1 = (u32) temp_f0_4;
    (*(u8 *)((s8 *)(arg0) + (0x20E))) = (u8) var_v1;
    (*(u8 *)((s8 *)(arg0) + (0x20F))) = 0xB9U;
    temp_v1_4 = (*(u8 *)((s8 *)(var_a1) + (4)));
    temp_f0_5 = (f32) (s32) temp_v1_4 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (0xC))) - temp_v1_4) * var_f20);
    (*(s8 *)((s8 *)(arg0) + (0x210))) = (s8) (u32) temp_f0_5;
    temp_v1_5 = (*(u8 *)((s8 *)(var_a1) + (5)));
    temp_f0_6 = (f32) (s32) temp_v1_5 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (0xD))) - temp_v1_5) * var_f20);
    (*(s8 *)((s8 *)(arg0) + (0x211))) = (s8) (u32) temp_f0_6;
    temp_v1_6 = (*(u8 *)((s8 *)(var_a1) + (6)));
    temp_f0_7 = (f32) (s32) temp_v1_6 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (0xE))) - temp_v1_6) * var_f20);
    var_v1_2 = (u32) temp_f0_7;
    (*(s8 *)((s8 *)(arg0) + (0x212))) = (s8) var_v1_2;
    (*(s8 *)((s8 *)(arg0) + (0x213))) = 0x5C;
    if (temp_f0 < 0.25f) {
        temp_f0_8 = (f32) (s32) (*(u8 *)((s8 *)(arg0) + (0x20F))) * ((func_80025000(2.0f * ((*(f32 *)((s8 *)(arg0) + (0x238))) * 3.1415927f)) + 1.0f) * 0.5f);
        (*(u8 *)((s8 *)(arg0) + (0x20F))) = (u8) (u32) temp_f0_8;
        var_f20 = (2.0f * var_f20) * arg1;
        (*(f32 *)((s8 *)(arg0) + (0x238))) += var_f20 + arg1;
    }
    temp_f12 = (*(f32 *)((s8 *)(arg0) + (0x23C)));
    if (temp_f12 > 0.0f) {
        var_f20 = (func_8002b2e0((2.0f * (2.0f * temp_f12 * 3.1415927f)) - 1.5707964f) + 1.0f) * 0.5f;
        temp_v1_7 = (*(u8 *)((s8 *)(arg0) + (0x20C)));
        temp_f0_9 = (f32) (s32) temp_v1_7 + ((f32) (0xFF - temp_v1_7) * var_f20);
        var_a0 = (u32) temp_f0_9;
        temp_v1_8 = (*(u8 *)((s8 *)(arg0) + (0x20D)));
        temp_f0_10 = (f32) (s32) temp_v1_8 + ((f32) (0xFF - temp_v1_8) * var_f20);
        (*(u8 *)((s8 *)(arg0) + (0x20C))) = (u8) var_a0;
        var_a0_2 = (u32) temp_f0_10;
        temp_v1_9 = (*(u8 *)((s8 *)(arg0) + (0x20E)));
        temp_f0_11 = (f32) (s32) temp_v1_9 + ((f32) (0xFF - temp_v1_9) * var_f20);
        (*(u8 *)((s8 *)(arg0) + (0x20D))) = (u8) var_a0_2;
        var_v1_4 = (u32) temp_f0_11;
        (*(u8 *)((s8 *)(arg0) + (0x20E))) = (u8) var_v1_4;
        temp_f0_12 = (f32) (s32) (*(u8 *)((s8 *)(arg0) + (0x20F))) * ((func_80025000(2.0f * (2.0f * (*(f32 *)((s8 *)(arg0) + (0x23C))) * 3.1415927f)) + 1.0f) * 0.5f);
        var_v1_5 = (u32) temp_f0_12;
        temp_f0_13 = (*(f32 *)((s8 *)(arg0) + (0x23C))) - arg1;
        (*(u8 *)((s8 *)(arg0) + (0x20F))) = (u8) var_v1_5;
        (*(f32 *)((s8 *)(arg0) + (0x23C))) = temp_f0_13;
        if (temp_f0_13 < 0.0f) {
            (*(f32 *)((s8 *)(arg0) + (0x23C))) = 0.0f;
        }
    }
}
