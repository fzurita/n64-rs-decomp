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
    u8 pad0[0x1A];
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u8 unk20;
    u8 unk21;
} Sub_800e217c;

typedef struct {
    u8 pad0[0x14];
    u16 unk14;
} Node_800e217c;

extern s32 func_80035ba0(u16, void *);
extern u16 func_80036ff8(u16, s32);
extern Node_800e217c *func_8003750c(u16);

s32 ovl0_func_800e217c(u8 *arg0) {
    Sub_800e217c *s0 = (Sub_800e217c *)(arg0 + 0x114);
    if (s0->unk21 == 0) return 0;
    if (s0->unk20 == 0) return 0;
    {
        s32 inv = 0xFFFF;
        if (s0->unk1C == 0xFFFF) return 0;
        if (s0->unk1E == inv) return 0;
        if (s0->unk1A == inv) return 0;
        {
            u16 id = func_80036ff8(s0->unk1C, 0);
            if (id != inv && (func_8003750c(id)->unk14 & 0x10) == 0) {
                return 1;
            }
        }
        if (s0->unk20 == 1 && s0->unk1A != inv) {
            if (func_80036ff8(s0->unk1C, 0) != inv) {
                func_80035ba0(s0->unk1E, func_8003750c(s0->unk1E));
            }
            s0->unk1A = inv;
            s0->unk1E = inv;
            s0->unk20 = 0;
        }
    }
    return 0;
}
