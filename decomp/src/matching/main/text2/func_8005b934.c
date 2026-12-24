/* @rodata_f32 0x3f000000=D_80033528 */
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

typedef struct { f32 delay; s16 id; s16 flags; s8 vol; u8 pad[3]; } QEntry_8005b934;
extern void func_8008f30c(s32);
extern u8 func_8008f39c(s32);
extern s32 D_80121720;
extern s32 D_8012a720[];
extern QEntry_8005b934 D_8012a750[16];
extern u8 D_8012a810;
extern u8 D_8012a811;
extern u8 D_8012a812;
extern u8 D_8012a813;
extern f32 D_8012a818;
extern f32 D_8012a81c;
extern u8 D_8012a82c;
extern u8 D_8012a82e;
extern u8 D_8012a82f;
static inline void stop_slot(u32 slot) {
    if (D_8012a720[slot & 0xFF] != -1) {
        if (func_8008f39c(D_8012a720[slot & 0xFF])) {
            func_8008f30c(D_8012a720[slot & 0xFF]);
        }
        D_8012a720[slot & 0xFF] = -1;
    }
}
static inline void stop_handle(u32 h) {
    h -= 1;
    if ((u8)h < 8) {
        stop_slot(h);
    }
}
void func_8005b934(s32 arg0, s8 arg1, f32 arg2, s16 arg3) {
    if ((arg0 < 0x2F4) && (D_8012a82e == 0) && ((D_8012a82c == 0) || (arg3 & 0x40)) && ((D_8012a812 == 0x10) || !(arg3 & 8)) && !(D_80121720 & 8) && (arg0 != 0x28C)) {
        if (arg3 & 0x10) {
            stop_handle(D_8012a813);
            D_8012a811 = 0;
            D_8012a810 = 0;
            D_8012a812 = 0x10;
            D_8012a813 = 0;
            D_8012a818 = 0.0f;
            D_8012a81c = 0.0f;
        }
        if (D_8012a812 != 0) {
            if (D_8012a812 == 0x10) {
                if (arg2 < 0.5f && D_8012a82f == 0 && (arg3 & 6)) {
                    arg2 = 0.5f;
                }
                D_8012a818 = arg2;
            }
            D_8012a750[D_8012a811].id = arg0;
            D_8012a750[D_8012a811].flags = arg3;
            D_8012a750[D_8012a811].vol = arg1;
            D_8012a750[D_8012a811].delay = arg2;
            D_8012a811 = (D_8012a811 + 1) % 16;
            D_8012a812 -= 1;
        }
        if (arg3 & 0x20) {
            D_8012a82c = 1;
        }
    }
}
