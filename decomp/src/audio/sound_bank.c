/* Merged Pure-C TU: main/engine/audio/sound_bank (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"

typedef struct { s32 id; F5_PTR_CELL(void) data; } LoadedSongSlot;
typedef struct { s32 id; F5_PTR_CELL(char) name; } SongNameEntry;
typedef struct {
    CamMode header;
    u8 pad08[0x20];
    f32 rightX;
    f32 downX;
    f32 dirX;
    f32 rightY;
    f32 downY;
    f32 dirY;
    f32 rightZ;
    f32 downZ;
    f32 dirZ;
    Vec3f pos;
} ListenerCam;

extern s32 g_sound_samp_handle;
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern s32 g_sound_listener;
extern SongNameEntry g_songNameTable[];
extern Vec3f g_listener_prev_pos;
extern Vec3f g_listener_vel;
extern u8 g_InFrontend;
extern F5_PTR_CELL(void) g_sound_sdir_data;
extern F5_PTR_CELL(void) g_sound_pool_data;
extern F5_PTR_CELL(void) g_sound_proj_data;
extern F5_PTR_CELL(ListenerCam) g_ViewCamera;
extern Vec3f g_listener_dir;
extern Vec3f g_listener_up;
extern Vec3f g_listener_pos;

extern void *Data_LoadResourceEx(void *, s32);
extern void audio_options_apply(void);
extern void sndVolume(s32, s32, s32);
extern s32 sndAddListener(s32 *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, f32, f32, s32, s32);
extern void *heap_alloc(u32, s32);
extern void heap_free(void *);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern s32 sprintf(char *, const char *, ...);
extern f32 vec3_length(Vec3f *);
extern u8 sndPushGroup(void *, u16, void *, void *, void *);
extern u32 sndUpdateListener(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, s32);
extern s32 sndRemoveEmitter(void *);
extern void sndSilence(void);
extern s32 sndIsIdle(void);

extern LoadedSongSlot g_loaded_songs[16];

void sound_bank_init(void) {
    s32 i;
    s32 neg1 = -1;
    for (i = 15; i >= 0; i--) {
        g_loaded_songs[i].id = neg1;
    }
    F5_PTR_SET(g_sound_proj_data, void, Data_LoadResourceEx("sound/proj_SND", 0));
    F5_PTR_SET(g_sound_pool_data, void, Data_LoadResourceEx("sound/pool_SND", 0));
    F5_PTR_SET(g_sound_sdir_data, void, Data_LoadResourceEx("sound/sdir_SND", 0));
    g_sound_samp_handle = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, "sound/samp_SND", 0);
    sndPushGroup(F5_PTR_GET(g_sound_proj_data, void), 0x24, F5_PTR(void, g_sound_samp_handle), F5_PTR_GET(g_sound_sdir_data, void), F5_PTR_GET(g_sound_pool_data, void));
    sndVolume(0, 0, 0xFE);
    sndVolume(0, 0, 0xFD);
    audio_options_apply();
}

void sound_listener_init(void) {
    g_listener_pos.x = F5_PTR_GET(g_ViewCamera, ListenerCam)->pos.x;
    g_listener_pos.y = F5_PTR_GET(g_ViewCamera, ListenerCam)->pos.y;
    g_listener_pos.z = F5_PTR_GET(g_ViewCamera, ListenerCam)->pos.z;
    g_listener_dir.x = F5_PTR_GET(g_ViewCamera, ListenerCam)->dirX;
    g_listener_dir.y = F5_PTR_GET(g_ViewCamera, ListenerCam)->dirY;
    g_listener_dir.z = F5_PTR_GET(g_ViewCamera, ListenerCam)->dirZ;
    g_listener_up.x = -F5_PTR_GET(g_ViewCamera, ListenerCam)->downX;
    g_listener_up.y = -F5_PTR_GET(g_ViewCamera, ListenerCam)->downY;
    g_listener_up.z = -F5_PTR_GET(g_ViewCamera, ListenerCam)->downZ;
    sndAddListener(&g_sound_listener, &g_listener_pos, &g_listener_dir, &g_listener_dir, &g_listener_up, 2.0f, 2.0f, 50.0f, 0, 0x7F);
}

s32 sound_load_song_data(s32 thread, s32 songId) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (g_loaded_songs[i].id == songId) {
            return 1;
        }
    }
    for (i = 0; i < 16; i++) {
        if (g_loaded_songs[i].id == -1) {
            s32 n;
            for (n = 0; g_songNameTable[n].id != -1; n++) {
                if (g_songNameTable[n].id == songId) {
                    char path[40];
                    u32 size;
                    s32 res;
                    sprintf(path, "sound/%s_SNG", F5_PTR_GET(g_songNameTable[n].name, char));
                    size = drive_entry_stored_size(g_data_drive, path);
                    F5_PTR_SET(g_loaded_songs[i].data, void, heap_alloc(size, 0));
                    res = drive_ring_post_open(thread, 0, g_data_drive, path, 0);
                    drive_ring_post_read(thread, 0, res, 0, size, F5_PTR_GET(g_loaded_songs[i].data, void));
                    gsys_UnloadResource(thread, res);
                    g_loaded_songs[i].id = songId;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void sound_listener_update(f32 dt) {
    ListenerCam *cam = F5_PTR_GET(g_ViewCamera, ListenerCam);
    f32 spd;
    f32 scale;

    g_listener_pos.x = cam->pos.x;
    g_listener_pos.y = cam->pos.y;
    g_listener_pos.z = cam->pos.z;
    if (dt > 0.0f) {
        g_listener_vel.x = (g_listener_pos.x - g_listener_prev_pos.x) / dt;
        g_listener_vel.y = (g_listener_pos.y - g_listener_prev_pos.y) / dt;
        g_listener_vel.z = (g_listener_pos.z - g_listener_prev_pos.z) / dt;
    } else {
        g_listener_vel.z = 0.0f;
        g_listener_vel.y = 0.0f;
        g_listener_vel.x = 0.0f;
    }
    spd = vec3_length(&g_listener_vel);
    if (spd > 37.5f) {
        spd /= 0.75f;
        scale = 50.0f / spd;
        g_listener_vel.x *= scale;
        g_listener_vel.y *= scale;
        g_listener_vel.z *= scale;
    }
    g_listener_prev_pos = g_listener_pos;
    g_listener_dir.x = cam->dirX;
    g_listener_dir.y = cam->dirY;
    g_listener_dir.z = cam->dirZ;
    g_listener_up.x = -cam->downX;
    g_listener_up.y = -cam->downY;
    g_listener_up.z = -cam->downZ;
    sndUpdateListener(&g_sound_listener, &g_listener_pos, &g_listener_vel, &g_listener_dir, &g_listener_up, 0x7F);
}

void sound_listener_remove(void) {
    sndRemoveEmitter(&g_sound_listener);
}

void sound_bank_shutdown(void) {
    sndSilence();
    do {

    } while (!(sndIsIdle() & 0xFF));
    if (g_InFrontend == 0) {
        heap_free(F5_PTR_GET(g_sound_proj_data, void));
        heap_free(F5_PTR_GET(g_sound_pool_data, void));
        heap_free(F5_PTR_GET(g_sound_sdir_data, void));
    }
}

s32 Audio_PushGroup(u16 groupId) {
    sndPushGroup(F5_PTR_GET(g_sound_proj_data, void), groupId, F5_PTR(void, g_sound_samp_handle), F5_PTR_GET(g_sound_sdir_data, void), F5_PTR_GET(g_sound_pool_data, void));
    return 1;
}

void Audio_FreeSong(s32 songId) {
    s32 i;
    if (songId == -1) {
        for (i = 0; i < 16; i++) {
            if (g_loaded_songs[i].id != -1) {
                heap_free(F5_PTR_GET(g_loaded_songs[i].data, void));
                g_loaded_songs[i].id = -1;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            if (g_loaded_songs[i].id == songId) {
                heap_free(F5_PTR_GET(g_loaded_songs[i].data, void));
                g_loaded_songs[i].id = -1;
            }
        }
    }
}

void *sound_get_song_data(s32 songId) {

    s32 i;
    for (i = 0; i < 16; i++) {
        if (g_loaded_songs[i].id == songId) {
            return F5_PTR_GET(g_loaded_songs[i].data, void);
        }
    }
    return NULL;
}
