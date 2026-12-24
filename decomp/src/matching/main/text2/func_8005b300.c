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
extern s32 func_8008da98();
extern s32 func_8008dae0();
extern u8 D_80121709;
extern s32 D_8012a6ec;
extern s32 D_8012a6f0;
extern s32 D_8012a6f4;
void func_8005b300(void) {
    func_8008da98();
    do {

    } while (!(func_8008dae0() & 0xFF));
    if (D_80121709 == 0) {
        func_8000227c(D_8012a6f4);
        func_8000227c(D_8012a6f0);
        func_8000227c(D_8012a6ec);
    }
}
