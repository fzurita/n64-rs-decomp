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

extern s32 func_800785c4();
extern s32 func_80078874(s32, f32, f32);
extern s32 ovl1_func_8009f5b8();
extern f32 ovl1_D_800bea3c;
extern s32 ovl1_D_800beddc;
extern u8 ovl1_D_800bede0;
void ovl1_func_8009fc60(u8 arg0, u8 arg1, f32 arg2) {
    s32 temp_a1;

    temp_a1 = arg1;
    if (temp_a1 != ovl1_D_800bede0) {
        func_800785c4(ovl1_D_800beddc, ovl1_func_8009f5b8(arg0, temp_a1));
        ovl1_D_800bede0 = arg1;
    }
    func_80078874(ovl1_D_800beddc, ovl1_D_800bea3c, arg2);
}
