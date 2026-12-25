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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[2];
    u8 flags;
    s8 minH;
    s8 maxH;
    s8 h[5][5];
} TileInfo;

typedef struct {
    u16 unk0;
    u16 unk2;
} TexEntry;

typedef struct {
    Vec3f color;
    u8 type;
    u8 neg;
    u8 padE;
    u8 flag1B;
    Vec3f dir;
    f32 radius;
} WorldLight;

typedef struct {
    s32 count;
    u8 amb[4];
    u8 fog[4];
    WorldLight lights[1];
} WorldLightTable;

typedef struct {
    Vec3f origin;
    u32 padC;
    f32 heightScale;
    u32 pad14;
    u16 numTiles;
    u16 numTex;
    TileInfo *tiles;
    WorldLightTable *lightTable;
    u16 width;
    u16 height;
    u16 tileGrid[1];
} HmpHeader;

typedef struct HalLight HalLight;
struct HalLight {
    HalLight *next;
    HalLight *prev;
    u8 type;
    u8 pad9[0xF];
    Vec3f dir;
    Vec3f color;
    u8 pad30[0x28];
};

typedef struct {
    u16 *tileGrid;
    TileInfo *tiles;
    u16 *cellHeads;
    u16 *texTable;
    f32 heightScale;
    Vec3f origin;
    f32 minX;
    f32 maxX;
    f32 sizeX;
    f32 minZ;
    f32 maxZ;
    f32 sizeZ;
    u16 width;
    u16 height;
    Vec3f ambColor;
    WorldLight *dirLights[4];
} WorldMap;

extern void *gsys_malloc(u32, s32);
extern s32 func_800051dc(s32, s32, s32, char *, s32);
extern u8 func_800053a0(s32, s32);
extern u32 func_8000548c(s32, char *);
extern u8 func_800055a0(s32, s32, s32, s32, u32, void *);
extern f32 func_800188d0(Vec3f *);
extern s32 sprintf(char *, const char *, ...);
extern void func_800392c0(s32);
extern void func_8003d6a0(u16);
extern s32 func_800425b8(WorldLight *, s32);
extern s32 func_80060114(void);
extern int abs(int);

extern u8 D_80121710[];
extern u16 D_8012181c;
extern WorldMap D_80127990;
extern HalLight D_801279f0[];
extern Vec3f D_80127b80;
extern HmpHeader *D_80127b94;
extern s32 D_801288cc;
extern s32 D_801294f0;
extern HalLight *D_801298f4;

