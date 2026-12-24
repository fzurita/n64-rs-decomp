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

extern s32 func_80036144();
extern u16 func_80036ff8();
extern u16 D_8012a130[];

void ovl2_func_800a006c(s32 arg0) {
    s32 sp10;
    s32 temp_a0;

    do {
        temp_a0 = func_80036ff8(D_8012a130[arg0], &sp10) & 0xFFFF;
        if (temp_a0 == 0xFFFF) {
            break;
        }
        func_80036144(temp_a0);
    } while (1);
}
