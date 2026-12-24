/* @rodata_f64 0xbfd3333333333333=ovl0_D_8009ad48 */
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
extern s32 ovl0_func_800b9004();
extern s32 ovl0_func_800b9038();
extern f32 ovl0_func_800b9218();
extern s32 ovl0_func_800b95e8(s32, f32);
s32 ovl0_func_800faaa0(void) {
    if (((f64) ovl0_func_800b9218() < -0.3) && (ovl0_func_800b8e68(0x64) == 0)) {
        ovl0_func_800b8e0c(0x64, 1);
        ovl0_func_800b8eb8(0x65, 1);
        ovl0_func_800b9004();
        ovl0_func_800b95e8(0x2B8, 0.0f);
        ovl0_func_800b95e8(0x1F0, 0.0f);
        return 0;
    }
    if (ovl0_func_800b8e68(0xA) == 1) {
        ovl0_func_800b9038();
    }
    return 0;
}
