/* @rodata_f32 0x41700000=ovl0_D_80098980 */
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

extern s32 ovl0_func_800c96c8();
extern f32 ovl0_func_800c9890();
extern f32 ovl0_func_800cb96c();
extern f32 ovl0_func_800cba3c();
extern f32 ovl0_func_800cbb10();
extern f32 ovl0_func_800cbc04();
extern s32 ovl0_func_800cbd30();
extern f32 ovl0_func_800cbd38();
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, f32);
extern f32 ovl0_D_800fc500[];
void ovl0_func_800c9344(void *arg0) {
    void *fn;
    u8 *temp_a3;

    temp_a3 = *(u8 **)((s8 *)arg0 + 0x34);
    *(s8 *)((s8 *)arg0 + 0x5E) = 0;
    *(s8 *)((s8 *)arg0 + 0x5F) = 0;
    switch (*(u8 *)((s8 *)arg0 + 0x5D)) {
    case 0: fn = &ovl0_func_800c96c8; break;
    case 1: fn = &ovl0_func_800c9890; break;
    case 2: fn = &ovl0_func_800cb96c; break;
    case 3: fn = &ovl0_func_800cba3c; break;
    case 4: fn = &ovl0_func_800cbb10; break;
    case 5: fn = &ovl0_func_800cbc04; break;
    case 6: fn = &ovl0_func_800cbd30; break;
    case 7: fn = &ovl0_func_800cbd38; break;
    default: return;
    }
    ovl0_func_800e4674(*(s32 *)((s8 *)arg0 + 0x38), *(s32 *)(temp_a3 + 0xD0), *(s32 *)(temp_a3 + 0xD4), *(s32 *)(temp_a3 + 0xD8), *(f32 *)(temp_a3 + 0xDC), fn, 0, ovl0_D_800fc500[*(u8 *)((s8 *)arg0 + 0x5D)], 15.0f, 0.0f);
}
