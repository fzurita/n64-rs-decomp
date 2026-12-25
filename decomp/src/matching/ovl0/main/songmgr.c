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

extern u8 g_smCrossfading;
extern u8 g_smStopping;
extern u8 g_smPlaying;
extern s8 g_smCacheCount;
extern u8 g_smChoiceEnabled;
extern u8 g_smCondFlagIdx;
extern u8 g_smCondFlagVal;
extern u8 g_smCondCounterIdx;
extern s32 g_smCondCounterVal;
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern u16 g_smBoxChoiceSong;
extern u8 g_smChoiceActive;
extern u8 g_smChoicePrev;
extern u16 g_smInitBoxChoice;
extern u8 g_smSelectRequest;
extern u8 g_smOverrideActive;
extern u16 g_smBoxFallbackSong;
extern u8 g_smJinglePlaying;
extern u8 g_smJingleStarting;
extern u8 g_smJingleEnded;
extern u8 g_smBoxEntering;
extern u8 g_smJinglePending;
extern u8 g_smChoiceChanged;
extern u8 g_smDelayActive;
extern u8 g_smLoopCounting;
extern f32 g_smDelayTimer;
extern f32 g_smDelayTarget;
extern s32 g_smLoopTarget;
extern s32 g_smLoopBase;
extern s32 g_smCurrentSongKey;
extern s32 g_smInitialSongKey;
extern s32 g_LoopEvents;
extern u8 g_smStackPtr;
extern u8 g_levelSongId[];
extern s32 g_CurrentLevelId;
extern LevelData_800e0514 *g_TrigGrid;
extern s32 g_GameThreadId;
extern InitBoxState g_smInitBoxInfo;
extern f32 g_RadarNearDist;
extern u8 g_smResetStateA;
extern u8 g_smResetStateB;
extern u8 g_smResetStateC;
extern s32 g_sound_samp_handle;
extern u8 g_smStarted;
extern s32 g_sound_sdir_data;
extern s32 g_sound_pool_data;
extern s32 g_sound_proj_data;
extern s32 g_LoopMode;
extern u16 g_jingleSongs[];
extern u8 g_smCurrentSongVolume;

