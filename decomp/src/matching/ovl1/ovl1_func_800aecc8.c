/* @rodata_f32 0x3f19999a=ovl1_D_80099430 0x3f400000=ovl1_D_80099434 0x437e0000=ovl1_D_80099438,ovl1_D_80099448 0x3f0ccccd=ovl1_D_8009943c 0x4f000000=ovl1_D_80099440,ovl1_D_8009944c 0x3f200000=ovl1_D_80099444 0x3f4ccccd=ovl1_D_80099450 */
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
    u8 r, g, b, a;
} Color4;

typedef struct {
    u8 pad0[0x24];
    f32 scaleX;
    f32 scaleY;
    Color4 color;
} FontLayer;

extern u8 func_80063ae8(void);
extern void func_800779e4(s32, s32, u8);
extern f32 func_80077ca4(u16, u16, f32);
extern FontLayer *func_800799b0(s32, s32);
extern void *func_80079a70(s32, void *, s32, s32, s32);
extern s32 ovl1_D_80099428;
extern s32 ovl1_D_8009942c;
extern Color4 ovl1_D_800bdc60;
extern Color4 ovl1_D_800bdc64;

void ovl1_func_800aecc8(u8 *arg0, f32 arg1) {
    u8 isPal = func_80063ae8();

    if (arg0[4] == 0) {
        FontLayer *l1;
        FontLayer *l2;
        func_80079a70(8, isPal ? &ovl1_D_80099428 : &ovl1_D_8009942c, 1, isPal ? -0x41 : -0x4B, isPal ? -0xBE : -0xC1);
        func_80079a70(8, &ovl1_D_80099428, 2, -0x46, -0x93);
        l1 = func_800799b0(8, 1);
        l2 = func_800799b0(8, 2);
        l1->color = ovl1_D_800bdc60;
        l2->color = ovl1_D_800bdc64;
        func_80077ca4(8, 1, isPal ? 0.75f : 0.6f);
        func_80077ca4(8, 2, 0.6f);
        l1->scaleY = 0.625f;
        l2->scaleY = 0.55f;
        func_800779e4(8, 1, (u8)(u32)(arg1 * 254.0f));
        func_800779e4(8, 2, (u8)(u32)(arg1 * 254.0f));
        l1->scaleX *= 0.8f;
        l2->scaleX *= 0.8f;
    }
}
