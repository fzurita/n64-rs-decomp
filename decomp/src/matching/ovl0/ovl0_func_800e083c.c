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
    s32 sid;
    u16 groupId;
    u16 songId;
    u8 volume;
    u8 pad9;
    u16 songIndex;
    s8 stopOld;
    s8 muteOld;
    s8 resumeCached;
    s8 startMuted;
    s16 fadeOut;
    s16 fadeIn;
    s32 pad14[4];
} SongEntry;
typedef struct {
    u16 groupId;
    u16 songId;
    u8 volume;
    u8 pad5;
} SongTableEntry;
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
    u8 pad28[8];
    u8 unk30;
    u8 interruptLoops;
} MusicBoxParams;
typedef struct {
    f32 enterDelay;
    u8 pad4[0x14];
    s32 loops;
    s32 maxLoops;
    u16 fallbackSong;
    u16 choiceSong;
    u16 unk26;
    u8 unk30;
    u8 interruptLoops;
} InitBoxState;
extern void ovl0_func_800decc0(void);
extern SongTableEntry ovl0_D_800fcdb0[];
extern s32 ovl0_D_800fdcd0;
extern SongEntry ovl0_D_800fdd30;
extern SongEntry ovl0_D_800fdd90;
extern SongEntry ovl0_D_800fdff0;
extern InitBoxState ovl0_D_800fe020;
void ovl0_func_800e083c(MusicBoxParams *arg0) {
    ovl0_D_800fdd90.sid = -1;
    ovl0_D_800fdd90.songIndex = arg0->enterSong;
    if (arg0->enterSong >= 2U) {
        ovl0_D_800fdd90.groupId = ovl0_D_800fcdb0[arg0->enterSong - 2].groupId;
        ovl0_D_800fdd90.songId = ovl0_D_800fcdb0[arg0->enterSong - 2].songId;
        ovl0_D_800fdd90.volume = ovl0_D_800fcdb0[arg0->enterSong - 2].volume;
    } else {
        ovl0_D_800fdd90.groupId = 0xFFFF;
        ovl0_D_800fdd90.songId = 0xFFFF;
        ovl0_D_800fdd90.volume = 0;
    }
    ovl0_D_800fdd90.stopOld = 0;
    ovl0_D_800fdd90.muteOld = 0;
    ovl0_D_800fdd90.resumeCached = 0;
    ovl0_D_800fdd90.startMuted = 0;
    ovl0_D_800fdd90.fadeOut = 0;
    ovl0_D_800fdd90.fadeIn = 0;
    ovl0_D_800fe020.enterDelay = arg0->enterDelay;
    ovl0_D_800fe020.loops = arg0->loops;
    ovl0_D_800fe020.maxLoops = arg0->maxLoops;
    ovl0_D_800fe020.fallbackSong = arg0->fallbackSong;
    ovl0_D_800fe020.choiceSong = arg0->choiceSong;
    ovl0_D_800fe020.unk26 = arg0->unk26;
    ovl0_D_800fe020.unk30 = arg0->unk30;
    ovl0_D_800fe020.interruptLoops = arg0->interruptLoops;
    ovl0_D_800fdd30 = ovl0_D_800fdd90;
    ovl0_func_800decc0();
    ovl0_D_800fdd90.sid = ovl0_D_800fdcd0;
    ovl0_D_800fdff0 = ovl0_D_800fdd90;
}
