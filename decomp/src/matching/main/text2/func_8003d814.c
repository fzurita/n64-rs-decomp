typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    f32 fC;
    f32 f10;
} AnimTrack;

typedef struct {
    u16 f0;
    u16 f2;
} Tile4;

typedef struct {
    u8 pad[0xC];
    Tile4 *tiles;
} MapState;

extern MapState D_80127990;
extern AnimTrack D_80127bc0[];
extern u8 D_80127d00[];
extern s32 D_80127d10;

void func_8003d814(f32 arg0) {
    u8 moved[4];
    s32 i, count;
    for (i = 0, count = 0; i < D_80127d10; i++) {
        AnimTrack *t = &D_80127bc0[D_80127d00[i]];
        u16 frame;

        t->fC += t->f10 * arg0;
        frame = (t->f4 + ((s32)t->fC % (s32)t->f6)) | 0x8000;
        if (count < 4) {
            if ((D_80127990.tiles[t->f8].f0 & 0x4000) && (D_80127990.tiles[t->f8].f0 & ~0x4000) != frame) {
                moved[count++] = i;
                D_80127990.tiles[t->f8].f0 = frame;
            }
        }
    }

    for (i = 0; i < count; i++) {
        s32 j;
        u8 saved = D_80127d00[moved[i]];
        for (j = moved[i]; j < D_80127d10 - 1; j++) {
            D_80127d00[j] = D_80127d00[j + 1];
        }
        D_80127d00[j] = saved;
    }
}