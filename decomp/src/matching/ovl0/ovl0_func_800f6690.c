/* @rodata_f32 0x41700000=ovl0_D_8009aaac 0x41200000=ovl0_D_8009aab0 */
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

extern u8 ovl0_func_800b8e0c(s32, s32);
extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8ee8(s32);
extern void ovl0_func_800b8f2c(s32, s32);
extern void ovl0_func_800b8f7c(s32);
extern void ovl0_func_800b9004(void);
extern void ovl0_func_800b9038(void);
extern void ovl0_func_800b9150(void *);
extern f32 ovl0_func_800b916c(void *);
extern void ovl0_func_800b9244(void *, f32, s32, f32);
extern void ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b9664(s32);
extern void ovl0_func_800f68bc(f32);
extern s32 ovl0_D_8009aa88;
extern s32 ovl0_D_8009aa98;
extern s32 ovl0_D_8009aaa4;
extern s32 ovl0_D_800feca0;
extern s32 ovl0_D_800feca4;
extern s32 ovl0_D_800feca8;
extern s32 ovl0_D_800fecac;
extern s32 ovl0_D_800fecb4;
s32 ovl0_func_800f6690(f32 arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    if ((ovl0_func_800b916c(&ovl0_D_8009aa88) <= 15.0f) && (ovl0_D_800feca0 == 0)) {
        ovl0_D_800feca0 = 1;
        ovl0_func_800b8e0c(8, 1);
        ovl0_func_800b8f2c(0, 1);
        ovl0_func_800b95e8(0x15A, 0.0f);
        ovl0_func_800b95e8(0x266, 2.0f);
        ovl0_D_800fecb4 = 1;
    }
    if ((ovl0_func_800b916c(&ovl0_D_8009aa98) <= 10.0f) && (ovl0_D_800feca4 == 0)) {
        ovl0_D_800feca4 = 1;
        ovl0_func_800b8e0c(6, 1);
        ovl0_func_800b95e8(0x158, 0.0f);
        ovl0_func_800b95e8(0x265, 2.0f);
        ovl0_func_800b95e8(0xE2, 0.0f);
    }
    temp_v0 = ovl0_func_800b8e68(5);
    if ((temp_v0 == 1) && (ovl0_D_800feca8 == 0)) {
        ovl0_D_800feca8 = temp_v0;
        ovl0_func_800b9004();
        ovl0_func_800b9150(&ovl0_D_8009aaa4);
        ovl0_func_800b95e8(0x267, 0.0f);
        ovl0_func_800b9244(&ovl0_D_8009aa88, 0.05f, 0, 5.0f);
        ovl0_func_800b9664(6);
    }
    temp_v0_2 = ovl0_func_800b8ee8(3);
    if ((temp_v0_2 == 1) && (ovl0_D_800feca8 == 0)) {
        ovl0_D_800feca8 = temp_v0_2;
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x15F, 0.0f);
        ovl0_func_800b95e8(0xFD, 2.0f);
    }
    if ((ovl0_func_800b8ee8(5) == 7) && (ovl0_D_800fecac == 0)) {
        ovl0_D_800fecac = 1;
        ovl0_func_800b9038();
        ovl0_func_800b8f7c(1);
        ovl0_func_800b8f7c(2);
        ovl0_func_800b9244(&ovl0_D_8009aa88, 0.025f, 0, 5.0f);
        ovl0_func_800b95e8(0x11E, 1.0f);
        ovl0_func_800b95e8(0x277, 0.0f);
    }
    ovl0_func_800f68bc(arg0);
    return 0;
}
