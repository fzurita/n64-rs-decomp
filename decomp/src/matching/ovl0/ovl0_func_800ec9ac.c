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
    u8 unk0;
    u8 pad1[0x277];
    f32 unk278;
    f32 unk27C;
    f32 unk280;
    u8 pad284[0x14];
    s32 unk298;
    s32 unk29C;
} Player_800ec9ac;

typedef struct {
    u16 unk0;
    u8 pad2[0x18];
    u16 unk1A;
    u8 pad1C[8];
} Cfg_800ec9ac;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Pad_800ec9ac;

extern u16 ovl0_D_800fdb98[];
extern Cfg_800ec9ac ovl0_D_800fda08[];
extern Pad_800ec9ac D_80121758[];
extern Player_800ec9ac D_80128988[];
extern u8 D_801288c4;
extern u8 D_80129408;
extern u8 D_801294f5;
extern u32 ovl0_D_800fe5d0;
extern u32 D_8012171c;
extern char D_80129410[];
extern char ovl0_D_8009a25c[];
extern s32 sprintf(char *, const char *, ...);

void ovl0_func_800ec9ac(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_80128988[i].unk0 != 0 && (D_80121758[i].unk0 & ovl0_D_800fda08[i].unk0) && D_801288c4 == 0 && D_80129408 == 0) {
            ovl0_D_800fe5d0 |= 0x10;
            D_801294f5 = 1;
            D_80128988[i].unk298 = 0;
            D_80128988[i].unk29C = 0x1D;
            ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].unk1A;
        }
    }
    if (D_8012171c & 0x04000000) {
        sprintf(D_80129410, ovl0_D_8009a25c, (f64)D_80128988[0].unk278, (f64)D_80128988[0].unk27C, (f64)D_80128988[0].unk280);
    }
}
