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
typedef struct { u16 groupId; u16 songId; u8 volume; u8 pad5; } SongTableEntry;
typedef struct {
    f32 enterDelay;
    f32 leaveDelay;
    u8 pad8[0x10];
    s32 loops;
    s32 maxLoops;
    u16 fallbackSong;
    u16 choiceSong;
    u16 unk26;
    u8 pad26;
    u8 unk27;
    u8 active;
    u8 condA;
    u8 condB;
    u8 condC;
    s32 condD;
} BoxState;
extern s16 func_80003b60(void);
extern u8 ovl0_func_800df750(void);
extern void ovl0_func_800df84c(u8);
extern SongTableEntry ovl0_D_800fcdb0[];
extern SongEntry ovl0_D_800fdcd0;
extern SongEntry ovl0_D_800fdd00;
extern SongEntry ovl0_D_800fdd60;
extern SongEntry ovl0_D_800fdd90;
extern SongEntry ovl0_D_800fddf0;
extern BoxState ovl0_D_800fde20;
extern u16 ovl0_D_800fde40;
extern u8 ovl0_D_800fde54;
extern u8 ovl0_D_800fde55;
extern u8 ovl0_D_800fde56;
extern u8 ovl0_D_800fde57;
extern u8 ovl0_D_800fde58;
extern u8 ovl0_D_800fde59;
extern u8 ovl0_D_800fdee1;
extern u8 ovl0_D_800fdee2;
extern u8 ovl0_D_800fdee3;
extern u8 ovl0_D_800fdee4;
extern u8 ovl0_D_800fdee5;
extern u8 ovl0_D_800fdee6;
extern u8 ovl0_D_800fdee7;
extern s32 ovl0_D_800fdee8;
extern u8 ovl0_D_800fdeec;
extern u8 ovl0_D_800fdeed;
extern f32 ovl0_D_800fdef0;
extern f32 ovl0_D_800fdef4;
extern s32 ovl0_D_800fdef8;
extern s32 ovl0_D_800fdefc;
extern SongEntry ovl0_D_800fdff0;
void ovl0_func_800dfa28(void) {
    if (ovl0_D_800fde58 == 1) {
        if (ovl0_D_800fde54 == 0 && ovl0_D_800fde55 == 0) {
            ovl0_D_800fdd00 = ovl0_D_800fddf0;
            ovl0_D_800fde55 = 1;
            ovl0_D_800fde54 = 0;
            ovl0_D_800fde56 = 0;
            ovl0_D_800fdeed = 0;
            ovl0_D_800fdeec = 0;
        }
        ovl0_D_800fde58 = 0;
    } else if (ovl0_D_800fde54 == 0 && ovl0_D_800fde55 == 0) {
        if (ovl0_D_800fde57 == 1) {
            if (ovl0_D_800fde20.active == 0) {
                if (ovl0_D_800fdee2 == 1 && ovl0_D_800fde20.leaveDelay > 0.0f) {
                    ovl0_D_800fdeec = 1;
                    ovl0_D_800fdeed = 0;
                    ovl0_D_800fdef4 = ovl0_D_800fde20.leaveDelay;
                    ovl0_D_800fdef0 = 0.0f;
                    ovl0_D_800fde20.leaveDelay = 0.0f;
                    ovl0_D_800fde57 = 0;
                    ovl0_D_800fdee3 = 0;
                    ovl0_D_800fdee2 = 0;
                } else {
                    ovl0_D_800fdee3 = 0;
                    ovl0_D_800fdee2 = 0;
                    ovl0_D_800fde57 = 0;
                    if (ovl0_D_800fdeec == 0 && ovl0_D_800fdeed == 0) {
                        ovl0_D_800fdd00 = ovl0_D_800fdd60;
                    }
                }
                ovl0_D_800fdee1 = 0;
            } else {
                ovl0_D_800fdee3 = 0;
                ovl0_D_800fdee2 = 0;
                ovl0_D_800fdee1 = 1;
                ovl0_D_800fdee5 = ovl0_D_800fde20.condA;
                ovl0_D_800fdee6 = ovl0_D_800fde20.condB;
                ovl0_D_800fdee7 = ovl0_D_800fde20.condC;
                ovl0_D_800fdee8 = ovl0_D_800fde20.condD;
                if (ovl0_D_800fde20.unk27 == 1) {
                    ovl0_D_800fdeed = 0;
                    ovl0_D_800fdeec = 0;
                }
                if (!ovl0_func_800df750()) {
                    if (ovl0_D_800fdeec == 0 && ovl0_D_800fdeed == 0) {
                        ovl0_D_800fde57 = 0;
                        if (ovl0_D_800fde20.enterDelay != 0.0f) {
                            ovl0_D_800fdef4 = ovl0_D_800fde20.enterDelay;
                            ovl0_D_800fdeec = 1;
                        } else if (ovl0_D_800fde20.loops != 1) {
                            ovl0_D_800fdeed = 1;
                            ovl0_D_800fdefc = -1;
                            ovl0_D_800fdef8 = ovl0_D_800fde20.loops;
                            if (ovl0_D_800fde20.loops == 0) {
                                ovl0_D_800fdef8 = (func_80003b60() % ovl0_D_800fde20.maxLoops) + 1;
                            }
                        }
                        ovl0_D_800fdd00 = ovl0_D_800fdd60;
                    } else {
                        ovl0_D_800fdd00 = ovl0_D_800fdcd0;
                    }
                } else {
                    ovl0_D_800fde57 = 0;
                    ovl0_D_800fdd00 = ovl0_D_800fdd60;
                }
            }
        } else if (ovl0_D_800fde56 != 0) {
            ovl0_D_800fde56 = 0;
            if (ovl0_D_800fdee2 == 0) {
                ovl0_D_800fdd00 = ovl0_D_800fdff0;
            } else {
                ovl0_D_800fdd00 = ovl0_D_800fdd60;
            }
            ovl0_D_800fdd00.songIndex = 1;
            ovl0_D_800fdd00.startMuted = 0;
            ovl0_D_800fdd00.fadeOut = 100;
            ovl0_D_800fdd00.fadeIn = 100;
            ovl0_D_800fdd00.stopOld = 1;
            ovl0_D_800fdd00.muteOld = 0;
            ovl0_D_800fdd00.resumeCached = 1;
        } else {
            if (ovl0_D_800fdee4 == 1) {
                if (ovl0_D_800fdee2 == 0) {
                    ovl0_D_800fdd00 = ovl0_D_800fdff0;
                    if (ovl0_D_800fde20.enterDelay != 0.0f) {
                        ovl0_D_800fdef4 = ovl0_D_800fde20.enterDelay;
                        ovl0_D_800fdeec = 1;
                    } else if (ovl0_D_800fde20.loops != 1) {
                        ovl0_D_800fdeed = 1;
                        ovl0_D_800fdefc = -1;
                        ovl0_D_800fdef8 = ovl0_D_800fde20.loops;
                        if (ovl0_D_800fde20.loops == 0) {
                            ovl0_D_800fdef8 = (func_80003b60() % ovl0_D_800fde20.maxLoops) + 1;
                        }
                    }
                } else {
                    ovl0_func_800df750();
                    ovl0_D_800fdd00 = ovl0_D_800fdd60;
                }
            } else if (ovl0_D_800fdefc != -1) {
                s32 song = ovl0_D_800fde40;
                ovl0_D_800fdefc = -1;
                if (song >= 2) {
                    SongEntry tmp = ovl0_D_800fdcd0;
                    tmp.songIndex = song;
                    tmp.groupId = ovl0_D_800fcdb0[song - 2].groupId;
                    tmp.songId = ovl0_D_800fcdb0[song - 2].songId;
                    tmp.volume = ovl0_D_800fcdb0[song - 2].volume;
                    tmp.stopOld = 1;
                    tmp.muteOld = 0;
                    tmp.resumeCached = 1;
                    tmp.startMuted = 0;
                    tmp.fadeOut = 0;
                    tmp.fadeIn = 0;
                    ovl0_D_800fdd00 = tmp;
                }
            } else {
                ovl0_D_800fdd00 = ovl0_D_800fdff0;
            }
            ovl0_D_800fdee4 = 0;
        }
    }
    if (ovl0_D_800fde59 == 1 && ovl0_D_800fdd00.groupId == ovl0_D_800fdd90.groupId && ovl0_D_800fdd00.songId == ovl0_D_800fdd90.songId) {
        ovl0_func_800df84c(0);
    }
}
