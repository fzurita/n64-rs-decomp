/* @rodata_f32 0x41700000=ovl0_D_8009ac9c 0x40000000=ovl0_D_8009aca0 */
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

extern s32 ovl0_func_800b8de0();
extern s32 ovl0_func_800b8ee8();
extern s32 ovl0_func_800b8f7c();
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern f32 ovl0_func_800b916c();
extern void ovl0_func_800b95c4();
extern s32 ovl0_func_800b95e8(s32, f32);
extern s32 ovl0_func_800f9e50(f32);
extern s32 ovl0_D_8009ac90;
extern s32 ovl0_D_800fed98;
extern s32 ovl0_D_800fed9c;
extern s32 ovl0_D_800feda0;
s32 ovl0_func_800f9c1c(f32 arg0) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_v0;

    temp_s0 = ovl0_func_800b8ee8(0xA);
    temp_s1 = ovl0_func_800b8ee8(0xB);
    temp_s0_2 = temp_s0 + temp_s1 + ovl0_func_800b8ee8(0xC);
    if (ovl0_D_800fed98 == 0) {
        if ((ovl0_func_800b8ee8(1) >= 0x19) && (ovl0_func_800b8de0() == 0)) {
            ovl0_D_800fed98 = 1;
            ovl0_func_800b9004();
            ovl0_func_800b95c4(0x250);
        }
        if (ovl0_func_800b8ee8(1) >= 0x12) {
            temp_v0 = ovl0_func_800b8de0();
            if (temp_v0 == 1) {
                ovl0_D_800fed98 = temp_v0;
                ovl0_func_800b9004();
                ovl0_func_800b95c4(0x250);
            }
        }
        if ((ovl0_func_800b8ee8(1) >= 0xB) && (ovl0_func_800b8de0() == 2)) {
            ovl0_D_800fed98 = 1;
            ovl0_func_800b9004();
            ovl0_func_800b95c4(0x250);
        }
        if ((ovl0_func_800b8ee8(1) >= 9) && (ovl0_func_800b8de0() == 3)) {
            ovl0_D_800fed98 = 1;
            ovl0_func_800b9004();
            ovl0_func_800b95c4(0x250);
        }
        if ((ovl0_func_800b8ee8(2) >= 3) && (temp_s0_2 == 0x14)) {
            ovl0_D_800fed98 = 1;
            ovl0_func_800b9038();
            ovl0_func_800b8f7c(2);
        }
        if ((ovl0_D_800fed9c == 0) && (ovl0_func_800b916c(&ovl0_D_8009ac90) <= 15.0f)) {
            ovl0_D_800fed9c = 1;
            ovl0_func_800b95e8(0x270, 0.0f);
            ovl0_func_800b95e8(0x2AE, 1.0f);
        }
        if ((ovl0_D_800feda0 == 0) && (temp_s0_2 < 0x14) && (ovl0_func_800b8ee8(2) == 3)) {
            ovl0_D_800feda0 = 1;
            ovl0_func_800b95e8(0x24F, 2.0f);
            ovl0_func_800b95e8(0x2AD, 2.0f);
        }
    }
    ovl0_func_800f9e50(arg0);
    return 0;
}
