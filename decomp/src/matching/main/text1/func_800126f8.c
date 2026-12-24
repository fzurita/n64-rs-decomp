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
extern s32 func_800169f0();
extern s32 func_8001d7f8();
extern s32 D_80100498;
extern s32 D_80105f9c;
extern s32 D_80107fa4;
extern s32 D_8010c034;
s32 func_800126f8(void) {
    func_8001d7f8();
    func_8000227c(D_8010c034);
    if (D_80107fa4 != 0) {
        func_8000227c(D_80107fa4);
    }
    if (D_80105f9c != 0) {
        func_8000227c(D_80105f9c);
    }
    func_8000227c((*(s32 *)(&D_80100498)));
    func_8000227c((*(s32 *)((s8 *)(&D_80100498) + (4))));
    func_800169f0();
    return 1;
}
