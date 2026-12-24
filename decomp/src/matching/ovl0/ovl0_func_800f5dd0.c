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

extern s32 ovl0_func_800b8e0c(s32, s32);
extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8eb8(s32, s32);
extern s32 ovl0_func_800b8ee8(s32);
extern void ovl0_func_800b8f7c(s32);
extern void ovl0_func_800b9004(void);
extern void ovl0_func_800b9038(void);
extern void ovl0_func_800b95c4(s32);
extern void ovl0_func_800b95e8(s32, f32);
s32 ovl0_func_800f5dd0(void) {
    if (ovl0_func_800b8ee8(0x22) == 1) {
        ovl0_func_800b9004();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (ovl0_func_800b8ee8(0x23) == 1) {
        ovl0_func_800b9004();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (ovl0_func_800b8ee8(0x24) == 1) {
        ovl0_func_800b9004();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (ovl0_func_800b8ee8(0x25) == 1) {
        ovl0_func_800b9004();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (ovl0_func_800b8ee8(0x26) == 1) {
        ovl0_func_800b9004();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (ovl0_func_800b8ee8(0x27) == 1) {
        ovl0_func_800b9004();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (ovl0_func_800b8ee8(0x62) == 6 && ovl0_func_800b8e68(0x62) == 0) {
        ovl0_func_800b8e0c(0x62, 1);
        ovl0_func_800b8eb8(0x63, 1);
        ovl0_func_800b95e8(0x64, 0.0f);
        ovl0_func_800b8f7c(1);
    }
    if (ovl0_func_800b8ee8(0x32) == 4 && ovl0_func_800b8e68(0x63) == 0) {
        ovl0_func_800b8e0c(0x63, 1);
        ovl0_func_800b8eb8(0x63, 1);
    }
    if (ovl0_func_800b8e68(0x28) == 1) {
        ovl0_func_800b8f7c(2);
    }
    if (ovl0_func_800b8e68(0x7D) == 1 && ovl0_func_800b8e68(0x7C) == 1 && ovl0_func_800b8e68(0x79) == 1) {
        ovl0_func_800b8f7c(3);
    }
    if (ovl0_func_800b8ee8(0x63) == 2 && ovl0_func_800b8e68(0xB) == 0) {
        ovl0_func_800b8e0c(0xB, 1);
        ovl0_func_800b9038();
    }
    return 0;
}
