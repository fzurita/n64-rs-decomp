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

extern s32 func_8004dcec();
extern s32 func_8004e714();
extern s32 func_80050c98();
extern s32 func_80050dc0();
extern s32 ovl1_D_800995cc;
extern s32 ovl1_D_800995e4;
extern s32 ovl1_D_800995ec;
extern s32 ovl1_D_800c08f0;
void ovl1_func_800bb97c(void) {
    s32 temp_v0;
    void *temp_a0;

    func_8004dcec(&ovl1_D_800995cc, 0, 0, 0);
    temp_v0 = func_8004e714(&ovl1_D_800995e4);
    ovl1_D_800c08f0 = temp_v0;
    func_80050dc0(temp_v0, 0, 0x60000, 0);
    temp_a0 = (*(s32 **)((s8 *)((*(s32 **)((s8 *)(func_80050c98(ovl1_D_800c08f0, &ovl1_D_800995ec, 0)) + (0x10)))) + (8)));
    (*(s32 *)((s8 *)(temp_a0) + (0xC))) = (s32) ((*(s32 *)((s8 *)(temp_a0) + (0xC))) | 0x800000);
}
