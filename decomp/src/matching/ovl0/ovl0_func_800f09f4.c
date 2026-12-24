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

typedef struct { u8 f0; u8 f1; u8 f2; u8 f3; u8 pad[0x274]; } ElemF0;
extern ElemF0 ovl0_D_800fe620[];
void ovl0_func_800f09f4(void) {
    u8 i;
    for (i = 0; i < 2; i++) {
        ovl0_D_800fe620[i].f2 = ovl0_D_800fe620[i].f3;
    }
}
