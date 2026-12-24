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
    s32 f00;
    s32 f04;
    u8 pad[0x28];
} Unk800bfb60;

typedef struct {
    s32 f00;
    u8 pad[0x8C];
} Unk800bfbd0;

extern void func_8004f000(s32);
extern u8 ovl1_D_800bdbb4[];
extern Unk800bfb60 ovl1_D_800bfb60[];
extern Unk800bfbd0 ovl1_D_800bfbd0[];

void ovl1_func_800aab90(u8 arg0) {
    u8 i;

    for (i = 0; i < 2; i++) {
        if (ovl1_D_800bfb60[i].f04 != 0) {
            func_8004f000(ovl1_D_800bfb60[i].f04);
        }
    }
    for (i = 0; i < ovl1_D_800bdbb4[arg0]; i++) {
        func_8004f000(ovl1_D_800bfbd0[i].f00);
    }
}
