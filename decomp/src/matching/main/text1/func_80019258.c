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

u16 func_80019258(u16 arg0) {
    u16 ret;

    switch (arg0 & 0xF) {
    case 4:
        ret = 5;
        break;
    case 0:
        ret = 1;
        break;
    case 5:
        ret = 6;
        break;
    case 1:
        ret = 2;
        break;
    case 2:
        ret = 3;
        break;
    case 3:
        ret = 4;
        break;
    }
    if (arg0 & 0x8000) ret |= 0x8000;
    if (arg0 & 0x4000) ret |= 0x4000;
    if (arg0 & 0x2000) ret |= 0x2000;
    if (arg0 & 0x1000) ret |= 0x1000;
    if (arg0 & 0x800)  ret |= 0x800;
    if (arg0 & 0x400)  ret |= 0x400;
    if (arg0 & 0x200)  ret |= 0x200;
    if (arg0 & 0x100)  ret |= 0x100;
    if (arg0 & 0x80)   ret |= 0x80;
    if (arg0 & 0x40)   ret |= 0x40;
    if (arg0 & 0x20)   ret |= 0x20;
    return ret;
}
