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

extern s32 D_80135374;
s32 func_80081950(s32 arg0) {
    s32 temp_v1;
    s32 var_a0;

    var_a0 = arg0;
    temp_v1 = var_a0 & 0xFF000000;
    if ((temp_v1 != 0x80000000) && (temp_v1 != 0xB0000000)) {
        var_a0 = ((s32 (*)()) D_80135374)();
    }
    return var_a0;
}
