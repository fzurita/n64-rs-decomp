/* @rodata_f32 0x447a0000=ovl0_D_80099bd4,ovl0_D_80099bdc 0x4f000000=ovl0_D_80099bd8,ovl0_D_80099be0 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 sid;
    u16 groupId;
    u16 songId;
    u8 volume;
    u8 pad9;
    u16 songIndex;
    s8 stopOld;
    s8 muteOld;
    s8 resumeCached;
    s8 startMuted;
    u16 fadeOut;
    u16 fadeIn;
    s32 pad14[4];
} SongEntry;
typedef struct { u16 groupId; u16 songId; u8 volume; u8 pad5; } SongTableEntry;
typedef struct {
    u8 pad0[0x3C];
    s32 songs[4];
    s32 pad4C;
    f32 fadeIn;
    f32 fadeOut;
} TriggerBox;
extern TriggerBox *func_8003eed8(const char *);
extern SongTableEntry ovl0_D_800fcdb0[];
extern SongEntry ovl0_D_800fddc0;
extern u8 ovl0_D_800fde59;
extern s32 ovl0_D_800fe610;
void ovl0_func_800e1230(const char *arg0, s32 arg1) {
    TriggerBox *box;
    s32 idx;
    if (ovl0_D_800fe610 != 0) {
        return;
    }
    box = func_8003eed8(arg0);
    if (box == NULL) {
        return;
    }
    switch (arg1) {
    case 0:
        idx = box->songs[0];
        idx -= 2;
        break;
    case 1:
        idx = box->songs[1];
        idx -= 2;
        break;
    case 2:
        idx = box->songs[2];
        idx -= 2;
        break;
    case 3:
        idx = box->songs[3];
        idx -= 2;
        break;
    default:
        return;
    }
    if (idx >= 0) {
        u16 g, s;
        s32 i = 0;
        ovl0_D_800fddc0.sid = -1;
        g = ovl0_D_800fcdb0[idx].groupId;
        ovl0_D_800fddc0.groupId = g;
        s = ovl0_D_800fcdb0[idx].songId;
        ovl0_D_800fde59 = 1;
        ovl0_D_800fddc0.songId = s;
        ovl0_D_800fddc0.volume = ovl0_D_800fcdb0[idx].volume;
        while (ovl0_D_800fcdb0[i].songId != s && ovl0_D_800fcdb0[i].groupId != g) {
            i++;
        }
        ovl0_D_800fddc0.songIndex = i + 2;
        ovl0_D_800fddc0.stopOld = 0;
        ovl0_D_800fddc0.muteOld = 0;
        ovl0_D_800fddc0.resumeCached = 0;
        ovl0_D_800fddc0.startMuted = 0;
        ovl0_D_800fddc0.fadeOut = (u32)(box->fadeOut * 1000.0f);
        ovl0_D_800fddc0.fadeIn = (u32)(box->fadeIn * 1000.0f);
    }
}