extern s32 sound_get_song_data(u16);
extern void sndSeqContinue(s32);
extern void sndSeqMute(s32, s32, s32);
extern void sndSeqCrossFade(XFadeParams *, s32 *);
extern s32 sndSeqPlay(u16, u16, s32, s32);
extern void sndVolume(u8, s32, s32);
extern u8 sndSeqGetValid(s32);
extern s16 Rand_Next(void);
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
    extern Info_800fdcd0 g_smCurrentSong;
    extern Entry_800fde60 g_smCache[8];

    s32 i;

    for (i = 0; i < 8; i++) {
        s32 cur = g_smCache[i].unk0;
        if (cur == ((g_smCurrentSong.unk4 << 16) | g_smCurrentSong.unk6)) {
            if (((u32)&g_smCache[i] << 1) & 1U) {
                do { arg0 = cur; } while (0);
            }
            g_smCache[i].unk4 = g_smCurrentSong.unk0;
            g_smCache[i].unkC = arg0;
            g_smCache[i].unk8 = 0;
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        if (g_smCache[i].unk0 == -1) {
            g_smCache[i].unk0 = (g_smCurrentSong.unk4 << 16) | g_smCurrentSong.unk6;
            g_smCache[i].unk4 = g_smCurrentSong.unk0;
            g_smCache[i].unkC = arg0;
            g_smCache[i].unk8 = 0;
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
            if (g_smCache[_i].key == _key) { \
                (out) = &g_smCache[_i]; \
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
        g_smCacheCount--; \
    }
#define EVICT_OLDEST() \
    { \
        if (g_smCacheCount == 8) { \
            s32 _oldest = 0; \
            s32 _i = 0; \
            u32 _maxAge = 0; \
            for (; _i < 8; _i++) { \
                if (g_smCache[_i].age > _maxAge) { \
                    _maxAge = g_smCache[_i].age; \
                    _oldest = _i; \
                } \
            } \
            sndSeqStop(g_smCache[_oldest].handle); \
            g_smCache[_oldest].key = -1; \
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
    extern SongInfo g_smCurrentSong;
    extern SongInfo g_smNext;
    extern SongCache g_smCache[8];
    extern void sndSeqStop(s32);
    extern void sndSeqVolume(u8, u16, s32, s32);

    s32 i;
    SongCache *e;

    for (i = 0; i < 8; i++) {
        if (g_smCache[i].key != -1) {
            g_smCache[i].age++;
        }
    }

    if (g_smPlaying == 0) {
        if (g_smNext.active == 0) {
            g_smCurrentSong = g_smNext;
            g_smCurrentSong.handle = -1;
            return;
        }
        FIND_CACHE(e, g_smNext.groupId, g_smNext.songId, found1);
        {
            if (e != NULL && sndSeqGetValid(e->handle)) {
                sndSeqContinue(e->handle);
                sndSeqVolume(g_smNext.vol, g_smNext.fadeIn, e->handle, 0);
                CLEAR_CACHE(e);
            } else {
                clear_if_present(e, 0);
            EVICT_OLDEST();
            g_smNext.handle = sndSeqPlay(g_smNext.groupId, g_smNext.songId, sound_get_song_data(g_smNext.songId), 0);
            sndVolume(g_smNext.vol, 0, 0xFD);
            }
        }
        g_smCurrentSong = g_smNext;
        g_smPlaying = 1;
        return;
    }

    if (g_smNext.active == 0) {
        g_smCrossfading = 1;
        g_smStopping = 1;
        g_smNext.handle = -1;
        sndSeqVolume(0, g_smNext.fadeOut, g_smCurrentSong.handle, 1);
        return;
    }

    if (sndSeqGetValid(g_smCurrentSong.handle)) {
        XFadeParams xf;
        s8 flags;

        if (g_smNext.flagC == 0) {
            if (g_smNext.flagD != 0) {
                flags = 0x40;
            } else {
                flags = 1;
            }
        } else {
            flags = 0;
        }
        if (g_smNext.flagF == 1) {
            flags |= 4;
        }

        FIND_CACHE(e, g_smNext.groupId, g_smNext.songId, found2);
        if (g_smNext.resume == 1) {
            if (e == NULL) {
                xf.data = sound_get_song_data(g_smNext.songId);
                xf.groupId = g_smNext.groupId;
                xf.songId = g_smNext.songId;
                EVICT_OLDEST();
            } else if (sndSeqGetValid(e->handle)) {
                xf.newHandle = e->handle;
                flags |= 2;
                if (e->paused == 1) {
                    sndSeqMute(e->handle, -1, -1);
                }
                g_smNext.handle = e->handle;
                CLEAR_CACHE(e);
            } else {
                CLEAR_CACHE(e);
                xf.data = sound_get_song_data(g_smNext.songId);
                xf.groupId = g_smNext.groupId;
                xf.songId = g_smNext.songId;
                EVICT_OLDEST();
            }
        } else {
            if (e != NULL) {
                sndSeqStop(e->handle);
                CLEAR_CACHE(e);
            }
            xf.data = sound_get_song_data(g_smNext.songId);
            xf.groupId = g_smNext.groupId;
            xf.songId = g_smNext.songId;
            EVICT_OLDEST();
        }

        if (g_smNext.flagC == 0) {
            EVICT_OLDEST();
            SongMgr_CacheCurrent(g_smNext.flagD);
        }

        g_smCrossfading = 1;
        xf.flags = flags;
        xf.oldHandle = g_smCurrentSong.handle;
        xf.fadeOut = g_smNext.fadeOut;
        xf.fadeIn = g_smNext.fadeIn;
        xf.vol = g_smNext.vol;
        g_smStopping = 0;
        sndSeqCrossFade(&xf, &g_smNext.handle);
        return;
    }

    FIND_CACHE(e, g_smNext.groupId, g_smNext.songId, found3);
    if (g_smNext.resume == 1) {
        if (e == NULL) {
            EVICT_OLDEST();
            g_smNext.handle = sndSeqPlay(g_smNext.groupId, g_smNext.songId, sound_get_song_data(g_smNext.songId), 0);
            sndVolume(g_smNext.vol, 0, 0xFD);
        } else if (sndSeqGetValid(e->handle)) {
            if (e->paused == 1) {
                sndSeqMute(e->handle, -1, -1);
            }
            sndSeqContinue(e->handle);
            sndSeqVolume(g_smNext.vol, g_smNext.fadeIn, e->handle, 0);
            g_smNext.handle = e->handle;
            CLEAR_CACHE(e);
        } else {
            CLEAR_CACHE(e);
            EVICT_OLDEST();
            g_smNext.handle = sndSeqPlay(g_smNext.groupId, g_smNext.songId, sound_get_song_data(g_smNext.songId), 0);
            sndVolume(g_smNext.vol, 0, 0xFD);
        }
    } else {
        if (e != NULL) {
            if (sndSeqGetValid(e->handle)) {
                sndSeqStop(e->handle);
            }
            CLEAR_CACHE(e);
        }
        EVICT_OLDEST();
        g_smNext.handle = sndSeqPlay(g_smNext.groupId, g_smNext.songId, sound_get_song_data(g_smNext.songId), 0);
        sndVolume(g_smNext.vol, 0, 0xFD);
    }

    g_smCurrentSong = g_smNext;
    g_smCrossfading = 0;
    g_smStopping = 0;
}

s32 SongMgr_CheckChoice(void) {
    if (g_smChoiceEnabled == 1) {
        if (g_smCondFlagIdx != 0) {
            if (g_ScriptFlags[g_smCondFlagIdx - 1] != g_smCondFlagVal) {
                return 0;
            }
            goto check7;
        }
        if (g_smCondCounterIdx != 0) {
check7:
            if (g_smCondCounterIdx != 0) {
                if (g_smCondCounterVal < 0) {
                    if (g_GameCounters[g_smCondCounterIdx - 1] >= -g_smCondCounterVal) {
                        return 0;
                    }
                } else {
                    if (g_GameCounters[g_smCondCounterIdx - 1] < g_smCondCounterVal) {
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
    extern SongTableEntry_800df750 g_songTable[];
    extern SongReq_800df750 g_smCurrentSong;
    extern SongReq_800df750 g_smBoxSong;

    u8 cond = SongMgr_CheckChoice();

    if (cond == 1) {
        s32 song = g_smBoxChoiceSong;
        g_smChoiceActive = 1;
        g_smChoicePrev = 1;
        if (song < 2) {
            song = g_smInitBoxChoice;
        }
        if (song == 1) {
            g_smBoxSong = g_smCurrentSong;
            return 1;
        }
        g_smBoxSong.unkA = song;
        g_smBoxSong.unk4 = g_songTable[song - 2].unk0;
        g_smBoxSong.unk6 = g_songTable[song - 2].unk2;
        g_smBoxSong.unk8 = g_songTable[song - 2].unk4;
        g_smBoxSong.unkE = 0;
        g_smBoxSong.unkC = 0;
        g_smBoxSong.unkD = 0;
        g_smBoxSong.unkF = 0;
        return 1;
    }
    return 0;
}

void SongMgr_ApplyOverride(u8 arg0) {
    extern void sndSeqStop(s32);
    extern SongEntry g_smPending;
    extern SongEntry g_smInitial;
    extern SongEntry g_smOverride;
    extern CacheEntry g_smCache[8];
    extern StackEntry g_smStack[8];
    extern SongEntry g_smSaved;

    s32 i, j;
    CacheEntry *found;
    CacheEntry *p;
    i = 0;
    p = g_smCache;
    for (; i < 8; i++, p++) {
        if (p->key == ((g_smInitial.groupId << 16) | g_smInitial.songId)) {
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
        if ((g_smStack[j].groupId = g_smInitial.groupId) && (g_smStack[j].songId = g_smInitial.songId)) {
            g_smStack[j].groupId = g_smOverride.groupId;
            g_smStack[j].songId = g_smOverride.songId;
            g_smStack[j].sid = -1;
        }
    }
    g_smOverrideActive = 0;
    g_smPending = g_smOverride;
    g_smSaved = g_smOverride;
    g_smInitial = g_smOverride;
    g_smSelectRequest = arg0;
}

void SongMgr_SelectNext(void) {
    extern SongTableEntry g_songTable[];
    extern SongEntry_u5 g_smCurrentSong;
    extern SongEntry_u5 g_smPending;
    extern SongEntry_u5 g_smBoxSong;
    extern SongEntry_u5 g_smInitial;
    extern SongEntry_u5 g_smJingle;
    extern BoxState g_smBoxInfo;
    extern SongEntry_u5 g_smSaved;

    if (g_smJinglePending == 1) {
        if (g_smJinglePlaying == 0 && g_smJingleStarting == 0) {
            g_smPending = g_smJingle;
            g_smJingleStarting = 1;
            g_smJinglePlaying = 0;
            g_smJingleEnded = 0;
            g_smLoopCounting = 0;
            g_smDelayActive = 0;
        }
        g_smJinglePending = 0;
    } else if (g_smJinglePlaying == 0 && g_smJingleStarting == 0) {
        if (g_smBoxEntering == 1) {
            if (g_smBoxInfo.active == 0) {
                if (g_smChoiceActive == 1 && g_smBoxInfo.leaveDelay > 0.0f) {
                    g_smDelayActive = 1;
                    g_smLoopCounting = 0;
                    g_smDelayTarget = g_smBoxInfo.leaveDelay;
                    g_smDelayTimer = 0.0f;
                    g_smBoxInfo.leaveDelay = 0.0f;
                    g_smBoxEntering = 0;
                    g_smChoicePrev = 0;
                    g_smChoiceActive = 0;
                } else {
                    g_smChoicePrev = 0;
                    g_smChoiceActive = 0;
                    g_smBoxEntering = 0;
                    if (g_smDelayActive == 0 && g_smLoopCounting == 0) {
                        g_smPending = g_smBoxSong;
                    }
                }
                g_smChoiceEnabled = 0;
            } else {
                g_smChoicePrev = 0;
                g_smChoiceActive = 0;
                g_smChoiceEnabled = 1;
                g_smCondFlagIdx = g_smBoxInfo.condA;
                g_smCondFlagVal = g_smBoxInfo.condB;
                g_smCondCounterIdx = g_smBoxInfo.condC;
                g_smCondCounterVal = g_smBoxInfo.condD;
                if (g_smBoxInfo.unk27 == 1) {
                    g_smLoopCounting = 0;
                    g_smDelayActive = 0;
                }
                if (!SongMgr_TryChoice()) {
                    if (g_smDelayActive == 0 && g_smLoopCounting == 0) {
                        g_smBoxEntering = 0;
                        if (g_smBoxInfo.enterDelay != 0.0f) {
                            g_smDelayTarget = g_smBoxInfo.enterDelay;
                            g_smDelayActive = 1;
                        } else if (g_smBoxInfo.loops != 1) {
                            g_smLoopCounting = 1;
                            g_smLoopBase = -1;
                            g_smLoopTarget = g_smBoxInfo.loops;
                            if (g_smBoxInfo.loops == 0) {
                                g_smLoopTarget = (Rand_Next() % g_smBoxInfo.maxLoops) + 1;
                            }
                        }
                        g_smPending = g_smBoxSong;
                    } else {
                        g_smPending = g_smCurrentSong;
                    }
                } else {
                    g_smBoxEntering = 0;
                    g_smPending = g_smBoxSong;
                }
            }
        } else if (g_smJingleEnded != 0) {
            g_smJingleEnded = 0;
            if (g_smChoiceActive == 0) {
                g_smPending = g_smSaved;
            } else {
                g_smPending = g_smBoxSong;
            }
            g_smPending.songIndex = 1;
            g_smPending.startMuted = 0;
            g_smPending.fadeOut = 100;
            g_smPending.fadeIn = 100;
            g_smPending.stopOld = 1;
            g_smPending.muteOld = 0;
            g_smPending.resumeCached = 1;
        } else {
            if (g_smChoiceChanged == 1) {
                if (g_smChoiceActive == 0) {
                    g_smPending = g_smSaved;
                    if (g_smBoxInfo.enterDelay != 0.0f) {
                        g_smDelayTarget = g_smBoxInfo.enterDelay;
                        g_smDelayActive = 1;
                    } else if (g_smBoxInfo.loops != 1) {
                        g_smLoopCounting = 1;
                        g_smLoopBase = -1;
                        g_smLoopTarget = g_smBoxInfo.loops;
                        if (g_smBoxInfo.loops == 0) {
                            g_smLoopTarget = (Rand_Next() % g_smBoxInfo.maxLoops) + 1;
                        }
                    }
                } else {
                    SongMgr_TryChoice();
                    g_smPending = g_smBoxSong;
                }
            } else if (g_smLoopBase != -1) {
                s32 song = g_smBoxFallbackSong;
                g_smLoopBase = -1;
                if (song >= 2) {
                    SongEntry_u5 tmp = g_smCurrentSong;
                    tmp.songIndex = song;
                    tmp.groupId = g_songTable[song - 2].groupId;
                    tmp.songId = g_songTable[song - 2].songId;
                    tmp.volume = g_songTable[song - 2].volume;
                    tmp.stopOld = 1;
                    tmp.muteOld = 0;
                    tmp.resumeCached = 1;
                    tmp.startMuted = 0;
                    tmp.fadeOut = 0;
                    tmp.fadeIn = 0;
                    g_smPending = tmp;
                }
            } else {
                g_smPending = g_smSaved;
            }
            g_smChoiceChanged = 0;
        }
    }
    if (g_smOverrideActive == 1 && g_smPending.groupId == g_smInitial.groupId && g_smPending.songId == g_smInitial.songId) {
        SongMgr_ApplyOverride(0);
    }
}

void SongMgr_UpdateLogic(f32 arg0) {
    extern s32 g_smCurrentSong;
    extern SongEntry_u6 g_smPending;
    extern SongEntry_u6 g_smNext;

    if (g_smDelayActive == 1) {
        g_smDelayTimer += arg0;
        if (g_smDelayTimer >= g_smDelayTarget) {
            g_smSelectRequest = 1;
            g_smDelayActive = 0;
            g_smChoiceActive = 0;
        }
    } else if (g_smLoopCounting == 1) {
        if (g_smLoopBase == -1) {
            g_smLoopBase = sndSeqGetLoopCount(g_smCurrentSong);
            g_smLoopTarget += g_smLoopBase;
        }
        if (sndSeqGetLoopCount(g_smCurrentSong) >= g_smLoopTarget) {
            g_smSelectRequest = 1;
            g_smLoopCounting = 0;
            g_smChoiceActive = 0;
        }
    }
    if (g_smJinglePlaying != 0 && !sndSeqGetValid(g_smCurrentSong)) {
        g_smJinglePlaying = 0;
        g_smJingleEnded = 1;
        g_smSelectRequest = 1;
        g_LoopEvents |= 0x100;
    }
    if (g_smChoiceEnabled == 1) {
        g_smChoicePrev = g_smChoiceActive;
        g_smChoiceActive = SongMgr_CheckChoice();
        if (g_smChoiceActive != g_smChoicePrev) {
            g_smChoiceChanged = 1;
            g_smChoicePrev = g_smChoiceActive;
            g_smSelectRequest = 1;
        }
    }
    if (g_smSelectRequest == 1) {
        SongMgr_SelectNext();
        if (g_smCrossfading == 0) {
            g_smSelectRequest = 0;
            if (g_smCurrentSongKey != g_smPending.w[1]) {
                g_smNext = g_smPending;
                SongMgr_StartNext();
            }
        }
    } else if (g_smOverrideActive == 1 && g_smCurrentSongKey == g_smInitialSongKey) {
        SongMgr_ApplyOverride(1);
    }
}

void SongMgr_PushSong(void) {
    extern S_fdf10 g_smStack[];
    extern S_fdff0 g_smSaved;

    g_smStack[g_smStackPtr].f0 = g_smSaved.f0;
    g_smStack[g_smStackPtr].f4 = g_smSaved.f4;
    g_smStack[g_smStackPtr].f6 = g_smSaved.f6;
    g_smStack[g_smStackPtr].fA = g_smSaved.f8;
    g_smStack[g_smStackPtr].f8 = g_smSaved.fA;
    g_smStackPtr++;
}

void SongMgr_PopSong(void) {
    extern S_fdd60 g_smBoxSong;
    extern S_fdf10 g_smStack[];

    g_smStackPtr--;
    g_smBoxSong.f0 = g_smStack[g_smStackPtr].f0;
    g_smBoxSong.f4 = g_smStack[g_smStackPtr].f4;
    g_smBoxSong.f6 = g_smStack[g_smStackPtr].f6;
    g_smBoxSong.f8 = g_smStack[g_smStackPtr].fA;
    g_smBoxSong.fA = g_smStack[g_smStackPtr].f8;
}

void SongMgr_LoadLevelSongs(void) {
    extern s32 sound_load_song_data(s32, u16);
    extern ResEntry_800e0514 g_songTable[];

    s32 total;
    u8 *used;
    s32 i;
    u8 craftType;
    s32 usedCount;

    total = 0;
    while (g_songTable[total].resId != 0xFFFF) {
        total++;
    }
    used = heap_alloc(total, 0);
    mem_fill_byte_fast(used, 0, total);
    for (i = 0; (u32)i < g_TrigGrid->count; i++) {
        LevelObj_800e0514 *obj = g_TrigGrid->objs[i];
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
        s32 craftIdx = g_CurrentLevelId;
        s32 idx = 0;
        while (g_songTable[idx].unk2 != g_levelSongId[craftIdx]) {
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

                n->prio = g_songTable[i].prio;
                n->resId = g_songTable[i].resId;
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
                sound_load_song_data(g_GameThreadId, g_songTable[i].unk2);
            }
        }
        heap_free(nodes);
    }
    heap_free(used);
}

void SongMgr_PlayInitial(MusicBoxParams *arg0) {
    extern SongTableEntry g_songTable[];
    extern s32 g_smCurrentSong;
    extern SongEntry_u10 g_smNext;
    extern SongEntry_u10 g_smInitial;
    extern SongEntry_u10 g_smSaved;

    g_smInitial.sid = -1;
    g_smInitial.songIndex = arg0->enterSong;
    if (arg0->enterSong >= 2U) {
        g_smInitial.groupId = g_songTable[arg0->enterSong - 2].groupId;
        g_smInitial.songId = g_songTable[arg0->enterSong - 2].songId;
        g_smInitial.volume = g_songTable[arg0->enterSong - 2].volume;
    } else {
        g_smInitial.groupId = 0xFFFF;
        g_smInitial.songId = 0xFFFF;
        g_smInitial.volume = 0;
    }
    g_smInitial.stopOld = 0;
    g_smInitial.muteOld = 0;
    g_smInitial.resumeCached = 0;
    g_smInitial.startMuted = 0;
    g_smInitial.fadeOut = 0;
    g_smInitial.fadeIn = 0;
    g_smInitBoxInfo.enterDelay = arg0->enterDelay;
    g_smInitBoxInfo.loops = arg0->loops;
    g_smInitBoxInfo.maxLoops = arg0->maxLoops;
    g_smInitBoxInfo.fallbackSong = arg0->fallbackSong;
    g_smInitBoxInfo.choiceSong = arg0->choiceSong;
    g_smInitBoxInfo.unk26 = arg0->unk26;
    g_smInitBoxInfo.unk30 = arg0->unk30;
    g_smInitBoxInfo.interruptLoops = arg0->interruptLoops;
    g_smNext = g_smInitial;
    SongMgr_StartNext();
    g_smInitial.sid = g_smCurrentSong;
    g_smSaved = g_smInitial;
}

void SongMgr_Reset(u8 arg0) {
    extern s32 g_smCurrentSong;
    extern s32 g_smPending;
    extern SongSlot g_smCache[8];

    s32 i;

    g_smResetStateB = 0;
    g_smResetStateA = 0;
    g_smResetStateC = 0;
    g_RadarNearDist = 0.7225f;
    if (arg0) {
        g_smPending = -1;
        g_smCurrentSong = -1;
        g_smCrossfading = 0;
    }
    g_smJinglePlaying = 0;
    g_smPlaying = 0;
    g_smSelectRequest = 0;
    g_smJingleEnded = 0;
    g_smJingleStarting = 0;
    g_smJinglePending = 0;
    g_smBoxEntering = 0;
    g_smOverrideActive = 0;
    g_smCacheCount = 0;
    g_smLoopCounting = 0;
    g_smDelayActive = 0;
    g_smDelayTimer = 0.0f;
    g_smLoopTarget = 0;
    g_smChoiceEnabled = 0;
    g_smChoiceChanged = 0;
    g_smChoicePrev = 0;
    g_smChoiceActive = 0;
    for (i = 0; i < 8; i++) {
        g_smCache[i].f0 = -1;
        g_smCache[i].f8 = 0;
    }
    g_smStackPtr = 0;
    g_smLoopBase = -1;
}

s32 SongMgr_LoadJingles(void) {
    extern s32 sound_load_song_data(s32, s32);
    extern f32 g_smBoxInfo;

    SongMgr_Reset(1);
    g_smStarted = 0;
    (*(f32 *)(&g_smBoxInfo)) = 0.0f;
    (*(s32 *)((s8 *)(&g_smBoxInfo) + (0x1C))) = 0;
    (*(s32 *)((s8 *)(&g_smBoxInfo) + (0x18))) = 0;
    (*(s8 *)((s8 *)(&g_smBoxInfo) + (0x27))) = 0;
    (*(s8 *)((s8 *)(&g_smBoxInfo) + (0x26))) = 0;
    (*(s32 *)((s8 *)(&g_smBoxInfo) + (4))) = 0;
    sndPushGroup(g_sound_proj_data, 0x1D, g_sound_samp_handle, g_sound_sdir_data, g_sound_pool_data);
    sound_load_song_data(g_GameThreadId, 0x35);
    sound_load_song_data(g_GameThreadId, 0x36);
    sound_load_song_data(g_GameThreadId, 0x37);
    sound_load_song_data(g_GameThreadId, 0x3C);
    switch (g_CurrentLevelId) {
    case 3:
        sound_load_song_data(g_GameThreadId, 0x3A);
        break;
    case 8:
        sound_load_song_data(g_GameThreadId, 0x39);
        break;
    case 9:
        sound_load_song_data(g_GameThreadId, 0x3A);
        sound_load_song_data(g_GameThreadId, 0x3B);
        break;
    case 18:
        sound_load_song_data(g_GameThreadId, 0x3B);
        break;
    }
    sndPushGroup(g_sound_proj_data, 0x1E, g_sound_samp_handle, g_sound_sdir_data, g_sound_pool_data);
    sound_load_song_data(g_GameThreadId, 0x59);
    return 1;
}

void SongMgr_FadeOutAll(f32 arg0) {
    extern void sndSeqStop(s32);
    extern void sndSeqVolume(s32, u16, s32, s32);
    extern s32 g_smCurrentSong;
    extern s32 g_smNext;
    extern SongSlot g_smCache[8];

    s32 i;
    for (i = 0; i < 8; i++) {
        if (g_smCache[i].f0 != -1) {
            g_smCache[i].f0 = -1;
            sndSeqStop(g_smCache[i].f4);
        }
    }
    if (g_smCrossfading != 0) {
        sndSeqStop(g_smCurrentSong);
        sndSeqVolume(0, (u16)(arg0 * 1000.0f), g_smNext, 1);
    } else {
        sndSeqVolume(0, (u16)(arg0 * 1000.0f), g_smCurrentSong, 1);
    }
    SongMgr_Reset(1);
}

void SongMgr_Update(f32 arg0) {
    extern SongTableEntry g_songTable[];
    extern SongEntry_u14 g_smCurrentSong;
    extern SongEntry_u14 g_smNext;

    if (g_smStarted == 0) {
        MusicBoxParams_u14 p;
        s32 level = g_CurrentLevelId;
        s32 i = 0;
        p.enterDelay = 0.0f;
        p.loops = 0;
        p.maxLoops = 0;
        while (g_songTable[i].songId != g_levelSongId[level]) {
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
        g_smStarted = 1;
        SongMgr_PlayInitial(&p);
    }
    if (g_smCrossfading == 1) {
        if (g_smStopping == 1) {
            if (!sndSeqGetValid(g_smCurrentSong.w[0])) {
                g_smStopping = 0;
                g_smCrossfading = 0;
                g_smCurrentSong = g_smNext;
                g_smPlaying = 0;
                g_smDelayTimer = 0.0f;
            }
        } else if (sndSeqCrossFadeDone(&g_smNext)) {
            g_smStopping = 0;
            g_smCrossfading = 0;
            g_smCurrentSong = g_smNext;
            g_smDelayTimer = 0.0f;
            if (g_smJingleStarting != 0) {
                g_smJingleStarting = 0;
                g_smJinglePlaying = 1;
                sndSeqLoop(g_smCurrentSong.w[0], 0);
            }
        }
    } else {
        SongMgr_UpdateLogic(arg0);
    }
}

s32 SongMgr_EnterBox(MusicBox_800e0fd0 *arg0) {
    extern SongTableEntry_800e0fd0 g_songTable[];
    extern SongReq_800e0fd0 g_smBoxSong;
    extern BoxState_800e0fd0 g_smBoxInfo;
    extern SongReq_800e0fd0 g_smSaved;

    if (g_LoopMode != 0) {
        return 0;
    }
    if (arg0->pushCurrent == 1) {
        SongMgr_PushSong();
        switch (arg0->enterSong) {
        case 0:
            g_smBoxSong.songIdx = 0;
            g_smBoxSong.songId = 0xFFFF;
            g_smBoxSong.groupId = 0xFFFF;
            break;
        case 1:
            g_smBoxSong.songIdx = 1;
            g_smBoxSong.groupId = g_smSaved.groupId;
            g_smBoxSong.songId = g_smSaved.songId;
            g_smBoxSong.volume = g_smSaved.volume;
            break;
        default:
            g_smBoxSong.groupId = g_songTable[arg0->enterSong - 2].groupId;
            g_smBoxSong.songId = g_songTable[arg0->enterSong - 2].songId;
            g_smBoxSong.volume = g_songTable[arg0->enterSong - 2].volume;
            g_smBoxSong.songIdx = arg0->enterSong;
            break;
        }
    } else {
        SongMgr_PopSong();
        if (arg0->enterSong == 0) {
            g_smBoxSong.songIdx = 0;
            g_smBoxSong.songId = 0xFFFF;
            g_smBoxSong.groupId = 0xFFFF;
        } else if (arg0->enterSong == 1) {
            g_smBoxSong.songIdx = 1;
        } else {
            g_smBoxSong.groupId = g_songTable[arg0->enterSong - 2].groupId;
            g_smBoxSong.songId = g_songTable[arg0->enterSong - 2].songId;
            g_smBoxSong.volume = g_songTable[arg0->enterSong - 2].volume;
            g_smBoxSong.songIdx = arg0->enterSong;
        }
    }
    g_smBoxSong.stopOld = arg0->stopOld;
    g_smBoxSong.unkD = 0;
    g_smBoxSong.unkE = ((s16)g_smBoxSong.songIdx == 1);
    g_smBoxSong.startMuted = arg0->startMuted;
    g_smBoxSong.fadeOut = arg0->fadeOut;
    g_smBoxEntering = 1;
    g_smBoxSong.fadeIn = arg0->fadeIn;
    g_smSaved = g_smBoxSong;
    g_smBoxInfo.pushCurrent = arg0->pushCurrent;
    g_smBoxInfo.enterDelay = arg0->enterDelay;
    g_smBoxInfo.choiceDelay = arg0->choiceDelay;
    g_smBoxInfo.loops = arg0->loops;
    g_smBoxInfo.maxLoops = arg0->maxLoops;
    g_smBoxInfo.fallbackSong = arg0->fallbackSong;
    g_smBoxInfo.choiceSong = arg0->choiceSong;
    g_smBoxInfo.unk24 = arg0->unk26;
    g_smBoxInfo.unk26 = arg0->unk30;
    g_smBoxInfo.condFlagIdx = arg0->condFlagIdx;
    g_smBoxInfo.condFlagVal = arg0->condFlagVal;
    g_smBoxInfo.condCounterIdx = arg0->condCounterIdx;
    g_smBoxInfo.condCounterVal = arg0->condCounterVal;
    g_smBoxInfo.interruptLoops = arg0->interruptLoops;
    g_smSelectRequest = 1;
    return 0;
}

void SongMgr_QueueBoxSong(const char *arg0, s32 arg1) {
    extern SongTableEntry g_songTable[];
    extern SongEntry_u16 g_smOverride;

    TriggerBox *box;
    s32 idx;
    if (g_LoopMode != 0) {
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
        g_smOverride.sid = -1;
        g = g_songTable[idx].groupId;
        g_smOverride.groupId = g;
        s = g_songTable[idx].songId;
        g_smOverrideActive = 1;
        g_smOverride.songId = s;
        g_smOverride.volume = g_songTable[idx].volume;
        while (g_songTable[i].songId != s && g_songTable[i].groupId != g) {
            i++;
        }
        g_smOverride.songIndex = i + 2;
        g_smOverride.stopOld = 0;
        g_smOverride.muteOld = 0;
        g_smOverride.resumeCached = 0;
        g_smOverride.startMuted = 0;
        g_smOverride.fadeOut = (u32)(box->fadeOut * 1000.0f);
        g_smOverride.fadeIn = (u32)(box->fadeIn * 1000.0f);
    }
}

void SongMgr_ForceBoxSong(const char *arg0, s32 arg1) {
    extern SongTableEntry g_songTable[];
    extern SongEntry_u17 g_smOverride;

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
        g_smOverride.sid = -1;
        g = g_songTable[idx].groupId;
        g_smOverride.groupId = g;
        s = g_songTable[idx].songId;
        g_smOverrideActive = 1;
        g_smOverride.songId = s;
        g_smOverride.volume = g_songTable[idx].volume;
        while (g_songTable[i].songId != s && g_songTable[i].groupId != g) {
            i++;
        }
        g_smOverride.songIndex = i + 2;
        g_smOverride.stopOld = 0;
        g_smOverride.muteOld = 0;
        g_smOverride.resumeCached = 0;
        g_smOverride.startMuted = 0;
        g_smOverride.fadeOut = (u32)(box->fadeOut * 1000.0f);
        g_smOverride.fadeIn = (u32)(box->fadeIn * 1000.0f);
        SongMgr_ApplyOverride(1);
    }
}

s32 SongMgr_Shutdown(void) {
    extern s32 sndSeqStop();
    extern s32 g_smCurrentSong;
    extern s32 g_smNext;

    if (g_smCrossfading != 0) {
        sndSeqStop(g_smNext);
    }
    sndSeqStop(g_smCurrentSong);
    Audio_FreeSong(-1);
    SongMgr_Reset(1);
    return 1;
}

s32 SongMgr_LoadLevel(void) {
    SongMgr_LoadLevelSongs();
    return 1;
}

s32 SongMgr_Restart(void) {
    extern s32 g_smCurrentSong;
    extern SongEntry_u20 g_smNext;
    extern SongEntry_u20 g_smInitial;
    extern SongEntry_u20 g_smSaved;

    if (g_smStarted == 0) {
        return 0;
    }
    g_smNext = g_smInitial;
    g_smSaved = g_smInitial;
    SongMgr_StartNext();
    g_smInitial.w[0] = g_smCurrentSong;
    return 1;
}

void SongMgr_PlayJingleSong(s16 arg0, s16 arg1) {
    extern S_fddf0 g_smJingle;

    g_smJingle.fA = 1;
    g_smJingle.f8 = 0x7F;
    g_smJingle.f4 = arg0;
    g_smJingle.f6 = arg1;
    g_smJingle.fF = 0;
    g_smJingle.f10 = 0x64;
    g_smJingle.f12 = 0x64;
    g_smJingle.fC = 0;
    g_smJingle.fD = 0;
    g_smJingle.fE = 0;
    g_smJinglePending = 1;
    g_smSelectRequest = 1;
}

void SongMgr_PlayJingle(u32 arg0) {
    extern SongReq g_smJingle;

    if (arg0 < 8U) {
        s16 g = (arg0 == 3) ? 0x1E : 0x1D;
        u16 s = g_jingleSongs[arg0];
        g_smJingle.fA = 1;
        g_smJingle.f4 = g;
        g_smJingle.f6 = s;
        g_smJingle.f8 = 0x7F;
        g_smJingle.fF = 0;
        g_smJingle.f10 = 0x64;
        g_smJingle.f12 = 0x64;
        g_smJingle.fC = 0;
        g_smJingle.fD = 0;
        g_smJingle.fE = 0;
        g_smJinglePending = 1;
        g_smSelectRequest = 1;
    }
}

u8 SongMgr_GetCurrentVolume(void) {
    return g_smCurrentSongVolume;
}

void SongMgr_Stub2(void) {

}

void Speech_Stub(void) {

}
