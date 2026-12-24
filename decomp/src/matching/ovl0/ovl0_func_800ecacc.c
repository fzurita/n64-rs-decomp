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
    u8 pad1[0x297];
    s32 unk298;
    s32 unk29C;
} Player_800ecacc;

typedef struct {
    u16 unk0;
    u8 pad2[0x18];
    u16 unk1A;
    u8 pad1C[8];
} Cfg_800ecacc;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Pad_800ecacc;

extern s32 func_80003458(void);
extern s32 func_80012b88(void);
extern s32 func_8005c3f4(void);
extern s32 func_8008da34(s32, s32, s32);
extern Cfg_800ecacc ovl0_D_800fda08[];
extern u16 ovl0_D_800fdb98[];
extern u8 ovl0_D_800fe5e1;
extern u32 ovl0_D_800fe60c;
extern s32 ovl0_D_800fe610;
extern Pad_800ecacc D_80121758[];
extern u8 D_801288c4;
extern Player_800ecacc D_80128988[];
extern u8 D_80129408;
extern u8 D_801294f5;
extern u8 D_8012a82f;

s32 ovl0_func_800ecacc(void) {
    s32 i;

    if (func_80012b88() < 0x3A98) {
        return 0;
    }
    if (ovl0_D_800fe610 == 0) {
        ovl0_D_800fe610 = 5;
        D_801288c4 = 1;
        D_801294f5 = 1;
        ovl0_D_800fe60c |= 1;
        ovl0_D_800fe5e1 = ((ovl0_D_800fe60c & 0x100) == 0);
        ovl0_D_800fe60c |= 0x100;
        func_80003458();
        func_8008da34(0x32, 0x1F4, 0xFD);
        func_8008da34(0, 0x1F4, 0xFE);
        func_8005c3f4();
        D_8012a82f = 0;
        for (i = 0; i < 1; i++) {
            if (D_80128988[i].unk0 != 0 && (D_80121758[i].unk0 & ovl0_D_800fda08[i].unk0) && D_801288c4 == 0 && D_80129408 == 0) {
                D_80128988[i].unk298 = 0;
                D_80128988[i].unk29C = 0x1D;
                ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].unk1A;
            }
        }
    }
    return 1;
}
