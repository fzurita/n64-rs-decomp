/* @rodata_f32 0x3f800000=D_8003353c */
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

extern u8 D_8012a810;
extern u8 D_8012a811;
extern u8 D_8012a812;
extern u8 D_8012a813;
extern f32 D_8012a818;
extern f32 D_8012a81c;
extern u8 D_8012a82c;
static inline void reset_q(void) {
    D_8012a811 = 0;
    D_8012a810 = 0;
    D_8012a812 = 16;
    D_8012a813 = 0;
    D_8012a818 = 0.0f;
    D_8012a81c = 0.0f;
}
void func_8005c388(void) {
    u8 cur = D_8012a813;
    reset_q();
    D_8012a813 = cur;
    D_8012a81c = 1.0f;
    D_8012a82c = 1;
}
