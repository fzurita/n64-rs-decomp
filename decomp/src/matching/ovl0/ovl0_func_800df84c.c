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
    u8 pad8[0x1C];
} SongEntry;
typedef struct {
    s32 key;
    s32 sid;
    s32 pad8[2];
} CacheEntry;
typedef struct {
    s32 sid;
    u16 groupId;
    u16 songId;
    u8 pad8[0x14];
} StackEntry;
extern void func_8007dc6c(s32);
extern SongEntry ovl0_D_800fdd00;
extern SongEntry ovl0_D_800fdd90;
extern SongEntry ovl0_D_800fddc0;
extern u8 ovl0_D_800fde52;
extern u8 ovl0_D_800fde59;
extern CacheEntry ovl0_D_800fde60[8];
extern StackEntry ovl0_D_800fdf10[8];
extern SongEntry ovl0_D_800fdff0;
void ovl0_func_800df84c(u8 arg0) {
    s32 i, j;
    CacheEntry *found;
    CacheEntry *p;
    i = 0;
    p = ovl0_D_800fde60;
    for (; i < 8; i++, p++) {
        if (p->key == ((ovl0_D_800fdd90.groupId << 16) | ovl0_D_800fdd90.songId)) {
            found = p;
            goto got_it;
        }
    }
    found = NULL;
got_it:
    if (found != NULL) {
        func_8007dc6c(found->sid);
        found->key = -1;
    }
    for (j = 0; j < 8; j++) {
        if ((ovl0_D_800fdf10[j].groupId = ovl0_D_800fdd90.groupId) && (ovl0_D_800fdf10[j].songId = ovl0_D_800fdd90.songId)) {
            ovl0_D_800fdf10[j].groupId = ovl0_D_800fddc0.groupId;
            ovl0_D_800fdf10[j].songId = ovl0_D_800fddc0.songId;
            ovl0_D_800fdf10[j].sid = -1;
        }
    }
    ovl0_D_800fde59 = 0;
    ovl0_D_800fdd00 = ovl0_D_800fddc0;
    ovl0_D_800fdff0 = ovl0_D_800fddc0;
    ovl0_D_800fdd90 = ovl0_D_800fddc0;
    ovl0_D_800fde52 = arg0;
}
