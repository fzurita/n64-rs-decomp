/* @rodata_f32 0x40000000=ovl0_D_800967d4,ovl0_D_800967d8 0x3f800000=ovl0_D_800967dc,ovl0_D_800967e0 */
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

typedef struct { u8 pad_0[0x28]; s32 f_0x28; s32 f_0x2C; s32 f_0x30; u8 pad_1[0x80]; u16 f_0xB4; u8 pad_2[0x2]; s32 f_0xB8; u8 pad_3[0xC]; f32 f_0xC8; u8 pad_4[0x90]; s32 f_0x15C; u8 pad_5[0xC]; f32 f_0x16C; u8 pad_6[0xC]; s32 f_0x17C; u8 pad_7[0x4]; f32 f_0x184; s32 f_0x188; s32 f_0x18C; u8 pad_8[0x8]; s32 f_0x198; s32 f_0x19C; s32 f_0x1A0; u8 pad_9[0x18]; s8 f_0x1BC; u8 pad_A[0xB]; s32 f_0x1C8; u16 f_0x1CC; u8 pad_B[0x7E]; u8 f_0x24C; } ArgA4;
typedef struct { u8 pad_0[0x184]; u16 f_0x184; u8 pad_end[0x11A]; } ElemA4;
typedef struct { u8 pad[0xC]; s32 fC[4]; } S_121710;
extern s32 func_800359c8(); extern s32 func_80036144(); extern void func_80036498(); extern u16 func_800375e8();
extern s32 func_8004a6ac(); extern s32 func_800868bc(); extern s32 ovl0_func_8009f6d0(); extern s32 ovl0_func_8009fb10(); extern s32 ovl0_func_800a4d84();
extern f32 ovl0_D_800fb2a0; extern s32 ovl0_D_800fb2a4; extern u8 ovl0_D_800fb2a8; extern u8 ovl0_D_800fb2a9;
extern f32 ovl0_D_800fd85c; extern f32 ovl0_D_800fd860; extern s32 ovl0_D_800fe60c; extern s32 D_801216e8;
extern S_121710 D_80121710; extern ElemA4 D_80128988[];
void ovl0_func_800a4e48(ArgA4 *arg0) {
    f32 var_f0; s32 temp_a0; u16 temp_v1;
    ovl0_D_800fb2a0 = 0.0f; ovl0_D_800fb2a4 = -1; arg0->f_0x28 = 0; arg0->f_0x2C = 0; arg0->f_0x30 = 0; ovl0_D_800fb2a8 = 1;
    if (!(D_80128988[arg0->f_0xB8].f_0x184 & 0x40)) { arg0->f_0x1C8 = 2; arg0->f_0x184 = 0.0f; arg0->f_0x15C = 0; arg0->f_0x1CC = 0xFFFFU; } else { arg0->f_0x184 = 2.0f; }
    if (arg0->f_0x1CC != 0xFFFF) { do { temp_a0 = func_800375e8(arg0->f_0x1CC) & 0xFFFF; if (temp_a0 == 0xFFFF) break; func_80036144(temp_a0); } while (1); func_80036498(arg0->f_0x1CC); arg0->f_0x1CC = 0xFFFFU; }
    if (arg0->f_0x24C != 0) { arg0->f_0x24C = 0U; func_800868bc((unsigned char *)(arg0) + 0x208); }
    arg0->f_0x1CC = func_800359c8(0);
    if (D_80121710.fC[arg0->f_0xB8] & 0x200) { arg0->f_0x16C = 2.0f; } else { arg0->f_0x16C = 1.0f; }
    var_f0 = 0.0f; if (D_801216e8 & 0x10000) var_f0 = 1.0f; arg0->f_0xC8 = var_f0;
    arg0->f_0x188 = 0; arg0->f_0x18C = 0; arg0->f_0x17C = 0;
    func_8004a6ac(arg0->f_0xB8, arg0->f_0xB4, (unsigned char *)(arg0) + 4);
    ovl0_D_800fd85c = 0.0f; ovl0_D_800fd860 = 0.0f; arg0->f_0x1A0 = 0; arg0->f_0x19C = 0; arg0->f_0x198 = 0;
    ovl0_D_800fe60c &= ~0x100; ovl0_func_800a4d84(arg0); ovl0_func_8009fb10();

    switch (arg0->f_0xB4) {
    case 3:
    case 4:
        D_80121710.fC[arg0->f_0xB8] &= ~0x01000000;
        break;
    default:
        D_80121710.fC[arg0->f_0xB8] |= 0x01000000;
        break;
    }

    ovl0_func_8009f6d0(arg0); ovl0_D_800fb2a9 = 0; arg0->f_0x1BC = 0;
}
