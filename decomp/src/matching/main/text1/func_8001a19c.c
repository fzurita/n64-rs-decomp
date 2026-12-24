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
    u8 r, g, b, a;
} ColorRGBA;

typedef struct {
    u16 flags;
    u8 mipCount;
    u8 alphaShift;
    ColorRGBA colorKey;
    u16 w;
    u16 h;
    s16 size;
    u16 pal;
    void *ptr;
    char name[16];
} TexEntry;

typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot;

extern void record_name_field_copy(char *, char *, s32);
extern s32 string_compare_max_len_bound(char *, char *, s32);
extern u16 func_80018dbc(u16, s32, u16, ColorRGBA *);
extern u16 func_80019258(u16);
extern s32 func_8001933c(s32, u16, u16, u16, u8, void *, ColorRGBA *);

extern MatSlot *D_8010c034;
extern s32 D_8010c3d0;
extern u16 D_8011aaf0;
extern TexEntry *D_8011ab08;

u16 func_8001a19c(void *mipData, s32 palette, u16 w, u16 h, u16 flags, u8 mipCount, u8 alphaShift, u16 oldTex, ColorRGBA *colorKey, char *name) {
    s32 idx;
    s32 addr;

    if (oldTex == 0xFFFF) {
        for (idx = 0; idx < (s32)D_8011aaf0; idx++) {
            if (D_8011ab08[idx].flags != 0 && string_compare_max_len_bound(D_8011ab08[idx].name, name, 16) == 0) {
                return idx;
            }
        }
        for (idx = 0; idx < (s32)D_8011aaf0; idx++) {
            if (D_8011ab08[idx].flags == 0) {
                break;
            }
        }
        addr = D_8010c3d0;
    } else {
        idx = oldTex;
        addr = (s32)D_8011ab08[idx].ptr;
    }

    if (idx != D_8011aaf0) {
        record_name_field_copy(D_8011ab08[idx].name, name, 16);
        D_8011ab08[idx].mipCount = mipCount;
        D_8011ab08[idx].flags = func_80019258(flags);
        D_8011ab08[idx].w = w;
        D_8011ab08[idx].h = h;
        D_8011ab08[idx].alphaShift = alphaShift;
        if (colorKey != NULL) {
            D_8011ab08[idx].colorKey = *colorKey;
        }

        if (!(flags & 0x20)) {
            s32 end;
            D_8011ab08[idx].ptr = (void *)addr;
            end = func_8001933c(addr, flags, w, h, mipCount, mipData, colorKey);
            if (flags & 0x800) {
                end = func_8001933c(end, 4, w >> alphaShift, h >> alphaShift, 1, (u8 *)mipData + 4, NULL);
            } else if (flags & 0x400) {
                end = func_8001933c(end, 5, w >> alphaShift, h >> alphaShift, 1, (u8 *)mipData + 4, NULL);
            }
            addr = (end + 15) & ~15;
            if (flags & 0x10) {
                switch (flags & 0xF) {
                case 0:
                    addr += 0x20;
                    break;
                case 1:
                    addr += 0x200;
                    break;
                }
            }
            D_8011ab08[idx].size = addr - (u16)(u32)D_8011ab08[idx].ptr;
            if (oldTex == 0xFFFF) {
                D_8010c3d0 = addr;
                D_8011ab08[idx].pal = func_80018dbc(0xFFFF, palette, flags, colorKey);
            } else {
                func_80018dbc(D_8011ab08[idx].pal, palette, flags, colorKey);
            }
        } else {
            TexEntry *ref = (TexEntry *)((D_8010c034[*((u16 *)mipData + 1)].texIdx * 0x24) + (u32)D_8011ab08);
            D_8011ab08[idx].ptr = ref->ptr;
            D_8011ab08[idx].size = ref->size;
            D_8011ab08[idx].pal = ref->pal;
        }
        return idx;
    }
    return 0xFFFF;
}
