/* Merged Pure-C TU: main/engine/sys/speech_mgr (20 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { f32 delay; s16 id; s16 flags; s8 vol; u8 pad[3]; } QEntry_8005b934;
typedef struct { f32 delay; s16 id; s16 flags; s8 vol; u8 pad[3]; } QEntry_8005bb58;
typedef struct {
    f32 delay;
    u16 id;
    u16 flags;
    u8 vol;
    u8 pad09[3];
} SpeechEntry;

extern char *k_speech_bank_paths[];
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern s32 g_speech_drive_handle;
extern s32 SpeechRAM;
extern s16 g_speech_next_slot;
extern u8 g_speech_q_head;
extern u8 g_speech_q_tail;
extern u8 g_speech_q_free;
extern u8 g_speech_active_slot;
extern f32 g_speech_delay_timer;
extern f32 g_speech_fade_timer;
extern f32 g_speech_master_vol;
extern f32 g_speech_eff_vol;
extern f32 g_speech_vol_scale;
extern u8 g_speech_locked;
extern u8 g_speech_paused;
extern u8 g_speech_disabled;
extern u8 g_speech_ducking_active;
extern u8 g_speech_slot_vols[];
extern s32 g_GameInfoFlags;
extern u8 g_speech_next_slot_lo;
extern s32 g_LoopMode;

extern s32 drive_ring_post_open(s32, s32, s32, char *, s32);
extern s32 asset_load_file(char *);
extern u8 speech_player_set_bank(s32, s32);
extern void speech_player_init(void);
extern s32 speech_player_play(s16, s32, s32, u8, s32, s32, s32);
extern void speech_player_stop(s32);
extern u8 speech_player_is_playing(s32);
extern void speech_player_set_mix(s32, u8, s32, s32, s32);
extern void Subtitles_Show(u16, s32);
extern void Subtitles_Clear(void);
extern void sndPauseVolume(s32, s32, s32);
extern s32 heap_free();
extern s32 gsys_UnloadResource();
extern s32 speech_player_exit();
extern f32 speech_player_get_progress(s32, f32 *);

u8 Speech_Init(s32 arg0, s32 arg1) {
    extern s32 g_speech_stream_ids[];

    f32 vol;
    u8 ret;
    s32 i;

    speech_player_init();
    g_speech_q_tail = 0;
    g_speech_q_head = 0;
    g_speech_q_free = 0x10;
    g_speech_active_slot = 0;
    g_speech_delay_timer = 0.0f;
    g_speech_fade_timer = 0.0f;
    g_speech_eff_vol = (f32)(arg1 & 0xFF) / 127.0f;
    g_speech_master_vol = g_speech_eff_vol;
    g_speech_vol_scale = 1.0f;
    if ((arg0 & 0xFF) == 0) {
        s32 h = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, k_speech_bank_paths[0], 1);
        g_speech_drive_handle = h;
        SpeechRAM = 0;
        ret = speech_player_set_bank(h, g_GameThreadId);
    } else {
        s32 h = asset_load_file(k_speech_bank_paths[arg0 & 0xFF]);
        SpeechRAM = h;
        ret = speech_player_set_bank(h, g_GameThreadId);
    }
    for (i = 0; i < 8; i++) {
        g_speech_stream_ids[i] = -1;
    }
    g_speech_next_slot = 0;
    g_speech_ducking_active = 0;
    g_speech_locked = 0;
    g_speech_paused = 0;
    g_speech_disabled = 0;
    return ret;
}

u8 speech_play_stream(u32 arg0, u8 arg1) {
    extern s16 g_speechSampleMap[];
    extern s32 g_speech_stream_ids[];

    s32 res;

    if (arg0 < 0x2F4U) {
        u32 idx;
        g_speech_next_slot = (g_speech_next_slot + 1) % 8;
        idx = (u8)g_speech_next_slot;
        if (g_speech_stream_ids[idx] != -1) {
            if (speech_player_is_playing(g_speech_stream_ids[idx])) {
                speech_player_stop(g_speech_stream_ids[idx]);
            }
            g_speech_stream_ids[idx] = -1;
        }
        res = speech_player_play(g_speechSampleMap[arg0], 0, 0xFF, (u8)(u32)(g_speech_eff_vol * (f32)arg1), 0x40, 0, 0);
        if (res != -1) {
            g_speech_stream_ids[g_speech_next_slot] = res;
            g_speech_slot_vols[g_speech_next_slot] = arg1;
            return (u8)g_speech_next_slot + 1;
        }
        return 0;
    }
    return 0;
}

static inline u8 is_playing(u8 id) {
    extern s32 g_speech_stream_ids[];

    if (id != 0 && g_speech_stream_ids[id - 1] != -1) {
        return speech_player_is_playing(g_speech_stream_ids[id - 1]);
    }
    return 0;
}

void speech_set_volume_scale(f32 arg0) {
    extern s32 g_speech_stream_ids[];

    u8 i;

    g_speech_vol_scale = arg0;
    g_speech_eff_vol = g_speech_master_vol * arg0;
    for (i = 1; i < 9; i++) {
        if (is_playing(i) == 1) {
            u8 vol = (u8)(g_speech_slot_vols[i - 1] * g_speech_eff_vol);
            if (g_speech_stream_ids[i - 1] != -1) {
                speech_player_set_mix(g_speech_stream_ids[i - 1], vol, 0x40, 0, 0);
            }
        }
    }
}

static inline void stop_slot(u32 slot) {
    extern s32 g_speech_stream_ids[];

    if (g_speech_stream_ids[slot & 0xFF] != -1) {
        if (speech_player_is_playing(g_speech_stream_ids[slot & 0xFF])) {
            speech_player_stop(g_speech_stream_ids[slot & 0xFF]);
        }
        g_speech_stream_ids[slot & 0xFF] = -1;
    }
}

static inline void stop_handle(u32 h) {
    h -= 1;
    if ((u8)h < 8) {
        stop_slot(h);
    }
}

void Speech_Queue(s32 arg0, u8 arg1, f32 arg2, s16 arg3) {
    extern QEntry_8005b934 g_speech_queue[16];

    if ((arg0 < 0x2F4) && (g_speech_disabled == 0) && ((g_speech_locked == 0) || (arg3 & 0x40)) && ((g_speech_q_free == 0x10) || !(arg3 & 8)) && !(g_GameInfoFlags & 8) && (arg0 != 0x28C)) {
        if (arg3 & 0x10) {
            stop_handle(g_speech_active_slot);
            g_speech_q_tail = 0;
            g_speech_q_head = 0;
            g_speech_q_free = 0x10;
            g_speech_active_slot = 0;
            g_speech_delay_timer = 0.0f;
            g_speech_fade_timer = 0.0f;
        }
        if (g_speech_q_free != 0) {
            if (g_speech_q_free == 0x10) {
                if (arg2 < 0.5f && g_speech_ducking_active == 0 && (arg3 & 6)) {
                    arg2 = 0.5f;
                }
                g_speech_delay_timer = arg2;
            }
            g_speech_queue[g_speech_q_tail].id = arg0;
            g_speech_queue[g_speech_q_tail].flags = arg3;
            g_speech_queue[g_speech_q_tail].vol = arg1;
            g_speech_queue[g_speech_q_tail].delay = arg2;
            g_speech_q_tail = (g_speech_q_tail + 1) % 16;
            g_speech_q_free -= 1;
        }
        if (arg3 & 0x20) {
            g_speech_locked = 1;
        }
    }
}

void speech_queue_front(s32 arg0, s8 arg1, f32 arg2, s16 arg3) {
    extern QEntry_8005bb58 g_speech_queue[16];

    if ((g_speech_disabled == 0) && ((g_speech_locked == 0) || (arg3 & 0x40)) && ((g_speech_q_free == 0x10) || !(arg3 & 8)) && !(g_GameInfoFlags & 8)) {
        if (arg3 & 0x10) {
            stop_handle(g_speech_active_slot);
            g_speech_q_tail = 0;
            g_speech_q_head = 0;
            g_speech_q_free = 0x10;
            g_speech_active_slot = 0;
            g_speech_delay_timer = 0.0f;
            g_speech_fade_timer = 0.0f;
        }
        if (g_speech_q_free != 0) {
            s32 head = (g_speech_q_head + 15) % 16;
            if (arg2 < 0.5f && g_speech_ducking_active == 0 && (arg3 & 6)) {
                arg2 = 0.5f;
            }
            g_speech_delay_timer = arg2;
            g_speech_queue[head].id = arg0;
            g_speech_queue[head].flags = arg3;
            g_speech_queue[head].vol = arg1;
            g_speech_queue[head].delay = arg2;
            g_speech_q_head = head;
            g_speech_q_free -= 1;
        }
        if (arg3 & 0x20) {
            g_speech_locked = 1;
        }
    }
}

static inline u8 is_voice_playing(u8 slot) {
    extern s32 g_speech_stream_ids[];

    if (slot != 0 && g_speech_stream_ids[slot - 1] != -1) {
        return speech_player_is_playing(g_speech_stream_ids[slot - 1]);
    }
    return 0;
}

static inline void stop_voice(u8 slot) {
    extern s32 g_speech_stream_ids[];

    if (slot > 0 && slot <= 8) {
        u8 ch = slot - 1;
        if (g_speech_stream_ids[ch] != -1) {
            if (speech_player_is_playing(g_speech_stream_ids[ch])) {
                speech_player_stop(g_speech_stream_ids[ch]);
            }
            g_speech_stream_ids[ch] = -1;
        }
    }
}

void speech_update(f32 dt) {
    extern u16 g_speechSampleMap[];
    extern s32 g_speech_stream_ids[];
    extern SpeechEntry g_speech_queue[];
    extern u16 g_speech_active_id;

    if (g_speech_q_tail != g_speech_q_head || g_speech_q_free != 0x10) {
        if (!is_voice_playing(g_speech_active_slot)) {
            if (g_speech_paused == 0 || (g_speech_fade_timer <= 0.0f && (g_speech_queue[g_speech_q_head].flags & 0x80))) {
                if (g_speech_delay_timer <= 0.0f) {
                    g_speech_active_slot = speech_play_stream(g_speech_queue[g_speech_q_head].id, g_speech_queue[g_speech_q_head].vol);
                    g_speech_active_id = g_speech_queue[g_speech_q_head].id;
                    if ((g_speech_queue[g_speech_q_head].flags & 1) && !(g_GameInfoFlags & 0x10)) {
                        Subtitles_Show(g_speechSampleMap[g_speech_queue[g_speech_q_head].id], g_speech_stream_ids[g_speech_active_slot - 1]);
                    }
                    g_speech_q_head = (g_speech_q_head + 1) % 16;
                    g_speech_q_free++;
                    if (g_speech_q_tail != g_speech_q_head) {
                        g_speech_delay_timer = g_speech_queue[g_speech_q_head].delay;
                    } else {
                        g_speech_delay_timer = 0.0f;
                    }
                } else if (g_speech_ducking_active == 0 && (g_speech_queue[g_speech_q_head].flags & 6)) {
                    g_speech_delay_timer -= dt;
                    if (g_speech_delay_timer < 0.5f) {
                        sndPauseVolume(0x46, 0x258, 0xFD);
                        sndPauseVolume(0x5A, 0x258, 0xFE);
                        g_speech_ducking_active = 1;
                    }
                } else {
                    g_speech_delay_timer -= dt;
                    if (g_speech_delay_timer < 0.0f) {
                        g_speech_delay_timer = 0.0f;
                    }
                }
            }
        }
    } else if (g_speech_ducking_active != 0) {
        if (!is_voice_playing(g_speech_active_slot)) {
            g_speech_delay_timer += dt;
            if (g_speech_delay_timer >= 0.25f) {
                sndPauseVolume(0x7F, 0x12C, 0xFF);
                g_speech_ducking_active = 0;
            }
        }
    }
    if (g_speech_fade_timer > 0.0f) {
        g_speech_fade_timer -= 2.0f * dt;
        if (g_speech_fade_timer < 0.0f) {
            g_speech_fade_timer = 0.0f;
            stop_voice(g_speech_active_slot);
            Subtitles_Clear();
        }
        if (is_voice_playing(g_speech_active_slot)) {
            u8 vol = (u8)((f32)g_speech_slot_vols[g_speech_active_slot - 1] * g_speech_eff_vol * g_speech_fade_timer);
            u8 s = g_speech_active_slot;
            if (g_speech_stream_ids[s - 1] != -1) {
                speech_player_set_mix(g_speech_stream_ids[s - 1], vol, 0x40, 0, 0);
            }
        }
    }
}

void speech_stop_and_lock(void) {
    stop_handle(g_speech_active_slot);
    g_speech_q_tail = 0;
    g_speech_q_head = 0;
    g_speech_q_free = 0x10;
    g_speech_active_slot = 0;
    g_speech_delay_timer = 0.0f;
    g_speech_fade_timer = 0.0f;
    g_speech_disabled = 1;
}

s32 speech_shutdown(void) {
    speech_player_exit();
    if (SpeechRAM != 0) {
        heap_free(SpeechRAM);
    } else {
        gsys_UnloadResource(g_GameThreadId, g_speech_drive_handle);
    }
    return 1;
}

static inline void reset_q(void) {
    g_speech_q_tail = 0;
    g_speech_q_head = 0;
    g_speech_q_free = 16;
    g_speech_active_slot = 0;
    g_speech_delay_timer = 0.0f;
    g_speech_fade_timer = 0.0f;
}

void speech_fade_out_and_lock(void) {
    u8 cur = g_speech_active_slot;
    reset_q();
    g_speech_active_slot = cur;
    g_speech_fade_timer = 1.0f;
    g_speech_locked = 1;
}

void speech_resume(void) {
    g_speech_locked = 0;
    g_speech_disabled = 0;
}

void speech_pause(void) {
    g_speech_paused = 1;
    g_speech_fade_timer = 1.0f;
}

void Speech_EndHold(void) {
    g_speech_paused = 0;
}

s32 speech_get_current_remaining(f32 *arg0) {
    extern s32 g_speech_stream_ids[];
    extern s16 g_speech_active_id;

    u8 playing;
    u8 idx = g_speech_active_slot;
    if (idx == 0) {
        playing = 0;
    } else {
        s32 ch = g_speech_stream_ids[(s32)idx - 1];
        if (ch != -1) {
            playing = speech_player_is_playing(ch);
        } else {
            playing = 0;
        }
    }
    if (playing) {
        if (arg0 != NULL) {
            f32 dur;
            f32 pos = speech_player_get_progress(g_speech_stream_ids[(s32)g_speech_active_slot - 1], &dur);
            *arg0 = dur - pos;
        }
        return (u16)g_speech_active_id;
    }
    return -1;
}

s32 speech_is_idle(void) {
    extern s32 g_speech_stream_ids[];

    if (g_speech_q_tail == g_speech_q_head) {
        u8 playing;
        u8 idx = g_speech_active_slot;
        if (idx == 0) {
            playing = 0;
        } else {
            s32 ch = g_speech_stream_ids[(s32)idx - 1];
            if (ch != -1) {
                playing = speech_player_is_playing(ch);
            } else {
                playing = 0;
            }
        }
        if (!playing) {
            return 1;
        }
    }
    return 0;
}

void speech_set_master_volume(u32 arg0) {
    g_speech_master_vol = (f32)(s32)(arg0 & 0xFF) / 127.0f;
    speech_set_volume_scale(g_speech_vol_scale);
}

s32 speech_is_slot_active(u8 arg0) {
    extern s32 g_speech_stream_ids[];

    if (arg0 != 0) {
        s32 ch = g_speech_stream_ids[(s32)arg0 - 1];
        if (ch != -1) {
            return speech_player_is_playing(ch);
        }
    }
    return 0;
}

void speech_stop_slot(u32 arg0) {
    arg0 -= 1;
    if ((u8)arg0 < 8) {
        stop_slot(arg0);
    }
}

void Speech_StopAll(void) {
    extern s32 g_speech_stream_ids[8];

    u8 i;
    for (i = 0; i < 8; i++) {
        if (g_speech_stream_ids[i] != -1) {
            if (speech_player_is_playing(g_speech_stream_ids[i])) {
                speech_player_stop(g_speech_stream_ids[i]);
            }
            g_speech_stream_ids[i] = -1;
        }
    }
    g_speech_next_slot = 0;
}

void Speech_StopLast(void) {
    extern s32 g_speech_stream_ids[];

    u32 idx = g_speech_next_slot_lo;
    if (g_speech_stream_ids[idx] != -1) {
        if (speech_player_is_playing(g_speech_stream_ids[idx])) {
            speech_player_stop(g_speech_stream_ids[idx]);
        }
        g_speech_stream_ids[idx] = -1;
    }
    g_speech_next_slot--;
    if (g_speech_next_slot < 0) {
        g_speech_next_slot += 8;
    }
}

void Speech_QueueIfIdle(s32 arg0, u8 arg1, f32 arg2, u8 arg3) {
    if ((g_LoopMode == 0) && ((arg3 == 0) || (g_speech_q_free == 0x10))) {
        Speech_Queue(arg0, arg1, arg2, (arg3 != 0) ? 8 : 0);
    }
}
