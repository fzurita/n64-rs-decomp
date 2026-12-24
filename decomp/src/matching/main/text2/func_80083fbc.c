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

extern s32 func_800824c4();
extern s32 func_80089970();
s32 func_80083fbc(u16 arg0, u8 arg1, u8 arg2) {
    s32 var_s0;
    u8 var_s1;
    u8 var_s2;
    void *temp_v0;

    var_s1 = arg1;
    var_s2 = arg2;
    var_s0 = -1;
    temp_v0 = func_80089970(arg0);
    if (temp_v0 != NULL) {
        if (var_s1 == 0xFF) {
            var_s1 = (*(u8 *)((s8 *)(temp_v0) + (6)));
        }
        if (var_s2 == 0xFF) {
            var_s2 = (*(u8 *)((s8 *)(temp_v0) + (7)));
        }
        var_s0 = func_800824c4(((*(u16 *)((s8 *)(temp_v0) + (2))) << 0x10) | ((*(u8 *)((s8 *)(temp_v0) + (5))) << 8) | (*(u8 *)((s8 *)(temp_v0) + (4))), (*(u8 *)((s8 *)(temp_v0) + (8))) | 0x80, var_s1, var_s2, 0xFF, 0xFF, 0, 0xFF, (s32) (*(u8 *)((s8 *)(temp_v0) + (9))), 0);
    }
    return var_s0;
}
