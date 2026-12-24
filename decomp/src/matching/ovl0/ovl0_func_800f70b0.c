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

extern s32 ovl0_func_800b8e0c();
extern s32 ovl0_func_800b8e68();
extern s32 ovl0_func_800b8eb8();
extern s32 ovl0_func_800b8f7c();
extern f32 ovl0_func_800b95e8();
void ovl0_func_800f70b0(void) {
    s32 temp_v0;

    temp_v0 = ovl0_func_800b8e68(2);
    if ((temp_v0 == 1) && (ovl0_func_800b8e68(6) == temp_v0)) {
        ovl0_func_800b95e8(0x14, 0);
        ovl0_func_800b8eb8(6, 1);
        ovl0_func_800b8f7c(2);
        ovl0_func_800b8e0c(0x21, 0);
    }
}
