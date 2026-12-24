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

extern void func_8000a2a4(void);
extern s32 func_8005c334(void);
extern void func_8008da98(void);
extern u8 func_8008dae0(void);
extern void ovl1_func_800a53c8(s32, s32 *);
extern s32 ovl1_D_800be9c8;
extern s32 ovl1_D_800be9d0;

void ovl1_func_8009f7d4(void) {
    s32 i;

    func_8008da98();
    do {
    } while (!(func_8008dae0() & 0xFF));
    func_8000a2a4();
    ovl1_func_800a53c8(ovl1_D_800be9c8, &ovl1_D_800be9d0);
    for (i = 7; i >= 0; i--) {
    }
    func_8005c334();
}
