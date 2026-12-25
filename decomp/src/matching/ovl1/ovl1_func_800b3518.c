/* @rodata_f32 0x3f000000=ovl1_D_80099820,ovl1_D_80099828 0x3f800000=ovl1_D_80099824,ovl1_D_8009982c 0x45800000=ovl1_D_80099830 0x4f000000=ovl1_D_80099834 0x437f0000=ovl1_D_80099838 */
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

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct TileSurf {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
} TileSurf;

typedef struct Backdrop {
    u8 pad00[0xC];
    TileSurf *surf;
} Backdrop;

typedef struct TitleQuad {
    u8 pad00[8];
    u32 material;
    u8 pad0C[8];
    u16 uv[4][2];
    u8 rgba[4][4];
} TitleQuad;

typedef struct StarMesh {
    u16 numTiles;
    u8 pad02[0x62];
    u32 numVerts;
    u8 pad68[0x50];
    u32 numPolys;
    TitleQuad tiles[48];
    Vec3 verts[192];
} StarMesh;

typedef struct Star {
    f32 time;
    Backdrop *shown;
    Backdrop *next;
    u8 mode;
    u8 pad0D[7];
    StarMesh *mesh;
} Star;

void ovl1_func_800b3518(Star *s) {
    s32 startCol = 0;
    s32 step = 0;
    u32 numTiles = 0;
    StarMesh *m = s->mesh;
    TileSurf *shown = s->shown->surf;
    TileSurf *next = s->next->surf;
    f32 x0 = 0.0f;
    f32 y0 = 0.0f;
    u8 mode = s->mode;
    u32 i;
    s32 k;

    switch (mode) {
    case 0:
        y0 = -(f32)shown->rows / 2.0f;
        x0 = -(f32)shown->cols / 2.0f + s->time - 1.0f;
        step = 1;
        numTiles = shown->rows * 3;
        startCol = (s32)s->time;
        startCol--;
        break;
    case 1:
        y0 = -(f32)shown->rows / 2.0f;
        x0 = (f32)shown->cols / 2.0f - s->time;
        step = -1;
        numTiles = shown->rows * 3;
        startCol = (s32)s->time;
        startCol = shown->cols - startCol;
        break;
    case 2:
    case 3:
        break;
    }

    m->numTiles = numTiles;
    m->numVerts = numTiles * 4;
    m->numPolys = numTiles;

    k = 0;
    for (i = 0; i < numTiles; k += 4, i++) {
        TitleQuad *tile = &m->tiles[i];
        u32 col = (u32)startCol + ((i % 3 == 1) ? (u32)step : 0);
        u32 cols = shown->cols;
        u32 ccol = col;
        s32 jj, ii;
        s32 xi;
        f32 f;
        do { if (((u32)col << 1) & 1U) col = 0; } while (0);
        if (ccol >= cols) {
            ccol = cols - 1;
        }
        do { do { if (((u32)ccol << 1) & 1U) ccol = 0; } while (0); } while (0);
        col = ccol + (i / 3) * cols;
        tile->material = (u32)next->tiles[col] << 16;

        for (jj = 0; jj < 2; jj++) {
            do { do { do { do { do { if (((u32)jj << 1) & 1U) jj = 0; } while (0); } while (0); } while (0); } while (0); } while (0);
            for (ii = 0; ii < 2; ii++) {
                m->verts[k + ii + jj * 2].x = x0 + (f32)ii;
                m->verts[k + ii + jj * 2].y = y0 + (f32)jj;
                m->verts[k + ii + jj * 2].z = 0.0f;
            }
        }

        if (x0 < 0.0f) {
            xi = (s32)x0;
        } else {
            xi = (s32)(x0 + 1.0f);
        }
        f = x0 - (f32)xi + 1.0f;

        switch (s->mode) {
        case 0: {
            u16 u = (u16)(u32)(f * 4096.0f);
            u8 c = (u8)(u32)(f * 255.0f);
            switch (i % 3) {
            case 2:
                m->verts[k].x = (f32)(xi - 1);
                m->verts[k + 2].x = (f32)(xi - 1);
                m->verts[k + 1].x -= 1.0f;
                m->verts[k + 3].x -= 1.0f;
                tile->uv[0][0] = 0;
                tile->uv[1][0] = u;
                tile->uv[2][0] = u;
                tile->uv[3][0] = 0;
                tile->rgba[3][3] = 0xFF;
                tile->rgba[2][3] = 0xFF;
                tile->rgba[1][3] = 0xFF;
                tile->rgba[0][3] = 0xFF;
                break;
            case 0:
                m->verts[k + 1].x = (f32)xi;
                m->verts[k + 3].x = (f32)xi;
                tile->uv[0][0] = u;
                tile->uv[1][0] = 0x1000;
                tile->uv[2][0] = 0x1000;
                tile->uv[3][0] = u;
                tile->rgba[0][3] = 0xFF;
                tile->rgba[1][3] = c;
                tile->rgba[2][3] = c;
                tile->rgba[3][3] = 0xFF;
                break;
            case 1:
                m->verts[k].x = (f32)xi;
                m->verts[k + 2].x = (f32)xi;
                tile->uv[0][0] = 0;
                tile->uv[1][0] = u;
                tile->uv[2][0] = u;
                tile->uv[3][0] = 0;
                tile->rgba[0][3] = c;
                tile->rgba[1][3] = 0;
                tile->rgba[2][3] = 0;
                tile->rgba[3][3] = c;
                break;
            }
            break;
        }
        case 1: {
            u16 u = (u16)(u32)((1.0f - f) * 4096.0f);
            u8 c = (u8)(u32)((1.0f - f) * 255.0f);
            switch (i % 3) {
            case 2:
                m->verts[k + 1].x = (f32)(xi + 1);
                m->verts[k + 3].x = (f32)(xi + 1);
                m->verts[k].x += 1.0f;
                m->verts[k + 2].x += 1.0f;
                tile->uv[0][0] = 0x1000 - u;
                tile->uv[1][0] = 0x1000;
                tile->uv[2][0] = 0x1000;
                tile->uv[3][0] = 0x1000 - u;
                tile->rgba[3][3] = 0xFF;
                tile->rgba[2][3] = 0xFF;
                tile->rgba[1][3] = 0xFF;
                tile->rgba[0][3] = 0xFF;
                break;
            case 0:
                m->verts[k].x = (f32)xi;
                m->verts[k + 2].x = (f32)xi;
                tile->uv[0][0] = 0;
                tile->uv[1][0] = 0x1000 - u;
                tile->uv[2][0] = 0x1000 - u;
                tile->uv[3][0] = 0;
                tile->rgba[0][3] = c;
                tile->rgba[1][3] = 0xFF;
                tile->rgba[2][3] = 0xFF;
                tile->rgba[3][3] = c;
                break;
            case 1:
                m->verts[k + 1].x = (f32)xi;
                m->verts[k + 3].x = (f32)xi;
                tile->uv[0][0] = 0x1000 - u;
                tile->uv[1][0] = 0x1000;
                tile->uv[2][0] = 0x1000;
                tile->uv[3][0] = 0x1000 - u;
                tile->rgba[0][3] = 0;
                tile->rgba[1][3] = c;
                tile->rgba[2][3] = c;
                tile->rgba[3][3] = 0;
                break;
            }
            break;
        }
        }

        if (i % 3 == 2) {
            x0 += 0.0f;
            y0 += 1.0f;
        }
    }
}
