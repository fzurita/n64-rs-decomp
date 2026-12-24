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

extern s32 func_80062c48(void);
extern u8 func_80076e00(s32, s32, u8 *);
extern s32 func_8008db88(s32, s32, s32);

void ovl1_func_800bbbf0(s32 arg0) {
    u8 sp10 = 0;

    switch (func_80076e00(arg0, 0, &sp10)) {
    case 0:
        func_8008db88(0x66, 0x6E, 0x40);
        break;
    case 1:
        func_8008db88(0x17, 0x5F, 0x40);
        break;
    }
    if (sp10 != 0) {
        func_80062c48();
    }
}
