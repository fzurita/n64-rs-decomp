/* @rodata_f32 0x41800000=ovl1_D_8009986c */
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
    char text[0x30];
    f32 x;
    f32 y;
    u8 pad38[0x180];
} KeyEntry;

typedef struct {
    u16 f00;
    u16 idx;
    s32 key;
} KeyMap;

typedef struct {
    u8 pad0[8];
    u16 count;
    u8 pad0A[2];
    u16 *mats;
    struct { s16 x; s16 y; } *pos;
    u8 pad14[4];
    f32 x;
    f32 y;
} FontSprite;

typedef struct {
    s16 x;
    s16 y;
} Pos16;

extern s32 func_80007d2c(char *, char *);
extern void c_memcpy(void *, void *, s32);
extern s32 func_8002bca0(char *);
extern char *func_8004d09c(u16);
extern void func_800779e4(u16, u16, u8);
extern void func_80077ca4(u16, u16, f32);
extern FontSprite *func_800799b0(u16, u16);
extern void *func_80079a70(u16, char *, u16, s16, s16);
extern void func_80079ba0(s32, s32, s32);
extern void func_80079bc8(u16, u16, void *);
extern u8 ovl1_D_800bdc64;
extern u16 *ovl1_D_800bddcc[];
extern u16 ovl1_D_800bdddc[];
extern u16 ovl1_D_800bde00[];
extern KeyMap ovl1_D_800bde24[14];
extern u16 ovl1_D_800c0120[];
extern Pos16 ovl1_D_800c0320[];

void ovl1_func_800b3f5c(KeyEntry *entries, u8 preset) {
    u32 seen[14];
    u16 *table = ovl1_D_800bddcc[preset];
    u16 *p;
    KeyMap *map;
    u32 i;
    u32 j;
    u16 total;
    FontSprite *first;

    for (i = 0; i < 14; i++) {
        seen[i] = 0;
        entries[i].text[0] = 0;
    }
    func_80079ba0(1, 0, 0);
    map = ovl1_D_800bde24;
    p = ovl1_D_800bdddc;
    while (1) {
        u16 action = *p++;
        u16 key;
        u16 slot;

        if (action == 0xFFFF) {
            break;
        }
        slot = 0xFFFF;
        key = table[action];
        for (j = 0; j < 14; j++) {
            if (map[j].key == key) {
                slot = map[j].idx;
                break;
            }
        }
        if (!((1 << action) & seen[slot])) {
            s32 len = func_8002bca0(entries[slot].text);
            if (len != 0) {
                entries[slot].text[len++] = '/';
            }
            {
                u16 *lbl = ovl1_D_800bde00;
                u32 id = lbl[action];
                if (((u32)len << 1) & 1U) { lbl = NULL; }
                func_80007d2c(&entries[slot].text[len], func_8004d09c(id));
            }
            seen[slot] |= (1 << action);
            if ((0xE00 >> action) & 1) {
                seen[slot] |= 0xE00;
            }
        }
    }
    for (i = 0; i < 14; i++) {
        func_80079a70(8, entries[i].text, i, (s16)entries[i].x, (s16)(entries[i].y + 16.0f));
        func_80079bc8(8, i, &ovl1_D_800bdc64);
        func_800779e4(8, i, 0);
        func_80077ca4(8, i, 1.0f);
    }
    total = 0;
    first = func_800799b0(8, 0);
    for (i = 0; i < 14; i++) {
        FontSprite *sp = func_800799b0(8, i);
        c_memcpy(&ovl1_D_800c0120[total], sp->mats, sp->count * 2);
        c_memcpy(&ovl1_D_800c0320[total], sp->pos, sp->count * 4);
        if (i != 0) {
            f32 dx = sp->x - first->x;
            f32 dy = sp->y - first->y;
                for (j = 0; j < sp->count; j++) {
                ovl1_D_800c0320[total + j].x = (s16)(ovl1_D_800c0320[total + j].x + dx);
                ovl1_D_800c0320[total + j].y = (s16)(ovl1_D_800c0320[total + j].y + dy);
            }
        }
        total += sp->count;
    }
    first->mats = ovl1_D_800c0120;
    first->pos = (void *)ovl1_D_800c0320;
    first->count = total;
    func_80079ba0(2, 0x200, 0);
}
