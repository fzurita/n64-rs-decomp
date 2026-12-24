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

extern s32 ovl0_func_800b8e68();
extern s32 ovl0_func_800b95e8(s32, f32);
void ovl0_func_800f5b88(void) {
    if ((ovl0_func_800b8e68(0x28) == 1) && (ovl0_func_800b8e68(0x23) == 0)) {
        ovl0_func_800b95e8(0xDB, 0.0f);
        ovl0_func_800b95e8(0x23B, 0.0f);
        ovl0_func_800b95e8(0x146, 0.0f);
    }
}
