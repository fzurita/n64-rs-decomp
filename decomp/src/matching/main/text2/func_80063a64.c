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

extern s32 func_80007358();
extern s32 func_800074cc();
extern s32 func_80063d88();
extern s32 D_80093c60;
extern u8 D_8012b151;
void func_80063a64(u8 arg0) {
    s32 temp_v0;

    temp_v0 = func_80007358(4, 0x800, arg0, &func_80063d88);
    D_80093c60 = temp_v0;
    func_800074cc(temp_v0);
    D_8012b151 = 0;
}
