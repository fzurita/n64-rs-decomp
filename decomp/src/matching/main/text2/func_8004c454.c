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

typedef struct { u8 pad[4]; s16 unk4; u8 pad2[4]; } S10_8004c454;
extern S10_8004c454 D_80128860[8];
void func_8004c454(void) {
    s32 i;
    for (i = 7; i >= 0; i--) {
        D_80128860[i].unk4 = 0;
    }
}
