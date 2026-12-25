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

extern char *D_800937c8[];
extern s32 D_801288cc;
extern s32 D_801294f0;
extern s32 D_8012a710;
extern s32 D_8012a714;
extern s16 D_8012a748;
extern u8 D_8012a810;
extern u8 D_8012a811;
extern u8 D_8012a812;
extern u8 D_8012a813;
extern f32 D_8012a818;
extern f32 D_8012a81c;
extern f32 D_8012a820;
extern f32 D_8012a824;
extern f32 D_8012a828;
extern u8 D_8012a82c;
extern u8 D_8012a82d;
extern u8 D_8012a82e;
extern u8 D_8012a82f;
extern u8 D_8012a740[];
extern s32 D_80121720;
extern u8 D_8012a749;
extern s32 D_800fe610;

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
    extern s32 D_8012a720[];

    f32 vol;
    u8 ret;
    s32 i;

    speech_player_init();
    D_8012a811 = 0;
    D_8012a810 = 0;
    D_8012a812 = 0x10;
    D_8012a813 = 0;
    D_8012a818 = 0.0f;
    D_8012a81c = 0.0f;
    D_8012a824 = (f32)(arg1 & 0xFF) / 127.0f;
    D_8012a820 = D_8012a824;
    D_8012a828 = 1.0f;
    if ((arg0 & 0xFF) == 0) {
        s32 h = drive_ring_post_open(D_801294f0, 0, D_801288cc, D_800937c8[0], 1);
        D_8012a710 = h;
        D_8012a714 = 0;
        ret = speech_player_set_bank(h, D_801294f0);
    } else {
        s32 h = asset_load_file(D_800937c8[arg0 & 0xFF]);
        D_8012a714 = h;
        ret = speech_player_set_bank(h, D_801294f0);
    }
    for (i = 0; i < 8; i++) {
        D_8012a720[i] = -1;
    }
    D_8012a748 = 0;
    D_8012a82f = 0;
    D_8012a82c = 0;
    D_8012a82d = 0;
    D_8012a82e = 0;
    return ret;
}

u8 speech_play_stream(u32 arg0, u8 arg1) {
    extern s16 D_800931e0[];
    extern s32 D_8012a720[];

    s32 res;

    if (arg0 < 0x2F4U) {
        u32 idx;
        D_8012a748 = (D_8012a748 + 1) % 8;
        idx = (u8)D_8012a748;
        if (D_8012a720[idx] != -1) {
            if (speech_player_is_playing(D_8012a720[idx])) {
                speech_player_stop(D_8012a720[idx]);
            }
            D_8012a720[idx] = -1;
        }
        res = speech_player_play(D_800931e0[arg0], 0, 0xFF, (u8)(u32)(D_8012a824 * (f32)arg1), 0x40, 0, 0);
        if (res != -1) {
            D_8012a720[D_8012a748] = res;
            D_8012a740[D_8012a748] = arg1;
            return (u8)D_8012a748 + 1;
        }
        return 0;
    }
    return 0;
}

static inline u8 is_playing(u8 id) {
    extern s32 D_8012a720[];

    if (id != 0 && D_8012a720[id - 1] != -1) {
        return speech_player_is_playing(D_8012a720[id - 1]);
    }
    return 0;
}

void speech_set_volume_scale(f32 arg0) {
    extern s32 D_8012a720[];

    u8 i;

    D_8012a828 = arg0;
    D_8012a824 = D_8012a820 * arg0;
    for (i = 1; i < 9; i++) {
        if (is_playing(i) == 1) {
            u8 vol = (u8)(D_8012a740[i - 1] * D_8012a824);
            if (D_8012a720[i - 1] != -1) {
                speech_player_set_mix(D_8012a720[i - 1], vol, 0x40, 0, 0);
            }
        }
    }
}

static inline void stop_slot(u32 slot) {
    extern s32 D_8012a720[];

    if (D_8012a720[slot & 0xFF] != -1) {
        if (speech_player_is_playing(D_8012a720[slot & 0xFF])) {
            speech_player_stop(D_8012a720[slot & 0xFF]);
        }
        D_8012a720[slot & 0xFF] = -1;
    }
}

static inline void stop_handle(u32 h) {
    h -= 1;
    if ((u8)h < 8) {
        stop_slot(h);
    }
}

