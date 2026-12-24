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
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u32 unk4;
    s32 unk8;
} Sub_8004db74;
extern s32 func_8004d178(u32);
extern Sub_8004db74 *D_80129be0;
void func_8004db74(s16 arg0, s32 arg1) {
    Sub_8004db74 *p;

    D_80129be0->unk0 = arg0;
    func_8004d178(arg0 & 0xFFFF);
    p = D_80129be0;
    p->unk3 = 0;
    p->unk8 = arg1;
    D_80129be0->unk2 = 0;
}
