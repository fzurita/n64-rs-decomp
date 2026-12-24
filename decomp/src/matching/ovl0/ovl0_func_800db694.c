/* @rodata_f32 0x3f800000=ovl0_D_8009995c 0x3e99999a=ovl0_D_80099960,ovl0_D_80099964 */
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
    u8 pad0[0x24];
    u8 unk24[0x4C];
    f32 unk70;
    f32 unk74;
    s16 unk78;
    u8 pad7A[0xA];
    s16 unk84;
    u8 pad86[0x16];
    f32 unk9C;
    f32 unkA0;
} Obj_800db694;

extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern f32 ovl0_D_800fcd74[];
extern u8 ovl0_D_800fcd88[];
extern f32 ovl0_D_800fcd8c[];
extern u8 ovl0_D_800fcd9c[];
extern f32 ovl0_D_800fcda0[];
extern u8 ovl0_D_800fcda8[];

void ovl0_func_800db694(Obj_800db694 *arg0, f32 arg1, u8 arg2) {
    f32 *times;
    u8 *kinds;

    switch (arg0->unk84) {
    case 0:
        times = ovl0_D_800fcd74;
        kinds = ovl0_D_800fcd88;
        break;
    case 1:
        times = ovl0_D_800fcd8c;
        kinds = ovl0_D_800fcd9c;
        break;
    case 2:
        times = ovl0_D_800fcda0;
        kinds = ovl0_D_800fcda8;
        break;
    default:
        return;
    }

    arg0->unk70 += arg1 / arg0->unkA0;
    if (arg0->unk70 > 1.0f) {
        arg0->unk78 = 0;
        arg0->unk70 = arg0->unk9C;
        arg0->unk74 = times[0];
        return;
    }
    if (!arg2 && arg0->unk74 <= arg0->unk70) {
        s16 idx = arg0->unk78;
        arg0->unk78 = idx + 1;
        if (kinds[idx] == 0) {
            func_800864bc(0, arg0, arg0->unk24, 12.0f, 0.3f, 0, 0x61, 120, 40);
        } else {
            func_800864bc(0, arg0, arg0->unk24, 12.0f, 0.3f, 0, 0x62, 120, 40);
        }
        arg0->unk74 = times[arg0->unk78];
    }
}
