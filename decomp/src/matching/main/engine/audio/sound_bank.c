/* Merged Pure-C TU: main/engine/audio/sound_bank (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { s32 id; void *ptr; } Song_8005ae00;
typedef struct { s32 id; void *data; } Song_8005afcc;
typedef struct { s32 id; char *name; } SongName_8005afcc;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    u8 pad0[0x2C];
    f32 f2C;
    f32 f30;
    u8 pad34[4];
    f32 f38;
    f32 f3C;
    u8 pad40[4];
    f32 f44;
    f32 f48;
    Vec3f pos;
} ListenerCam;
typedef struct { s32 id; void *ptr; } Song_8005b3b0;
typedef struct { s32 id; void *ptr; } Song_8005b468;

extern s32 g_sound_samp_handle;
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern s32 g_sound_listener;
extern SongName_8005afcc g_songNameTable[];
extern Vec3f g_listener_prev_pos;
extern Vec3f g_listener_vel;
extern u8 g_InFrontend;

extern void *Data_LoadResourceEx(void *, s32);
extern void audio_options_apply(void);
extern void sndVolume(s32, s32, s32);
extern s32 sndAddListener(s32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32, s32, s32);
extern void *heap_alloc(u32, s32);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern u8 drive_ring_post_read(s32, s32, s32, s32, u32, void *);
extern s32 sprintf(char *, const char *, ...);
extern f32 vec3_length(Vec3f *);
extern u32 sndUpdateListener(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, s32);
extern s32 sndRemoveEmitter();
extern s32 sndSilence();
extern s32 sndIsIdle();

void sound_bank_init(void) {
    extern s32 drive_ring_post_open(s32, s32, s32, void *, s32);
    extern void sndPushGroup(void *, s32, s32, void *, void *);
    extern Song_8005ae00 g_loaded_songs[16];
    extern void *g_sound_sdir_data;
    extern void *g_sound_pool_data;
    extern void *g_sound_proj_data;

    s32 i;
    s32 neg1 = -1;
    for (i = 15; i >= 0; i--) {
        g_loaded_songs[i].id = neg1;
    }
    g_sound_proj_data = Data_LoadResourceEx("sound/proj_SND", 0);
    g_sound_pool_data = Data_LoadResourceEx("sound/pool_SND", 0);
    g_sound_sdir_data = Data_LoadResourceEx("sound/sdir_SND", 0);
    g_sound_samp_handle = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, "sound/samp_SND", 0);
    sndPushGroup(g_sound_proj_data, 0x24, g_sound_samp_handle, g_sound_sdir_data, g_sound_pool_data);
    sndVolume(0, 0, 0xFE);
    sndVolume(0, 0, 0xFD);
    audio_options_apply();
}

void sound_listener_init(void) {
    extern s32 g_ViewCamera;
    extern f32 g_listener_dir;
    extern f32 g_listener_up;
    extern f32 g_listener_pos;

    (*(f32 *)(&g_listener_pos)) = (*(f32 *)((s8 *)(g_ViewCamera) + (0x4C)));
    (*(f32 *)((s8 *)(&g_listener_pos) + (4))) = (f32) (*(f32 *)((s8 *)(g_ViewCamera) + (0x50)));
    (*(f32 *)((s8 *)(&g_listener_pos) + (8))) = (f32) (*(f32 *)((s8 *)(g_ViewCamera) + (0x54)));
    (*(f32 *)(&g_listener_dir)) = (*(f32 *)((s8 *)(g_ViewCamera) + (0x30)));
    (*(f32 *)((s8 *)(&g_listener_dir) + (4))) = (f32) (*(f32 *)((s8 *)(g_ViewCamera) + (0x3C)));
    (*(f32 *)((s8 *)(&g_listener_dir) + (8))) = (f32) (*(f32 *)((s8 *)(g_ViewCamera) + (0x48)));
    (*(f32 *)(&g_listener_up)) = -(*(f32 *)((s8 *)(g_ViewCamera) + (0x2C)));
    (*(f32 *)((s8 *)(&g_listener_up) + (4))) = (f32) -(*(f32 *)((s8 *)(g_ViewCamera) + (0x38)));
    (*(f32 *)((s8 *)(&g_listener_up) + (8))) = (f32) -(*(f32 *)((s8 *)(g_ViewCamera) + (0x44)));
    sndAddListener(&g_sound_listener, &g_listener_pos, &g_listener_dir, &g_listener_dir, &g_listener_up, 2.0f, 2.0f, 50.0f, 0, 0x7F);
}

s32 sound_load_song_data(s32 thread, s32 songId) {
    extern s32 drive_ring_post_open(s32, s32, s32, char *, s32);
    extern Song_8005afcc g_loaded_songs[16];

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
                    sprintf(path, "sound/%s_SNG", g_songNameTable[n].name);
                    size = drive_entry_stored_size(g_data_drive, path);
                    g_loaded_songs[i].data = heap_alloc(size, 0);
                    res = drive_ring_post_open(thread, 0, g_data_drive, path, 0);
                    drive_ring_post_read(thread, 0, res, 0, size, g_loaded_songs[i].data);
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
    extern ListenerCam *g_ViewCamera;
    extern Vec3f g_listener_dir;
    extern Vec3f g_listener_up;
    extern Vec3f g_listener_pos;

    ListenerCam *cam = g_ViewCamera;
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
    g_listener_dir.x = cam->f30;
    g_listener_dir.y = cam->f3C;
    g_listener_dir.z = cam->f48;
    g_listener_up.x = -cam->f2C;
    g_listener_up.y = -cam->f38;
    g_listener_up.z = -cam->f44;
    sndUpdateListener(&g_sound_listener, &g_listener_pos, &g_listener_vel, &g_listener_dir, &g_listener_up, 0x7F);
}

void sound_listener_remove(void) {
    sndRemoveEmitter(&g_sound_listener);
}

void sound_bank_shutdown(void) {
    extern s32 heap_free();
    extern s32 g_sound_sdir_data;
    extern s32 g_sound_pool_data;
    extern s32 g_sound_proj_data;

    sndSilence();
    do {

    } while (!(sndIsIdle() & 0xFF));
    if (g_InFrontend == 0) {
        heap_free(g_sound_proj_data);
        heap_free(g_sound_pool_data);
        heap_free(g_sound_sdir_data);
    }
}

s32 Audio_PushGroup(u16 arg0) {
    extern s32 sndPushGroup();
    extern s32 g_sound_sdir_data;
    extern s32 g_sound_pool_data;
    extern s32 g_sound_proj_data;

    sndPushGroup(g_sound_proj_data, arg0, g_sound_samp_handle, g_sound_sdir_data, g_sound_pool_data);
    return 1;
}

void Audio_FreeSong(s32 arg0) {
    extern void heap_free(void *);
    extern Song_8005b3b0 g_loaded_songs[16];

    s32 i;
    if (arg0 == -1) {
        for (i = 0; i < 16; i++) {
            if (g_loaded_songs[i].id != -1) {
                heap_free(g_loaded_songs[i].ptr);
                g_loaded_songs[i].id = -1;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            if (g_loaded_songs[i].id == arg0) {
                heap_free(g_loaded_songs[i].ptr);
                g_loaded_songs[i].id = -1;
            }
        }
    }
}

void *sound_get_song_data(s32 arg0) {
    extern Song_8005b468 g_loaded_songs[16];

    s32 i;
    for (i = 0; i < 16; i++) {
        if (g_loaded_songs[i].id == arg0) {
            return g_loaded_songs[i].ptr;
        }
    }
    return NULL;
}
