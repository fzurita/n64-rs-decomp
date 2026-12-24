#include "bfn_constants.h"
#include "musyx_types.h"
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

extern SYNTH_VOICE synthVoice[32];

extern void voiceResetLastStarted();

extern VID_LIST vidList[32];

extern u32 vidRoot;

extern u32 vidFree;

extern u32 vidCurrentId;

extern SYNTH_VOICELIST voicePrioSortVoices[32];

extern u8 voicePrioSortVoicesRoot[256];

extern SYNTH_ROOTLIST voicePrioSortRootList[256];

extern u16 voicePrioSortRootListRoot;

extern u8 synthIdleWaitActive;

extern u8 voiceFxRunning;

extern u8 voiceMusicRunning;

extern u8 msx_synthInfo_maxMusic;

extern u8 msx_synthInfo_maxSFX;

extern u8 msx_synthInfo_voiceNum;

extern u8 voiceListRoot;

extern SYNTH_VOICELIST voiceList[32];

extern u8 voiceListInsert;

extern void hwBreak(s32 vid);

extern u32 hwIsActive(u32);

extern void hwOff(s32 vid);

extern u8 cast_walk_enable_latch;
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

static __inline__ VID_LIST *get_vidlist(u32 vid);

static __inline__ u32 get_newvid();

static __inline__ void vidRemove(F5_PTR_CELL(VID_LIST) *vidList);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

static __inline__ void _voiceInitFreeList_n64(void);

static __inline__ void _voiceInitPrioSort_n64(void);
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

static __inline__ VID_LIST *_get_vidlist_n64(u32 vid);

static __inline__ u32 _vidGetInternalId_n64(u32 vid);

static __inline__ void _voiceKill_n64(u32 vi);
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

void vidRemoveVoiceReferences(SYNTH_VOICE *svoice);

extern __inline__ VID_LIST *get_vidlist(u32 vid);

extern __inline__ u32 get_newvid();

extern __inline__ void vidRemove(F5_PTR_CELL(VID_LIST) *vidList);

u32 vidMakeNew(SYNTH_VOICE *svoice);

void voiceRemovePriority(SYNTH_VOICE *svoice);

void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio);

void voiceFree(u8 *svoice);

extern __inline__ void _voiceInitFreeList_n64(void);

extern __inline__ void _voiceInitPrioSort_n64(void);

void synthInitAllocationAids(void);

u32 voiceBlock(u8 prio);

extern __inline__ VID_LIST *_get_vidlist_n64(u32 vid);

extern __inline__ u32 _vidGetInternalId_n64(u32 vid);

extern __inline__ void _voiceKill_n64(u32 vi);

s32 voiceKillSound(u32 voiceid);

void synthKillAllVoices(u8 musiconly);

void vidInit();

u32 vidGetInternalId(u32 vid);

void voiceUnblock(u32 voice);




/* --- member 4: voiceAllocate --- */
/* musyx: synthvoice.c (voiceAllocate) */


u32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag) {
    s32 i;
    s32 num;
    s32 voice;
    u16 p;
    u8 type_alloc;
    SYNTH_VOICELIST *sfv;

    if (!synthIdleWaitActive) {
        if (fxFlag) {
            type_alloc = (voiceMusicRunning >= msx_synthInfo_maxSFX && msx_synthInfo_voiceNum > msx_synthInfo_maxSFX);
            if (msx_synthInfo_maxSFX <= maxVoices) {
                goto _skip_alloc;
            }
            goto _do_alloc;
        } else {
            type_alloc = (voiceFxRunning >= msx_synthInfo_maxMusic && msx_synthInfo_voiceNum > msx_synthInfo_maxMusic);
            if (msx_synthInfo_maxMusic <= maxVoices) {
                goto _skip_alloc;
            }
        _do_alloc:;
        }

        num = 0;
        voice = -1;
        p = voicePrioSortRootListRoot;
        while (p != INVALID_IDX_U16 && priority >= p && voice == -1) {
            for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
                if (synthVoice[i].block)
                    continue;
                if (synthVoice[i].allocId != allocId)
                    continue;
                ++num;
                if (!type_alloc || synthVoice[i].fxFlag == fxFlag) {
                    if (synthVoice[i].cFlags & 2)
                        continue;
                    if (voice != -1) {
                        if (synthVoice[i].age < synthVoice[voice].age)
                            voice = i;
                    } else {
                        voice = i;
                    }
                }
            }
            p = voicePrioSortRootList[p].next;
        }

        if (num < maxVoices) {
            while (p != INVALID_IDX_U16 && num < maxVoices) {
                i = voicePrioSortVoicesRoot[p];
                while (i != 0xFF) {
                    if (!synthVoice[i].block) {
                        if (synthVoice[i].allocId == allocId) {
                            num++;
                        }
                    }
                    i = voicePrioSortVoices[i].next;
                }
                p = voicePrioSortRootList[p].next;
            }
            if (num < maxVoices) {
            _skip_alloc:
                voice = -1;
                if (voiceListRoot != 0xFF && type_alloc == 0) {
                    voice = voiceListRoot;
                    goto _update;
                }
                if (priority < voicePrioSortRootListRoot) {
                    return -1;
                }
                p = voicePrioSortRootListRoot;
                while (p != INVALID_IDX_U16 && priority >= p && voice == -1) {
                    for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
                        if (synthVoice[i].block != 0)
                            continue;
                        if (!type_alloc || synthVoice[i].fxFlag == fxFlag) {
                            if (synthVoice[i].cFlags & 2)
                                continue;
                            if (voice != -1) {
                                if (synthVoice[voice].age > synthVoice[i].age)
                                    voice = i;
                            } else {
                                voice = i;
                            }
                        }
                    }
                    p = voicePrioSortRootList[p].next;
                }
                if (voice == -1) {
                    return INVALID_HANDLE_U32;
                }
            _update:
                if (synthVoice[voice].prio > priority) {
                    goto _fail;
                }
            }
        }
        if (voice == -1) {
            goto _fail;
        }
        if (voiceList[voice].user == 1) {
            sfv = &voiceList[voice];
            i = sfv->prev;
            if (i != 0xFF) {
                voiceList[i].next = sfv->next;
            } else {
                voiceListRoot = sfv->next;
            }
            i = sfv->next;
            if (i != 0xFF) {
                voiceList[i].prev = sfv->prev;
            }
            if (voice == voiceListInsert) {
                voiceListInsert = sfv->prev;
            }
            sfv->user = 0;
        } else if (synthVoice[voice].fxFlag) {
            voiceMusicRunning--;
        } else {
            voiceFxRunning--;
        }
        if (fxFlag != 0) {
            ++voiceMusicRunning;
        } else {
            ++voiceFxRunning;
        }
        return voice;
    }
_fail:
    return -1;
}
