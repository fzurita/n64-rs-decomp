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

extern s32 osSendMesg();
extern s32 D_8009502c;
extern s32 D_80135320;
void func_800813c8(void) {
    s32 temp_v0;

    if (D_8009502c > 0) {
        temp_v0 = D_8009502c - 1;
        D_8009502c = temp_v0;
        if (temp_v0 == 0) {
            osSendMesg(&D_80135320, 0, 0);
        }
    }
}
