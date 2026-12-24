/* @rodata_f32 0x3f800000=ovl0_D_8009a790 */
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

typedef struct { u8 pad[0xE8]; f32 fE8; } CraftE8;
typedef struct {
    CraftE8 *f0;
    u8 *count;
    u16 *ids[2];
    s8 f10;
    s8 f11;
    s8 f12;
    s8 f13;
    u8 pad[4];
} Trail18;
typedef struct { u8 pad[0xF4]; f32 fF4; f32 fF8; } S_feb28;
extern u16 *func_800020c0(s32, s32);
extern void ovl0_func_800f19c0(void *);
extern void ovl0_func_800f2154(u8);
extern Trail18 ovl0_D_800feb10[];
extern S_feb28 ovl0_D_800feb28;
void ovl0_func_800f2380(CraftE8 *arg0, u8 arg1, u8 *arg2) {
    ovl0_D_800feb10[arg1].count = arg2;
    ovl0_D_800feb10[arg1].f0 = arg0;
    if (*arg2 != 0) {
        u8 i, j;
        ovl0_D_800feb10[arg1].ids[0] = func_800020c0(*arg2 * 2, 0);
        ovl0_D_800feb10[arg1].ids[1] = func_800020c0(*arg2 * 2, 0);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < *ovl0_D_800feb10[arg1].count; j++) {
                ovl0_D_800feb10[arg1].ids[i][j] = 0xFFFF;
            }
        }
        ovl0_func_800f2154(arg1);
        ovl0_D_800feb10[arg1].f10 = 0;
        ovl0_D_800feb10[arg1].f11 = 0;
        ovl0_D_800feb10[arg1].f12 = 0;
        ovl0_D_800feb10[arg1].f13 = 0;
        ovl0_D_800feb28.fF4 = ovl0_D_800feb10[arg1].f0->fE8;
        ovl0_D_800feb28.fF8 = 1.0f;
    }
    ovl0_func_800f19c0(arg0);
}
