/* Merged Pure-C TU: ovl0/main/songmgr (26 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} Info_800fdcd0;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s8 unkC;
    u8 pad[3];
} Entry_800fde60;
typedef struct {
    s32 handle;     /* 0x00 */
    u16 groupId;    /* 0x04 */
    u16 songId;     /* 0x06 */
    u8 vol;         /* 0x08 */
    u8 pad_9;       /* 0x09 */
    s16 active;     /* 0x0A */
    u8 flagC;       /* 0x0C */
    u8 flagD;       /* 0x0D */
    u8 resume;      /* 0x0E */
    u8 flagF;       /* 0x0F */
    u16 fadeOut;    /* 0x10 */
    u16 fadeIn;     /* 0x12 */
    u8 pad_14[0x10];/* 0x14..0x23 */
} SongInfo;
typedef struct {
    s32 key;        /* 0x00 */
    s32 handle;     /* 0x04 */
    u32 age;        /* 0x08 */
    u8 paused;      /* 0x0C */
    u8 pad[3];      /* 0x0D..0x0F */
} SongCache;
typedef struct {
    s32 oldHandle;  /* 0x00 (sp10) */
    u16 fadeOut;    /* 0x04 (sp14) */
    u16 pad_6;      /* 0x06 */
    s32 newHandle;  /* 0x08 (sp18) */
    u16 fadeIn;     /* 0x0C (sp1C) */
    u16 pad_E;      /* 0x0E */
    s32 data;       /* 0x10 (sp20) */
    u16 groupId;    /* 0x14 (sp24) */
    u16 songId;     /* 0x16 (sp26) */
    u8 vol;         /* 0x18 (sp28) */
    u8 pad_19[0xD]; /* 0x19..0x25 */
    s8 flags;       /* 0x26 (sp36) */
    u8 pad_27;      /* 0x27 */
} XFadeParams;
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
typedef struct {
    s32 sid;
    u16 groupId;
    u16 songId;
    u8 pad8[0x1C];
} SongEntry;
typedef struct {
    s32 key;
    s32 sid;
    s32 pad8[2];
} CacheEntry;
typedef struct {
    s32 sid;
    u16 groupId;
    u16 songId;
    u8 pad8[0x14];
} StackEntry;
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
} SongEntry_u5;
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
typedef struct { s32 w[9]; } SongEntry_u6;
typedef struct {
    s32 f0;
    u16 f4;
    u16 f6;
    u8 f8;
    u8 pad9;
    u16 fA;
} S_fdff0;
typedef struct {
    s32 f0;
    u16 f4;
    u16 f6;
    u16 f8;
    u8 fA;
    u8 padB[0x11];
} S_fdf10;
typedef struct {
    s32 f0;
    u16 f4;
    u16 f6;
    u8 f8;
    u8 pad9;
    u16 fA;
} S_fdd60;
typedef struct {
    u16 resId;
    u16 unk2;
    u8 unk4;
    u8 prio;
} ResEntry_800e0514;
typedef struct {
    s16 idx;
    s16 prio;
    u16 resId;
    s16 next;
} SortNode_800e0514;
typedef struct {
    u8 pad0[0x34];
    s32 flags;
    u8 pad38[4];
    u32 deps[4];
} LevelObj_800e0514;
typedef struct {
    u8 pad0[0x30];
    u32 count;
    LevelObj_800e0514 **objs;
} LevelData_800e0514;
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
} SongEntry_u10;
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
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; } SongSlot;
typedef struct { s32 w[9]; } SongEntry_u14;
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
} MusicBoxParams_u14;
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
    u16 fadeOut;
    u16 fadeIn;
    s32 pad14[4];
} SongEntry_u16;
typedef struct {
    u8 pad0[0x3C];
    s32 songs[4];
    s32 pad4C;
    f32 fadeIn;
    f32 fadeOut;
} TriggerBox;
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
    u16 fadeOut;
    u16 fadeIn;
    s32 pad14[4];
} SongEntry_u17;
typedef struct { s32 w[9]; } SongEntry_u20;
typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    s8 f8;
    u8 f9;
    s16 fA;
    s8 fC;
    s8 fD;
    s8 fE;
    s8 fF;
    s16 f10;
    s16 f12;
} S_fddf0;
typedef struct {
    s32 f0;
    s16 f4;
    u16 f6;
    s8 f8;
    u8 pad9;
    s16 fA;
    s8 fC;
    s8 fD;
    s8 fE;
    s8 fF;
    s16 f10;
    s16 f12;
} SongReq;

