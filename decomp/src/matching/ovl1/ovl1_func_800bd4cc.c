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
    s32 pad[3];
    s32 flags[32];
} Unk80121710;

extern Unk80121710 D_80121710;

s32 ovl1_func_800bd4cc(u8 arg0, u8 arg1, u8 arg2) {
    s32 var_a3;

    var_a3 = 0xFF;
    switch (arg1) {
    case 0:
        var_a3 = 5;
        break;
    case 1:
        var_a3 = 4;
        break;
    case 2:
        var_a3 = 2;
        break;
    case 3:
        var_a3 = 7;
        break;
    case 4:
        var_a3 = 6;
        break;
    case 6:
    case 7:
        var_a3 = 0xFF;
        break;
    case 5:
    case 8:
        var_a3 = 8;
        break;
    }
    if (arg0 == 8) {
        if (!arg1) {
            var_a3 = 1;
        }
    }
    if (var_a3 == 2) {
        if (D_80121710.flags[arg2] & 0x800) {
            var_a3 = 3;
        }
    }
    if (var_a3 == 5) {
        if (D_80121710.flags[arg2] & 0x2000) {
            var_a3 = 8;
        }
    }
    if ((var_a3 == 7) && (D_80121710.flags[arg2] & 0x4000)) {
        var_a3 = 9;
    }
    return var_a3;
}
