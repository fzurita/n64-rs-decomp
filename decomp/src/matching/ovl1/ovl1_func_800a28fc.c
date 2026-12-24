/* @rodata_f32 0x3fc00000=ovl1_D_80096b58 0x42000000=ovl1_D_80096b5c 0x44000000=ovl1_D_80096b60 0x3b000000=ovl1_D_80096b64 0x42960000=ovl1_D_80096b68 0x3f8ccccd=ovl1_D_80096b6c 0x43aa0000=ovl1_D_80096b70 */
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

typedef struct Rgba {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Rgba;

typedef struct IconLayer {
    u8 pad00[0x18];
    f32 x;
    f32 y;
    u8 pad20[0x0C];
    Rgba rgba;
} IconLayer;

typedef struct Pos2 {
    s16 x;
    s16 y;
} Pos2;

extern void func_800590cc(s32, IconLayer *, s32);
extern u32 ovl1_func_800bcfb8(u8);
extern u32 ovl1_func_800bd158(u8);
extern Rgba ovl1_D_800bda38;
extern Rgba ovl1_D_800bda3c;
extern Pos2 ovl1_D_800bda8c[9][8];
extern IconLayer ovl1_D_800bf110[];
extern Pos2 ovl1_D_800bf2e0[];

void ovl1_func_800a28fc(s32 pool, u8 level) {
    u32 maskA;
    u32 maskB;
    s32 count;
    u32 i;
    s32 slot;

    maskA = ovl1_func_800bcfb8(level) & ~0x100;
    maskB = ovl1_func_800bd158(level) & ~0x100;
    count = 0;
    for (i = 0; i < 9; i++) {
        if (maskB & (1 << i)) {
            count++;
        }
    }
    slot = 0;
    for (i = 0; i < 9; i++) {
        if (maskB & (1 << i)) {
            f32 x = ((((f32)ovl1_D_800bda8c[count - 1][slot].x / 1.5f) - 32.0f) * 512.0f) / 512.0f;
            f32 y;
            ovl1_D_800bf110[i].x = x;
            ovl1_D_800bf2e0[i].x = (s16)x;
            y = ((((f32)ovl1_D_800bda8c[count - 1][slot].y / 1.1f) - 75.0f) * 340.0f) / 340.0f;
            ovl1_D_800bf110[i].y = y;
            ovl1_D_800bf2e0[i].y = (s16)y;
            slot++;
        }
        if (maskA & (1 << i)) {
            ovl1_D_800bf110[i].rgba = ovl1_D_800bda38;
        } else {
            ovl1_D_800bf110[i].rgba = ovl1_D_800bda3c;
        }
        func_800590cc(pool, &ovl1_D_800bf110[i], (maskB & (1 << i)) != 0);
    }
}
