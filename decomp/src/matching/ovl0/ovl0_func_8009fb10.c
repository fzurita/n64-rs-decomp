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

extern s32 ovl0_D_800fd330[];
extern u8 ovl0_D_800fd370[];
extern u8 D_80121710;

void ovl0_func_8009fb10(void) {
    s32 i;

    for (i = 0; i < 14; i++) {
        ovl0_D_800fd370[i] = 0;
    }
    ovl0_D_800fd330[0] = (D_80121710 != 0xF) ? 0x104 : 0x28C;
    ovl0_D_800fd330[1] = (D_80121710 != 0xF) ? 0x272 : 0x28C;
    ovl0_D_800fd330[2] = (D_80121710 != 0xF) ? 0x134 : 0x28C;
    ovl0_D_800fd330[3] = (D_80121710 != 0xF) ? 0x122 : 0x206;
    ovl0_D_800fd330[4] = (D_80121710 != 0xF) ? 0x123 : 0x207;
    ovl0_D_800fd330[5] = (D_80121710 != 0xF) ? 0x124 : 0x208;
    ovl0_D_800fd330[6] = (D_80121710 != 0xF) ? 0x12B : 0x20F;
    ovl0_D_800fd330[7] = (D_80121710 != 0xF) ? 0x12E : 0x212;
    ovl0_D_800fd330[8] = (D_80121710 != 0xF) ? 0x12F : 0x213;
    ovl0_D_800fd330[9] = (D_80121710 != 0xF) ? 0x12D : 0x211;
    ovl0_D_800fd330[10] = (D_80121710 != 0xF) ? 0x130 : 0x214;
    ovl0_D_800fd330[11] = (D_80121710 != 0xF) ? 0x131 : 0x28C;
    ovl0_D_800fd330[12] = (D_80121710 != 0xF) ? 0x132 : 0x28C;
    ovl0_D_800fd330[13] = (D_80121710 != 0xF) ? 0x133 : 0x28C;
}
