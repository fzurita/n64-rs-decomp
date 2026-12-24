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

extern s32 func_8000227c();
extern s32 D_80128850;
extern s32 D_80128854;
void func_8004c27c(void) {
    s32 var_s0;
    void *temp_a0;

    var_s0 = 0;
    if (D_80128850 > 0) {
        do {
            temp_a0 = (var_s0 * 0x10) + D_80128854;
            if ((*(u16 *)((s8 *)(temp_a0) + (6))) & 0x8000) {
                func_8000227c((*(s32 *)(temp_a0)));
            }
            var_s0 += 1;
        } while (var_s0 < D_80128850);
    }
    func_8000227c(D_80128854);
}
