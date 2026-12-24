/* @rodata_f32 0x42800000=ovl0_D_80097c5c,ovl0_D_80097c60 0x3c000000=ovl0_D_80097c64 */
/* @rodata_f64 0x3fd0000000000000=ovl0_D_80097c68 */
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

typedef struct { f32 f_0x0; f32 f_0x4; f32 f_0x8; u8 pad_0[0x38]; f32 f_0x44; u8 pad_1[0x14]; f32 f_0x5C; f32 f_0x60; f32 f_0x64; f32 f_0x68; f32 f_0x6C; f32 f_0x70; f32 f_0x74; f32 f_0x78; u8 pad_2[0x66]; s16 f_0xE2; } ArgBB;
extern double fabs(double);
extern s32 func_80003b60(void);
extern f32 func_800188a4(f32 *);
extern f32 func_800188d0(f32 *);
void ovl0_func_800bbe48(ArgBB *arg0) {
    f32 sp10[3];
    f64 temp_f0;
    if (arg0->f_0x68 > 0.0f) {
        sp10[0] = ((f32) (func_80003b60() & 0x7F) - 64.0f) / (64.0f / arg0->f_0x68);
        sp10[1] = ((f32) (func_80003b60() & 0x7F) - 64.0f) / (64.0f / arg0->f_0x68);
        sp10[2] = ((f32) (func_80003b60() & 0x7F) - 64.0f) / (64.0f / arg0->f_0x68);
        if (func_800188a4(sp10) > (arg0->f_0x68 - arg0->f_0x44)) {
            func_800188d0(sp10);
            sp10[0] *= arg0->f_0x68 - arg0->f_0x44;
            sp10[1] *= arg0->f_0x68 - arg0->f_0x44;
            sp10[2] *= arg0->f_0x68 - arg0->f_0x44;
        }
        arg0->f_0x6C = (f32) (arg0->f_0x5C + sp10[0]);
        arg0->f_0x70 = (f32) (arg0->f_0x60 + sp10[1]);
        arg0->f_0x74 = (f32) (arg0->f_0x64 + sp10[2]);
    } else {
        arg0->f_0x6C = (f32) arg0->f_0x0;
        arg0->f_0x70 = (f32) arg0->f_0x4;
        arg0->f_0x74 = (f32) arg0->f_0x8;
    }
    temp_f0 = fabs((f64) (((f32) (func_80003b60() & 0x7F) - 64.0f) * 0.0078125f)) + 0.25;
    arg0->f_0xE2 = 1;
    arg0->f_0x78 = (f32) temp_f0;
}
