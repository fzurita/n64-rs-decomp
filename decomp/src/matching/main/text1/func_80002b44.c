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

typedef struct SysCfg {
    u8 pad[0x44];
    s32 flags;
} SysCfg;
extern s32 D_80000318;
extern SysCfg *D_801018a0;
s32 func_80002b44(void) {
    if (D_801018a0->flags & 0x2000) {
        return 0x400000;
    }
    return D_80000318;
}
