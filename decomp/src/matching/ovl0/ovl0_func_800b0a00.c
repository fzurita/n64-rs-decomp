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
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0xF];
    u8 f23;
} S_80121710;
extern s32 ovl0_D_800fd898;
extern S_80121710 D_80121710;
extern s16 D_801288d0;
extern u16 D_80128c2c;
void ovl0_func_800b0a00(void) {
    s32 temp_v0;

    if (D_80121710.f10 & 0x60) {
        ovl0_D_800fd898 = D_80121710.f10;
        if (D_80121710.f23 != 0) {
            D_80121710.f10 |= 1;
        }
        temp_v0 = D_80121710.f10 & 1;
        D_801288d0 = temp_v0;
        D_80128c2c = temp_v0;
    }
}