extern u8 ovl0_D_800fde50;
extern u8 ovl0_D_800fde51;
extern u8 ovl0_D_800fde53;
extern s8 ovl0_D_800fdee0;
extern u8 ovl0_D_800fdee1;
extern u8 ovl0_D_800fdee5;
extern u8 ovl0_D_800fdee6;
extern u8 ovl0_D_800fdee7;
extern s32 ovl0_D_800fdee8;
extern s32 D_80128c30[];
extern u8 D_80129470[];
extern u16 ovl0_D_800fde42;
extern u8 ovl0_D_800fdee2;
extern u8 ovl0_D_800fdee3;
extern u16 ovl0_D_800fe042;
extern u8 ovl0_D_800fde52;
extern u8 ovl0_D_800fde59;
extern u16 ovl0_D_800fde40;
extern u8 ovl0_D_800fde54;
extern u8 ovl0_D_800fde55;
extern u8 ovl0_D_800fde56;
extern u8 ovl0_D_800fde57;
extern u8 ovl0_D_800fde58;
extern u8 ovl0_D_800fdee4;
extern u8 ovl0_D_800fdeec;
extern u8 ovl0_D_800fdeed;
extern f32 ovl0_D_800fdef0;
extern f32 ovl0_D_800fdef4;
extern s32 ovl0_D_800fdef8;
extern s32 ovl0_D_800fdefc;
extern s32 ovl0_D_800fdcd4;
extern s32 ovl0_D_800fdd94;
extern s32 ovl0_D_800fe5d0;
extern u8 ovl0_D_800fdf00;
extern u8 ovl0_D_800fcedc[];
extern s32 D_80121740;
extern LevelData_800e0514 *D_801281a8;
extern s32 D_801294f0;
extern InitBoxState ovl0_D_800fe020;
extern f32 ovl0_D_800fbbd0;
extern u8 ovl0_D_800fe050;
extern u8 ovl0_D_800fe051;
extern u8 ovl0_D_800fe052;
extern s32 D_80092ed0;
extern u8 ovl0_D_800fe014;
extern s32 D_8012a6ec;
extern s32 D_8012a6f0;
extern s32 D_8012a6f4;
extern s32 ovl0_D_800fe610;
extern u16 ovl0_D_800fcef4[];
extern u8 ovl0_D_800fdcd8;

