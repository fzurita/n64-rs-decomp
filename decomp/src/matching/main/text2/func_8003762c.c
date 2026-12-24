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

typedef struct { void *ptr; u16 unk4; u16 unk6; } Ref_8003762c;
extern Ref_8003762c *D_80121780;
u16 func_8003762c(u16 arg0) {
    if (arg0 == 0xFFFF) {
        return 0xFFFF;
    }
    return D_80121780[arg0].unk4;
}
