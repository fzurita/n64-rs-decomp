/* Merged Pure-C TU: ovl1/frontend/speech_queue (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 delay;
    f32 timer;
    u16 samples[8];
    u16 count;
    u8 idx;
    u8 vol;
    u8 handle;
    u8 active;
    u8 stopping;
    u8 pad1F;
    f32 fade;
} SpeechQueue;
typedef struct {
    f32 delay;
    s32 timerRaw;
    u16 samples[8];
    s16 count;
    s8 idx;
    s8 vol;
    s8 handle;
    s8 active;
    s8 stopping;
    s8 pad1F;
    s32 fadeRaw;
} SpeechQueueInit;

extern void heap_free(void *);
extern u8 speech_play_stream(u16, u8);
extern void speech_set_volume_scale(f32);
extern u8 speech_is_slot_active(u8);
extern void speech_stop_slot(u32);
extern void *heap_alloc(s32, s32);

s32 SpeechQueue_Update(SpeechQueue *arg0, f32 arg1) {
    if (arg0 == NULL) {
        return 1;
    }
    if (arg0->stopping == 1) {
        if (arg0->handle != 0) {
            arg0->fade += arg1;
            if (arg0->fade > 1.0f) {
                arg0->fade = 1.0f;
            }
            speech_set_volume_scale(1.0f - arg0->fade);
            if (arg0->fade == 1.0f) {
                speech_stop_slot(arg0->handle);
                return 1;
            }
            return 0;
        }
        heap_free(arg0);
        return 1;
    }
    if (arg0->active != 0) {
        if (arg0->handle != 0) {
            if (!speech_is_slot_active(arg0->handle)) {
                arg0->handle = 0;
            }
        } else {
            arg0->timer += arg1;
            if (arg0->timer > arg0->delay) {
                arg0->timer = 0.0f;
                arg0->active = 0;
            }
        }
    } else {
        if (arg0->idx == arg0->count) {
            heap_free(arg0);
            return 1;
        }
        arg0->handle = speech_play_stream(arg0->samples[arg0->idx], arg0->vol);
        arg0->active = 1;
        arg0->idx += 1;
    }
    return 0;
}

SpeechQueueInit *SpeechQueue_Create(u16 *arg0, f32 arg1, s8 arg2) {
    u16 i;
    SpeechQueueInit *obj;

    obj = (SpeechQueueInit *)heap_alloc(0x24, 0);
    obj->vol = arg2;
    obj->timerRaw = 0;
    obj->idx = 0;
    obj->handle = 0;
    obj->active = 0;
    obj->stopping = 0;
    obj->fadeRaw = 0;
    obj->delay = arg1;
    speech_set_volume_scale(1.0f);
    for (i = 0; arg0[i] != 0xFFFF; i++) {
        obj->samples[i] = arg0[i];
    }
    obj->count = i;
    return obj;
}

void Scroller_RequestStop(SpeechQueue *arg0) {
    arg0->stopping = 1;
}
