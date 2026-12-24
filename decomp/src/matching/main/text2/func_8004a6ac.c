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

typedef struct {
    u8 pad0[0x1CC];
    s32 unk1CC;
    u8 pad1D0[0x2A0 - 0x1D0];
} Struct2A0;

extern void func_80048540(s32, s32, s32, f32, s32);
extern s32 D_80092c68[];
extern Struct2A0 D_80128988[];

void func_8004a6ac(s32 arg0, s32 arg1, s32 arg2) {
    func_80048540(D_80092c68[arg1], arg0, arg2, 0.046875f, D_80128988[arg0].unk1CC);
}
