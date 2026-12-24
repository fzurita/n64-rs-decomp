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

typedef struct { u16 f0; u16 f2; u16 f4; } Pad6;
typedef struct { u8 pad0[0x1A]; u16 f1A; u8 f1C; u8 f1D; u16 f1E; u8 pad20[4]; } Bind24;
typedef struct { u8 pad[0x2A0]; } Craft2A0;
extern void ovl0_func_800ac090(s32 *, u8);
extern s32 ovl0_func_800ac45c(void *, s32 *, f32);
extern s32 ovl0_func_800ee2e0(s32, f32, void *, s32, s32, u16 *, s32);
extern void ovl0_func_800f00cc(s32, u16, void *, s32, s32, s32, s32);
extern s32 ovl0_func_800f2510(s32, f32);
extern Bind24 ovl0_D_800fda08[];
extern Pad6 D_80121758[];
extern Craft2A0 D_8012898c[];
void ovl0_func_800acca0(s32 *arg0, f32 arg1) {
    u16 sp20;
    f32 temp_f2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    u8 *temp_s0;
    u8 *temp_s1;

    temp_a1 = *arg0;
    temp_s0 = (u8 *)&D_8012898c[temp_a1];
    if ((*(u16 *)((u8 *)&D_8012898c[*(s32 *)(temp_s0 + 0xB8)] + 0x180)) & 1) {
        temp_f2 = *(f32 *)(temp_s0 + 0x160);
        if (temp_f2 > 0.0f) {
            *(f32 *)(temp_s0 + 0x160) = temp_f2 - arg1;
        } else if (D_80121758[temp_a1].f0 & ovl0_D_800fda08[temp_a1].f1A) {
            *(f32 *)(temp_s0 + 0x160) = temp_f2 + *(f32 *)(temp_s0 + 0x164);
            ovl0_func_800ac090(arg0, *(u8 *)(temp_s0 + 0x159));
            *(u16 *)(temp_s0 + 0x158) ^= 1;
        }
        temp_s1 = temp_s0 + 4;
        temp_a0 = *arg0;
        if (ovl0_func_800ee2e0(0, arg1, temp_s1, *(s32 *)temp_s0, ((u8)D_80121758[temp_a0].f0) & ovl0_D_800fda08[temp_a0].f1D, &sp20, *(u16 *)(temp_s0 + 0xB6)) & 0xFF) {
            ovl0_func_800f00cc(0, *(u16 *)(temp_s0 + 0xB6), temp_s1, *(s32 *)temp_s0, *(s32 *)(temp_s0 + 0x178), *(u16 *)(temp_s0 + 0x158), sp20);
        }
        temp_a0_2 = *arg0;
        if (D_80121758[temp_a0_2].f0 & ovl0_D_800fda08[temp_a0_2].f1E) {
            *(u16 *)(temp_s0 + 0x158) = 0;
            *(s32 *)(temp_s0 + 0x15C) = (*(s32 *)(temp_s0 + 0x15C) + 1) & 3;
        }
    }
    ovl0_func_800ac45c(temp_s0, arg0, arg1);
    ovl0_func_800f2510(0, arg1);
}
