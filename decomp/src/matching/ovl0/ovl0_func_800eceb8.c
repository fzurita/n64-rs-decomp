/* @rodata_f32 0x3fa8a8a9=ovl0_D_8009a274 0x42455249=ovl0_D_8009a278 */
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

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x10]; Vec3 pos; } Actor_eceb8;
typedef struct { u8 pad[0x14]; s32 f14; u8 pad2[8]; f32 f20; } Cam_801298f0;
extern void func_800129f4(s32, s32, u16, u16, u16, s32, s32, s32);
extern void func_8003cb3c(f32);
extern Actor_eceb8 *func_8003eed8(const char *);
extern void func_8003f1d0(void);
extern void func_8003f804(void);
extern void func_80049f00(s32, const char *);
extern void func_8004da40(s32, s32);
extern void func_8004f1dc(s32);
extern u16 func_8005fe50(void);
extern u16 func_8005fe60(void);
extern void ovl0_func_800f2154(s32);
extern const char *D_80092c90;
extern const char *D_80092ce0;
extern f32 ovl0_D_800fdbcc;
extern s32 ovl0_D_800fe5d8;
extern f32 ovl0_D_800fe5dc;
extern u8 ovl0_D_800fe5e0;
extern s32 ovl0_D_800fe60c;
extern s32 ovl0_D_800fe610;
extern Vec3 D_801281c8;
extern Cam_801298f0 D_801298f0;
s32 ovl0_func_800eceb8(void) {
    Cam_801298f0 *view;
    s32 y0;
    if (ovl0_D_800fe610 != 7 && ovl0_D_800fe610 != 0) {
        return 0;
    }
    if (D_80092ce0 != D_80092c90) {
        Actor_eceb8 *actor = func_8003eed8(D_80092ce0);
        D_801281c8 = actor->pos;
        ovl0_D_800fe60c |= 8;
        func_8003f1d0();
    }
    func_80049f00(0, D_80092ce0);
    view = &D_801298f0;
    func_8003cb3c(1.3176471f);
    view->f20 = 49.330357f;
    view->f14 = ((s32)func_8005fe60() * 0xAA) / 224;
    y0 = ((s32)func_8005fe60() - view->f14) / 2;
    func_800129f4(0, 0, (u16)y0, func_8005fe50(), (u16)(func_8005fe60() - 1 - y0), 0, 0, 0);
    func_8004da40(0, -4);
    ovl0_D_800fe60c |= 4;
    ovl0_D_800fe60c |= 0x100;
    ovl0_D_800fdbcc = 0.0f;
    ovl0_D_800fe610 = 7;
    ovl0_D_800fe5e0 = 0;
    ovl0_D_800fe5dc = 0.0f;
    ovl0_D_800fe5d8 = 3;
    func_8003f804();
    func_8004f1dc(0);
    ovl0_func_800f2154(0);
    return 1;
}
