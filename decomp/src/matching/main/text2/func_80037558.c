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

typedef struct { void *ptr; u16 unk4; u16 unk6; } Ref_80037558;
extern u16 func_800359c8(s32, u16);
extern void func_80035a54(u16, void *);
extern Ref_80037558 *D_80121780;
u16 func_80037558(s32 arg0, u16 arg1) {
    u16 res = 0xFFFF;
    if (arg1 != 0xFFFF) {
        if (D_80121780[arg1].ptr != NULL) {
            res = func_800359c8(0, arg1);
            if (res != 0xFFFF) {
                func_80035a54(res, D_80121780[arg1].ptr);
            }
        }
    }
    return res;
}
