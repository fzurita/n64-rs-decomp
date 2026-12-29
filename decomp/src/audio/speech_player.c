#include "types.h"

enum SpeechSlotState {
    SPEECH_STATE_IDLE     = 0,
    SPEECH_STATE_STARTING = 1,
    SPEECH_STATE_PLAYING  = 2,
    SPEECH_STATE_STOPPING = 3
};

typedef struct SpeechMesgQueue {
    u8 pad[0x18];
} SpeechMesgQueue;

typedef struct SpeechSlot {
    u8 dec_pad0[0x11A0];
    u16 framesLeft;
    u16 headerRate;
    u8 dec_pad1[0x39];
    u8 decState;
    u8 dec_pad2[0x2];
    u8 dmaQueue[0x18];
    F5_PTR_CELL(void) dmaMesgBuf[2];
    volatile u8 state;
    u8 vol;
    u8 pan;
    u8 span;
    u8 prio;
    u8 pad_1205[3];
    u32 rate;
    s32 streamId;
    F5_PTR_CELL(s16) buffer;
    u32 bufferSamples;
    u8 stopCountdown;
    u8 auxVol;
    u8 pad_121A[2];
    u32 samplesPlayed;
    f32 durationSec;
    u32 id;
} SpeechSlot;

extern SpeechSlot g_speechSlots[1];
extern u8 g_speechOwnsBank;
extern u8 g_speechActive;
extern u32 g_speechNextId;
extern SpeechMesgQueue g_speechSem;
extern F5_PTR_CELL(void) g_speechSemBuf[1];
extern u32 g_speechTickStart;
extern u32 g_speechBankCount;
extern F5_PTR_CELL(s16) g_speechBuffer;
extern u32 g_speechTickElapsed;
extern F5_PTR_CELL(u32) g_speechBankEntries;
extern u32 g_speechTickEnd;
extern u32 g_speechBankRomBase;

