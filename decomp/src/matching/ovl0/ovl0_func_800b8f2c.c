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

typedef struct { u8 pad[6]; u8 f6; } S_1216e0;
extern S_1216e0 D_801216e0;
void ovl0_func_800b8f2c(s32 arg0, s32 arg1) {
    if (arg1 >= 1 && arg1 <= 8) {
        S_1216e0 *p = &D_801216e0;
        if (arg0 != 0) {
            p->f6 |= 1 << (arg1 - 1);
        } else {
            p->f6 &= ~(1 << (arg1 - 1));
        }
    }
}
