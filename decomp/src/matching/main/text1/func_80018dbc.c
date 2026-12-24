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

extern u16 *func_80018b78(void *, u16, void *, u16, s32);
extern u8 *D_8010c3c8;
extern u8 **D_8011aafc;
extern u16 D_8011ab04;

u16 func_80018dbc(u16 arg0, void *arg1, u16 arg2, s32 arg3) {
    s16 count;

    switch (arg2 & 0xF) {
    case 0:
        count = 0x10;
        break;
    case 1:
        count = 0x100;
        break;
    default:
        return 0xFFFF;
    }
    if (((u32)arg1 & 0xFF000000U) != 0x80000000U) {
        return (u16)(u32)arg1;
    }
    if (arg0 == 0xFFFF) {
        for (arg0 = 0; arg0 < D_8011ab04; arg0++) {
            if (D_8011aafc[arg0] == NULL) {
                break;
            }
        }
        if (arg0 == D_8011ab04) {
            return 0xFFFF;
        }
        D_8010c3c8 -= count * 2;
        D_8011aafc[arg0] = D_8010c3c8;
        func_80018b78(D_8010c3c8, arg2, arg1, count, arg3);
    } else {
        func_80018b78(D_8011aafc[arg0], arg2, arg1, count, arg3);
    }
    return arg0;
}
