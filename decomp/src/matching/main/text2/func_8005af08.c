/* @rodata_f32 0x42480000=D_800334ec 0x40000000=D_800334f0 */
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

extern s32 func_80086074(s32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, s32, s32);
extern s32 D_801298ec;
extern s32 D_8012a620;
extern f32 D_8012a6d0;
extern f32 D_8012a6e0;
extern f32 D_8012a6f8;
void func_8005af08(void) {
    (*(f32 *)(&D_8012a6f8)) = (*(f32 *)((s8 *)(D_801298ec) + (0x4C)));
    (*(f32 *)((s8 *)(&D_8012a6f8) + (4))) = (f32) (*(f32 *)((s8 *)(D_801298ec) + (0x50)));
    (*(f32 *)((s8 *)(&D_8012a6f8) + (8))) = (f32) (*(f32 *)((s8 *)(D_801298ec) + (0x54)));
    (*(f32 *)(&D_8012a6d0)) = (*(f32 *)((s8 *)(D_801298ec) + (0x30)));
    (*(f32 *)((s8 *)(&D_8012a6d0) + (4))) = (f32) (*(f32 *)((s8 *)(D_801298ec) + (0x3C)));
    (*(f32 *)((s8 *)(&D_8012a6d0) + (8))) = (f32) (*(f32 *)((s8 *)(D_801298ec) + (0x48)));
    (*(f32 *)(&D_8012a6e0)) = -(*(f32 *)((s8 *)(D_801298ec) + (0x2C)));
    (*(f32 *)((s8 *)(&D_8012a6e0) + (4))) = (f32) -(*(f32 *)((s8 *)(D_801298ec) + (0x38)));
    (*(f32 *)((s8 *)(&D_8012a6e0) + (8))) = (f32) -(*(f32 *)((s8 *)(D_801298ec) + (0x44)));
    func_80086074(&D_8012a620, &D_8012a6f8, &D_8012a6d0, &D_8012a6d0, &D_8012a6e0, 2.0f, 2.0f, 50.0f, 0, 0x7F);
}
