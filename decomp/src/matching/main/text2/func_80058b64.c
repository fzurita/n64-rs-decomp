/* @rodata_f32 0x3f800000=D_80032570 */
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

typedef struct { s32 a; s32 b; f32 c; s32 d; s32 e; } Msg_80058b64;
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_80057f80(void);
void func_80058b64(s32 arg0) {
    Msg_80058b64 sp10;
    sp10.a = arg0;
    sp10.c = 1.0f;
    func_800373bc(&func_80057f80, &sp10, 1, 0xA);
}
