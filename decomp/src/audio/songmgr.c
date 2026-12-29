/* Merged Pure-C TU: ovl0/main/songmgr (26 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum SongIndexSpecial {
    SONG_IDX_NONE = 0,
    SONG_IDX_KEEP = 1
} SongIndexSpecial;

typedef enum SongBoxSlot {
    BOX_SONG_ENTER    = 0,
    BOX_SONG_CHOICE1  = 1,
    BOX_SONG_FALLBACK = 2,
    BOX_SONG_LEAVE    = 3
} SongBoxSlot;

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
    s32 oldHandle;  /* 0x00 */
    u16 fadeOut;    /* 0x04 */
    u16 pad_6;      /* 0x06 */
    s32 newHandle;  /* 0x08 */
    u16 fadeIn;     /* 0x0C */
    u16 pad_E;      /* 0x0E */
    F5_PTR_CELL(void) data; /* 0x10 */
    u16 groupId;    /* 0x14 */
    u16 songId;     /* 0x16 */
    u8 vol;         /* 0x18 */
    u8 pad_19[0xD]; /* 0x19..0x25 */
    s8 flags;       /* 0x26 */
    u8 pad_27;      /* 0x27 */
} XFadeParams;
typedef struct {
    s32 sid;
    u16 groupId;
    u16 songId;
    u8 volume;
    u8 pad9;
    s16 songIndex;
    u8 stopOld;
    u8 muteOld;
    u8 resumeCached;
    u8 startMuted;
    u16 fadeOut;
    u16 fadeIn;
    s32 pad14[4];
} SongEntry;
typedef struct {
    s32 sid;
    u16 groupId;
    u16 songId;
    u8 pad8[0x14];
} StackEntry;
typedef struct {
    u16 groupId;
    u16 songId;
    u8 volume;
    u8 priority;
} SongTableEntry;
typedef struct {
    f32 enterDelay;
    f32 leaveDelay;
    u8 pad8[0x10];
    s32 loops;
    s32 maxLoops;
    u16 fallbackSong;
    u16 choiceSong;
    u16 defaultFlag;
    u8 isEnterFlag;
    u8 interruptLoops;
    u8 active;
    u8 condFlagIdx;
    u8 condFlagVal;
    u8 condCounterIdx;
    s32 condCounterVal;
} BoxState;
typedef struct { s32 w[9]; } SongRawWords;
typedef struct {
    s32 sid;
    u16 groupId;
    u16 songId;
    u8 volume;
    u8 pad9;
    u16 songIndex;
} SavedSongEntry;
typedef struct {
    s32 sid;
    u16 groupId;
    u16 songId;
    u16 songIndex;
    u8 volume;
    u8 padB[0x11];
} SongStackSlot;
typedef struct {
    s16 idx;
    s16 prio;
    u16 resId;
    s16 next;
} SongSortNode;
typedef struct {
    u8 pad0[0x34];
    s32 flags;
    u8 pad38[4];
    u32 deps[4];
} LevelSongObj;
typedef struct {
    u8 pad0[0x30];
    u32 count;
    F5_PTR_CELL(F5Ptr32) objs;
} LevelSongTable;
typedef struct {
    f32 enterDelay;
    f32 choiceDelay;
    s32 loops;
    s32 maxLoops;
    u8 pad10[0x10];
    u16 enterSong;
    u16 fallbackSong;
    u16 choiceSong;
    u16 defaultFlag;
    u16 fadeIn;
    u16 fadeOut;
    u16 savedIndex;
    u8 pushCurrent;
    u8 stopOld;
    u8 isEnterFlag;
    u8 interruptLoops;
    u8 startMuted;
    u8 condFlagIdx;
    u8 condFlagVal;
    u8 condCounterIdx;
    u8 pad36[2];
    s32 condCounterVal;
} MusicBoxParams;
typedef struct { s32 key; s32 handle; s32 age; s32 muted; } SongSlot;
typedef struct {
    u8 pad0[0x3C];
    s32 songs[4];
    s32 pad4C;
    f32 fadeIn;
    f32 fadeOut;
} TriggerBox;
typedef struct {
    s32 sid;
    s16 groupId;
    u16 songId;
    s8 volume;
    u8 pad9;
    s16 songIndex;
    s8 stopOld;
    s8 muteOld;
    s8 resumeCached;
    s8 startMuted;
    s16 fadeOut;
    s16 fadeIn;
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
extern F5_PTR_CELL(LevelSongTable) g_TrigGrid;
extern s32 g_GameThreadId;
extern BoxState g_smInitBoxInfo;
extern f32 g_RadarNearDist;
extern u8 g_smResetStateA;
extern u8 g_smResetStateB;
extern u8 g_smResetStateC;
extern s32 g_sound_samp_handle;
extern u8 g_smStarted;
extern F5_PTR_CELL(void) g_sound_sdir_data;
extern F5_PTR_CELL(void) g_sound_pool_data;
extern F5_PTR_CELL(void) g_sound_proj_data;
extern s32 g_LoopMode;
extern u16 g_jingleSongs[];
extern u8 g_smCurrentSongVolume;

extern void * sound_get_song_data(s32);
extern void sndSeqContinue(s32);
extern void sndSeqMute(s32, s32, s32);
extern void sndSeqCrossFade(XFadeParams *, s32 *);
extern u32 sndSeqPlay(u16, u16, void *, void *);
extern void sndVolume(u8, s32, s32);
extern u8 sndSeqGetValid(s32);
extern s16 Rand_Next(void);
extern u16 sndSeqGetLoopCount(s32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern u8 Audio_PushGroup(s16);
extern u8 sndPushGroup(void *, u16, void *, void *, void *);
extern u8 sndSeqCrossFadeDone(void *);
extern u32 sndSeqLoop(u32, u8);
extern TriggerBox *Actor_Find(const char *);
extern void Audio_FreeSong(s32);

extern SongTableEntry g_songTable[];
extern SongEntry g_smOverride;
extern SongEntry g_smCurrentSong;
extern SongEntry g_smNext;
extern SongEntry g_smPending;
extern SongEntry g_smInitial;
extern SongEntry g_smSaved;
extern SongEntry g_smBoxSong;
extern SongEntry g_smJingle;
extern SongCache g_smCache[8];
extern SongStackSlot g_smStack[8];
extern BoxState g_smBoxInfo;

extern void sndSeqStop(s32);
extern void sndSeqVolume(u8, u16, s32, s32);
extern s32 sound_load_song_data(s32, u16);

void SongMgr_CacheCurrent(s32 paused) {
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 cur = g_smCache[i].key;
        if (cur == ((g_smCurrentSong.groupId << 16) | g_smCurrentSong.songId)) {
            if ((F5_PTR_ADDR(&g_smCache[i]) << 1) & 1U) {
                do { paused = cur; } while (0);
            }
            g_smCache[i].handle = g_smCurrentSong.sid;
            g_smCache[i].paused = paused;
            g_smCache[i].age = 0;
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        if (g_smCache[i].key == -1) {
            g_smCache[i].key = (g_smCurrentSong.groupId << 16) | g_smCurrentSong.songId;
            g_smCache[i].handle = g_smCurrentSong.sid;
            g_smCache[i].paused = paused;
            g_smCache[i].age = 0;
            return;
        }
    }
}

#define NULL ((void *)0)
#define FIND_CACHE(out, g, s, done_lbl) \
    { \
        s32 _i; \
        s32 _key = ((g) << 16) | (s); \
        for (_i = 0; _i < 8; _i++) { \
            if (g_smCache[_i].key == _key) { \
                (out) = &g_smCache[_i]; \
                goto done_lbl; \
            } \
        } \
        (out) = NULL; \
    done_lbl: ; \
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
    s32 i;
    SongCache *e;

    for (i = 0; i < 8; i++) {
        if (g_smCache[i].key != -1) {
            g_smCache[i].age++;
        }
    }

    if (g_smPlaying == 0) {
        if (g_smNext.songIndex == 0) {
            g_smCurrentSong = g_smNext;
            g_smCurrentSong.sid = -1;
            return;
        }
        FIND_CACHE(e, g_smNext.groupId, g_smNext.songId, found1);
        {
            if (e != NULL && sndSeqGetValid(e->handle)) {
                sndSeqContinue(e->handle);
                sndSeqVolume(g_smNext.volume, g_smNext.fadeIn, e->handle, 0);
                CLEAR_CACHE(e);
            } else {
                clear_if_present(e, 0);
            EVICT_OLDEST();
            g_smNext.sid = sndSeqPlay(g_smNext.groupId, g_smNext.songId, sound_get_song_data(g_smNext.songId), 0);
            sndVolume(g_smNext.volume, 0, 0xFD);
            }
        }
        g_smCurrentSong = g_smNext;
        g_smPlaying = 1;
        return;
    }

    if (g_smNext.songIndex == 0) {
        g_smCrossfading = 1;
        g_smStopping = 1;
        g_smNext.sid = -1;
        sndSeqVolume(0, g_smNext.fadeOut, g_smCurrentSong.sid, 1);
        return;
    }

    if (sndSeqGetValid(g_smCurrentSong.sid)) {
        XFadeParams xf;
        s8 flags;

        if (g_smNext.stopOld == 0) {
            if (g_smNext.muteOld != 0) {
                flags = 0x40;
            } else {
                flags = 1;
            }
        } else {
            flags = 0;
        }
        if (g_smNext.startMuted == 1) {
            flags |= 4;
        }

        FIND_CACHE(e, g_smNext.groupId, g_smNext.songId, found2);
        if (g_smNext.resumeCached == 1) {
            if (e == NULL) {
                F5_PTR_SET(xf.data, void, sound_get_song_data(g_smNext.songId));
                xf.groupId = g_smNext.groupId;
                xf.songId = g_smNext.songId;
                EVICT_OLDEST();
            } else if (sndSeqGetValid(e->handle)) {
                xf.newHandle = e->handle;
                flags |= 2;
                if (e->paused == 1) {
                    sndSeqMute(e->handle, -1, -1);
                }
                g_smNext.sid = e->handle;
                CLEAR_CACHE(e);
            } else {
                CLEAR_CACHE(e);
                F5_PTR_SET(xf.data, void, sound_get_song_data(g_smNext.songId));
                xf.groupId = g_smNext.groupId;
                xf.songId = g_smNext.songId;
                EVICT_OLDEST();
            }
        } else {
            if (e != NULL) {
                sndSeqStop(e->handle);
                CLEAR_CACHE(e);
            }
            F5_PTR_SET(xf.data, void, sound_get_song_data(g_smNext.songId));
            xf.groupId = g_smNext.groupId;
            xf.songId = g_smNext.songId;
            EVICT_OLDEST();
        }

        if (g_smNext.stopOld == 0) {
            EVICT_OLDEST();
            SongMgr_CacheCurrent(g_smNext.muteOld);
        }

        g_smCrossfading = 1;
        xf.flags = flags;
        xf.oldHandle = g_smCurrentSong.sid;
        xf.fadeOut = g_smNext.fadeOut;
        xf.fadeIn = g_smNext.fadeIn;
        xf.vol = g_smNext.volume;
        g_smStopping = 0;
        sndSeqCrossFade(&xf, &g_smNext.sid);
        return;
    }

    FIND_CACHE(e, g_smNext.groupId, g_smNext.songId, found3);
    if (g_smNext.resumeCached == 1) {
        if (e == NULL) {
            EVICT_OLDEST();
            g_smNext.sid = sndSeqPlay(g_smNext.groupId, g_smNext.songId, sound_get_song_data(g_smNext.songId), 0);
            sndVolume(g_smNext.volume, 0, 0xFD);
        } else if (sndSeqGetValid(e->handle)) {
            if (e->paused == 1) {
                sndSeqMute(e->handle, -1, -1);
            }
            sndSeqContinue(e->handle);
            sndSeqVolume(g_smNext.volume, g_smNext.fadeIn, e->handle, 0);
            g_smNext.sid = e->handle;
            CLEAR_CACHE(e);
        } else {
            CLEAR_CACHE(e);
            EVICT_OLDEST();
            g_smNext.sid = sndSeqPlay(g_smNext.groupId, g_smNext.songId, sound_get_song_data(g_smNext.songId), 0);
            sndVolume(g_smNext.volume, 0, 0xFD);
        }
    } else {
        if (e != NULL) {
            if (sndSeqGetValid(e->handle)) {
                sndSeqStop(e->handle);
            }
            CLEAR_CACHE(e);
        }
        EVICT_OLDEST();
        g_smNext.sid = sndSeqPlay(g_smNext.groupId, g_smNext.songId, sound_get_song_data(g_smNext.songId), 0);
        sndVolume(g_smNext.volume, 0, 0xFD);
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
            goto check_counter;
        }
        if (g_smCondCounterIdx != 0) {
check_counter:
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
        g_smBoxSong.songIndex = song;
        g_smBoxSong.groupId = g_songTable[song - 2].groupId;
        g_smBoxSong.songId = g_songTable[song - 2].songId;
        g_smBoxSong.volume = g_songTable[song - 2].volume;
        g_smBoxSong.resumeCached = 0;
        g_smBoxSong.stopOld = 0;
        g_smBoxSong.muteOld = 0;
        g_smBoxSong.startMuted = 0;
        return 1;
    }
    return 0;
}

void SongMgr_ApplyOverride(u8 selectReq) {
    s32 i, j;
    SongCache *found;
    SongCache *p;
    i = 0;
    p = g_smCache;
    for (; i < 8; i++, p++) {
        if (p->key == ((g_smInitial.groupId << 16) | g_smInitial.songId)) {
            found = p;
            goto cache_found;
        }
    }
    found = NULL;
cache_found:
    if (found != NULL) {
        sndSeqStop(found->handle);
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
    g_smSelectRequest = selectReq;
}

void SongMgr_SelectNext(void) {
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
                g_smCondFlagIdx = g_smBoxInfo.condFlagIdx;
                g_smCondFlagVal = g_smBoxInfo.condFlagVal;
                g_smCondCounterIdx = g_smBoxInfo.condCounterIdx;
                g_smCondCounterVal = g_smBoxInfo.condCounterVal;
                if (g_smBoxInfo.interruptLoops == 1) {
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
                    SongEntry fallbackEntry = g_smCurrentSong;
                    fallbackEntry.songIndex = song;
                    fallbackEntry.groupId = g_songTable[song - 2].groupId;
                    fallbackEntry.songId = g_songTable[song - 2].songId;
                    fallbackEntry.volume = g_songTable[song - 2].volume;
                    fallbackEntry.stopOld = 1;
                    fallbackEntry.muteOld = 0;
                    fallbackEntry.resumeCached = 1;
                    fallbackEntry.startMuted = 0;
                    fallbackEntry.fadeOut = 0;
                    fallbackEntry.fadeIn = 0;
                    g_smPending = fallbackEntry;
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

void SongMgr_UpdateLogic(f32 dt) {
    if (g_smDelayActive == 1) {
        g_smDelayTimer += dt;
        if (g_smDelayTimer >= g_smDelayTarget) {
            g_smSelectRequest = 1;
            g_smDelayActive = 0;
            g_smChoiceActive = 0;
        }
    } else if (g_smLoopCounting == 1) {
        if (g_smLoopBase == -1) {
            g_smLoopBase = sndSeqGetLoopCount(g_smCurrentSong.sid);
            g_smLoopTarget += g_smLoopBase;
        }
        if (sndSeqGetLoopCount(g_smCurrentSong.sid) >= g_smLoopTarget) {
            g_smSelectRequest = 1;
            g_smLoopCounting = 0;
            g_smChoiceActive = 0;
        }
    }
    if (g_smJinglePlaying != 0 && !sndSeqGetValid(g_smCurrentSong.sid)) {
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
            if (g_smCurrentSongKey != ((SongRawWords *)&g_smPending)->w[1]) {
                g_smNext = g_smPending;
                SongMgr_StartNext();
            }
        }
    } else if (g_smOverrideActive == 1 && g_smCurrentSongKey == g_smInitialSongKey) {
        SongMgr_ApplyOverride(1);
    }
}

void SongMgr_PushSong(void) {
    g_smStack[g_smStackPtr].sid = g_smSaved.sid;
    g_smStack[g_smStackPtr].groupId = g_smSaved.groupId;
    g_smStack[g_smStackPtr].songId = g_smSaved.songId;
    g_smStack[g_smStackPtr].volume = g_smSaved.volume;
    g_smStack[g_smStackPtr].songIndex = g_smSaved.songIndex;
    g_smStackPtr++;
}

void SongMgr_PopSong(void) {
    g_smStackPtr--;
    g_smBoxSong.sid = g_smStack[g_smStackPtr].sid;
    g_smBoxSong.groupId = g_smStack[g_smStackPtr].groupId;
    g_smBoxSong.songId = g_smStack[g_smStackPtr].songId;
    g_smBoxSong.volume = g_smStack[g_smStackPtr].volume;
    g_smBoxSong.songIndex = g_smStack[g_smStackPtr].songIndex;
}

void SongMgr_LoadLevelSongs(void) {
    s32 total;
    u8 *used;
    s32 i;
    u8 craftType;
    s32 usedCount;

    total = 0;
    while (g_songTable[total].groupId != 0xFFFF) {
        total++;
    }
    used = heap_alloc(total, 0);
    mem_fill_byte_fast(used, 0, total);
    for (i = 0; (u32)i < F5_PTR_GET(g_TrigGrid, LevelSongTable)->count; i++) {
        LevelSongObj *obj = F5_PTR_IDX_LOAD(F5_PTR_GET(g_TrigGrid, LevelSongTable)->objs, i, LevelSongObj);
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
        while (g_songTable[idx].songId != g_levelSongId[craftIdx]) {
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
        SongSortNode *nodes = heap_alloc((usedCount + 1) * sizeof(SongSortNode), 0);
        s32 nextFree = 1;
        SongSortNode *cur;

        nodes[0].prio = -1;
        nodes[0].next = -1;
        for (i = 0; i < usedCount + 1; i++) {
            nodes[i].idx = i;
        }
        for (i = 0; i < total; i++) {
            if (used[i] != 0) {
                SongSortNode *n = &nodes[nextFree++];
                cur = &nodes[0];

                n->prio = g_songTable[i].priority;
                n->resId = g_songTable[i].groupId;
                while (cur->next != -1) {
                    SongSortNode *nxt = F5_PTR(SongSortNode, (u32)(cur->next * 8) + F5_PTR_ADDR(nodes));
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
                sound_load_song_data(g_GameThreadId, g_songTable[i].songId);
            }
        }
        heap_free(nodes);
    }
    heap_free(used);
}

void SongMgr_PlayInitial(MusicBoxParams *params) {
    g_smInitial.sid = -1;
    g_smInitial.songIndex = params->enterSong;
    if (params->enterSong >= 2U) {
        g_smInitial.groupId = g_songTable[params->enterSong - 2].groupId;
        g_smInitial.songId = g_songTable[params->enterSong - 2].songId;
        g_smInitial.volume = g_songTable[params->enterSong - 2].volume;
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
    g_smInitBoxInfo.enterDelay = params->enterDelay;
    g_smInitBoxInfo.loops = params->loops;
    g_smInitBoxInfo.maxLoops = params->maxLoops;
    g_smInitBoxInfo.fallbackSong = params->fallbackSong;
    g_smInitBoxInfo.choiceSong = params->choiceSong;
    g_smInitBoxInfo.defaultFlag = params->defaultFlag;
    g_smInitBoxInfo.isEnterFlag = params->isEnterFlag;
    g_smInitBoxInfo.interruptLoops = params->interruptLoops;
    g_smNext = g_smInitial;
    SongMgr_StartNext();
    g_smInitial.sid = g_smCurrentSong.sid;
    g_smSaved = g_smInitial;
}

void SongMgr_Reset(u8 resetHandles) {
    s32 i;

    g_smResetStateB = 0;
    g_smResetStateA = 0;
    g_smResetStateC = 0;
    g_RadarNearDist = 0.7225f;
    if (resetHandles) {
        g_smPending.sid = -1;
        g_smCurrentSong.sid = -1;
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
        g_smCache[i].key = -1;
        g_smCache[i].age = 0;
    }
    g_smStackPtr = 0;
    g_smLoopBase = -1;
}

s32 SongMgr_LoadJingles(void) {
    SongMgr_Reset(1);
    g_smStarted = 0;
    g_smBoxInfo.enterDelay = 0.0f;
    g_smBoxInfo.maxLoops = 0;
    g_smBoxInfo.loops = 0;
    g_smBoxInfo.interruptLoops = 0;
    g_smBoxInfo.isEnterFlag = 0;
    g_smBoxInfo.leaveDelay = 0.0f;
    sndPushGroup(F5_PTR_GET(g_sound_proj_data, void), 0x1D, F5_PTR(void, g_sound_samp_handle), F5_PTR_GET(g_sound_sdir_data, void), F5_PTR_GET(g_sound_pool_data, void));
    sound_load_song_data(g_GameThreadId, 0x35);
    sound_load_song_data(g_GameThreadId, 0x36);
    sound_load_song_data(g_GameThreadId, 0x37);
    sound_load_song_data(g_GameThreadId, 0x3C);
    switch (g_CurrentLevelId) {
    case LEVEL_CORELLIA:
        sound_load_song_data(g_GameThreadId, 0x3A);
        break;
    case LEVEL_KESSEL_1:
        sound_load_song_data(g_GameThreadId, 0x39);
        break;
    case LEVEL_KESSEL_2:
        sound_load_song_data(g_GameThreadId, 0x3A);
        sound_load_song_data(g_GameThreadId, 0x3B);
        break;
    case LEVEL_BONUS_3:
        sound_load_song_data(g_GameThreadId, 0x3B);
        break;
    }
    sndPushGroup(F5_PTR_GET(g_sound_proj_data, void), 0x1E, F5_PTR(void, g_sound_samp_handle), F5_PTR_GET(g_sound_sdir_data, void), F5_PTR_GET(g_sound_pool_data, void));
    sound_load_song_data(g_GameThreadId, 0x59);
    return 1;
}

void SongMgr_FadeOutAll(f32 fadeSec) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (g_smCache[i].key != -1) {
            g_smCache[i].key = -1;
            sndSeqStop(g_smCache[i].handle);
        }
    }
    if (g_smCrossfading != 0) {
        sndSeqStop(g_smCurrentSong.sid);
        sndSeqVolume(0, (u16)(fadeSec * 1000.0f), g_smNext.sid, 1);
    } else {
        sndSeqVolume(0, (u16)(fadeSec * 1000.0f), g_smCurrentSong.sid, 1);
    }
    SongMgr_Reset(1);
}

void SongMgr_Update(f32 dt) {
    if (g_smStarted == 0) {
        MusicBoxParams p;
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
        p.savedIndex = 0xFFFF;
        p.choiceSong = 1;
        p.defaultFlag = 1;
        p.fadeIn = 0;
        p.fadeOut = 0;
        p.pushCurrent = 1;
        p.stopOld = 1;
        p.isEnterFlag = 0;
        p.interruptLoops = 0;
        g_smStarted = 1;
        SongMgr_PlayInitial(&p);
    }
    if (g_smCrossfading == 1) {
        if (g_smStopping == 1) {
            if (!sndSeqGetValid(g_smCurrentSong.sid)) {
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
                sndSeqLoop(g_smCurrentSong.sid, 0);
            }
        }
    } else {
        SongMgr_UpdateLogic(dt);
    }
}

s32 SongMgr_EnterBox(MusicBoxParams *params) {
    if (g_LoopMode != 0) {
        return 0;
    }
    if (params->pushCurrent == 1) {
        SongMgr_PushSong();
        switch (params->enterSong) {
        case SONG_IDX_NONE:
            g_smBoxSong.songIndex = 0;
            g_smBoxSong.songId = 0xFFFF;
            g_smBoxSong.groupId = 0xFFFF;
            break;
        case SONG_IDX_KEEP:
            g_smBoxSong.songIndex = 1;
            g_smBoxSong.groupId = g_smSaved.groupId;
            g_smBoxSong.songId = g_smSaved.songId;
            g_smBoxSong.volume = g_smSaved.volume;
            break;
        default:
            g_smBoxSong.groupId = g_songTable[params->enterSong - 2].groupId;
            g_smBoxSong.songId = g_songTable[params->enterSong - 2].songId;
            g_smBoxSong.volume = g_songTable[params->enterSong - 2].volume;
            g_smBoxSong.songIndex = params->enterSong;
            break;
        }
    } else {
        SongMgr_PopSong();
        if (params->enterSong == 0) {
            g_smBoxSong.songIndex = 0;
            g_smBoxSong.songId = 0xFFFF;
            g_smBoxSong.groupId = 0xFFFF;
        } else if (params->enterSong == 1) {
            g_smBoxSong.songIndex = 1;
        } else {
            g_smBoxSong.groupId = g_songTable[params->enterSong - 2].groupId;
            g_smBoxSong.songId = g_songTable[params->enterSong - 2].songId;
            g_smBoxSong.volume = g_songTable[params->enterSong - 2].volume;
            g_smBoxSong.songIndex = params->enterSong;
        }
    }
    g_smBoxSong.stopOld = params->stopOld;
    g_smBoxSong.muteOld = 0;
    g_smBoxSong.resumeCached = ((s16)g_smBoxSong.songIndex == 1);
    g_smBoxSong.startMuted = params->startMuted;
    g_smBoxSong.fadeOut = params->fadeOut;
    g_smBoxEntering = 1;
    g_smBoxSong.fadeIn = params->fadeIn;
    g_smSaved = g_smBoxSong;
    g_smBoxInfo.active = params->pushCurrent;
    g_smBoxInfo.enterDelay = params->enterDelay;
    g_smBoxInfo.leaveDelay = params->choiceDelay;
    g_smBoxInfo.loops = params->loops;
    g_smBoxInfo.maxLoops = params->maxLoops;
    g_smBoxInfo.fallbackSong = params->fallbackSong;
    g_smBoxInfo.choiceSong = params->choiceSong;
    g_smBoxInfo.defaultFlag = params->defaultFlag;
    g_smBoxInfo.isEnterFlag = params->isEnterFlag;
    g_smBoxInfo.condFlagIdx = params->condFlagIdx;
    g_smBoxInfo.condFlagVal = params->condFlagVal;
    g_smBoxInfo.condCounterIdx = params->condCounterIdx;
    g_smBoxInfo.condCounterVal = params->condCounterVal;
    g_smBoxInfo.interruptLoops = params->interruptLoops;
    g_smSelectRequest = 1;
    return 0;
}

void SongMgr_QueueBoxSong(const char *boxName, s32 slot) {

    TriggerBox *box;
    s32 idx;
    if (g_LoopMode != 0) {
        return;
    }
    box = Actor_Find(boxName);
    if (box == NULL) {
        return;
    }
    switch (slot) {
    case BOX_SONG_ENTER:
        idx = box->songs[0];
        idx -= 2;
        break;
    case BOX_SONG_CHOICE1:
        idx = box->songs[1];
        idx -= 2;
        break;
    case BOX_SONG_FALLBACK:
        idx = box->songs[2];
        idx -= 2;
        break;
    case BOX_SONG_LEAVE:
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

void SongMgr_ForceBoxSong(const char *boxName, s32 slot) {

    TriggerBox *box = Actor_Find(boxName);
    s32 idx;
    if (box == NULL) {
        return;
    }
    switch (slot) {
    case BOX_SONG_ENTER:
        idx = box->songs[0];
        idx -= 2;
        break;
    case BOX_SONG_CHOICE1:
        idx = box->songs[1];
        idx -= 2;
        break;
    case BOX_SONG_FALLBACK:
        idx = box->songs[2];
        idx -= 2;
        break;
    case BOX_SONG_LEAVE:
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
    if (g_smCrossfading != 0) {
        sndSeqStop(g_smNext.sid);
    }
    sndSeqStop(g_smCurrentSong.sid);
    Audio_FreeSong(-1);
    SongMgr_Reset(1);
    return 1;
}

s32 SongMgr_LoadLevel(void) {
    SongMgr_LoadLevelSongs();
    return 1;
}

s32 SongMgr_Restart(void) {
    if (g_smStarted == 0) {
        return 0;
    }
    g_smNext = g_smInitial;
    g_smSaved = g_smInitial;
    SongMgr_StartNext();
    g_smInitial.sid = g_smCurrentSong.sid;
    return 1;
}

void SongMgr_PlayJingleSong(s16 groupId, s16 songId, s32 unused2, s32 unused3) {
    g_smJingle.songIndex = 1;
    g_smJingle.volume = 0x7F;
    g_smJingle.groupId = groupId;
    g_smJingle.songId = songId;
    g_smJingle.startMuted = 0;
    g_smJingle.fadeOut = 0x64;
    g_smJingle.fadeIn = 0x64;
    g_smJingle.stopOld = 0;
    g_smJingle.muteOld = 0;
    g_smJingle.resumeCached = 0;
    g_smJinglePending = 1;
    g_smSelectRequest = 1;
}

void SongMgr_PlayJingle(u32 jingleIdx) {
    if (jingleIdx < 8U) {
        s16 g = (jingleIdx == 3) ? 0x1E : 0x1D;
        u16 s = g_jingleSongs[jingleIdx];
        g_smJingle.songIndex = 1;
        g_smJingle.groupId = g;
        g_smJingle.songId = s;
        g_smJingle.volume = 0x7F;
        g_smJingle.startMuted = 0;
        g_smJingle.fadeOut = 0x64;
        g_smJingle.fadeIn = 0x64;
        g_smJingle.stopOld = 0;
        g_smJingle.muteOld = 0;
        g_smJingle.resumeCached = 0;
        g_smJinglePending = 1;
        g_smSelectRequest = 1;
    }
}

u8 SongMgr_GetCurrentVolume(void) {
    return g_smCurrentSongVolume;
}

void SongMgr_Stub2(s32 unused0, s32 unused1) {

}

void Speech_Stub(s32 speechId) {

}
