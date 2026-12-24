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

extern s32 func_8000798c();
extern s32 D_80102944;
void func_80005a7c(s32 arg0) {
    s32 var_a1;

    var_a1 = arg0;
    if (var_a1 <= 0) {
        var_a1 = 0x20;
    }
    func_8000798c(D_80102944, var_a1 & 0xFF);
}
