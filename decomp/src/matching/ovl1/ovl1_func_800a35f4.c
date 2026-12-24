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

extern s32 func_8000a2a4();
extern s32 func_8005c334();
extern s32 func_8008da98();
extern s32 func_8008dae0();
extern s32 ovl1_func_800a5030();
extern s32 ovl1_func_800a53c8();
extern s32 ovl1_D_800befe0;
extern s32 ovl1_D_800bf03c;
void ovl1_func_800a35f4(void) {
    func_8008da98();
    do {

    } while (!(func_8008dae0() & 0xFF));
    func_8000a2a4();
    ovl1_func_800a53c8(ovl1_D_800bf03c, &ovl1_D_800befe0);
    ovl1_func_800a5030();
    func_8005c334();
}
