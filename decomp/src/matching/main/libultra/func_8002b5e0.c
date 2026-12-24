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

extern void func_8002a7a0();
extern s32 __osSiDeviceBusy();
extern s32 D_80000f04;
extern s32 D_80000f08;
s32 func_8002b5e0(s32 arg0, s32 arg1) {
    if (arg0 & 3) {
        func_8002a7a0(&D_80000f04, &D_80000f08, 0x34);
    }
    if (__osSiDeviceBusy() != 0) {
        return -1;
    }
    (*(s32 *)((arg0 | 0xA0000000))) = arg1;
    return 0;
}
