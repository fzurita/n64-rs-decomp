/* Merged Pure-C TU: main/engine/world/save_manager (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad_0x00[0x10];
    s32 w;
    s32 h;
    s32 cx;
    s32 cy;
    f32 fov;
    f32 near;
    f32 far;
    u8 mtx[0x30];
} Cam5C;
typedef struct {
    u8 pad_0x00[0x20];
    u8 f_0x20;
    u8 f_0x21;
} Unk801216e0;
typedef struct {
    u8 lives[1];
    u8 rank[1];
    u8 pad02[10];
    u8 medals[19];
    u8 highestLevel;
    u8 pad20;
    u8 continueMode;
    u8 pad22[2];
    u8 ownerId;
} ProfileInfo;
typedef struct {
    u8 level;
    u8 pad01[3];
    u8 saveSlot;
    u8 pad05[2];
    char pilotName[1][4];
    u8 pad0B;
    u32 cheatFlags[1];
    u8 pad10[8];
    u32 progressWords[1];
} GameInfo;
typedef struct {
    char pilotName[4];
    u8 rank;
    u8 missionsCompleted;
    u8 pad06[6];
    u32 progressFlags;
    u8 highScoreId;
    u8 pad11[3];
} ProfileProgress;
typedef struct {
    u8 pad00[0x14];
    ProfileProgress slots[3];
    u8 pad50;
    u8 currentSlot;
} SaveFile;
typedef struct { u8 f0; u8 f1; u8 f2; s8 f3; s16 f4; u8 f6; u8 f7; } Elem_8006274c;
typedef struct { u8 pad[0x52]; Elem_8006274c arr[16]; } S_8006274c;

extern void *D_801288cc;
extern u8 D_8012b150;
extern u8 D_8012b151;
extern u8 D_8012173c;
extern u8 D_8012170a;
extern u8 D_80121709;
extern u8 D_80121770;
extern u8 D_80121708;
extern u8 D_80121726;
extern GameInfo D_80121710;
extern ProfileProgress D_8012b174[];
extern u8 *D_80093c64[];

extern void mem_fill_byte_fast(void *, s32, s32);
extern void hal_MtxIdentity(void *);
extern void color_rgb_bytes_store(s32, s32, s32);
extern void pad_records_pump(void);
extern void dc0_retry_wait(void);
extern void ring_cursor_zeroer(void);
extern void dl_segment_begin(void *);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(void);
extern void save_game_ctx_init(void);
extern void *drive_mount_load(char *);
extern void *asset_load_file(char *);
extern u8 pak_workbuf_eeprom_format_verify(void *, void *);
extern void eeprom_format_verify_cb(void);
extern void heap_free(void *);
extern void save_factory_reset(void);
extern u8 eeprom_read_save_ctl(void);
extern u8 eeprom_save_magic_invalid(void);
extern void drive_mount_release(void *);
extern u8 pad_is_connected(s32);
extern void save_options_load(void);
extern void name_table_entry_walk(char *, char *);
extern void c_memcpy(void *, void *, s32);
extern void save_medals_unpack(ProfileProgress *, u8 *);
extern void eeprom_write_save_ctl(SaveFile *);

void save_system_init(void) {
    extern u8 D_8012b160[];
    extern Unk801216e0 D_801216e0;

    Cam5C cam;
    u32 i;
    void *ptr;

    mem_fill_byte_fast(&cam, 0, sizeof(cam));
    cam.w = 320;
    cam.h = 224;
    cam.cx = 160;
    cam.cy = 112;
    cam.fov = 45.0f;
    cam.near = 0.5f;
    cam.far = 10.0f;
    hal_MtxIdentity(cam.mtx);
    color_rgb_bytes_store(0, 0, 0);

    for (i = 0; i < 36; i++) {
        pad_records_pump();
        dc0_retry_wait();
        ring_cursor_zeroer();
        dl_segment_begin(&cam);
        dl_frame_seal();
        frame_post_seal_gc();
    }

    mem_fill_byte_fast(D_8012b160, 0, 0xB0);
    save_game_ctx_init();
    D_801288cc = drive_mount_load("data");
    D_8012b150 = 0;
    D_8012b151 = 0;
    ptr = asset_load_file("gamesave");
    if (!pak_workbuf_eeprom_format_verify(ptr, eeprom_format_verify_cb)) {
        D_8012173c = 1;
    }
    heap_free(ptr);
    if (D_8012b150 == 1) {
    clear_save:
        save_factory_reset();
        D_8012b150 = 0;
    } else if (!eeprom_read_save_ctl() || eeprom_save_magic_invalid()) {
        goto clear_save;
    }
    drive_mount_release(D_801288cc);
    D_8012170a = 0;
    D_80121709 = 0;
    D_80121770 = 0;
    D_80121708 = 0;
    D_801216e0.f_0x20 = 1;
    D_801216e0.f_0x21 = 0;

    for (i = 0; i < 12; i++) {
        pad_records_pump();
        dc0_retry_wait();
        ring_cursor_zeroer();
        dl_segment_begin(&cam);
        dl_frame_seal();
        frame_post_seal_gc();
    }

    D_80121726 = !pad_is_connected(0);
    save_options_load();
}

void save_slot_load(u8 slot) {
    extern ProfileInfo D_801216e0;
    extern SaveFile D_8012b160;

    u8 medals[0x14];
    ProfileProgress *p;
    u8 i;
    u32 j;

    for (i = 0; i < 1; i++) {
        D_801216e0.lives[i] = 3;
    }

    p = &D_8012b174[slot];
    for (j = 0; j < 1; j++) {
        D_801216e0.rank[j] = p->rank;
        name_table_entry_walk(D_80121710.pilotName[j], p->pilotName);
        D_80121710.cheatFlags[j] = (D_80121710.cheatFlags[j] & ~0x7FFE00U) | (p->progressFlags & 0x7FFE00U);
    }

    D_801216e0.highestLevel = p->missionsCompleted;
    D_80121710.level = p->missionsCompleted;
    D_801216e0.ownerId = p->highScoreId;
    D_80121710.saveSlot = slot;
    save_medals_unpack(p, medals);
    c_memcpy(D_801216e0.medals, medals, 19);
    D_801216e0.continueMode = 1;
    if (D_80121710.progressWords[0] & 0x01000000U) {
        D_80121710.cheatFlags[0] |= 0x0001FE00U;
    }
    if (D_8012b160.currentSlot != slot) {
        D_8012b160.currentSlot = slot;
        eeprom_write_save_ctl(&D_8012b160);
    }
}

void save_highscore_reset_defaults(void) {
    extern S_8006274c D_8012b160;

    s8 i;
    for (i = 0; i < 10; i++) {
        D_8012b160.arr[i].f0 = D_80093c64[i][0];
        D_8012b160.arr[i].f1 = D_80093c64[i][1];
        D_8012b160.arr[i].f2 = D_80093c64[i][2];
        D_8012b160.arr[i].f4 = 9 - i;
        D_8012b160.arr[i].f3 = 9 - i;
    }
}
