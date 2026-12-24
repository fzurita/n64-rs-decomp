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
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 pad5;
} SongTableEntry_800df750;

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9;
    u16 unkA;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 pad10[0x14];
} SongReq_800df750;

extern s32 ovl0_func_800df670(void);
extern SongTableEntry_800df750 ovl0_D_800fcdb0[];
extern SongReq_800df750 ovl0_D_800fdcd0;
extern SongReq_800df750 ovl0_D_800fdd60;
extern u16 ovl0_D_800fde42;
extern u8 ovl0_D_800fdee2;
extern u8 ovl0_D_800fdee3;
extern u16 ovl0_D_800fe042;

s32 ovl0_func_800df750(void) {
    u8 cond = ovl0_func_800df670();

    if (cond == 1) {
        s32 song = ovl0_D_800fde42;
        ovl0_D_800fdee2 = 1;
        ovl0_D_800fdee3 = 1;
        if (song < 2) {
            song = ovl0_D_800fe042;
        }
        if (song == 1) {
            ovl0_D_800fdd60 = ovl0_D_800fdcd0;
            return 1;
        }
        ovl0_D_800fdd60.unkA = song;
        ovl0_D_800fdd60.unk4 = ovl0_D_800fcdb0[song - 2].unk0;
        ovl0_D_800fdd60.unk6 = ovl0_D_800fcdb0[song - 2].unk2;
        ovl0_D_800fdd60.unk8 = ovl0_D_800fcdb0[song - 2].unk4;
        ovl0_D_800fdd60.unkE = 0;
        ovl0_D_800fdd60.unkC = 0;
        ovl0_D_800fdd60.unkD = 0;
        ovl0_D_800fdd60.unkF = 0;
        return 1;
    }
    return 0;
}
