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
    u8 pad0[5];
    s8 h[25];
} TileRec;

typedef struct {
    u8 pad0[4];
    TileRec *recs;
} WorldMap;

typedef struct {
    u8 pad0[68];
    s8 *heights;
    u8 pad48[15];
    u8 baked03;
    u8 pad58[96];
} CachedTile;

extern f32 __sinf(f32);
extern void func_80040be4(CachedTile *, WorldMap *);
extern void func_80040f8c(CachedTile *, WorldMap *);
extern void func_80041388(CachedTile *, WorldMap *);
extern void func_80041e68(CachedTile *);

extern f32 D_80127ba0[8];
extern u8 D_80127d20;
extern u8 D_80127d21;
extern f32 D_80127d24;
extern f32 D_80127d28;
extern f32 D_80127d2c;
extern f32 D_80127d30;
extern f32 D_80127d34;
extern s32 D_80127d38;
extern CachedTile D_80127d40[4];
extern WorldMap D_80128020;
extern TileRec D_801280a0[2][4];
extern s32 D_80128190;

void func_8003cef0(f32 dt) {
    s32 i;
    s32 j;
    f32 phaseX;
    f32 phaseZ;
    f32 wave;
    s8 *left;
    s8 *right;

    if (D_80127d20 == 0) {
        return;
    }

    D_80127d38 = 0;
    D_80127d21 = (D_80127d21 == 0);

    D_80127d24 += (D_80127d2c * 3.1415927f) * dt;
    D_80127d28 += (D_80127d30 * 3.1415927f) * dt;
    phaseX = D_80127d24;

    for (i = 0; i < 8; i++) {
        D_80127ba0[i] = __sinf(phaseX);
        phaseX += 0.7853982f;
    }

    left = D_801280a0[D_80127d21][0].h;
    right = D_801280a0[D_80127d21][1].h;
    phaseZ = D_80127d28;
    for (j = 0; j < 5; j++) {
        wave = __sinf(phaseZ) * D_80127d34;
        left[0] = right[4] = (s8)(s32)(D_80127ba0[0] * wave + (f32)D_80128190);
        left[1] = (s8)(s32)(D_80127ba0[1] * wave + (f32)D_80128190);
        left[2] = (s8)(s32)(D_80127ba0[2] * wave + (f32)D_80128190);
        left[3] = (s8)(s32)(D_80127ba0[3] * wave + (f32)D_80128190);
        left[4] = right[0] = (s8)(s32)(D_80127ba0[4] * wave + (f32)D_80128190);
        right[1] = (s8)(s32)(D_80127ba0[5] * wave + (f32)D_80128190);
        right[2] = (s8)(s32)(D_80127ba0[6] * wave + (f32)D_80128190);
        right[3] = (s8)(s32)(D_80127ba0[7] * wave + (f32)D_80128190);
        left += 5;
        right += 5;
        phaseZ += 0.7853982f;
    }

    phaseZ -= 0.7853982f;
    left = D_801280a0[D_80127d21][2].h;
    right = D_801280a0[D_80127d21][3].h;
    for (j = 0; j < 5; j++) {
        wave = __sinf(phaseZ) * D_80127d34;
        left[0] = right[4] = (s8)(s32)(D_80127ba0[0] * wave + (f32)D_80128190);
        left[1] = (s8)(s32)(D_80127ba0[1] * wave + (f32)D_80128190);
        left[2] = (s8)(s32)(D_80127ba0[2] * wave + (f32)D_80128190);
        left[3] = (s8)(s32)(D_80127ba0[3] * wave + (f32)D_80128190);
        left[4] = right[0] = (s8)(s32)(D_80127ba0[4] * wave + (f32)D_80128190);
        right[1] = (s8)(s32)(D_80127ba0[5] * wave + (f32)D_80128190);
        right[2] = (s8)(s32)(D_80127ba0[6] * wave + (f32)D_80128190);
        right[3] = (s8)(s32)(D_80127ba0[7] * wave + (f32)D_80128190);
        left += 5;
        right += 5;
        phaseZ += 0.7853982f;
    }

    D_80128020.recs = D_801280a0[D_80127d21];
    for (j = 0; j < 4; j++) {
        D_80127d40[j].heights = D_801280a0[D_80127d21][j].h;
        func_80040be4(&D_80127d40[j], &D_80128020);
        func_80040f8c(&D_80127d40[j], &D_80128020);
        func_80041388(&D_80127d40[j], &D_80128020);
        func_80041e68(&D_80127d40[j]);
        D_80127d40[j].baked03 = 1;
    }
}
