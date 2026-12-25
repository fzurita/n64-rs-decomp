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

extern s32 D_80092ed0;
extern s32 D_801288cc;
extern s32 D_801294f0;
extern s32 D_8012a620;
extern SongName_8005afcc D_80092ed4[];
extern Vec3f D_8012a6b0;
extern Vec3f D_8012a6c0;
extern u8 D_80121709;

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
    extern Song_8005ae00 D_8012a5a0[16];
    extern void *D_8012a6ec;
    extern void *D_8012a6f0;
    extern void *D_8012a6f4;

    s32 i;
    s32 neg1 = -1;
    for (i = 15; i >= 0; i--) {
        D_8012a5a0[i].id = neg1;
    }
    D_8012a6f4 = Data_LoadResourceEx("sound/proj_SND", 0);
    D_8012a6f0 = Data_LoadResourceEx("sound/pool_SND", 0);
    D_8012a6ec = Data_LoadResourceEx("sound/sdir_SND", 0);
    D_80092ed0 = drive_ring_post_open(D_801294f0, 0, D_801288cc, "sound/samp_SND", 0);
    sndPushGroup(D_8012a6f4, 0x24, D_80092ed0, D_8012a6ec, D_8012a6f0);
    sndVolume(0, 0, 0xFE);
    sndVolume(0, 0, 0xFD);
    audio_options_apply();
}

void sound_listener_init(void) {
    extern s32 D_801298ec;
    extern f32 D_8012a6d0;
    extern f32 D_8012a6e0;
    extern f32 D_8012a6f8;

    (*(f32 *)(&D_8012a6f8)) = (*(f32 *)((s8 *)(D_801298ec) + (0x4C)));
    (*(f32 *)((s8 *)(&D_8012a6f8) + (4))) = (f32) (*(f32 *)((s8 *)(D_801298ec) + (0x50)));
    (*(f32 *)((s8 *)(&D_8012a6f8) + (8))) = (f32) (*(f32 *)((s8 *)(D_801298ec) + (0x54)));
    (*(f32 *)(&D_8012a6d0)) = (*(f32 *)((s8 *)(D_801298ec) + (0x30)));
    (*(f32 *)((s8 *)(&D_8012a6d0) + (4))) = (f32) (*(f32 *)((s8 *)(D_801298ec) + (0x3C)));
    (*(f32 *)((s8 *)(&D_8012a6d0) + (8))) = (f32) (*(f32 *)((s8 *)(D_801298ec) + (0x48)));
    (*(f32 *)(&D_8012a6e0)) = -(*(f32 *)((s8 *)(D_801298ec) + (0x2C)));
    (*(f32 *)((s8 *)(&D_8012a6e0) + (4))) = (f32) -(*(f32 *)((s8 *)(D_801298ec) + (0x38)));
    (*(f32 *)((s8 *)(&D_8012a6e0) + (8))) = (f32) -(*(f32 *)((s8 *)(D_801298ec) + (0x44)));
    sndAddListener(&D_8012a620, &D_8012a6f8, &D_8012a6d0, &D_8012a6d0, &D_8012a6e0, 2.0f, 2.0f, 50.0f, 0, 0x7F);
}

