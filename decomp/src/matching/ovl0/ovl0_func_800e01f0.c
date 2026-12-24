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

typedef struct { s32 w[9]; } SongEntry;
extern u16 sndSeqGetLoopCount(s32);
extern u8 sndSeqGetValid(s32);
extern void ovl0_func_800decc0(void);
extern u8 ovl0_func_800df670(void);
extern void ovl0_func_800df84c(s32);
extern void ovl0_func_800dfa28(void);
extern s32 ovl0_D_800fdcd0;
extern s32 ovl0_D_800fdcd4;
extern SongEntry ovl0_D_800fdd00;
extern SongEntry ovl0_D_800fdd30;
extern s32 ovl0_D_800fdd94;
extern u8 ovl0_D_800fde50;
extern u8 ovl0_D_800fde52;
extern u8 ovl0_D_800fde54;
extern u8 ovl0_D_800fde56;
extern u8 ovl0_D_800fde59;
extern u8 ovl0_D_800fdee1;
extern u8 ovl0_D_800fdee2;
extern u8 ovl0_D_800fdee3;
extern u8 ovl0_D_800fdee4;
extern u8 ovl0_D_800fdeec;
extern u8 ovl0_D_800fdeed;
extern f32 ovl0_D_800fdef0;
extern f32 ovl0_D_800fdef4;
extern s32 ovl0_D_800fdef8;
extern s32 ovl0_D_800fdefc;
extern s32 ovl0_D_800fe5d0;
void ovl0_func_800e01f0(f32 arg0) {
    if (ovl0_D_800fdeec == 1) {
        ovl0_D_800fdef0 += arg0;
        if (ovl0_D_800fdef0 >= ovl0_D_800fdef4) {
            ovl0_D_800fde52 = 1;
            ovl0_D_800fdeec = 0;
            ovl0_D_800fdee2 = 0;
        }
    } else if (ovl0_D_800fdeed == 1) {
        if (ovl0_D_800fdefc == -1) {
            ovl0_D_800fdefc = sndSeqGetLoopCount(ovl0_D_800fdcd0);
            ovl0_D_800fdef8 += ovl0_D_800fdefc;
        }
        if (sndSeqGetLoopCount(ovl0_D_800fdcd0) >= ovl0_D_800fdef8) {
            ovl0_D_800fde52 = 1;
            ovl0_D_800fdeed = 0;
            ovl0_D_800fdee2 = 0;
        }
    }
    if (ovl0_D_800fde54 != 0 && !sndSeqGetValid(ovl0_D_800fdcd0)) {
        ovl0_D_800fde54 = 0;
        ovl0_D_800fde56 = 1;
        ovl0_D_800fde52 = 1;
        ovl0_D_800fe5d0 |= 0x100;
    }
    if (ovl0_D_800fdee1 == 1) {
        ovl0_D_800fdee3 = ovl0_D_800fdee2;
        ovl0_D_800fdee2 = ovl0_func_800df670();
        if (ovl0_D_800fdee2 != ovl0_D_800fdee3) {
            ovl0_D_800fdee4 = 1;
            ovl0_D_800fdee3 = ovl0_D_800fdee2;
            ovl0_D_800fde52 = 1;
        }
    }
    if (ovl0_D_800fde52 == 1) {
        ovl0_func_800dfa28();
        if (ovl0_D_800fde50 == 0) {
            ovl0_D_800fde52 = 0;
            if (ovl0_D_800fdcd4 != ovl0_D_800fdd00.w[1]) {
                ovl0_D_800fdd30 = ovl0_D_800fdd00;
                ovl0_func_800decc0();
            }
        }
    } else if (ovl0_D_800fde59 == 1 && ovl0_D_800fdcd4 == ovl0_D_800fdd94) {
        ovl0_func_800df84c(1);
    }
}