extern s32 sound_get_song_data(u16);
extern void sndSeqContinue(s32);
extern void sndSeqMute(s32, s32, s32);
extern void sndSeqCrossFade(XFadeParams *, s32 *);
extern s32 sndSeqPlay(u16, u16, s32, s32);
extern void sndVolume(u8, s32, s32);
extern u8 sndSeqGetValid(s32);
extern s16 func_80003b60(void);
extern u16 sndSeqGetLoopCount(s32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern s32 mem_fill_byte_fast(void *, s32, s32);
extern u8 Audio_PushGroup(s16);
extern void sndPushGroup(s32, s32, s32, s32, s32);
extern u8 sndSeqCrossFadeDone(void *);
extern void sndSeqLoop(s32, s32);
extern TriggerBox *Actor_Find(const char *);
extern s32 Audio_FreeSong();

void SongMgr_CacheCurrent(s32 arg0) {
    extern Info_800fdcd0 ovl0_D_800fdcd0;
    extern Entry_800fde60 ovl0_D_800fde60[8];

    s32 i;

    for (i = 0; i < 8; i++) {
        s32 cur = ovl0_D_800fde60[i].unk0;
        if (cur == ((ovl0_D_800fdcd0.unk4 << 16) | ovl0_D_800fdcd0.unk6)) {
            if (((u32)&ovl0_D_800fde60[i] << 1) & 1U) {
                do { arg0 = cur; } while (0);
            }
            ovl0_D_800fde60[i].unk4 = ovl0_D_800fdcd0.unk0;
            ovl0_D_800fde60[i].unkC = arg0;
            ovl0_D_800fde60[i].unk8 = 0;
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        if (ovl0_D_800fde60[i].unk0 == -1) {
            ovl0_D_800fde60[i].unk0 = (ovl0_D_800fdcd0.unk4 << 16) | ovl0_D_800fdcd0.unk6;
            ovl0_D_800fde60[i].unk4 = ovl0_D_800fdcd0.unk0;
            ovl0_D_800fde60[i].unkC = arg0;
            ovl0_D_800fde60[i].unk8 = 0;
            return;
        }
    }
}

#define NULL ((void *)0)
#define FIND_CACHE(out, g, s, lbl) \
    { \
        s32 _i; \
        s32 _key = ((g) << 16) | (s); \
        for (_i = 0; _i < 8; _i++) { \
            if (ovl0_D_800fde60[_i].key == _key) { \
                (out) = &ovl0_D_800fde60[_i]; \
                goto lbl; \
            } \
        } \
        (out) = NULL; \
    lbl: ; \
    }
#define CLEAR_CACHE(e) \
    { \
        (e)->key = -1; \
        (e)->handle = 0; \
        (e)->age = 0; \
        ovl0_D_800fdee0--; \
    }
#define EVICT_OLDEST() \
    { \
        if (ovl0_D_800fdee0 == 8) { \
            s32 _oldest = 0; \
            s32 _i = 0; \
            u32 _maxAge = 0; \
            for (; _i < 8; _i++) { \
                if (ovl0_D_800fde60[_i].age > _maxAge) { \
                    _maxAge = ovl0_D_800fde60[_i].age; \
                    _oldest = _i; \
                } \
            } \
            sndSeqStop(ovl0_D_800fde60[_oldest].handle); \
            ovl0_D_800fde60[_oldest].key = -1; \
        } \
    }
static __inline__ void clear_if_present(SongCache *e, s32 f) {
    if (f) {
        e = NULL;
    }
    if (e != NULL) {
        CLEAR_CACHE(e);
    }
}

void SongMgr_StartNext(void) {
    extern SongInfo ovl0_D_800fdcd0;
    extern SongInfo ovl0_D_800fdd30;
    extern SongCache ovl0_D_800fde60[8];
    extern void sndSeqStop(s32);
    extern void sndSeqVolume(u8, u16, s32, s32);

    s32 i;
    SongCache *e;

    for (i = 0; i < 8; i++) {
        if (ovl0_D_800fde60[i].key != -1) {
            ovl0_D_800fde60[i].age++;
        }
    }

    if (ovl0_D_800fde53 == 0) {
        if (ovl0_D_800fdd30.active == 0) {
            ovl0_D_800fdcd0 = ovl0_D_800fdd30;
            ovl0_D_800fdcd0.handle = -1;
            return;
        }
        FIND_CACHE(e, ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, found1);
        {
            if (e != NULL && sndSeqGetValid(e->handle)) {
                sndSeqContinue(e->handle);
                sndSeqVolume(ovl0_D_800fdd30.vol, ovl0_D_800fdd30.fadeIn, e->handle, 0);
                CLEAR_CACHE(e);
            } else {
                clear_if_present(e, 0);
            EVICT_OLDEST();
            ovl0_D_800fdd30.handle = sndSeqPlay(ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, sound_get_song_data(ovl0_D_800fdd30.songId), 0);
            sndVolume(ovl0_D_800fdd30.vol, 0, 0xFD);
            }
        }
        ovl0_D_800fdcd0 = ovl0_D_800fdd30;
        ovl0_D_800fde53 = 1;
        return;
    }

    if (ovl0_D_800fdd30.active == 0) {
        ovl0_D_800fde50 = 1;
        ovl0_D_800fde51 = 1;
        ovl0_D_800fdd30.handle = -1;
        sndSeqVolume(0, ovl0_D_800fdd30.fadeOut, ovl0_D_800fdcd0.handle, 1);
        return;
    }

    if (sndSeqGetValid(ovl0_D_800fdcd0.handle)) {
        XFadeParams xf;
        s8 flags;

        if (ovl0_D_800fdd30.flagC == 0) {
            if (ovl0_D_800fdd30.flagD != 0) {
                flags = 0x40;
            } else {
                flags = 1;
            }
        } else {
            flags = 0;
        }
        if (ovl0_D_800fdd30.flagF == 1) {
            flags |= 4;
        }

        FIND_CACHE(e, ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, found2);
        if (ovl0_D_800fdd30.resume == 1) {
            if (e == NULL) {
                xf.data = sound_get_song_data(ovl0_D_800fdd30.songId);
                xf.groupId = ovl0_D_800fdd30.groupId;
                xf.songId = ovl0_D_800fdd30.songId;
                EVICT_OLDEST();
            } else if (sndSeqGetValid(e->handle)) {
                xf.newHandle = e->handle;
                flags |= 2;
                if (e->paused == 1) {
                    sndSeqMute(e->handle, -1, -1);
                }
                ovl0_D_800fdd30.handle = e->handle;
                CLEAR_CACHE(e);
            } else {
                CLEAR_CACHE(e);
                xf.data = sound_get_song_data(ovl0_D_800fdd30.songId);
                xf.groupId = ovl0_D_800fdd30.groupId;
                xf.songId = ovl0_D_800fdd30.songId;
                EVICT_OLDEST();
            }
        } else {
            if (e != NULL) {
                sndSeqStop(e->handle);
                CLEAR_CACHE(e);
            }
            xf.data = sound_get_song_data(ovl0_D_800fdd30.songId);
            xf.groupId = ovl0_D_800fdd30.groupId;
            xf.songId = ovl0_D_800fdd30.songId;
            EVICT_OLDEST();
        }

        if (ovl0_D_800fdd30.flagC == 0) {
            EVICT_OLDEST();
            SongMgr_CacheCurrent(ovl0_D_800fdd30.flagD);
        }

        ovl0_D_800fde50 = 1;
        xf.flags = flags;
        xf.oldHandle = ovl0_D_800fdcd0.handle;
        xf.fadeOut = ovl0_D_800fdd30.fadeOut;
        xf.fadeIn = ovl0_D_800fdd30.fadeIn;
        xf.vol = ovl0_D_800fdd30.vol;
        ovl0_D_800fde51 = 0;
        sndSeqCrossFade(&xf, &ovl0_D_800fdd30.handle);
        return;
    }

    FIND_CACHE(e, ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, found3);
    if (ovl0_D_800fdd30.resume == 1) {
        if (e == NULL) {
            EVICT_OLDEST();
            ovl0_D_800fdd30.handle = sndSeqPlay(ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, sound_get_song_data(ovl0_D_800fdd30.songId), 0);
            sndVolume(ovl0_D_800fdd30.vol, 0, 0xFD);
        } else if (sndSeqGetValid(e->handle)) {
            if (e->paused == 1) {
                sndSeqMute(e->handle, -1, -1);
            }
            sndSeqContinue(e->handle);
            sndSeqVolume(ovl0_D_800fdd30.vol, ovl0_D_800fdd30.fadeIn, e->handle, 0);
            ovl0_D_800fdd30.handle = e->handle;
            CLEAR_CACHE(e);
        } else {
            CLEAR_CACHE(e);
            EVICT_OLDEST();
            ovl0_D_800fdd30.handle = sndSeqPlay(ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, sound_get_song_data(ovl0_D_800fdd30.songId), 0);
            sndVolume(ovl0_D_800fdd30.vol, 0, 0xFD);
        }
    } else {
        if (e != NULL) {
            if (sndSeqGetValid(e->handle)) {
                sndSeqStop(e->handle);
            }
            CLEAR_CACHE(e);
        }
        EVICT_OLDEST();
        ovl0_D_800fdd30.handle = sndSeqPlay(ovl0_D_800fdd30.groupId, ovl0_D_800fdd30.songId, sound_get_song_data(ovl0_D_800fdd30.songId), 0);
        sndVolume(ovl0_D_800fdd30.vol, 0, 0xFD);
    }

    ovl0_D_800fdcd0 = ovl0_D_800fdd30;
    ovl0_D_800fde50 = 0;
    ovl0_D_800fde51 = 0;
}

s32 SongMgr_CheckChoice(void) {
    if (ovl0_D_800fdee1 == 1) {
        if (ovl0_D_800fdee5 != 0) {
            if (D_80129470[ovl0_D_800fdee5 - 1] != ovl0_D_800fdee6) {
                return 0;
            }
            goto check7;
        }
        if (ovl0_D_800fdee7 != 0) {
check7:
            if (ovl0_D_800fdee7 != 0) {
                if (ovl0_D_800fdee8 < 0) {
                    if (D_80128c30[ovl0_D_800fdee7 - 1] >= -ovl0_D_800fdee8) {
                        return 0;
                    }
                } else {
                    if (D_80128c30[ovl0_D_800fdee7 - 1] < ovl0_D_800fdee8) {
                        return 0;
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}

u8 SongMgr_TryChoice(void) {
    extern SongTableEntry_800df750 ovl0_D_800fcdb0[];
    extern SongReq_800df750 ovl0_D_800fdcd0;
    extern SongReq_800df750 ovl0_D_800fdd60;

    u8 cond = SongMgr_CheckChoice();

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

void SongMgr_ApplyOverride(u8 arg0) {
    extern void sndSeqStop(s32);
    extern SongEntry ovl0_D_800fdd00;
    extern SongEntry ovl0_D_800fdd90;
    extern SongEntry ovl0_D_800fddc0;
    extern CacheEntry ovl0_D_800fde60[8];
    extern StackEntry ovl0_D_800fdf10[8];
    extern SongEntry ovl0_D_800fdff0;

    s32 i, j;
    CacheEntry *found;
    CacheEntry *p;
    i = 0;
    p = ovl0_D_800fde60;
    for (; i < 8; i++, p++) {
        if (p->key == ((ovl0_D_800fdd90.groupId << 16) | ovl0_D_800fdd90.songId)) {
            found = p;
            goto got_it;
        }
    }
    found = NULL;
got_it:
    if (found != NULL) {
        sndSeqStop(found->sid);
        found->key = -1;
    }
    for (j = 0; j < 8; j++) {
        if ((ovl0_D_800fdf10[j].groupId = ovl0_D_800fdd90.groupId) && (ovl0_D_800fdf10[j].songId = ovl0_D_800fdd90.songId)) {
            ovl0_D_800fdf10[j].groupId = ovl0_D_800fddc0.groupId;
            ovl0_D_800fdf10[j].songId = ovl0_D_800fddc0.songId;
            ovl0_D_800fdf10[j].sid = -1;
        }
    }
    ovl0_D_800fde59 = 0;
    ovl0_D_800fdd00 = ovl0_D_800fddc0;
    ovl0_D_800fdff0 = ovl0_D_800fddc0;
    ovl0_D_800fdd90 = ovl0_D_800fddc0;
    ovl0_D_800fde52 = arg0;
}

void SongMgr_SelectNext(void) {
    extern SongTableEntry ovl0_D_800fcdb0[];
    extern SongEntry_u5 ovl0_D_800fdcd0;
    extern SongEntry_u5 ovl0_D_800fdd00;
    extern SongEntry_u5 ovl0_D_800fdd60;
    extern SongEntry_u5 ovl0_D_800fdd90;
    extern SongEntry_u5 ovl0_D_800fddf0;
    extern BoxState ovl0_D_800fde20;
    extern SongEntry_u5 ovl0_D_800fdff0;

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
                if (!SongMgr_TryChoice()) {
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
                    SongMgr_TryChoice();
                    ovl0_D_800fdd00 = ovl0_D_800fdd60;
                }
            } else if (ovl0_D_800fdefc != -1) {
                s32 song = ovl0_D_800fde40;
                ovl0_D_800fdefc = -1;
                if (song >= 2) {
                    SongEntry_u5 tmp = ovl0_D_800fdcd0;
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
        SongMgr_ApplyOverride(0);
    }
}

void SongMgr_UpdateLogic(f32 arg0) {
    extern s32 ovl0_D_800fdcd0;
    extern SongEntry_u6 ovl0_D_800fdd00;
    extern SongEntry_u6 ovl0_D_800fdd30;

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
        ovl0_D_800fdee2 = SongMgr_CheckChoice();
        if (ovl0_D_800fdee2 != ovl0_D_800fdee3) {
            ovl0_D_800fdee4 = 1;
            ovl0_D_800fdee3 = ovl0_D_800fdee2;
            ovl0_D_800fde52 = 1;
        }
    }
    if (ovl0_D_800fde52 == 1) {
        SongMgr_SelectNext();
        if (ovl0_D_800fde50 == 0) {
            ovl0_D_800fde52 = 0;
            if (ovl0_D_800fdcd4 != ovl0_D_800fdd00.w[1]) {
                ovl0_D_800fdd30 = ovl0_D_800fdd00;
                SongMgr_StartNext();
            }
        }
    } else if (ovl0_D_800fde59 == 1 && ovl0_D_800fdcd4 == ovl0_D_800fdd94) {
        SongMgr_ApplyOverride(1);
    }
}

void SongMgr_PushSong(void) {
    extern S_fdf10 ovl0_D_800fdf10[];
    extern S_fdff0 ovl0_D_800fdff0;

    ovl0_D_800fdf10[ovl0_D_800fdf00].f0 = ovl0_D_800fdff0.f0;
    ovl0_D_800fdf10[ovl0_D_800fdf00].f4 = ovl0_D_800fdff0.f4;
    ovl0_D_800fdf10[ovl0_D_800fdf00].f6 = ovl0_D_800fdff0.f6;
    ovl0_D_800fdf10[ovl0_D_800fdf00].fA = ovl0_D_800fdff0.f8;
    ovl0_D_800fdf10[ovl0_D_800fdf00].f8 = ovl0_D_800fdff0.fA;
    ovl0_D_800fdf00++;
}

void SongMgr_PopSong(void) {
    extern S_fdd60 ovl0_D_800fdd60;
    extern S_fdf10 ovl0_D_800fdf10[];

    ovl0_D_800fdf00--;
    ovl0_D_800fdd60.f0 = ovl0_D_800fdf10[ovl0_D_800fdf00].f0;
    ovl0_D_800fdd60.f4 = ovl0_D_800fdf10[ovl0_D_800fdf00].f4;
    ovl0_D_800fdd60.f6 = ovl0_D_800fdf10[ovl0_D_800fdf00].f6;
    ovl0_D_800fdd60.f8 = ovl0_D_800fdf10[ovl0_D_800fdf00].fA;
    ovl0_D_800fdd60.fA = ovl0_D_800fdf10[ovl0_D_800fdf00].f8;
}

void SongMgr_LoadLevelSongs(void) {
    extern s32 sound_load_song_data(s32, u16);
    extern ResEntry_800e0514 ovl0_D_800fcdb0[];

    s32 total;
    u8 *used;
    s32 i;
    u8 craftType;
    s32 usedCount;

    total = 0;
    while (ovl0_D_800fcdb0[total].resId != 0xFFFF) {
        total++;
    }
    used = heap_alloc(total, 0);
    mem_fill_byte_fast(used, 0, total);
    for (i = 0; (u32)i < D_801281a8->count; i++) {
        LevelObj_800e0514 *obj = D_801281a8->objs[i];
        if ((obj->flags & 0x80) != 0) {
            if (obj->deps[0] >= 2) {
                used[obj->deps[0] - 2] = 1;
            }
            if (obj->deps[1] >= 2) {
                used[obj->deps[1] - 2] = 1;
            }
            if (obj->deps[2] >= 2) {
                used[obj->deps[2] - 2] = 1;
            }
            if (obj->deps[3] >= 2) {
                used[obj->deps[3] - 2] = 1;
            }
        }
    }
    {
        s32 craftIdx = D_80121740;
        s32 idx = 0;
        while (ovl0_D_800fcdb0[idx].unk2 != ovl0_D_800fcedc[craftIdx]) {
            idx++;
        }
        used[idx] = 1;
    }
    usedCount = 0;
    for (i = 0; i < total; i++) {
        if (used[i] != 0) {
            usedCount++;
        }
    }
    if (usedCount > 0) {
        SortNode_800e0514 *nodes = heap_alloc((usedCount + 1) * sizeof(SortNode_800e0514), 0);
        s32 nextFree = 1;
        SortNode_800e0514 *cur;

        nodes[0].prio = -1;
        nodes[0].next = -1;
        for (i = 0; i < usedCount + 1; i++) {
            nodes[i].idx = i;
        }
        for (i = 0; i < total; i++) {
            if (used[i] != 0) {
                SortNode_800e0514 *n = &nodes[nextFree++];
                cur = &nodes[0];

                n->prio = ovl0_D_800fcdb0[i].prio;
                n->resId = ovl0_D_800fcdb0[i].resId;
                while (cur->next != -1) {
                    SortNode_800e0514 *nxt = (SortNode_800e0514 *)((u32)(cur->next * 8) + (u32)nodes);
                    if (n->prio < nxt->prio) {
                        break;
                    }
                    cur = nxt;
                }
                n->next = cur->next;
                cur->next = n->idx;
            }
        }
        cur = &nodes[0];
        while (cur->next != -1) {
            cur = &nodes[cur->next];
            Audio_PushGroup(cur->resId);
        }
        for (i = 0; i < total; i++) {
            if (used[i] != 0) {
                sound_load_song_data(D_801294f0, ovl0_D_800fcdb0[i].unk2);
            }
        }
        heap_free(nodes);
    }
    heap_free(used);
}

void SongMgr_PlayInitial(MusicBoxParams *arg0) {
    extern SongTableEntry ovl0_D_800fcdb0[];
    extern s32 ovl0_D_800fdcd0;
    extern SongEntry_u10 ovl0_D_800fdd30;
    extern SongEntry_u10 ovl0_D_800fdd90;
    extern SongEntry_u10 ovl0_D_800fdff0;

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
    SongMgr_StartNext();
    ovl0_D_800fdd90.sid = ovl0_D_800fdcd0;
    ovl0_D_800fdff0 = ovl0_D_800fdd90;
}

void SongMgr_Reset(u8 arg0) {
    extern s32 ovl0_D_800fdcd0;
    extern s32 ovl0_D_800fdd00;
    extern SongSlot ovl0_D_800fde60[8];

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

s32 SongMgr_LoadJingles(void) {
    extern s32 sound_load_song_data(s32, s32);
    extern f32 ovl0_D_800fde20;

    SongMgr_Reset(1);
    ovl0_D_800fe014 = 0;
    (*(f32 *)(&ovl0_D_800fde20)) = 0.0f;
    (*(s32 *)((s8 *)(&ovl0_D_800fde20) + (0x1C))) = 0;
    (*(s32 *)((s8 *)(&ovl0_D_800fde20) + (0x18))) = 0;
    (*(s8 *)((s8 *)(&ovl0_D_800fde20) + (0x27))) = 0;
    (*(s8 *)((s8 *)(&ovl0_D_800fde20) + (0x26))) = 0;
    (*(s32 *)((s8 *)(&ovl0_D_800fde20) + (4))) = 0;
    sndPushGroup(D_8012a6f4, 0x1D, D_80092ed0, D_8012a6ec, D_8012a6f0);
    sound_load_song_data(D_801294f0, 0x35);
    sound_load_song_data(D_801294f0, 0x36);
    sound_load_song_data(D_801294f0, 0x37);
    sound_load_song_data(D_801294f0, 0x3C);
    switch (D_80121740) {
    case 3:
        sound_load_song_data(D_801294f0, 0x3A);
        break;
    case 8:
        sound_load_song_data(D_801294f0, 0x39);
        break;
    case 9:
        sound_load_song_data(D_801294f0, 0x3A);
        sound_load_song_data(D_801294f0, 0x3B);
        break;
    case 18:
        sound_load_song_data(D_801294f0, 0x3B);
        break;
    }
    sndPushGroup(D_8012a6f4, 0x1E, D_80092ed0, D_8012a6ec, D_8012a6f0);
    sound_load_song_data(D_801294f0, 0x59);
    return 1;
}

void SongMgr_FadeOutAll(f32 arg0) {
    extern void sndSeqStop(s32);
    extern void sndSeqVolume(s32, u16, s32, s32);
    extern s32 ovl0_D_800fdcd0;
    extern s32 ovl0_D_800fdd30;
    extern SongSlot ovl0_D_800fde60[8];

    s32 i;
    for (i = 0; i < 8; i++) {
        if (ovl0_D_800fde60[i].f0 != -1) {
            ovl0_D_800fde60[i].f0 = -1;
            sndSeqStop(ovl0_D_800fde60[i].f4);
        }
    }
    if (ovl0_D_800fde50 != 0) {
        sndSeqStop(ovl0_D_800fdcd0);
        sndSeqVolume(0, (u16)(arg0 * 1000.0f), ovl0_D_800fdd30, 1);
    } else {
        sndSeqVolume(0, (u16)(arg0 * 1000.0f), ovl0_D_800fdcd0, 1);
    }
    SongMgr_Reset(1);
}

void SongMgr_Update(f32 arg0) {
    extern SongTableEntry ovl0_D_800fcdb0[];
    extern SongEntry_u14 ovl0_D_800fdcd0;
    extern SongEntry_u14 ovl0_D_800fdd30;

    if (ovl0_D_800fe014 == 0) {
        MusicBoxParams_u14 p;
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
        SongMgr_PlayInitial(&p);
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
        SongMgr_UpdateLogic(arg0);
    }
}

s32 SongMgr_EnterBox(MusicBox_800e0fd0 *arg0) {
    extern SongTableEntry_800e0fd0 ovl0_D_800fcdb0[];
    extern SongReq_800e0fd0 ovl0_D_800fdd60;
    extern BoxState_800e0fd0 ovl0_D_800fde20;
    extern SongReq_800e0fd0 ovl0_D_800fdff0;

    if (ovl0_D_800fe610 != 0) {
        return 0;
    }
    if (arg0->pushCurrent == 1) {
        SongMgr_PushSong();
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
        SongMgr_PopSong();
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

void SongMgr_QueueBoxSong(const char *arg0, s32 arg1) {
    extern SongTableEntry ovl0_D_800fcdb0[];
    extern SongEntry_u16 ovl0_D_800fddc0;

    TriggerBox *box;
    s32 idx;
    if (ovl0_D_800fe610 != 0) {
        return;
    }
    box = Actor_Find(arg0);
    if (box == NULL) {
        return;
    }
    switch (arg1) {
    case 0:
        idx = box->songs[0];
        idx -= 2;
        break;
    case 1:
        idx = box->songs[1];
        idx -= 2;
        break;
    case 2:
        idx = box->songs[2];
        idx -= 2;
        break;
    case 3:
        idx = box->songs[3];
        idx -= 2;
        break;
    default:
        return;
    }
    if (idx >= 0) {
        u16 g, s;
        s32 i = 0;
        ovl0_D_800fddc0.sid = -1;
        g = ovl0_D_800fcdb0[idx].groupId;
        ovl0_D_800fddc0.groupId = g;
        s = ovl0_D_800fcdb0[idx].songId;
        ovl0_D_800fde59 = 1;
        ovl0_D_800fddc0.songId = s;
        ovl0_D_800fddc0.volume = ovl0_D_800fcdb0[idx].volume;
        while (ovl0_D_800fcdb0[i].songId != s && ovl0_D_800fcdb0[i].groupId != g) {
            i++;
        }
        ovl0_D_800fddc0.songIndex = i + 2;
        ovl0_D_800fddc0.stopOld = 0;
        ovl0_D_800fddc0.muteOld = 0;
        ovl0_D_800fddc0.resumeCached = 0;
        ovl0_D_800fddc0.startMuted = 0;
        ovl0_D_800fddc0.fadeOut = (u32)(box->fadeOut * 1000.0f);
        ovl0_D_800fddc0.fadeIn = (u32)(box->fadeIn * 1000.0f);
    }
}

void SongMgr_ForceBoxSong(const char *arg0, s32 arg1) {
    extern SongTableEntry ovl0_D_800fcdb0[];
    extern SongEntry_u17 ovl0_D_800fddc0;

    TriggerBox *box = Actor_Find(arg0);
    s32 idx;
    if (box == NULL) {
        return;
    }
    switch (arg1) {
    case 0:
        idx = box->songs[0];
        idx -= 2;
        break;
    case 1:
        idx = box->songs[1];
        idx -= 2;
        break;
    case 2:
        idx = box->songs[2];
        idx -= 2;
        break;
    case 3:
        idx = box->songs[3];
        idx -= 2;
        break;
    default:
        return;
    }
    if (idx >= 0) {
        u16 g, s;
        s32 i = 0;
        ovl0_D_800fddc0.sid = -1;
        g = ovl0_D_800fcdb0[idx].groupId;
        ovl0_D_800fddc0.groupId = g;
        s = ovl0_D_800fcdb0[idx].songId;
        ovl0_D_800fde59 = 1;
        ovl0_D_800fddc0.songId = s;
        ovl0_D_800fddc0.volume = ovl0_D_800fcdb0[idx].volume;
        while (ovl0_D_800fcdb0[i].songId != s && ovl0_D_800fcdb0[i].groupId != g) {
            i++;
        }
        ovl0_D_800fddc0.songIndex = i + 2;
        ovl0_D_800fddc0.stopOld = 0;
        ovl0_D_800fddc0.muteOld = 0;
        ovl0_D_800fddc0.resumeCached = 0;
        ovl0_D_800fddc0.startMuted = 0;
        ovl0_D_800fddc0.fadeOut = (u32)(box->fadeOut * 1000.0f);
        ovl0_D_800fddc0.fadeIn = (u32)(box->fadeIn * 1000.0f);
        SongMgr_ApplyOverride(1);
    }
}

s32 SongMgr_Shutdown(void) {
    extern s32 sndSeqStop();
    extern s32 ovl0_D_800fdcd0;
    extern s32 ovl0_D_800fdd30;

    if (ovl0_D_800fde50 != 0) {
        sndSeqStop(ovl0_D_800fdd30);
    }
    sndSeqStop(ovl0_D_800fdcd0);
    Audio_FreeSong(-1);
    SongMgr_Reset(1);
    return 1;
}

s32 SongMgr_LoadLevel(void) {
    SongMgr_LoadLevelSongs();
    return 1;
}

s32 SongMgr_Restart(void) {
    extern s32 ovl0_D_800fdcd0;
    extern SongEntry_u20 ovl0_D_800fdd30;
    extern SongEntry_u20 ovl0_D_800fdd90;
    extern SongEntry_u20 ovl0_D_800fdff0;

    if (ovl0_D_800fe014 == 0) {
        return 0;
    }
    ovl0_D_800fdd30 = ovl0_D_800fdd90;
    ovl0_D_800fdff0 = ovl0_D_800fdd90;
    SongMgr_StartNext();
    ovl0_D_800fdd90.w[0] = ovl0_D_800fdcd0;
    return 1;
}

void SongMgr_PlayJingleSong(s16 arg0, s16 arg1) {
    extern S_fddf0 ovl0_D_800fddf0;

    ovl0_D_800fddf0.fA = 1;
    ovl0_D_800fddf0.f8 = 0x7F;
    ovl0_D_800fddf0.f4 = arg0;
    ovl0_D_800fddf0.f6 = arg1;
    ovl0_D_800fddf0.fF = 0;
    ovl0_D_800fddf0.f10 = 0x64;
    ovl0_D_800fddf0.f12 = 0x64;
    ovl0_D_800fddf0.fC = 0;
    ovl0_D_800fddf0.fD = 0;
    ovl0_D_800fddf0.fE = 0;
    ovl0_D_800fde58 = 1;
    ovl0_D_800fde52 = 1;
}

void SongMgr_PlayJingle(u32 arg0) {
    extern SongReq ovl0_D_800fddf0;

    if (arg0 < 8U) {
        s16 g = (arg0 == 3) ? 0x1E : 0x1D;
        u16 s = ovl0_D_800fcef4[arg0];
        ovl0_D_800fddf0.fA = 1;
        ovl0_D_800fddf0.f4 = g;
        ovl0_D_800fddf0.f6 = s;
        ovl0_D_800fddf0.f8 = 0x7F;
        ovl0_D_800fddf0.fF = 0;
        ovl0_D_800fddf0.f10 = 0x64;
        ovl0_D_800fddf0.f12 = 0x64;
        ovl0_D_800fddf0.fC = 0;
        ovl0_D_800fddf0.fD = 0;
        ovl0_D_800fddf0.fE = 0;
        ovl0_D_800fde58 = 1;
        ovl0_D_800fde52 = 1;
    }
}

u8 SongMgr_GetCurrentVolume(void) {
    return ovl0_D_800fdcd8;
}

void SongMgr_Stub2(void) {

}

void Speech_Stub(void) {

}
