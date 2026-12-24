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

typedef struct { u8 c[4]; } Name4;
void ovl0_func_800b58ec(void *arg0, u16 arg1, Name4 *arg2) {
    s32 temp_a1 = arg1;
    if (temp_a1 != 0xFFFF) {
        *(s32 *)((s8 *)arg0 + 0x28) = temp_a1 << 0x10;
        *(s32 *)((s8 *)arg0 + 0x20) &= ~0x100;
        *(Name4 *)((s8 *)arg0 + 0x44) = *arg2;
        return;
    }
    *(s32 *)((s8 *)arg0 + 0x20) |= 0x100;
}
