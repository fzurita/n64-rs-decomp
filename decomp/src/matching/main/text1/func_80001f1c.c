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

extern s32 func_80001844();
extern s32 osCreateThread();
extern s32 osSetThreadPri();
extern s32 osStartThread();
extern s32 osViBlack();
extern s32 func_8002c1f0();
extern s32 D_800fefc0;
extern s32 D_80107fa0;
void func_80001f1c(void) {
    func_8002c1f0(0xFE);
    osViBlack(1);
    osCreateThread(&D_800fefc0, 0, &func_80001844, 0, &D_80107fa0, 9);
    osStartThread(&D_800fefc0);
    osSetThreadPri(0, 0);
    do {

    } while (1);
}
