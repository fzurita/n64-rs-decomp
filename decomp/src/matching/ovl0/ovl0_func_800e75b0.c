/* @rodata_f32 0x3f000000=ovl0_D_80099f7c,ovl0_D_80099f80 0x41200000=ovl0_D_80099f84 0x3f800000=ovl0_D_80099f88 0x43340000=ovl0_D_80099f8c 0x3dcccccd=ovl0_D_80099f90 0x4b189680=ovl0_D_80099f94 0x41340000=ovl0_D_80099f98 0x41b40000=ovl0_D_80099f9c 0x40a00000=ovl0_D_80099fa0 0x3fe66666=ovl0_D_80099fa4 0x3ecccccd=ovl0_D_80099fa8 */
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
extern void func_80007ff0(void *, s32, s32);
extern Vec3 *func_8003752c(u16);
extern u8 *func_8003eed8(const char *);
s32 ovl0_func_800e75b0(u8 *arg0, const u8 *arg1, f32 arg2, f32 arg3, s32 arg4) {
    u8 *s0 = arg0 + 8;
    u8 *s2 = arg0 + 0x50;
    f32 f20 = arg3;
    f32 scale;
    *(s8 *)(arg0 + 0x112) = 4;
    if (*arg1 != 0) {
        u8 *act = func_8003eed8(arg1);
        if (act != NULL) {
            switch (*(u8 *)(act + 2)) {
            case 6:
                *(s16 *)(s0 + 0xEC) = 1;
                *(Vec3 *)(arg0 + 0xD0) = *(Vec3 *)(act + 0x10);
                *(Vec3 *)(arg0 + 0xE8) = *(Vec3 *)(act + 0x28);
                *(f32 *)(s0 + 0xD4) = *(f32 *)(act + 0x10) + *(f32 *)(act + 0x28) * 0.5f;
                *(f32 *)(s0 + 0xD8) = *(f32 *)(act + 0x14) + *(f32 *)(act + 0x2C) * 0.5f;
                *(f32 *)(s0 + 0xDC) = *(f32 *)(act + 0x18) + *(f32 *)(act + 0x30) * 0.5f;
                goto done_area;
            case 7:
                *(s16 *)(s0 + 0xEC) = 2;
                *(Vec3 *)(arg0 + 0xD0) = *(Vec3 *)(act + 0x10);
                *(f32 *)(s0 + 0xE0) = *(f32 *)(act + 0x1C);
                *(f32 *)(s0 + 0xD4) = *(f32 *)(s0 + 0xC8);
                *(f32 *)(s0 + 0xDC) = *(f32 *)(s0 + 0xD0);
                *(f32 *)(s0 + 0xD8) = *(f32 *)(s0 + 0xCC) - *(f32 *)(s0 + 0xE0) * 0.5f;
                goto done_area;
            }
        }
    }
    {
        Vec3 *pos = func_8003752c(*(u16 *)(arg0 + 0x198));
        *(Vec3 *)(s0 + 0xD4) = *pos;
        *(Vec3 *)(s0 + 0xC8) = *(Vec3 *)(s0 + 0xD4);
        *(s16 *)(s0 + 0xEC) = 0;
    }
done_area:
    *(Vec3 *)(s0 + 0x98) = *(Vec3 *)(s0 + 0xD4);
    *(s32 *)(s0 + 0xA4) = 0;
    *(s32 *)(s0 + 0xA8) = 0;
    *(s32 *)(s0 + 0xB0) = 0;
    *(s32 *)(s0 + 0xB8) = 0;
    *(s32 *)(s0 + 0xBC) = 0;
    *(s32 *)(s0 + 0xC0) = 0;
    *(s32 *)(s0 + 0xC4) = 0;
    *(s8 *)(s0 + 0x96) = 0;
    *(f32 *)(s0 + 0x18) = arg2;
    *(f32 *)(s0 + 0x20) = arg2;
    *(f32 *)(s0 + 0x3C) = arg2;
    *(s32 *)(s0 + 0x2C) = 0;
    *(s32 *)(s0 + 0x30) = 0;
    *(f32 *)(s0 + 0xAC) = 1.0f;
    *(f32 *)(s0 + 0xB4) = 1.0f;
    if (f20 < 10.0f) {
        f20 = 10.0f;
    }
    if (f20 > 180.0f) {
        f20 = 180.0f;
    }
    scale = (f32)arg4 / 10.0f;
    *(f32 *)(s0 + 0x1C) = f20;
    *(f32 *)(s0 + 0x24) = f20;
    *(f32 *)(s0 + 0x34) = 1.0f - scale;
    if (*(f32 *)(s0 + 0x34) < 0.1f) {
        *(f32 *)(s0 + 0x34) = 0.1f;
    }
    *(f32 *)(s0 + 0xF8) = 10000000.0f;
    *(f32 *)(s0 + 0x28) = 10000000.0f;
    *(s32 *)(s0 + 0xF4) = 0;
    *(s16 *)(s0 + 0xF2) = 0;
    *(f32 *)(s0 + 0x38) = scale + 1.0f;
    *(f32 *)(s2 + 0) = 11.25f;
    *(f32 *)(s2 + 4) = 22.5f;
    *(f32 *)(s2 + 8) = *(f32 *)(s0 + 0x34) * 5.0f;
    if (*(f32 *)(s2 + 8) < 1.8f) {
        *(f32 *)(s2 + 8) = 1.0f;
    }
    *(f32 *)(s2 + 0xC) = *(f32 *)(s0 + 0x34) + *(f32 *)(s0 + 0x34);
    if (*(f32 *)(s2 + 0xC) < 1.0f) {
        *(f32 *)(s2 + 0xC) = 0.4f;
    }
    *(s32 *)(s0 + 0x100) = 0;
    func_80007ff0(s2 + 0x10, 0xFF, 0x15);
    return 1;
}
