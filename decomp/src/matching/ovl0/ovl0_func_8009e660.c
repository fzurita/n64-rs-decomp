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
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[0x0C];
    f32 f18;
    u8 pad1C[0x08];
    f32 f24;
    u8 pad28[0x08];
    f32 f30;
    u8 pad34[0xF4 - 0x34];
    u8 active;
    u8 padF5[3];
} SlotF8;

typedef struct {
    u8 pad0;
    u8 idx;
    u8 pad2[0x3E];
    f32 x;
    f32 y;
    f32 z;
} Target9e660;

extern SlotF8 *ovl0_D_800fd2d0;

void ovl0_func_8009e660(Target9e660 *arg0) {
    SlotF8 *tbl = ovl0_D_800fd2d0;
    if (tbl[arg0->idx].active != 0) {
        arg0->x = tbl[arg0->idx].f0 + tbl[arg0->idx].f18;
        arg0->y = tbl[arg0->idx].f4 + tbl[arg0->idx].f24;
        arg0->z = tbl[arg0->idx].f8 + tbl[arg0->idx].f30;
    } else {
        arg0->x = arg0->y = arg0->z = 0.0f;
    }
}
