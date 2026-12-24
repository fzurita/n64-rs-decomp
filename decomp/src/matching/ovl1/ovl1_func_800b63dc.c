/* @rodata_f32 0x3f800000=ovl1_D_80099aa8 0x3ef5c28f=ovl1_D_80099aac 0x43200000=ovl1_D_80099ab0 0x43540000=ovl1_D_80099ab4 0xc3800000=ovl1_D_80099ab8 0x3f99999a=ovl1_D_80099abc 0x437e0000=ovl1_D_80099ac0 0x4f000000=ovl1_D_80099ac4 */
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

extern void *func_8004d09c(s32);
extern void func_800779e4(u8, u8, u8);
extern f32 func_80077ca4(u16, u16, f32);
extern void *func_800799b0(u8, u8);
extern void *func_80079a70(u8, void *, u8, s16, s32);
extern void func_80079ba0(s32, s32, s32);
extern void func_80079bc8(u8, u8, void *);
extern u8 ovl1_D_800bdc6c;
extern u8 D_80121726;

void ovl1_func_800b63dc(u8 arg0, f32 arg1) {
    u8 a;
    u8 b;
    f32 scale;
    f32 xpos;
    void *sp;

    a = arg0 ? 9 : 8;
    b = arg0 ? 14 : 16;
    scale = arg0 ? 0.48f : 1.0f;
    xpos = arg0 ? 212.0f : 160.0f;

    if (D_80121726 != 0) {
        sp = func_800799b0(a, b);
        func_80079ba0(2, 0x200, 0);
        func_80079a70(a, func_8004d09c(0xD4), b, (s16)(s32)(xpos + -256.0f), 0xBE);
        func_80079bc8(a, b, &ovl1_D_800bdc6c);
        func_80077ca4(a, b, scale);
        if (arg0 != 0) {
            (*(f32 *)((s8 *)sp + 0x28)) *= 1.2f;
        }
        func_800779e4(a, b, (u8)(u32)(arg1 * 254.0f));
    } else {
        func_800779e4(a, b, 0);
    }
}
