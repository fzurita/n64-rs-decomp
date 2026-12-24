/* @rodata_f32 0x4f000000=D_80033520 */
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

extern s32 func_8008f018(s16, s32, s32, u8, s32, s32, s32);
extern void func_8008f30c(s32);
extern u8 func_8008f39c(s32);
extern s16 D_800931e0[];
extern s32 D_8012a720[];
extern u8 D_8012a740[];
extern s16 D_8012a748;
extern f32 D_8012a824;

u8 func_8005b650(u32 arg0, u8 arg1) {
    s32 res;

    if (arg0 < 0x2F4U) {
        u32 idx;
        D_8012a748 = (D_8012a748 + 1) % 8;
        idx = (u8)D_8012a748;
        if (D_8012a720[idx] != -1) {
            if (func_8008f39c(D_8012a720[idx])) {
                func_8008f30c(D_8012a720[idx]);
            }
            D_8012a720[idx] = -1;
        }
        res = func_8008f018(D_800931e0[arg0], 0, 0xFF, (u8)(u32)(D_8012a824 * (f32)arg1), 0x40, 0, 0);
        if (res != -1) {
            D_8012a720[D_8012a748] = res;
            D_8012a740[D_8012a748] = arg1;
            return (u8)D_8012a748 + 1;
        }
        return 0;
    }
    return 0;
}