void Speech_Queue(s32 arg0, u8 arg1, f32 arg2, s16 arg3) {
    extern QEntry_8005b934 D_8012a750[16];

    if ((arg0 < 0x2F4) && (D_8012a82e == 0) && ((D_8012a82c == 0) || (arg3 & 0x40)) && ((D_8012a812 == 0x10) || !(arg3 & 8)) && !(D_80121720 & 8) && (arg0 != 0x28C)) {
        if (arg3 & 0x10) {
            stop_handle(D_8012a813);
            D_8012a811 = 0;
            D_8012a810 = 0;
            D_8012a812 = 0x10;
            D_8012a813 = 0;
            D_8012a818 = 0.0f;
            D_8012a81c = 0.0f;
        }
        if (D_8012a812 != 0) {
            if (D_8012a812 == 0x10) {
                if (arg2 < 0.5f && D_8012a82f == 0 && (arg3 & 6)) {
                    arg2 = 0.5f;
                }
                D_8012a818 = arg2;
            }
            D_8012a750[D_8012a811].id = arg0;
            D_8012a750[D_8012a811].flags = arg3;
            D_8012a750[D_8012a811].vol = arg1;
            D_8012a750[D_8012a811].delay = arg2;
            D_8012a811 = (D_8012a811 + 1) % 16;
            D_8012a812 -= 1;
        }
        if (arg3 & 0x20) {
            D_8012a82c = 1;
        }
    }
}

void speech_queue_front(s32 arg0, s8 arg1, f32 arg2, s16 arg3) {
    extern QEntry_8005bb58 D_8012a750[16];

    if ((D_8012a82e == 0) && ((D_8012a82c == 0) || (arg3 & 0x40)) && ((D_8012a812 == 0x10) || !(arg3 & 8)) && !(D_80121720 & 8)) {
        if (arg3 & 0x10) {
            stop_handle(D_8012a813);
            D_8012a811 = 0;
            D_8012a810 = 0;
            D_8012a812 = 0x10;
            D_8012a813 = 0;
            D_8012a818 = 0.0f;
            D_8012a81c = 0.0f;
        }
        if (D_8012a812 != 0) {
            s32 head = (D_8012a810 + 15) % 16;
            if (arg2 < 0.5f && D_8012a82f == 0 && (arg3 & 6)) {
                arg2 = 0.5f;
            }
            D_8012a818 = arg2;
            D_8012a750[head].id = arg0;
            D_8012a750[head].flags = arg3;
            D_8012a750[head].vol = arg1;
            D_8012a750[head].delay = arg2;
            D_8012a810 = head;
            D_8012a812 -= 1;
        }
        if (arg3 & 0x20) {
            D_8012a82c = 1;
        }
    }
}

static inline u8 is_voice_playing(u8 slot) {
    extern s32 D_8012a720[];

    if (slot != 0 && D_8012a720[slot - 1] != -1) {
        return speech_player_is_playing(D_8012a720[slot - 1]);
    }
    return 0;
}

static inline void stop_voice(u8 slot) {
    extern s32 D_8012a720[];

    if (slot > 0 && slot <= 8) {
        u8 ch = slot - 1;
        if (D_8012a720[ch] != -1) {
            if (speech_player_is_playing(D_8012a720[ch])) {
                speech_player_stop(D_8012a720[ch]);
            }
            D_8012a720[ch] = -1;
        }
    }
}

void speech_update(f32 dt) {
    extern u16 D_800931e0[];
    extern s32 D_8012a720[];
    extern SpeechEntry D_8012a750[];
    extern u16 D_8012a814;

    if (D_8012a811 != D_8012a810 || D_8012a812 != 0x10) {
        if (!is_voice_playing(D_8012a813)) {
            if (D_8012a82d == 0 || (D_8012a81c <= 0.0f && (D_8012a750[D_8012a810].flags & 0x80))) {
                if (D_8012a818 <= 0.0f) {
                    D_8012a813 = speech_play_stream(D_8012a750[D_8012a810].id, D_8012a750[D_8012a810].vol);
                    D_8012a814 = D_8012a750[D_8012a810].id;
                    if ((D_8012a750[D_8012a810].flags & 1) && !(D_80121720 & 0x10)) {
                        Subtitles_Show(D_800931e0[D_8012a750[D_8012a810].id], D_8012a720[D_8012a813 - 1]);
                    }
                    D_8012a810 = (D_8012a810 + 1) % 16;
                    D_8012a812++;
                    if (D_8012a811 != D_8012a810) {
                        D_8012a818 = D_8012a750[D_8012a810].delay;
                    } else {
                        D_8012a818 = 0.0f;
                    }
                } else if (D_8012a82f == 0 && (D_8012a750[D_8012a810].flags & 6)) {
                    D_8012a818 -= dt;
                    if (D_8012a818 < 0.5f) {
                        sndPauseVolume(0x46, 0x258, 0xFD);
                        sndPauseVolume(0x5A, 0x258, 0xFE);
                        D_8012a82f = 1;
                    }
                } else {
                    D_8012a818 -= dt;
                    if (D_8012a818 < 0.0f) {
                        D_8012a818 = 0.0f;
                    }
                }
            }
        }
    } else if (D_8012a82f != 0) {
        if (!is_voice_playing(D_8012a813)) {
            D_8012a818 += dt;
            if (D_8012a818 >= 0.25f) {
                sndPauseVolume(0x7F, 0x12C, 0xFF);
                D_8012a82f = 0;
            }
        }
    }
    if (D_8012a81c > 0.0f) {
        D_8012a81c -= 2.0f * dt;
        if (D_8012a81c < 0.0f) {
            D_8012a81c = 0.0f;
            stop_voice(D_8012a813);
            Subtitles_Clear();
        }
        if (is_voice_playing(D_8012a813)) {
            u8 vol = (u8)((f32)D_8012a740[D_8012a813 - 1] * D_8012a824 * D_8012a81c);
            u8 s = D_8012a813;
            if (D_8012a720[s - 1] != -1) {
                speech_player_set_mix(D_8012a720[s - 1], vol, 0x40, 0, 0);
            }
        }
    }
}

