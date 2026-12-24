/* @rodata_f32 0x42fe0000=D_80033544 */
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

extern void func_8005b7dc(f32);
extern f32 D_8012a820;
extern f32 D_8012a828;
void func_8005c54c(u32 arg0) {
    D_8012a820 = (f32)(s32)(arg0 & 0xFF) / 127.0f;
    func_8005b7dc(D_8012a828);
}
