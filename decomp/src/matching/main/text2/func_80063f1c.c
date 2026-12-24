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

s32 func_80063f1c(u8 arg0, u8 arg1) {
    s32 var_a2;
    u32 temp_v1;

    temp_v1 = arg0;
    var_a2 = 0;
    switch (temp_v1) {
    case 0:
        var_a2 = 6;
        if (arg1 == 1) {
block_3:
            var_a2 = 0xFF;
        }
        break;
    case 7:
        goto block_3;
    case 1:
        var_a2 = 0x14;
        break;
    case 3:
    case 4:
        var_a2 = 6;
        break;
    case 5:
        var_a2 = 0xF;
        break;
    case 2:
    case 6:
        var_a2 = 8;
        break;
    case 8:
        var_a2 = 0xA;
        break;
    }
    return var_a2;
}
