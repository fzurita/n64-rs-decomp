/* @rodata_f32 0xc1c00000=ovl0_D_8009acf8 */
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

extern s32 ovl0_func_800b8e0c(s32, u8);
extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8eb8(s32, s32);
extern s32 ovl0_func_800b8ee8(s32);
extern s32 ovl0_func_800b9004(void);
extern s32 ovl0_func_800b9038(void);
extern s32 ovl0_func_800b906c();
extern s32 ovl0_func_800b907c();
extern s32 ovl0_func_800b9130(void *, f32);
extern s32 ovl0_func_800b9150(void *);
extern f32 ovl0_func_800b9218(void);
extern void ovl0_func_800b95c4(s32);
extern s32 ovl0_func_800b95e8(s32, f32);
extern s32 ovl0_func_800fa654();
extern s32 ovl0_func_800fa660(f32);
extern s32 ovl0_D_8009ace0;
extern s32 ovl0_D_8009acec;
extern s32 ovl0_D_800fedb8;
extern s32 ovl0_D_800fedbc;
extern s32 ovl0_D_800fedc0;
extern s32 ovl0_D_800fedc4;
extern s32 ovl0_D_800fedc8;
extern s32 ovl0_D_800fedcc;
s32 ovl0_func_800fa0d0(f32 arg0) {
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    s32 temp_v0_16;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;

    if ((ovl0_func_800b906c() == 0) && (ovl0_D_800fedb8 == 0)) {
        ovl0_D_800fedb8 = 1;
        ovl0_func_800b95e8(0x17E, 0.0f);
        ovl0_func_800b95e8(0x17F, 0.0f);
        ovl0_func_800b95e8(0x26A, 0.0f);
        ovl0_func_800b95e8(0x39, 0.0f);
        ovl0_func_800b95e8(0x180, 0.0f);
        ovl0_func_800b95e8(0x252, 0.0f);
    }
    temp_v0 = ovl0_func_800b8e68(3);
    if (temp_v0 == 1) {
        temp_v0_2 = ovl0_func_800b8e68(7);
        if ((temp_v0_2 == temp_v0) && (ovl0_D_800fedbc == 0)) {
            ovl0_func_800b9038();
            ovl0_func_800b9150(&ovl0_D_8009ace0);
            ovl0_func_800b95e8(0x182, 0.0f);
            ovl0_func_800b95e8(0x253, 0.0f);
            ovl0_func_800b95e8(0x148, 0.0f);
            ovl0_func_800b8e0c(0xB, 1);
            ovl0_func_800b907c(3);
            ovl0_D_800fedbc = temp_v0_2;
        }
    }
    temp_v0_3 = ovl0_func_800b8e68(3);
    if (temp_v0_3 == 1) {
        temp_v0_4 = ovl0_func_800b8e68(8);
        if ((temp_v0_4 == temp_v0_3) && (ovl0_D_800fedbc == 0)) {
            ovl0_func_800b9038();
            ovl0_func_800b9150(&ovl0_D_8009ace0);
            ovl0_func_800b95e8(0x181, 0.0f);
            ovl0_func_800b8e0c(0xB, 1);
            ovl0_func_800b907c(2);
            ovl0_D_800fedbc = temp_v0_4;
        }
    }
    temp_v0_5 = ovl0_func_800b8e68(3);
    if (temp_v0_5 == 1) {
        temp_v0_6 = ovl0_func_800b8e68(9);
        if ((temp_v0_6 == temp_v0_5) && (ovl0_D_800fedbc == 0)) {
            ovl0_func_800b9038();
            ovl0_func_800b9150(&ovl0_D_8009ace0);
            ovl0_func_800b95e8(0x181, 0.0f);
            ovl0_func_800b8e0c(0xB, 1);
            ovl0_func_800b907c(1);
            ovl0_D_800fedbc = temp_v0_6;
        }
    }
    temp_v0_7 = ovl0_func_800b8e68(5);
    if (temp_v0_7 == 1) {
        temp_v0_8 = ovl0_func_800b8e68(7);
        if ((temp_v0_8 == temp_v0_7) && (ovl0_D_800fedbc == 0)) {
            ovl0_func_800b9004();
            ovl0_func_800b9150(&ovl0_D_8009acec);
            ovl0_func_800b95e8(0x3A, 0.0f);
            ovl0_func_800b8e0c(0xA, 1);
            ovl0_func_800b907c(0);
            ovl0_D_800fedbc = temp_v0_8;
        }
    }
    temp_v0_9 = ovl0_func_800b8e68(4);
    if (temp_v0_9 == 1) {
        temp_v0_10 = ovl0_func_800b8e68(9);
        if ((temp_v0_10 == temp_v0_9) && (ovl0_D_800fedbc == 0)) {
            ovl0_func_800b9004();
            ovl0_func_800b9150(&ovl0_D_8009acec);
            ovl0_func_800b95e8(0x3A, 0.0f);
            ovl0_func_800b8e0c(0xA, 1);
            ovl0_func_800b907c(0);
            ovl0_D_800fedbc = temp_v0_10;
        }
    }
    temp_v0_11 = ovl0_func_800b8e68(6);
    if (temp_v0_11 == 1) {
        temp_v0_12 = ovl0_func_800b8e68(8);
        if ((temp_v0_12 == temp_v0_11) && (ovl0_D_800fedbc == 0)) {
            ovl0_func_800b9004();
            ovl0_func_800b9150(&ovl0_D_8009acec);
            ovl0_func_800b95e8(0x3A, 0.0f);
            ovl0_func_800b95e8(0x143, 0.0f);
            ovl0_func_800b8e0c(0xA, 1);
            ovl0_func_800b907c(0);
            ovl0_D_800fedbc = temp_v0_12;
        }
    }
    temp_v0_13 = ovl0_func_800b8e68(3);
    if ((temp_v0_13 == 1) && (ovl0_func_800b8e68(8) == 0) && (ovl0_func_800b8e68(9) == 0) && (ovl0_func_800b8e68(7) == 0) && (ovl0_D_800fedbc == 0)) {
        ovl0_func_800b9004();
        ovl0_func_800b9150(&ovl0_D_8009acec);
        ovl0_func_800b95e8(0x26B, 0.0f);
        ovl0_func_800b95e8(0x3A, 0.0f);
        ovl0_D_800fedbc = temp_v0_13;
        ovl0_func_800b8e0c(0xA, 1);
        ovl0_func_800b907c(0);
    }
    if ((ovl0_func_800b9218() < -24.0f) && (ovl0_D_800fedc0 == 0)) {
        ovl0_D_800fedc0 = 1;
        ovl0_func_800b95c4(0x26B);
        ovl0_func_800b8eb8(2, 1);
        ovl0_func_800b9130(&ovl0_func_800fa654, 1.5f);
    }
    if (ovl0_func_800b8ee8(2) >= 2) {
        ovl0_func_800b9004();
        ovl0_func_800b9150(&ovl0_D_8009acec);
        ovl0_func_800b95e8(0x26B, 0.0f);
        ovl0_func_800b95e8(0x3A, 0.0f);
        ovl0_D_800fedbc = 1;
        ovl0_func_800b8e0c(0xA, 1);
        ovl0_func_800b907c(0);
    }
    temp_v0_14 = ovl0_func_800b8e68(0x14);
    if ((temp_v0_14 == 1) && (ovl0_D_800fedc4 == 0)) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x1F0, 0.0f);
        ovl0_D_800fedc4 = temp_v0_14;
    }
    temp_v0_15 = ovl0_func_800b8e68(0x15);
    if ((temp_v0_15 == 1) && (ovl0_D_800fedc8 == 0)) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x1F0, 0.0f);
        ovl0_D_800fedc8 = temp_v0_15;
    }
    temp_v0_16 = ovl0_func_800b8e68(0x16);
    if ((temp_v0_16 == 1) && (ovl0_D_800fedcc == 0)) {
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x1F0, 0.0f);
        ovl0_D_800fedcc = temp_v0_16;
    }
    ovl0_func_800fa660(arg0);
    return 0;
}
