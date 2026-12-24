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

extern s32 func_8005afcc();
extern s32 func_8005b368();
extern s32 func_8008d91c();
extern s32 D_801294f0;
void ovl1_func_800bb57c(void) {
    func_8005b368(0xC);
    func_8005b368(0x1D);
    func_8005afcc(D_801294f0, 0x1C);
    func_8005afcc(D_801294f0, 0x35);
    func_8005afcc(D_801294f0, 0x36);
    func_8005afcc(D_801294f0, 0x37);
    func_8008d91c(0x7F, 0x32, 0xFE);
    func_8008d91c(0x78, 0x32, 0xFD);
}
