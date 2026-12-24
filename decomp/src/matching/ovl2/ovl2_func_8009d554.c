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

extern void *func_800020c0(u32, u32);
extern u8 *ovl2_D_800a2ac0[4];

void ovl2_func_8009d554(void) {
    s8 i, j;
    u8 r, g, b, a;

    for (i = 0; i < 3; i++) {
        ovl2_D_800a2ac0[i] = func_800020c0(0x80, 0x10);
        for (j = 0; j < 0x20; j++) {
            r = g = b = 0;
            a = 0xFF;
            if (j & 1) {
                switch (i) {
                case 0:
                    r = g = b = a = (u8)(0xFF - j * 7);
                    break;
                case 1:
                    g = (u8)(0xFF - j * 7);
                    break;
                case 2:
                    r = (u8)(0xFF - j * 7);
                    g = r / 3;
                    break;
                }
            } else {
                switch (i) {
                case 0:
                    r = g = b = a = 0;
                    break;
                case 1:
                    r = g = b = a = 0;
                    break;
                case 2:
                    b = a = 0xC8;
                    r = g = 0x50;
                    break;
                }
            }
            ovl2_D_800a2ac0[i][j * 4 + 0] = r;
            ovl2_D_800a2ac0[i][j * 4 + 1] = g;
            ovl2_D_800a2ac0[i][j * 4 + 2] = b;
            ovl2_D_800a2ac0[i][j * 4 + 3] = a;
        }
    }
}
