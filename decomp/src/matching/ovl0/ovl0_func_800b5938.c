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
    u8 pad0[0xC4];
    f32 cur;
    f32 max;
    u8 padCC[0x2A0 - 0xCC];
} CraftSlot;

extern CraftSlot D_80128988[];

f32 ovl0_func_800b5938(s32 arg0) {
    if (D_80128988[arg0].cur <= 0.0f) {
        return 0.0f;
    }
    return D_80128988[arg0].cur / D_80128988[arg0].max;
}
