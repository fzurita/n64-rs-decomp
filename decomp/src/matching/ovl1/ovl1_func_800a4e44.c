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

typedef struct BdMap {
    u8 pad00[0x0C];
    u16 *tiles;
} BdMap;

typedef struct Backdrop {
    u8 pad00[0x0C];
    BdMap *map;
    u8 pad10[0x04];
    u16 *ids;
    u8 pad18[0x04];
    u32 flags;
} Backdrop;

typedef struct BdLoadState {
    u8 pad00[0x10];
    s32 tileIdx;
    u8 info14[0x16];
    char name2A[0x0E];
    void *mip38;
    void *mip3C;
    u8 pad40[0x1C];
    char *str5C;
    u8 pad60[0x0C];
    void *dec6C;
    void *dec70;
} BdLoadState;

extern u16 func_8001cc38(s32, void *, void *, s32);
extern u16 func_8001d284(void *, void *, s32);
extern s32 sprintf(char *, char *, ...);
extern void ovl1_func_800a7c0c(void *, void *);
extern char ovl1_D_80096c10[];

void ovl1_func_800a4e44(Backdrop *bd, BdLoadState *st, u16 count) {
    u32 i;
    for (i = 0; i < count; i++) {
        sprintf(st->name2A, ovl1_D_80096c10, st->tileIdx);
        sprintf(st->str5C + 2, ovl1_D_80096c10, st->tileIdx);
        ovl1_func_800a7c0c(st->dec6C, st->mip38);
        if (bd->flags & 6) {
            ovl1_func_800a7c0c(st->dec70, st->mip3C);
        }
        {
            u16 *slot = (u16 *)((u32)(st->tileIdx * 2) + (u32)bd->ids);
            *slot = (*slot == 0xFFFF)
                ? func_8001d284(st->info14, &st->mip38, 0)
                : func_8001cc38(*slot, st->info14, &st->mip38, 0);
        }
        bd->map->tiles[st->tileIdx] = bd->ids[st->tileIdx];
        st->tileIdx++;
    }
}
