/* @rodata_f32 0x3f800000=ovl1_D_80096ba0 */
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

extern void func_80059118(s32, void *, s32);
extern void func_800779e4(s32, u8, s32);
extern f32 func_80077ca4(u16, u16, f32);
extern void *func_800799b0(s32, s32);
extern void *func_80079a70(s32, void *, s32, s32, s32);
extern void func_80079bc8(s32, u8, void *);
extern s32 ovl1_D_80096b94;
extern s32 ovl1_D_80096b98;
extern s32 ovl1_D_80096b9c;
extern s32 ovl1_D_800bda34;
extern s32 ovl1_D_800bf03c;

void ovl1_func_800a2e74(void) {
    u8 i;

    func_80079a70(0, &ovl1_D_80096b94, 6, -0x100, 0x72);
    func_80079a70(0, &ovl1_D_80096b94, 9, -0x100, 0x72);
    func_80077ca4(0, 6, 1.0f);
    func_80077ca4(0, 9, 1.0f);
    func_80059118(ovl1_D_800bf03c, func_800799b0(0, 6), 0x19);
    func_80059118(ovl1_D_800bf03c, func_800799b0(0, 9), 0x19);
    func_80079a70(0, &ovl1_D_80096b98, 4, -0x100, 0x76);
    func_80079a70(0, &ovl1_D_80096b98, 7, -0x100, 0x76);
    func_80079a70(0, &ovl1_D_80096b9c, 5, -0x100, 0x76);
    func_80079a70(0, &ovl1_D_80096b9c, 8, -0x100, 0x76);
    for (i = 4; i < 10; i++) {
        func_800779e4(0, i, 0);
        func_80079bc8(0, i, &ovl1_D_800bda34);
        func_80077ca4(0, i, 1.0f);
    }
}
