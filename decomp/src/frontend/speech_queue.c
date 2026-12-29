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

s32 SpeechQueue_Update(SpeechQueue *queue, f32 dt) {
    if (queue == NULL) {
        return 1;
    }
    if (queue->stopping == 1) {
        if (queue->handle != 0) {
            queue->fade += dt;
            if (queue->fade > 1.0f) {
                queue->fade = 1.0f;
            }
            speech_set_volume_scale(1.0f - queue->fade);
            if (queue->fade == 1.0f) {
                speech_stop_slot(queue->handle);
                return 1;
            }
            return 0;
        }
        heap_free(queue);
        return 1;
    }
    if (queue->active != 0) {
        if (queue->handle != 0) {
            if (!speech_is_slot_active(queue->handle)) {
                queue->handle = 0;
            }
        } else {
            queue->timer += dt;
            if (queue->timer > queue->delay) {
                queue->timer = 0.0f;
                queue->active = 0;
            }
        }
    } else {
        if (queue->idx == queue->count) {
            heap_free(queue);
            return 1;
        }
        queue->handle = speech_play_stream(queue->samples[queue->idx], queue->vol);
        queue->active = 1;
        queue->idx += 1;
    }
    return 0;
}

SpeechQueueInit *SpeechQueue_Create(u16 *samples, f32 delay, s8 vol) {
    u16 i;
    SpeechQueueInit *obj;

    obj = (SpeechQueueInit *)heap_alloc(0x24, 0);
    obj->vol = vol;
    obj->timerRaw = 0;
    obj->idx = 0;
    obj->handle = 0;
    obj->active = 0;
    obj->stopping = 0;
    obj->fadeRaw = 0;
    obj->delay = delay;
    speech_set_volume_scale(1.0f);
    for (i = 0; samples[i] != 0xFFFF; i++) {
        obj->samples[i] = samples[i];
    }
    obj->count = i;
    return obj;
}

void Scroller_RequestStop(SpeechQueue *queue) {
    queue->stopping = 1;
}
