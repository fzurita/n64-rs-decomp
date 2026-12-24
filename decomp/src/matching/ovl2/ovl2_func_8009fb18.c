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

extern s32 func_800050c4();
extern s32 c_memcpy();
extern s32 func_8004d0d4();
extern s32 D_8002e4d0;
extern s32 ovl2_D_800a1940;
extern s32 D_801288cc;
void ovl2_func_8009fb18(void) {
    func_8004d0d4();
    func_800050c4(D_801288cc);
    c_memcpy(&D_8002e4d0, &ovl2_D_800a1940, 0x50);
}
