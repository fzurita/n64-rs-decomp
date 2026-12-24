/* @rodata_f32 0x43800000=D_80031e64 0x4f000000=D_80031e68 */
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

typedef struct { u8 pad[0xC]; u32 unkC; } Entry_8004c3a0;
extern s32 D_80128850;
extern Entry_8004c3a0 *D_80128854;
void func_8004c3a0(u16 arg0, f32 arg1) {
    if (arg0 < D_80128850) {
        D_80128854[arg0].unkC = (u32)(arg1 * 256.0f);
    }
}