s32 sound_load_song_data(s32 thread, s32 songId) {
    extern s32 drive_ring_post_open(s32, s32, s32, char *, s32);
    extern Song_8005afcc D_8012a5a0[16];

    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_8012a5a0[i].id == songId) {
            return 1;
        }
    }
    for (i = 0; i < 16; i++) {
        if (D_8012a5a0[i].id == -1) {
            s32 n;
            for (n = 0; D_80092ed4[n].id != -1; n++) {
                if (D_80092ed4[n].id == songId) {
                    char path[40];
                    u32 size;
                    s32 res;
                    sprintf(path, "sound/%s_SNG", D_80092ed4[n].name);
                    size = drive_entry_stored_size(D_801288cc, path);
                    D_8012a5a0[i].data = heap_alloc(size, 0);
                    res = drive_ring_post_open(thread, 0, D_801288cc, path, 0);
                    drive_ring_post_read(thread, 0, res, 0, size, D_8012a5a0[i].data);
                    gsys_UnloadResource(thread, res);
                    D_8012a5a0[i].id = songId;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void sound_listener_update(f32 dt) {
    extern ListenerCam *D_801298ec;
    extern Vec3f D_8012a6d0;
    extern Vec3f D_8012a6e0;
    extern Vec3f D_8012a6f8;

    ListenerCam *cam = D_801298ec;
    f32 spd;
    f32 scale;

    D_8012a6f8.x = cam->pos.x;
    D_8012a6f8.y = cam->pos.y;
    D_8012a6f8.z = cam->pos.z;
    if (dt > 0.0f) {
        D_8012a6c0.x = (D_8012a6f8.x - D_8012a6b0.x) / dt;
        D_8012a6c0.y = (D_8012a6f8.y - D_8012a6b0.y) / dt;
        D_8012a6c0.z = (D_8012a6f8.z - D_8012a6b0.z) / dt;
    } else {
        D_8012a6c0.z = 0.0f;
        D_8012a6c0.y = 0.0f;
        D_8012a6c0.x = 0.0f;
    }
    spd = vec3_length(&D_8012a6c0);
    if (spd > 37.5f) {
        spd /= 0.75f;
        scale = 50.0f / spd;
        D_8012a6c0.x *= scale;
        D_8012a6c0.y *= scale;
        D_8012a6c0.z *= scale;
    }
    D_8012a6b0 = D_8012a6f8;
    D_8012a6d0.x = cam->f30;
    D_8012a6d0.y = cam->f3C;
    D_8012a6d0.z = cam->f48;
    D_8012a6e0.x = -cam->f2C;
    D_8012a6e0.y = -cam->f38;
    D_8012a6e0.z = -cam->f44;
    sndUpdateListener(&D_8012a620, &D_8012a6f8, &D_8012a6c0, &D_8012a6d0, &D_8012a6e0, 0x7F);
}

void sound_listener_remove(void) {
    sndRemoveEmitter(&D_8012a620);
}

void sound_bank_shutdown(void) {
    extern s32 heap_free();
    extern s32 D_8012a6ec;
    extern s32 D_8012a6f0;
    extern s32 D_8012a6f4;

    sndSilence();
    do {

    } while (!(sndIsIdle() & 0xFF));
    if (D_80121709 == 0) {
        heap_free(D_8012a6f4);
        heap_free(D_8012a6f0);
        heap_free(D_8012a6ec);
    }
}

s32 Audio_PushGroup(u16 arg0) {
    extern s32 sndPushGroup();
    extern s32 D_8012a6ec;
    extern s32 D_8012a6f0;
    extern s32 D_8012a6f4;

    sndPushGroup(D_8012a6f4, arg0, D_80092ed0, D_8012a6ec, D_8012a6f0);
    return 1;
}

void Audio_FreeSong(s32 arg0) {
    extern void heap_free(void *);
    extern Song_8005b3b0 D_8012a5a0[16];

    s32 i;
    if (arg0 == -1) {
        for (i = 0; i < 16; i++) {
            if (D_8012a5a0[i].id != -1) {
                heap_free(D_8012a5a0[i].ptr);
                D_8012a5a0[i].id = -1;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            if (D_8012a5a0[i].id == arg0) {
                heap_free(D_8012a5a0[i].ptr);
                D_8012a5a0[i].id = -1;
            }
        }
    }
}

void *sound_get_song_data(s32 arg0) {
    extern Song_8005b468 D_8012a5a0[16];

    s32 i;
    for (i = 0; i < 16; i++) {
        if (D_8012a5a0[i].id == arg0) {
            return D_8012a5a0[i].ptr;
        }
    }
    return NULL;
}
