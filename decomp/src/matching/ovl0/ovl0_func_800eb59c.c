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

extern s32 ovl0_func_800e5c24(void *, f32);
extern s32 ovl0_func_800e69c4(void *, f32);
extern s32 ovl0_func_800e6ef4(void *, f32);
extern s32 ovl0_func_800e9f18(void *, f32);
void ovl0_func_800eb59c(void *arg0, f32 arg1) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x112)));
    switch (temp_v1) {
    case 1:
        ovl0_func_800e5c24(arg0, arg1);
        return;
    case 2:
        ovl0_func_800e69c4(arg0, arg1);
        return;
    case 3:
        ovl0_func_800e6ef4(arg0, arg1);
        return;
    case 4:
        ovl0_func_800e9f18(arg0, arg1);
        return;
    }
}