extern void *heap_alloc(u32, u32);
extern void heap_free(void *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern void drive_dma_slot_request_then_remainder_pump(u32, void *, u32);
extern s32 drive_handle_position_compute_forward_thunk(s32);
extern void hal_AddHook(void *);
extern void hal_RemoveHook(void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern u64 osGetTime(void);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern s32 sndStreamAlloc(u8, void *, u32, u32, u8, u8, u8, u8, void *, u32);
extern u32 sndStreamAllocLength(u32);
extern void sndStreamFree(s32);
extern void sndStreamMixParameter(s32, u8, u8, u8, u8);
extern void audio_stream_decode_pump(SpeechSlot *);
extern void audio_stream_slot_init(SpeechSlot *, u32, s16 *, u32, void *);
extern void gsm_start_playback(SpeechSlot *);
extern void gsm_finish(SpeechSlot *);
extern s32 consume_stream_counter_clamped_by_remaining(void *, u32);

u8 speech_player_stream_callback(s16 *buf1, u32 len1, s16 *buf2, u32 len2, u32 slot);
void speech_player_dma_callback(s32 romAddr, u32 destAddr, s32 len, void *mq);

static __inline__ s32 speech_player_find_slot(s32 id) {
    u32 i;
    for (i = 0; i < 1; i++) {
        if (g_speechSlots[i].state != 0 && g_speechSlots[i].id == (u32)id) {
            return (s32)i;
        }
    }
    return -1;
}

u32 speech_player_assign_id(u32 slot) {
    for (;;) {
        u32 i;
        for (i = 0; i < 1; i++) {
            if (g_speechSlots[i].state != 0 && i != slot && g_speechSlots[i].id == g_speechNextId) {
                break;
            }
        }
        if (i == 1) {
            break;
        }
        g_speechNextId++;
        if (g_speechNextId == 0xFFFFFFFFU) {
            g_speechNextId = 0;
        }
    }
    g_speechSlots[slot].id = g_speechNextId;
    g_speechNextId++;
    if (g_speechNextId == 0xFFFFFFFFU) {
        g_speechNextId = 0;
    }
    return g_speechSlots[slot].id;
}

s32 speech_player_play(u32 index, u32 rate, u32 prio, u8 vol, u8 pan, u8 span, u8 auxVol) {
    if (g_speechActive != 0) {
        if (index < g_speechBankCount) {
            s32 i;
            for (i = 0; i < 1; i++) {
                if (g_speechSlots[i].state == 0) {
                    break;
                }
            }
            if (i != 1) {
                SpeechSlot *s = &g_speechSlots[i];
                osCreateMesgQueue(s->dmaQueue, s->dmaMesgBuf, 2);
                if (rate == 0) {
                    if ((F5_PTR_GET(g_speechBankEntries, u32)[index] >> 24) == 0) {
                        rate = 8000;
                    } else {
                        rate = 16000;
                    }
                }
                s->prio = prio;
                s->vol = vol;
                s->pan = pan;
                s->span = span;
                s->auxVol = auxVol;
                s->rate = rate;
                F5_PTR_SET(s->buffer, s16, F5_PTR_GET(g_speechBuffer, s16));
                s->bufferSamples = (((rate * 8) / 30 + 159) / 160) * 160;
                osRecvMesg(&g_speechSem, NULL, 1);
                audio_stream_slot_init(
                    s,
                    (F5_PTR_GET(g_speechBankEntries, u32)[index] & 0x00FFFFFFU) + g_speechBankRomBase,
                    F5_PTR_GET(s->buffer, s16),
                    s->bufferSamples,
                    (void *)speech_player_dma_callback
                );
                s->streamId = -1;
                s->state = 1;
                osSendMesg(&g_speechSem, NULL, 0);
                return (s32)speech_player_assign_id((u32)i);
            }
        }
    }
    return -1;
}

void speech_player_stop_slot(u32 slot) {
    switch (g_speechSlots[slot].state) {
    case SPEECH_STATE_STARTING:
        g_speechSlots[slot].state = SPEECH_STATE_IDLE;
        break;
    case SPEECH_STATE_PLAYING:
        osRecvMesg(&g_speechSem, NULL, 1);
        gsm_finish(&g_speechSlots[slot]);
        g_speechSlots[slot].state = SPEECH_STATE_STOPPING;
        g_speechSlots[slot].stopCountdown = 4;
        osSendMesg(&g_speechSem, NULL, 0);
        break;
    }
}

u8 speech_player_stop(s32 id) {
    if (id != -1 && g_speechActive != 0) {
        s32 slot = speech_player_find_slot(id);
        if (slot != -1) {
            speech_player_stop_slot((u32)slot);
            return 1;
        }
    }
    return 0;
}

u8 speech_player_is_playing(s32 id) {
    if (g_speechActive != 0) {
        if ((id = speech_player_find_slot(id)) == -1) {
            return 0;
        }
        return g_speechSlots[id].state != 0;
    }
    return 0;
}

u8 speech_player_set_mix(s32 id, u8 vol, u8 pan, u8 span, u8 auxVol) {
    if (g_speechActive != 0) {
        s32 slot = speech_player_find_slot(id);
        if (slot != -1) {
            osRecvMesg(&g_speechSem, NULL, 1);
            if (g_speechSlots[slot].streamId != -1) {
                sndStreamMixParameter(g_speechSlots[slot].streamId, vol, pan, span, auxVol);
            }
            g_speechSlots[slot].pan = pan;
            g_speechSlots[slot].span = span;
            g_speechSlots[slot].vol = vol;
            osSendMesg(&g_speechSem, NULL, 0);
            return 1;
        }
    }
    return 0;
}

void speech_player_timer_tick(void) {
    s32 i;
    if (g_speechActive == 0) {
        return;
    }
    osRecvMesg(&g_speechSem, NULL, 1);
    g_speechTickStart = (u32)osGetTime();
    for (i = 0; i < 1; i++) {
        if (g_speechSlots[i].state != 0) {
            audio_stream_decode_pump(&g_speechSlots[i]);
            switch (g_speechSlots[i].state) {
            case SPEECH_STATE_STARTING:
                if (g_speechSlots[i].decState == 2) {
                    g_speechSlots[i].durationSec = ((f32)g_speechSlots[i].framesLeft * 160.0f) / (f32)g_speechSlots[i].rate;
                    g_speechSlots[i].samplesPlayed = 0;
                    g_speechSlots[i].state = SPEECH_STATE_PLAYING;
                    gsm_start_playback(&g_speechSlots[i]);
                    if ((g_speechSlots[i].streamId = sndStreamAlloc(
                        g_speechSlots[i].prio,
                        F5_PTR_GET(g_speechSlots[i].buffer, s16),
                        g_speechSlots[i].bufferSamples,
                        g_speechSlots[i].rate,
                        g_speechSlots[i].vol,
                        g_speechSlots[i].pan,
                        g_speechSlots[i].span,
                        g_speechSlots[i].auxVol,
                        (void *)speech_player_stream_callback,
                        (u32)i
                    )) == -1) {
                        gsm_finish(&g_speechSlots[i]);
                        g_speechSlots[i].state = SPEECH_STATE_IDLE;
                    }
                }
                break;
            case SPEECH_STATE_PLAYING:
                if (g_speechSlots[i].decState == 4) {
                    g_speechSlots[i].state = SPEECH_STATE_STOPPING;
                    g_speechSlots[i].stopCountdown = 4;
                }
                break;
            case SPEECH_STATE_STOPPING:
                if (g_speechSlots[i].stopCountdown == 0) {
                    g_speechSlots[i].state = SPEECH_STATE_IDLE;
                } else {
                    if (g_speechSlots[i].stopCountdown == 2) {
                        sndStreamFree(g_speechSlots[i].streamId);
                        g_speechSlots[i].streamId = -1;
                    }
                    g_speechSlots[i].stopCountdown--;
                }
                break;
            }
        }
    }
    g_speechTickEnd = (u32)osGetTime();
    g_speechTickElapsed = g_speechTickEnd - g_speechTickStart;
    osSendMesg(&g_speechSem, NULL, 0);
}

f32 speech_player_get_progress(s32 id, f32 *durationSec) {
    if (id != -1 && g_speechActive != 0) {
        if ((id = speech_player_find_slot(id)) != -1) {
            f32 t;
            osRecvMesg(&g_speechSem, NULL, 1);
            if (g_speechSlots[id].state == 2) {
                t = (f32)g_speechSlots[id].samplesPlayed / (f32)g_speechSlots[id].rate;
            } else {
                t = 0.0f;
            }
            *durationSec = g_speechSlots[id].durationSec;
            osSendMesg(&g_speechSem, NULL, 0);
            return t;
        }
    }
    return 0.0f;
}

u8 speech_player_set_bank(void *bank, s32 driveId) {
    if (g_speechActive != 0) {
        if (F5_PTR_GET(g_speechBankEntries, u32) != NULL && g_speechOwnsBank != 0) {
            heap_free(F5_PTR_GET(g_speechBankEntries, u32));
        }
        if ((F5_PTR_ADDR(bank) & 0xF0000000U) != 0x80000000U) {
            u32 *countBuf;
            g_speechBankRomBase = drive_handle_position_compute_forward_thunk((s32)F5_PTR_ADDR(bank));
            countBuf = (u32 *)heap_alloc(4, 8);
            if (countBuf == NULL) {
                return 0;
            }
            drive_ring_post_read(driveId, 0, (s32)F5_PTR_ADDR(bank), 0, 4, countBuf);
            g_speechBankCount = *countBuf;
            heap_free(countBuf);
            F5_PTR_SET(g_speechBankEntries, u32, (u32 *)heap_alloc(g_speechBankCount * 4, 0));
            if (F5_PTR_GET(g_speechBankEntries, u32) == NULL) {
                return 0;
            }
            drive_ring_post_read(driveId, 0, (s32)F5_PTR_ADDR(bank), 4, g_speechBankCount * 4, F5_PTR_GET(g_speechBankEntries, u32));
            g_speechOwnsBank = 1;
        } else {
            g_speechBankRomBase = F5_PTR_ADDR(bank);
            F5_PTR_SET(g_speechBankEntries, u32, (u32 *)((u8 *)bank + 4));
            g_speechBankCount = *(u32 *)bank;
            g_speechOwnsBank = 0;
        }
        return 1;
    }
    return 0;
}

void speech_player_init(void) {
    s32 i;
    F5_PTR_SET(g_speechBankEntries, u32, NULL);
    for (i = 0; i < 1; i++) {
        audio_stream_slot_init(&g_speechSlots[i], 0, NULL, 0, NULL);
        g_speechSlots[i].state = 0;
    }
    osCreateMesgQueue(&g_speechSem, g_speechSemBuf, 1);
    osSendMesg(&g_speechSem, NULL, 0);
    F5_PTR_SET(g_speechBuffer, s16, (s16 *)heap_alloc(sndStreamAllocLength(4320), 0));
    hal_AddHook((void *)speech_player_timer_tick);
    g_speechActive = 1;
    g_speechNextId = 0;
}

void speech_player_wait_all_idle(void) {
    s32 i;
    do {
        for (i = 0; i < 1; i++) {
            if (g_speechSlots[i].state != 0) {
                break;
            }
        }
    } while (i != 1);
}

void speech_player_exit(void) {
    s32 i;
    for (i = 0; i < 1; i++) {
        speech_player_stop_slot((u32)i);
    }
    {
        s32 j;
        do {
            for (j = 0; j < 1; j++) {
                if (g_speechSlots[j].state != 0) {
                    break;
                }
            }
        } while (j != 1);
    }
    g_speechActive = 0;
    hal_RemoveHook((void *)speech_player_timer_tick);
    if (F5_PTR_GET(g_speechBankEntries, u32) != NULL && g_speechOwnsBank != 0) {
        heap_free(F5_PTR_GET(g_speechBankEntries, u32));
    }
    heap_free(F5_PTR_GET(g_speechBuffer, s16));
}

u8 speech_player_stream_callback(s16 *buf1, u32 len1, s16 *buf2, u32 len2, u32 slot) {
    (void)buf1;
    (void)buf2;
    if (g_speechActive != 0) {
        consume_stream_counter_clamped_by_remaining(&g_speechSlots[slot], len1 + len2);
        g_speechSlots[slot].samplesPlayed += len1 + len2;
    }
    return 0;
}

void speech_player_dma_callback(s32 romAddr, u32 destAddr, s32 len, void *mq) {
    drive_dma_slot_request_then_remainder_pump(romAddr, F5_PTR(void, destAddr), len);
    osSendMesg(mq, NULL, 1);
}
