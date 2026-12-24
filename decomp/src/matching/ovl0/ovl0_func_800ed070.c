/* @rodata_f32 0x3f800000=ovl0_D_8009a27c 0x42820000=ovl0_D_8009a280 */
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

typedef struct { s8 f0[4]; s8 f4; } S_1216e0;
typedef struct { u8 pad[0x180]; s32 f180; } Craft_180;
typedef struct { u8 pad[0x14]; s32 f14; u8 pad2[8]; f32 f20; } Cam_801298f0;
extern void func_80012a40(void);
extern void func_8003cb3c(f32);
extern void func_8003f804(void);
extern void func_8004a3b0(s32);
extern void func_8004da40(s32, s32);
extern void func_8004f1dc(s32);
extern u16 func_8005fe60(void);
extern void ovl0_func_800a12a0(void *, void *);
extern void ovl0_func_800f090c(void);
extern void ovl0_func_800f09f4(void);
extern void ovl0_func_800f2154(s32);
extern s32 ovl0_D_800fe5d0;
extern s32 ovl0_D_800fe5d8;
extern f32 ovl0_D_800fe5dc;
extern u8 ovl0_D_800fe5e0;
extern u8 ovl0_D_800fe608;
extern s32 ovl0_D_800fe60c;
extern s32 ovl0_D_800fe610;
extern S_1216e0 D_801216e0;
extern u8 D_80121711;
extern Craft_180 D_8012898c;
extern Cam_801298f0 D_801298f0;
s32 ovl0_func_800ed070(void) {
    Cam_801298f0 *view;
    if (D_8012898c.f180 & 0x380000) {
        if (--D_801216e0.f0[ovl0_D_800fe608] == 0) {
            D_801216e0.f4 = 3;
            ovl0_D_800fe5d0 |= 1;
            return 1;
        }
    }
    if (ovl0_D_800fe5d0 & 0xC) {
        ovl0_D_800fe610 = (ovl0_D_800fe5d0 & 4) ? 4 : 3;
        ovl0_D_800fe5d0 &= ~4;
        ovl0_D_800fe5d0 &= ~8;
        ovl0_D_800fe5e0 = 0;
        ovl0_D_800fe5dc = 0.0f;
        return 1;
    }
    ovl0_D_800fe60c &= ~8;
    ovl0_func_800f090c();
    ovl0_func_800f2154(0);
    ovl0_func_800a12a0(&D_8012898c, (u8 *)&D_8012898c + 4);
    func_8004a3b0(0);
    view = &D_801298f0;
    func_8003cb3c(1.0f);
    view->f14 = func_8005fe60();
    view->f20 = 65.0f;
    func_80012a40();
    func_8004da40((D_80121711 != 4) ? 0x24 : 0, -10);
    ovl0_D_800fe60c &= ~4;
    ovl0_D_800fe60c &= ~0x100;
    ovl0_D_800fe610 = 0;
    ovl0_D_800fe5e0 = 0;
    ovl0_D_800fe5dc = 0.0f;
    ovl0_D_800fe5d8 = 3;
    func_8003f804();
    func_8004f1dc(0);
    if (D_8012898c.f180 & 0x780000) {
        ovl0_func_800f09f4();
        ovl0_D_800fe610 = 1;
        ovl0_D_800fe5e0 = 1;
        ovl0_D_800fe5dc = 0.0f;
        ovl0_D_800fe5d0 &= ~2;
    }
    return 1;
}
