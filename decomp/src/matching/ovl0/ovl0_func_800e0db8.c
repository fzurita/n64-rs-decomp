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
typedef struct { u16 groupId; u16 songId; u8 volume; u8 pad5; } SongTableEntry;
typedef struct {
    f32 enterDelay;
    s32 pad4;
    s32 loops;
    s32 maxLoops;
    u8 pad10[0x10];
    u16 enterSong;
    u16 fallbackSong;
    u16 choiceSong;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    s8 unk2E;
    s8 unk2F;
    s8 unk30;
    s8 interruptLoops;
    u8 pad32[0xA];
} MusicBoxParams;
extern u8 sndSeqGetValid(s32);
extern u8 sndSeqCrossFadeDone(void *);
extern void sndSeqLoop(s32, s32);
extern void ovl0_func_800e01f0(f32);
extern void ovl0_func_800e083c(MusicBoxParams *);
extern SongTableEntry ovl0_D_800fcdb0[];
extern u8 ovl0_D_800fcedc[];
extern SongEntry ovl0_D_800fdcd0;
extern SongEntry ovl0_D_800fdd30;
extern u8 ovl0_D_800fde50;
extern u8 ovl0_D_800fde51;
extern u8 ovl0_D_800fde53;
extern u8 ovl0_D_800fde54;
extern u8 ovl0_D_800fde55;
extern f32 ovl0_D_800fdef0;
extern u8 ovl0_D_800fe014;
extern s32 D_80121740;
void ovl0_func_800e0db8(f32 arg0) {
    if (ovl0_D_800fe014 == 0) {
        MusicBoxParams p;
        s32 level = D_80121740;
        s32 i = 0;
        p.enterDelay = 0.0f;
        p.loops = 0;
        p.maxLoops = 0;
        while (ovl0_D_800fcdb0[i].songId != ovl0_D_800fcedc[level]) {
            i++;
        }
        p.enterSong = i + 2;
        p.fallbackSong = 1;
        p.unk2C = 0xFFFF;
        p.choiceSong = 1;
        p.unk26 = 1;
        p.unk28 = 0;
        p.unk2A = 0;
        p.unk2E = 1;
        p.unk2F = 1;
        p.unk30 = 0;
        p.interruptLoops = 0;
        ovl0_D_800fe014 = 1;
        ovl0_func_800e083c(&p);
    }
    if (ovl0_D_800fde50 == 1) {
        if (ovl0_D_800fde51 == 1) {
            if (!sndSeqGetValid(ovl0_D_800fdcd0.w[0])) {
                ovl0_D_800fde51 = 0;
                ovl0_D_800fde50 = 0;
                ovl0_D_800fdcd0 = ovl0_D_800fdd30;
                ovl0_D_800fde53 = 0;
                ovl0_D_800fdef0 = 0.0f;
            }
        } else if (sndSeqCrossFadeDone(&ovl0_D_800fdd30)) {
            ovl0_D_800fde51 = 0;
            ovl0_D_800fde50 = 0;
            ovl0_D_800fdcd0 = ovl0_D_800fdd30;
            ovl0_D_800fdef0 = 0.0f;
            if (ovl0_D_800fde55 != 0) {
                ovl0_D_800fde55 = 0;
                ovl0_D_800fde54 = 1;
                sndSeqLoop(ovl0_D_800fdcd0.w[0], 0);
            }
        }
    } else {
        ovl0_func_800e01f0(arg0);
    }
}
