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
    f32 enterDelay;
    f32 choiceDelay;
    s32 loops;
    s32 maxLoops;
    u8 pad10[0x10];
    u16 enterSong;
    u16 fallbackSong;
    u16 choiceSong;
    u16 unk26;
    u16 fadeIn;
    u16 fadeOut;
    u8 pad2C[2];
    u8 pushCurrent;
    u8 stopOld;
    u8 unk30;
    u8 interruptLoops;
    u8 startMuted;
    u8 condFlagIdx;
    u8 condFlagVal;
    u8 condCounterIdx;
    u8 pad36[2];
    s32 condCounterVal;
} MusicBox_800e0fd0;

typedef struct {
    u16 groupId;
    u16 songId;
    u8 volume;
    u8 pad5;
} SongTableEntry_800e0fd0;

typedef struct {
    s32 sid;
    u16 groupId;
    u16 songId;
    u8 volume;
    u8 pad9;
    u16 songIdx;
    u8 stopOld;
    u8 unkD;
    u8 unkE;
    u8 startMuted;
    u16 fadeOut;
    u16 fadeIn;
    u8 pad14[0x10];
} SongReq_800e0fd0;

typedef struct {
    f32 enterDelay;
    f32 choiceDelay;
    u8 pad8[0x10];
    s32 loops;
    s32 maxLoops;
    u16 fallbackSong;
    u16 choiceSong;
    u16 unk24;
    u8 unk26;
    u8 interruptLoops;
    u8 pushCurrent;
    u8 condFlagIdx;
    u8 condFlagVal;
    u8 condCounterIdx;
    s32 condCounterVal;
} BoxState_800e0fd0;

extern s32 ovl0_func_800e0444(void);
extern s32 ovl0_func_800e04b4(void);
extern SongTableEntry_800e0fd0 ovl0_D_800fcdb0[];
extern SongReq_800e0fd0 ovl0_D_800fdd60;
extern BoxState_800e0fd0 ovl0_D_800fde20;
extern u8 ovl0_D_800fde52;
extern u8 ovl0_D_800fde57;
extern SongReq_800e0fd0 ovl0_D_800fdff0;
extern s32 ovl0_D_800fe610;

s32 ovl0_func_800e0fd0(MusicBox_800e0fd0 *arg0) {
    if (ovl0_D_800fe610 != 0) {
        return 0;
    }
    if (arg0->pushCurrent == 1) {
        ovl0_func_800e0444();
        switch (arg0->enterSong) {
        case 0:
            ovl0_D_800fdd60.songIdx = 0;
            ovl0_D_800fdd60.songId = 0xFFFF;
            ovl0_D_800fdd60.groupId = 0xFFFF;
            break;
        case 1:
            ovl0_D_800fdd60.songIdx = 1;
            ovl0_D_800fdd60.groupId = ovl0_D_800fdff0.groupId;
            ovl0_D_800fdd60.songId = ovl0_D_800fdff0.songId;
            ovl0_D_800fdd60.volume = ovl0_D_800fdff0.volume;
            break;
        default:
            ovl0_D_800fdd60.groupId = ovl0_D_800fcdb0[arg0->enterSong - 2].groupId;
            ovl0_D_800fdd60.songId = ovl0_D_800fcdb0[arg0->enterSong - 2].songId;
            ovl0_D_800fdd60.volume = ovl0_D_800fcdb0[arg0->enterSong - 2].volume;
            ovl0_D_800fdd60.songIdx = arg0->enterSong;
            break;
        }
    } else {
        ovl0_func_800e04b4();
        if (arg0->enterSong == 0) {
            ovl0_D_800fdd60.songIdx = 0;
            ovl0_D_800fdd60.songId = 0xFFFF;
            ovl0_D_800fdd60.groupId = 0xFFFF;
        } else if (arg0->enterSong == 1) {
            ovl0_D_800fdd60.songIdx = 1;
        } else {
            ovl0_D_800fdd60.groupId = ovl0_D_800fcdb0[arg0->enterSong - 2].groupId;
            ovl0_D_800fdd60.songId = ovl0_D_800fcdb0[arg0->enterSong - 2].songId;
            ovl0_D_800fdd60.volume = ovl0_D_800fcdb0[arg0->enterSong - 2].volume;
            ovl0_D_800fdd60.songIdx = arg0->enterSong;
        }
    }
    ovl0_D_800fdd60.stopOld = arg0->stopOld;
    ovl0_D_800fdd60.unkD = 0;
    ovl0_D_800fdd60.unkE = ((s16)ovl0_D_800fdd60.songIdx == 1);
    ovl0_D_800fdd60.startMuted = arg0->startMuted;
    ovl0_D_800fdd60.fadeOut = arg0->fadeOut;
    ovl0_D_800fde57 = 1;
    ovl0_D_800fdd60.fadeIn = arg0->fadeIn;
    ovl0_D_800fdff0 = ovl0_D_800fdd60;
    ovl0_D_800fde20.pushCurrent = arg0->pushCurrent;
    ovl0_D_800fde20.enterDelay = arg0->enterDelay;
    ovl0_D_800fde20.choiceDelay = arg0->choiceDelay;
    ovl0_D_800fde20.loops = arg0->loops;
    ovl0_D_800fde20.maxLoops = arg0->maxLoops;
    ovl0_D_800fde20.fallbackSong = arg0->fallbackSong;
    ovl0_D_800fde20.choiceSong = arg0->choiceSong;
    ovl0_D_800fde20.unk24 = arg0->unk26;
    ovl0_D_800fde20.unk26 = arg0->unk30;
    ovl0_D_800fde20.condFlagIdx = arg0->condFlagIdx;
    ovl0_D_800fde20.condFlagVal = arg0->condFlagVal;
    ovl0_D_800fde20.condCounterIdx = arg0->condCounterIdx;
    ovl0_D_800fde20.condCounterVal = arg0->condCounterVal;
    ovl0_D_800fde20.interruptLoops = arg0->interruptLoops;
    ovl0_D_800fde52 = 1;
    return 0;
}
