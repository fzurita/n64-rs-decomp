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

extern u8 D_8012173c;
extern s32 D_8012b160;
extern u8 func_80007064(s32, s32, s32, void *, s32);

s32 func_80063bd8(void) {
    u8 err;
    if (D_8012173c != 0) {
        return 0;
    }
    err = func_80007064(1, 0, 0, &D_8012b160, 0xB0);
    if (err != 0) {
        err = func_80007064(1, 0, 1, &D_8012b160, 0xB0);
    }
    return err == 0;
}
