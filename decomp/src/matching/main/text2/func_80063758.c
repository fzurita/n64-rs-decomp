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

extern s32 func_80007ff0();
extern s32 func_8006274c();
extern s32 func_80062c48();
extern s32 func_80062fc8();
extern s32 func_80063c64();
extern s32 D_8012b160;
void func_80063758(void) {
    func_80062fc8();
    func_80007ff0(&D_8012b160, 0, 0xB0);
    func_8006274c();
    func_80063c64();
    func_80062c48();
}
