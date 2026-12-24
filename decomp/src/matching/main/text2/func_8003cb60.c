typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[2];
    u8 flags;
    s8 minY;
    s8 maxY;
    u8 pad5[0x19];
} TileInfo;

typedef struct {
    u16 *grid;
    TileInfo *tiles;
    s32 f8;
    u8 padC[4];
    f32 scaleY;
    u8 pad14[0x24];
    u16 width;
    u16 height;
    u8 pad3C[0x1C];
} WorldMap;

typedef struct {
    u8 pad0[0x60];
    s32 waterHeight;
    s32 waveAmp;
    f32 waveFreq;
    f32 waveSpeed;
} WaterObj;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[2];
    s16 f18;
    s16 f1A;
    u8 pad1C[2];
    u16 f1E;
    u8 pad20[0x10];
    s8 f30;
    u8 pad31[0x87];
} WaterQuad;

extern void *func_800020c0(s32, s32);
extern void c_memcpy(void *, void *, s32);
extern WaterObj *func_8003eed8(const char *);

extern f32 D_80127b78;
extern void *D_80127d18[2];
extern u8 D_80127d20;
extern u8 D_80127d21;
extern f32 D_80127d24;
extern f32 D_80127d28;
extern f32 D_80127d2c;
extern f32 D_80127d30;
extern f32 D_80127d34;
extern s32 D_80127d38;
extern WaterQuad D_80127d40[4];
extern WorldMap D_80128020;
extern u16 D_80128080[];
extern TileInfo D_801280a0[];
extern s32 D_80128190;

void func_8003cb60(WorldMap *arg0, s32 arg1) {
    WaterObj *water;
    TileInfo *tile;
    s32 i;
    s32 j;

    D_80127d20 = 0;
    water = func_8003eed8("player_StartPosition");
    if (water != NULL) {
        if (water->waterHeight != 0) {
            D_80128190 = 0x7F - water->waterHeight;
            D_80127d34 = (f32)water->waveAmp;
            D_80127d2c = water->waveFreq;
            D_80127d30 = water->waveSpeed;
            D_80127b78 = (D_80127d34 * arg0->scaleY) * 0.00390625f;

            tile = arg0->tiles;
            for (j = 0; j < arg1; j++, tile++) {
                if (tile->minY >= D_80128190) {
                    tile->flags |= 8;
                    tile->minY = (s8)(s32)((f32)D_80128190 - D_80127d34);
                    tile->maxY = (s8)(s32)((f32)D_80128190 + D_80127d34);
                    D_80127d20 = 1;
                } else if (tile->maxY >= D_80128190) {
                    tile->flags |= 0x10;
                    tile->maxY = (s8)(s32)((f32)D_80128190 + D_80127d34);
                    D_80127d20 = 1;
                }
            }

            tile = arg0->tiles;
            j = 0;
            i = 0;
            for (; j < arg0->width * arg0->height; j++) {
                if (tile[arg0->grid[j] & 0x1FFF].flags & 0x18) {
                    arg0->grid[j] |= 0x2000;
                    arg0->grid[j] &= 0x3FFF;
                    if (tile[arg0->grid[j] & 0x1FFF].flags & 0x10) {
                        i++;
                    }
                }
            }

            if (i > 0) {
                D_80127d18[0] = func_800020c0(i * 0x19, 0);
                D_80127d18[1] = func_800020c0(i * 0x19, 0);
            }

            c_memcpy(&D_80128020, arg0, sizeof(WorldMap));
            D_80128020.grid = D_80128080;
            D_80128020.height = 4;
            D_80128020.width = 4;
            D_80128020.tiles = D_801280a0;
            D_80128020.f8 = 0;

            for (i = 0; i < 4; i++) {
                D_80127d40[i].f18 = (i % 2) + 1;
                D_80127d40[i].f1A = (i / 2) + 1;
                D_80127d40[i].f30 = 0;
                D_80127d40[i].f12 = 0;
                D_80127d40[i].f10 = 0;
                D_80127d40[i].fE = 0;
                D_80127d40[i].fC = 0;
                D_80127d40[i].fA = 0;
                D_80127d40[i].f14 = 0;
                D_80127d40[i].f1E = 0xFFFF;
            }

            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    D_80128080[i * 4 + j] = ((i + 1) % 2) * 2 + ((j + 1) % 2);
                }
            }

            D_80127d21 = 0;
            D_80127d38 = 0;
            D_80127d24 = D_80127d28 = 0.0f;
        }
    }
}
