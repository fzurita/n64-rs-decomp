/* @rodata_f32 0x3f38f5c3=ovl0_D_80099bc0 */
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

typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; } SongSlot;
extern f32 ovl0_D_800fbbd0;
extern s32 ovl0_D_800fdcd0;
extern s32 ovl0_D_800fdd00;
extern u8 ovl0_D_800fde50;
extern u8 ovl0_D_800fde52;
extern u8 ovl0_D_800fde53;
extern u8 ovl0_D_800fde54;
extern u8 ovl0_D_800fde55;
extern u8 ovl0_D_800fde56;
extern u8 ovl0_D_800fde57;
extern u8 ovl0_D_800fde58;
extern u8 ovl0_D_800fde59;
extern SongSlot ovl0_D_800fde60[8];
extern s8 ovl0_D_800fdee0;
extern u8 ovl0_D_800fdee1;
extern u8 ovl0_D_800fdee2;
extern u8 ovl0_D_800fdee3;
extern u8 ovl0_D_800fdee4;
extern u8 ovl0_D_800fdeec;
extern u8 ovl0_D_800fdeed;
extern f32 ovl0_D_800fdef0;
extern s32 ovl0_D_800fdef8;
extern s32 ovl0_D_800fdefc;
extern u8 ovl0_D_800fdf00;
extern u8 ovl0_D_800fe050;
extern u8 ovl0_D_800fe051;
extern u8 ovl0_D_800fe052;
void ovl0_func_800e09f4(u8 arg0) {
    s32 i;

    ovl0_D_800fe051 = 0;
    ovl0_D_800fe050 = 0;
    ovl0_D_800fe052 = 0;
    ovl0_D_800fbbd0 = 0.7225f;
    if (arg0) {
        ovl0_D_800fdd00 = -1;
        ovl0_D_800fdcd0 = -1;
        ovl0_D_800fde50 = 0;
    }
    ovl0_D_800fde54 = 0;
    ovl0_D_800fde53 = 0;
    ovl0_D_800fde52 = 0;
    ovl0_D_800fde56 = 0;
    ovl0_D_800fde55 = 0;
    ovl0_D_800fde58 = 0;
    ovl0_D_800fde57 = 0;
    ovl0_D_800fde59 = 0;
    ovl0_D_800fdee0 = 0;
    ovl0_D_800fdeed = 0;
    ovl0_D_800fdeec = 0;
    ovl0_D_800fdef0 = 0.0f;
    ovl0_D_800fdef8 = 0;
    ovl0_D_800fdee1 = 0;
    ovl0_D_800fdee4 = 0;
    ovl0_D_800fdee3 = 0;
    ovl0_D_800fdee2 = 0;
    for (i = 0; i < 8; i++) {
        ovl0_D_800fde60[i].f0 = -1;
        ovl0_D_800fde60[i].f8 = 0;
    }
    ovl0_D_800fdf00 = 0;
    ovl0_D_800fdefc = -1;
}