s32 func_8003b144(const s32 arg0, char *arg1) {
    char path[40];
    Vec3f normCol;
    s32 sz;
    s32 fd;
    s32 i;
    s32 c;
    s32 numTiles;
    f32 ox;
    f32 oz;
    s32 pass;
    s32 numDir;
    s32 numNodes;

    sprintf(path, "%s/hmp", arg1);
    sz = func_8000548c(D_801288cc, path);
    D_80127b94 = gsys_malloc(sz, 0);
    fd = func_800051dc(D_801294f0, 0, D_801288cc, path, 0);
    func_800055a0(D_801294f0, 0, fd, 0, sz, D_80127b94);
    func_800053a0(D_801294f0, fd);

    D_80127b94->tiles = (TileInfo *)((u8 *)D_80127b94->tiles + (u32)D_80127b94);
    D_80127b94->lightTable = (WorldLightTable *)((u8 *)D_80127b94->lightTable + (u32)D_80127b94);
    D_80127990.tileGrid = D_80127b94->tileGrid;
    D_80127990.tiles = D_80127b94->tiles;

    numTiles = D_80127b94->numTiles;
    for (i = 0; i < numTiles; i++) {
        sz = 0;
        for (numDir = 1; numDir < 4; numDir++) {
            for (c = 1; c < 4; c++) {
                s8 v = D_80127990.tiles[i].h[numDir][c];
                sz += abs(v - D_80127990.tiles[i].h[numDir][c - 1]);
                sz += abs(v - D_80127990.tiles[i].h[numDir][c + 1]);
                sz += abs(v - D_80127990.tiles[i].h[numDir - 1][c]);
                sz += abs(v - D_80127990.tiles[i].h[numDir + 1][c]);
            }
        }
        if (sz < 20) {
            D_80127990.tiles[i].flags |= 1;
        }
    }

    ox = D_80127b94->origin.x;
    D_80127990.minX = ox;
    D_80127990.maxX = ox + 2.0f * (f32)D_80127b94->width;
    oz = D_80127b94->origin.z;
    D_80127990.minZ = oz;
    D_80127990.maxZ = oz + 2.0f * (f32)D_80127b94->height;
    D_80127990.sizeX = 2.0f * (f32)D_80127b94->width;
    D_80127990.sizeZ = 2.0f * (f32)D_80127b94->height;
    D_80127990.width = D_80127b94->width;
    D_80127990.height = D_80127b94->height;
    D_80127990.heightScale = D_80127b94->heightScale * 256.0f;
    D_80127990.origin.x = ox;
    D_80127990.origin.y = D_80127b94->origin.y;
    D_80127990.origin.z = oz;

    D_80127990.cellHeads = gsys_malloc(D_80127990.width * D_80127990.height * 2, 0);
    for (i = 0; i < D_80127990.width * D_80127990.height; i++) {
        D_80127990.cellHeads[i] = 0xFFFF;
    }
    for (i = 0; i < D_80127990.width * D_80127990.height; i++) {
        if (D_80127990.tiles[D_80127990.tileGrid[i] & 0x1FFF].flags & 1) {
            D_80127990.tileGrid[i] |= 0x8000;
        }
    }

    sprintf(path, "%s_TEX", arg1);
    sz = func_8000548c(D_801288cc, path);
    D_80127990.texTable = gsys_malloc(sz, 0);
    fd = func_800051dc(D_801294f0, 0, D_801288cc, path, 0);
    func_800055a0(D_801294f0, 0, fd, 0, sz, D_80127990.texTable);
    func_800053a0(D_801294f0, fd);

    for (i = 0; i < D_80127b94->numTex; i++) {
        D_80127990.texTable[(i << 1) | 1] = 0xFFFF;
    }

    pass = 0;
    numDir = 0;
    numNodes = 0;
    func_8003d6a0(D_80127b94->numTex);

    for (; pass < 2; pass++) {
        for (i = 0; i < D_80127b94->lightTable->count; i++) {
            if (D_80127b94->lightTable->lights[i].type == 0) {
                if ((D_80127b94->lightTable->lights[i].flag1B == 0 || D_80121710[0x23] != 0) && numDir <= 0 && pass == 0) {
                    func_800188d0(&D_80127b94->lightTable->lights[i].dir);
                    if (D_80127b94->lightTable->lights[i].neg != 0) {
                        D_80127b94->lightTable->lights[i].color.x = -D_80127b94->lightTable->lights[i].color.x;
                        D_80127b94->lightTable->lights[i].color.y = -D_80127b94->lightTable->lights[i].color.y;
                        D_80127b94->lightTable->lights[i].color.z = -D_80127b94->lightTable->lights[i].color.z;
                    }
                    if (arg0 == 0) {
                        D_801279f0[numDir].next = NULL;
                        if (numDir == 0) {
                            D_801279f0[0].prev = NULL;
                        } else {
                            D_801279f0[numDir].prev = &D_801279f0[numDir - 1];
                            D_801279f0[numDir - 1].next = &D_801279f0[numDir];
                        }
                        D_801279f0[numDir].type = 1;
                        D_801279f0[numDir].dir.x = D_80127b94->lightTable->lights[i].dir.x;
                        D_801279f0[numDir].dir.y = D_80127b94->lightTable->lights[i].dir.y;
                        D_801279f0[numDir].dir.z = D_80127b94->lightTable->lights[i].dir.z;
                        normCol.x = D_80127b94->lightTable->lights[i].color.x / 255.0f;
                        normCol.y = D_80127b94->lightTable->lights[i].color.y / 255.0f;
                        normCol.z = D_80127b94->lightTable->lights[i].color.z / 255.0f;
                        func_800188d0(&normCol);
                        D_801279f0[numDir].color.x = normCol.x;
                        D_801279f0[numDir].color.y = normCol.y;
                        D_801279f0[numDir].color.z = normCol.z;
                    }
                    D_80127990.dirLights[numDir] = &D_80127b94->lightTable->lights[i];
                    numDir++;
                }
            } else if (D_80127b94->lightTable->lights[i].type == 1) {
                if (D_80127b94->lightTable->lights[i].neg != 0 && pass == 1) {
                    D_80127b94->lightTable->lights[i].color.x = -D_80127b94->lightTable->lights[i].color.x;
                    D_80127b94->lightTable->lights[i].color.y = -D_80127b94->lightTable->lights[i].color.y;
                    D_80127b94->lightTable->lights[i].color.z = -D_80127b94->lightTable->lights[i].color.z;
                }
                if (pass == 0) {
                    numNodes += func_800425b8(&D_80127b94->lightTable->lights[i], 0);
                } else {
                    func_800425b8(&D_80127b94->lightTable->lights[i], 1);
                }
            }
        }
        if (pass == 0) {
            func_800392c0(numNodes + D_8012181c + func_80060114());
            if (numNodes == 0) {
                break;
            }
        }
    }

    if (numDir < 4) {
        D_80127990.dirLights[numDir] = NULL;
    }
    D_80127990.ambColor.x = (f32)D_80127b94->lightTable->amb[0];
    D_80127990.ambColor.y = (f32)D_80127b94->lightTable->amb[1];
    D_80127990.ambColor.z = (f32)D_80127b94->lightTable->amb[2];
    D_80127b80.x = (f32)D_80127b94->lightTable->fog[0] / 255.0f;
    D_80127b80.y = (f32)D_80127b94->lightTable->fog[1] / 255.0f;
    D_80127b80.z = (f32)D_80127b94->lightTable->fog[2] / 255.0f;

    if (arg0 == 0) {
        if (numDir < 4) {
            D_801279f0[numDir].next = NULL;
            if (numDir == 0) {
                D_801279f0[0].prev = NULL;
            } else {
                D_801279f0[numDir].prev = &D_801279f0[numDir - 1];
                D_801279f0[numDir - 1].next = &D_801279f0[numDir];
            }
            D_801279f0[numDir].type = 0;
            D_801279f0[numDir].color.x = 0.5f;
            D_801279f0[numDir].color.y = 0.5f;
            D_801279f0[numDir].color.z = 0.5f;
            numDir++;
        }
        if (numDir > 0) {
            D_801298f4 = D_801279f0;
        }
    }
    return 1;
}