void speech_stop_and_lock(void) {
    stop_handle(D_8012a813);
    D_8012a811 = 0;
    D_8012a810 = 0;
    D_8012a812 = 0x10;
    D_8012a813 = 0;
    D_8012a818 = 0.0f;
    D_8012a81c = 0.0f;
    D_8012a82e = 1;
}

s32 speech_shutdown(void) {
    speech_player_exit();
    if (D_8012a714 != 0) {
        heap_free(D_8012a714);
    } else {
        gsys_UnloadResource(D_801294f0, D_8012a710);
    }
    return 1;
}

static inline void reset_q(void) {
    D_8012a811 = 0;
    D_8012a810 = 0;
    D_8012a812 = 16;
    D_8012a813 = 0;
    D_8012a818 = 0.0f;
    D_8012a81c = 0.0f;
}

void speech_fade_out_and_lock(void) {
    u8 cur = D_8012a813;
    reset_q();
    D_8012a813 = cur;
    D_8012a81c = 1.0f;
    D_8012a82c = 1;
}

void speech_resume(void) {
    D_8012a82c = 0;
    D_8012a82e = 0;
}

void speech_pause(void) {
    D_8012a82d = 1;
    D_8012a81c = 1.0f;
}

void Speech_EndHold(void) {
    D_8012a82d = 0;
}

s32 speech_get_current_remaining(f32 *arg0) {
    extern s32 D_8012a720[];
    extern s16 D_8012a814;

    u8 playing;
    u8 idx = D_8012a813;
    if (idx == 0) {
        playing = 0;
    } else {
        s32 ch = D_8012a720[(s32)idx - 1];
        if (ch != -1) {
            playing = speech_player_is_playing(ch);
        } else {
            playing = 0;
        }
    }
    if (playing) {
        if (arg0 != NULL) {
            f32 dur;
            f32 pos = speech_player_get_progress(D_8012a720[(s32)D_8012a813 - 1], &dur);
            *arg0 = dur - pos;
        }
        return (u16)D_8012a814;
    }
    return -1;
}

s32 speech_is_idle(void) {
    extern s32 D_8012a720[];

    if (D_8012a811 == D_8012a810) {
        u8 playing;
        u8 idx = D_8012a813;
        if (idx == 0) {
            playing = 0;
        } else {
            s32 ch = D_8012a720[(s32)idx - 1];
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
    D_8012a820 = (f32)(s32)(arg0 & 0xFF) / 127.0f;
    speech_set_volume_scale(D_8012a828);
}

s32 speech_is_slot_active(u8 arg0) {
    extern s32 D_8012a720[];

    if (arg0 != 0) {
        s32 ch = D_8012a720[(s32)arg0 - 1];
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
    extern s32 D_8012a720[8];

    u8 i;
    for (i = 0; i < 8; i++) {
        if (D_8012a720[i] != -1) {
            if (speech_player_is_playing(D_8012a720[i])) {
                speech_player_stop(D_8012a720[i]);
            }
            D_8012a720[i] = -1;
        }
    }
    D_8012a748 = 0;
}

void Speech_StopLast(void) {
    extern s32 D_8012a720[];

    u32 idx = D_8012a749;
    if (D_8012a720[idx] != -1) {
        if (speech_player_is_playing(D_8012a720[idx])) {
            speech_player_stop(D_8012a720[idx]);
        }
        D_8012a720[idx] = -1;
    }
    D_8012a748--;
    if (D_8012a748 < 0) {
        D_8012a748 += 8;
    }
}

void Speech_QueueIfIdle(s32 arg0, u8 arg1, f32 arg2, u8 arg3) {
    if ((D_800fe610 == 0) && ((arg3 == 0) || (D_8012a812 == 0x10))) {
        Speech_Queue(arg0, arg1, arg2, (arg3 != 0) ? 8 : 0);
    }
}
