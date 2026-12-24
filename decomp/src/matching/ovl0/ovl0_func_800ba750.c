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

extern s32 func_80017e4c();
extern s32 func_80017edc();
extern s32 func_80017f78();
extern s32 func_80018014();
extern s32 func_800180f0();
extern s32 func_8004e714(const char *);
extern void func_8004f000(s32);
extern const char ovl0_D_80097a8c[];
extern const char ovl0_D_80097a98[];
extern const char ovl0_D_80097aa4[];
extern const char ovl0_D_80097ab0[];
void ovl0_func_800ba750(void *arg0) {
    void *temp_s0;

    func_8004f000(*(s32 *)((s8 *)arg0 + 0x30));
    switch (*(s16 *)((s8 *)arg0 + 0x70)) {
    case 2:
        *(s32 *)((s8 *)arg0 + 0x30) = func_8004e714(ovl0_D_80097a8c);
        break;
    case 3:
        *(s32 *)((s8 *)arg0 + 0x30) = func_8004e714(ovl0_D_80097a98);
        break;
    case 4:
        *(s32 *)((s8 *)arg0 + 0x30) = func_8004e714(ovl0_D_80097aa4);
        break;
    default:
        *(s32 *)((s8 *)arg0 + 0x30) = func_8004e714(ovl0_D_80097ab0);
        break;
    }
    temp_s0 = *(void **)((s8 *)arg0 + 0x34);
    func_800180f0(*(s32 *)((s8 *)arg0 + 0x30) + 0x28, *(s32 *)((s8 *)temp_s0 + 0x28), *(s32 *)((s8 *)temp_s0 + 0x2C), *(s32 *)((s8 *)temp_s0 + 0x30));
    func_80017edc(*(s32 *)((s8 *)arg0 + 0x30) + 0x28, *(s32 *)((s8 *)temp_s0 + 0x1C));
    func_80017f78(*(s32 *)((s8 *)arg0 + 0x30) + 0x28, *(s32 *)((s8 *)temp_s0 + 0x20));
    func_80018014(*(s32 *)((s8 *)arg0 + 0x30) + 0x28, *(s32 *)((s8 *)temp_s0 + 0x24));
    func_80017e4c(*(s32 *)((s8 *)arg0 + 0x30) + 0x28, *(s32 *)arg0, *(s32 *)((s8 *)arg0 + 4), *(s32 *)((s8 *)arg0 + 8));
}
