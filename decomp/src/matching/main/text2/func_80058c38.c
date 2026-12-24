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

typedef struct { s32 a; s32 b; s32 c; s32 d; s8 e; s32 pad; } Msg_80058c38;
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_800581f0(void);
void func_80058c38(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Msg_80058c38 sp10;
    sp10.a = arg0;
    sp10.c = arg1;
    sp10.d = arg2;
    sp10.b = arg3;
    sp10.e = 1;
    func_800373bc(&func_800581f0, &sp10, 1, 0xA);
}
