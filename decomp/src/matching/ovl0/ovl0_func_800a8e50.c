/* @rodata_f32 0x3de66667=ovl0_D_80096ba4 0x3fd80000=ovl0_D_80096ba8 0x3d99999a=ovl0_D_80096bac 0x40580000=ovl0_D_80096bb0 0x3f800000=ovl0_D_80096bb4 0x3e900000=ovl0_D_80096bb8 */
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
typedef struct { u8 pad0[0x12]; u16 f12; u8 pad14[4]; u16 f18; u8 pad1A[0xA]; } Bind24;
typedef struct { u8 pad[0x2A0]; } Craft2A0;
extern s32 func_80047084(s32, f32, f32, void *, f32, f32);
extern s32 ovl0_func_800a31e0(void *, f32);
extern void ovl0_func_800f2bd8(s32, s8, f32);
extern u8 ovl0_func_800f2c00(s32);
extern f32 ovl0_func_800f2c28(s32);
extern Bind24 ovl0_D_800fda08[];
extern Pad6 D_80121758[];
extern Craft2A0 D_8012898c[];
extern Craft2A0 D_80128bdc[];
void ovl0_func_800a8e50(s32 *arg0, f32 arg1) {
    f32 temp_f2; f32 temp_f4; f32 temp_f4_2; f32 temp_f6; f32 var_f20; s32 temp_a1; u16 temp_v1; u8 *temp_s0;
    temp_a1 = *arg0; temp_s0 = (u8 *)&D_8012898c[temp_a1];
    if ((*(u16 *)((u8 *)&D_8012898c[*(s32 *)(temp_s0 + 0xB8)] + 0x180)) & 1) {
        temp_v1 = D_80121758[temp_a1].f0; var_f20 = *(f32 *)(temp_s0 + 0xEC);
        if ((temp_v1 & ovl0_D_800fda08[temp_a1].f12) && !(temp_v1 & ovl0_D_800fda08[temp_a1].f18)) var_f20 -= 0.112500004f;
        if (var_f20 < 1.6875f) var_f20 = 1.6875f;
        if (D_80121758[*arg0].f0 & ovl0_D_800fda08[*arg0].f18) {
            var_f20 += 0.075f;
            if (!ovl0_func_800f2c00(0)) ovl0_func_800f2bd8(0, 1, 0.0f);
        } else if (ovl0_func_800f2c00(0) == 1 && ovl0_func_800f2c28(0) == 0.0f) {
            ovl0_func_800f2bd8(0, 1, 0.5f);
        }
        if (var_f20 > 3.375f) var_f20 = 3.375f;
        temp_f4 = *(f32 *)(temp_s0 + 0xE8); temp_f2 = *(f32 *)(temp_s0 + 0xF0); *(f32 *)(temp_s0 + 0xEC) = var_f20;
        if ((var_f20 - temp_f4) > temp_f2) *(f32 *)(temp_s0 + 0xE8) = temp_f4 + temp_f2; else *(f32 *)(temp_s0 + 0xE8) = var_f20;
        temp_f6 = *(f32 *)(temp_s0 + 0xE8); temp_f4_2 = *(f32 *)(temp_s0 + 0xF4);
        if ((var_f20 - temp_f6) < -temp_f4_2) *(f32 *)(temp_s0 + 0xE8) = temp_f6 - temp_f4_2; else *(f32 *)(temp_s0 + 0xE8) = var_f20;
    }
    ovl0_func_800a31e0(temp_s0, arg1);
    { f32 one = 1.0f; func_80047084(*arg0, 0.28125f, 0.28125f, &D_80128bdc[*arg0], one, arg1); }
}
