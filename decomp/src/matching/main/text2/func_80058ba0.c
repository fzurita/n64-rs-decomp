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

typedef struct { s32 a; s32 b; f32 c; f32 d; s32 e; } Msg_80058ba0;
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_80057f80(void);
void func_80058ba0(s32 arg0, f32 arg1) {
    Msg_80058ba0 sp10;
    sp10.a = arg0;
    sp10.c = arg1;
    sp10.d = arg1;
    func_800373bc(&func_80057f80, &sp10, 1, 0xA);
}
