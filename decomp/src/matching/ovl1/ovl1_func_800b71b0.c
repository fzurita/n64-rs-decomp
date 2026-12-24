/* @rodata_f32 0x3e54ad4c=ovl1_D_80099b94 0x3e4ccccd=ovl1_D_80099b98 0x3e44ec4f=ovl1_D_80099b9c 0x3fb33333=ovl1_D_80099ba0,ovl1_D_80099bc4 0x3fac0831=ovl1_D_80099ba4 0x3fa872b0=ovl1_D_80099ba8 0x3dcccccd=ovl1_D_80099bac,ovl1_D_80099bc0 0x3d9fbe77=ovl1_D_80099bb0 0x3f95c28f=ovl1_D_80099bb4 0x3f333333=ovl1_D_80099bb8 0x3efae148=ovl1_D_80099bbc 0x3fd9999a=ovl1_D_80099bc8 0x3f9851ec=ovl1_D_80099bcc */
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
    u8 pad0[0x24];
    f32 f24, f28, f2C;
    u8 pad30[0x4C];
    f32 f7C, f80, f84;
} UnkLight;

extern UnkLight ovl1_D_800be04c;
extern UnkLight ovl1_D_800be104;

void ovl1_func_800b71b0(s32 arg0, u8 arg1) {
    switch (arg1) {
    case 0:
        ovl1_D_800be04c.f24 = 0.20769233f;
        ovl1_D_800be04c.f28 = 0.2f;
        ovl1_D_800be04c.f2C = 0.1923077f;
        ovl1_D_800be04c.f7C = 1.4f;
        ovl1_D_800be04c.f80 = 1.344f;
        ovl1_D_800be04c.f84 = 1.316f;
        break;
    case 1:
        ovl1_D_800be104.f24 = 0.1f;
        ovl1_D_800be104.f28 = 0.078f;
        ovl1_D_800be104.f2C = 0.078f;
        ovl1_D_800be104.f7C = 1.17f;
        ovl1_D_800be104.f80 = 0.7f;
        ovl1_D_800be104.f84 = 0.49f;
        break;
    case 2:
        ovl1_D_800be104.f24 = 0.1f;
        ovl1_D_800be104.f28 = 0.1f;
        ovl1_D_800be104.f2C = 0.1f;
        ovl1_D_800be104.f7C = 1.4f;
        ovl1_D_800be104.f80 = 1.4f;
        ovl1_D_800be104.f84 = 1.4f;
        break;
    case 3:
        ovl1_D_800be104.f24 = 0.0f;
        ovl1_D_800be104.f28 = 0.0f;
        ovl1_D_800be104.f2C = 0.0f;
        ovl1_D_800be104.f84 = 0.0f;
        ovl1_D_800be104.f7C = 1.7f;
        ovl1_D_800be104.f80 = 1.19f;
        break;
    }
}
