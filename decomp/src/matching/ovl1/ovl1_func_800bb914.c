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
extern s32 func_80050dc0();
extern s32 ovl1_func_800b01e8();
extern s32 ovl1_func_800bb97c();
extern s32 ovl1_D_80099574;
extern s32 ovl1_D_80099594;
extern s32 ovl1_D_800c08dc;
void ovl1_func_800bb914(void) {
    s32 temp_v0;

    func_8004dcec(&ovl1_D_80099574, 0, 0, 0);
    temp_v0 = func_8004e714(&ovl1_D_80099594);
    ovl1_D_800c08dc = temp_v0;
    func_80050dc0(temp_v0, 0, 0x01060000, 0);
    ovl1_func_800bb97c();
    ovl1_func_800b01e8(1, 0);
}
