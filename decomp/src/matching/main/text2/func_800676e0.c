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

typedef struct UnkNode {
    u8 f_0x0;
    u8 f_0x1;
    s16 f_0x2;
    u8 f_0x4;
    u8 pad_5[3];
    struct UnkNode *f_0x8;
    u8 pad_c[0x2c];
} UnkNode;

extern u16 D_80093ca0[][4];

void func_800676e0(UnkNode *arg0, s32 arg1, f32 arg2) {
    s32 i;
    if (arg0->f_0x0 & 0x80) {
        for (i = 0; i < arg0->f_0x4; i++) {
            func_800676e0(&arg0->f_0x8[i], arg1, arg2);
        }
    } else {
        arg0->f_0x2 = (s16)((f32)arg0->f_0x2 + (f32)D_80093ca0[arg0->f_0x0 & 0x1F][arg0->f_0x1] * arg2);
        if (arg0->f_0x2 > 0x100) {
            arg0->f_0x2 = 0;
            arg0->f_0x1 = (arg0->f_0x1 + 1) & 3;
        }
    }
}
