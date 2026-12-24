/* @rodata_f32 0x3f99999a=ovl1_D_80099548 */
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

extern s32 sprintf(char *, void *, ...);
extern void func_80059118(s32, void *, s32);
extern f32 func_80077ca4(u16, u16, f32);
extern void *func_800799b0(s32, s32);
extern void *func_80079a70(s32, void *, s32, s32, s32);
extern void func_80079bc8(s32, s32, void *);
extern void ovl1_func_800bc394(f32);
extern s32 ovl1_D_8009951c;
extern s32 ovl1_D_8009953c;
extern s32 ovl1_D_800bdc60;
extern u8 ovl1_D_800bdc64;
extern s32 ovl1_D_800c0868;

void ovl1_func_800afdac(u8 *arg0) {
    char buf[64];
    u8 counts[4];
    u8 i;

    counts[3] = 0;
    counts[2] = 0;
    counts[1] = 0;
    counts[0] = 0;
    if (arg0 != NULL) {
        for (i = 0; i < 19; i++) {
            counts[arg0[i]]++;
        }
    }
    sprintf(buf, &ovl1_D_8009951c, counts[3], counts[2], counts[1]);
    func_80079a70(8, &ovl1_D_8009953c, 1, -0x74, -0x7F);
    func_80079a70(8, buf, 2, -0x7C, -0x7F);
    func_80079a70(8, buf, 3, -0x7B, -0x7D);
    func_80059118(ovl1_D_800c0868, func_800799b0(8, 1), 0xF);
    func_80059118(ovl1_D_800c0868, func_800799b0(8, 2), 0xA);
    func_80059118(ovl1_D_800c0868, func_800799b0(8, 3), 0xC);
    func_80079bc8(8, 1, &ovl1_D_800bdc64);
    func_80079bc8(8, 2, &ovl1_D_800bdc64);
    func_80079bc8(8, 3, &ovl1_D_800bdc60);
    func_80077ca4(8, 1, 1.0f);
    func_80077ca4(8, 2, 1.2f);
    func_80077ca4(8, 3, 1.2f);
    ovl1_func_800bc394(0.0f);
}
