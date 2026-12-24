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

extern s32 osRecvMesg();
extern s32 D_8009502c;
extern s32 D_80135320;
void func_80081380(void) {
    if (D_8009502c == 0) {
        osRecvMesg(&D_80135320, 0, 1);
    }
    D_8009502c += 1;
}
