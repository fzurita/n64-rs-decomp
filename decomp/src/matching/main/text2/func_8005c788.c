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

extern s32 func_8005b934(s32, u8, f32, s32);
extern s32 D_800fe610;
extern u8 D_8012a812;
void func_8005c788(s32 arg0, u8 arg1, f32 arg2, u8 arg3) {
    if ((D_800fe610 == 0) && ((arg3 == 0) || (D_8012a812 == 0x10))) {
        func_8005b934(arg0, arg1, arg2, (arg3 != 0) ? 8 : 0);
    }
}
