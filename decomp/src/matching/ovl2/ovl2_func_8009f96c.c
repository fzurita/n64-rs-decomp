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

extern s32 ovl2_D_8009647c;
extern s32 ovl2_D_800964a4;
extern s32 ovl2_D_800964bc;
extern s32 ovl2_D_800964d4;
extern s32 ovl2_D_80096bb4;
extern s32 ovl2_D_80096bbc;
extern s32 ovl2_D_80096bcc;
s32 *ovl2_func_8009f96c(u8 arg0) {
    u32 temp_v1;

    temp_v1 = arg0;
    switch (temp_v1) {
    case 0x0:
    case 0x14:
    case 0x21:
    case 0x33:
    case 0x44:
    case 0x4A:
    case 0x4B:
        return NULL;
    case 0x42:
        return &ovl2_D_800964d4;
    case 0x2A:
        return &ovl2_D_80096bb4;
    case 0x2B:
        return &ovl2_D_80096bbc;
    case 0x2E:
        return &ovl2_D_80096bcc;
    case 0x28:
        return &ovl2_D_800964a4;
    case 0x41:
        return &ovl2_D_800964bc;
    case 0xD:
        return &ovl2_D_8009647c;
    default:
        return NULL;
    }
}
