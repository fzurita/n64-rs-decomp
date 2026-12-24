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

s32 func_80088528(u8 arg0) {
    s32 temp_v0;
    u8 var_a0;

    var_a0 = arg0;
    temp_v0 = var_a0;
    switch (temp_v0) {
    case 0x80:
        var_a0 = 0x80;
        break;
    case 0x81:
        var_a0 = 0x82;
        break;
    case 0x82:
        var_a0 = 0xA0;
        break;
    case 0x83:
        var_a0 = 0xA1;
        break;
    case 0x84:
        var_a0 = 0x83;
        break;
    case 0x85:
        var_a0 = 0x84;
        break;
    }
    return var_a0;
}
