/* Merged Pure-C TU: main/engine/sys/collision (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "f5_fpu_intrinsics.h"
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    s32 x, y, z;
} Vec3i;
typedef struct {
    Vec3f pos;
    Vec3f normal;
} WorldHit;
typedef struct {
    Vec3i pos;
    Vec3i normal;
} WorldHitI;
typedef struct {
    u8 pad[5];
    s8 h[25];
} TileRec;
typedef struct {
    u16 *tileMap;
    TileRec *tileRecords;
    u32 f08;
    u32 f0C;
    f32 heightScale;
    u32 f14;
    f32 heightBase;
    u32 f1C;
    f32 minX;
    f32 maxX;
    u32 f28;
    f32 minZ;
    f32 maxZ;
    u32 f34;
    u16 mapWidth;
    u16 mapHeight;
} WorldMap;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    u8 pad[5];
    s8 h[5][5];
} TerrainTile;
typedef struct {
    u16 *grid;          /* 0x00 */
    TerrainTile *tiles; /* 0x04 */
    u8 pad08[0x08];
    f32 heightScale;    /* 0x10 */
    u8 pad14[0x04];
    f32 baseHeight;     /* 0x18 */
    u8 pad1C[0x04];
    f32 minX;           /* 0x20 */
    f32 sizeX;          /* 0x24 */
    u8 pad28[0x04];
    f32 minZ;           /* 0x2C */
    f32 sizeZ;          /* 0x30 */
    u8 pad34[0x04];
    u16 width;          /* 0x38 */
    u16 height;         /* 0x3A */
} WorldHeightMap;
typedef struct {
    Vec3 pos;
    Vec3 normal;
} WorldHeightHit;
typedef struct {
    u8 pad0[5];
    s8 heights[5][5];
} TileHeights;
typedef struct {
    u8 pad[3];
    s8 maxH;
    u8 pad4;
    s8 h[5][5];
} TerrainLosTile;
typedef struct {
    u16 *grid;          /* 0x00 */
    TerrainLosTile *tiles; /* 0x04 */
    u8 pad08[0x08];
    f32 heightScale;    /* 0x10 */
    u8 pad14[0x04];
    f32 baseHeight;     /* 0x18 */
    u8 pad1C[0x04];
    f32 minX;           /* 0x20 */
    f32 sizeX;          /* 0x24 */
    u8 pad28[0x04];
    f32 minZ;           /* 0x2C */
    f32 sizeZ;          /* 0x30 */
    u8 pad34[0x04];
    u16 width;          /* 0x38 */
    u16 height;         /* 0x3A */
} WorldLosMap;
typedef struct {
    Vec3 pos;           /* 0x00 */
    Vec3 normal;        /* 0x0C */
    f32 t;              /* 0x18 */
    f32 dist;           /* 0x1C */
} WorldLosHit;
typedef struct {
    u8 pad_0[2];
    u8 flags;
    u8 pad_3[2];
    s8 heights[5][5];
} Tile;
typedef struct {
    u16 *grid;
    Tile *tiles;
    u8 pad_8[0x18];
    f32 boxMinX;
    f32 boxMaxX;
    u8 pad_28[4];
    f32 boxMinZ;
    f32 boxMaxZ;
    u8 pad_34[4];
    u16 width;
} World;

extern s32 g_WaterSampleLevel;

f32 World_GetHeight(f32 x, f32 z, s32 cache, WorldHit *out) {
    extern WorldMap world_hmap;

    f32 fx, fz;
    s32 ix, iz;
    s32 qx, qz;
    TileRec *rec;
    f32 scale;
    f32 h;
    WorldMap *wm;
    s32 base, dx, dz;

    fx = x - world_hmap.minX;
    if (fx < 0.0f) {
        fx = fx - (f32)(s32)(fx * 0.5f) * 2.0f + 2.0f;
    } else if (fx >= world_hmap.maxX) {
        fx = fx - (f32)(s32)(fx * 0.5f) * 2.0f;
    }
    fx *= 2.0f;
    ix = (s32)fx;
    fx -= (f32)ix;
    qx = ix % 4;
    ix /= 4;

    fz = z - world_hmap.minZ;
    if (fz < 0.0f) {
        fz = fz - (f32)(s32)(fz * 0.5f) * 2.0f + 2.0f;
    } else if (fz >= world_hmap.maxZ) {
        fz = fz - (f32)(s32)(fz * 0.5f) * 2.0f;
    }
    fz *= 2.0f;
    iz = (s32)fz;
    fz -= (f32)iz;
    qz = iz % 4;
    iz /= 4;

    if (ix < 0) goto oob;
    wm = &world_hmap;
    if (ix >= (s32)wm->mapWidth || iz < 0 || iz >= (s32)wm->mapHeight) {
        if ((((u32)out) << 1) & 1U) {
            WorldHitI *outi = (WorldHitI *)out;
            s32 a, b;
            do { do { do { do { do { do { out->pos.x = wm->heightScale; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
            rec = (TileRec *)out;
            do { do { do { do { do { do { out->pos.z = (f32)rec->h[0]; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
            base = outi->pos.x;
            do { do { do { outi->pos.y = base; } while (0); } while (0); } while (0);
            a = outi->pos.x;
            b = outi->pos.z;
            dx = outi->normal.x;
            dz = outi->normal.z;
            outi->pos.y = a + dx + dz;
            outi->pos.z = b + dx - dz;
        }
    oob:
        if (out != NULL) {
            out->pos.x = x;
            out->pos.y = 0.0f;
            out->pos.z = z;
            out->normal.x = 0.0f;
            out->normal.y = 1.0f;
            out->normal.z = 0.0f;
        }
        return 0.0f;
    }

    scale = wm->heightScale * 0.00390625f;
    rec = &wm->tileRecords[world_hmap.tileMap[ix + iz * wm->mapWidth] & 0x1FFF];
    if (fx - fz >= 0.0f) {
        s32 r0 = qz * 5;
        s32 r0p1 = r0 + 1;
        s32 r1p1;
        base = rec->h[qx + r0p1];
        dx = rec->h[qx + r0] - base;
        r1p1 = (qz + 1) * 5 + 1;
        dz = rec->h[qx + r1p1] - base;
        h = (1.0f - fx) * (f32)dx;
        h += fz * (f32)dz;
        h += (f32)base;
        if (out != NULL) {
            out->normal.x = (f32)dx * scale;
            out->normal.y = 1.0f;
            out->normal.z = (f32)(-dz) * scale;
        }
    } else {
        s32 r1 = (qz + 1) * 5;
        s32 r1p1 = r1 + 1;
        base = rec->h[qx + r1];
        dx = rec->h[qx + r1p1] - base;
        dz = rec->h[qx + qz * 5] - base;
        h = fx * (f32)dx;
        h += (1.0f - fz) * (f32)dz;
        h += (f32)base;
        if (out != NULL) {
            out->normal.x = (f32)(-dx) * scale;
            out->normal.y = 1.0f;
            out->normal.z = (f32)dz * scale;
        }
    }
    h *= scale;
    h += world_hmap.heightBase;
    if (out != NULL) {
        out->pos.x = x;
        out->pos.y = h;
        out->pos.z = z;
        scale = sqrtf(out->normal.x * out->normal.x + 1.0f + out->normal.z * out->normal.z);
        out->normal.x /= scale;
        out->normal.y /= scale;
        out->normal.z /= scale;
    }
    return h;
}

f32 World_GetHeightEx(const f32 x, const f32 z, s32 cache, WorldHeightHit *out) {
    extern WorldHeightMap world_hmap;

        s8 h[4][4];
    Vec3 n[3];
    f32 rx, rz, scaleY, invScale, invScaleSq;
    s32 tx, tz, subX, subZ;
    TerrainTile *tile;
    TerrainTile *adj;
    s32 h12, h21;
    f32 ht;
    f32 dx, dz, len, w;

    rx = x - world_hmap.minX;
    invScale = 256.0f / world_hmap.heightScale;
    if (rx < 0.0f) {
        rx = (rx - 2.0f * (f32)(s32)(rx * 0.5f)) + 2.0f;
    } else if (rx >= world_hmap.sizeX) {
        rx -= 2.0f * (f32)(s32)(rx * 0.5f);
    }
    rx *= 2.0f;
    tx = (s32)rx;
    rx -= (f32)tx;
    subX = tx % 4;
    tx /= 4;

    rz = z - world_hmap.minZ;
    if (rz < 0.0f) {
        rz = (rz - 2.0f * (f32)(s32)(rz * 0.5f)) + 2.0f;
    } else if (rz >= world_hmap.sizeZ) {
        rz -= 2.0f * (f32)(s32)(rz * 0.5f);
    }
    rz *= 2.0f;
    tz = (s32)rz;
    rz -= (f32)tz;
    subZ = tz % 4;
    tz /= 4;

    if (tx < 0 || tx >= world_hmap.width || tz < 0 || tz >= world_hmap.height) {
        if (out != NULL) {
            out->pos.x = x;
            out->pos.y = 0.0f;
            out->pos.z = z;
            out->normal.x = 0.0f;
            out->normal.y = 1.0f;
            out->normal.z = 0.0f;
        }
        return 0.0f;
    }

    tile = &world_hmap.tiles[world_hmap.grid[tx + tz * world_hmap.width] & 0x1FFF];
    h[1][1] = tile->h[subZ][subX];
    h[1][2] = tile->h[subZ][subX + 1];
    h[2][1] = tile->h[subZ + 1][subX];
    h[2][2] = tile->h[subZ + 1][subX + 1];
    scaleY = world_hmap.heightScale * 0.00390625f;

    if (subX == 0) {
        adj = (tx > 0) ? &world_hmap.tiles[world_hmap.grid[tz * world_hmap.width + tx - 1] & 0x1FFF] : tile;
        h[1][0] = adj->h[subZ][2];
        h[2][0] = adj->h[subZ + 1][2];
    } else {
        h[1][0] = tile->h[subZ][subX - 1];
        h[2][0] = tile->h[subZ + 1][subX - 1];
    }
    if (subX == 3) {
        adj = (tx < world_hmap.width - 1) ? &world_hmap.tiles[world_hmap.grid[tz * world_hmap.width + tx + 1] & 0x1FFF] : tile;
        h[1][3] = adj->h[subZ][1];
        h[2][3] = adj->h[subZ + 1][1];
    } else {
        h[1][3] = tile->h[subZ][subX + 2];
        h[2][3] = tile->h[subZ + 1][subX + 2];
    }
    if (subZ == 0) {
        adj = (tz > 0) ? &world_hmap.tiles[world_hmap.grid[tx + (tz - 1) * world_hmap.width] & 0x1FFF] : tile;
        h[0][1] = adj->h[2][subX];
        h[0][2] = adj->h[2][subX + 1];
    } else {
        h[0][1] = tile->h[subZ - 1][subX];
        h[0][2] = tile->h[subZ - 1][subX + 1];
    }
    if (subZ == 3) {
        adj = (tz < world_hmap.height - 1) ? &world_hmap.tiles[world_hmap.grid[tx + (tz + 1) * world_hmap.width] & 0x1FFF] : tile;
        h[3][1] = adj->h[1][subX];
        h[3][2] = adj->h[1][subX + 1];
    } else {
        h[3][1] = tile->h[subZ + 2][subX];
        h[3][2] = tile->h[subZ + 2][subX + 1];
    }

    do { dx = (f32)(h[1][0] - (h12 = h[1][2])); h21 = h[2][1]; invScaleSq = invScale * invScale; } while (0);
    dz = (f32)(h[0][1] - h21);
    len = sqrtf(dx * dx + invScaleSq + dz * dz);
    n[1].x = dx / len;
    n[1].y = invScale / len;
    n[1].z = dz / len;

    dx = (f32)(h21 - h[2][3]);
    dz = (f32)(h12 - h[3][2]);
    len = sqrtf(dx * dx + invScaleSq + dz * dz);
    n[2].x = dx / len;
    n[2].y = invScale / len;
    n[2].z = dz / len;

    if (rx - rz >= 0.0f) {
        w = 1.0f - rx;
        tx = h[1][1] - h12;
        ht = w * (f32)tx;
        tz = h[2][2] - h12;
        ht += rz * (f32)tz;
        ht += (f32)h12;
        if (out != NULL) {
            dx = (f32)(h[1][1] - h[1][3]);
            dz = (f32)(h[0][2] - h[2][2]);
            len = sqrtf(dx * dx + invScaleSq + dz * dz);
            n[0].x = dx / len;
            n[0].y = invScale / len;
            n[0].z = dz / len;
            out->normal.x = n[0].x + (n[1].x - n[0].x) * w + (n[2].x - n[0].x) * rz;
            out->normal.y = n[0].y + (n[1].y - n[0].y) * w + (n[2].y - n[0].y) * rz;
            out->normal.z = n[0].z + (n[1].z - n[0].z) * w + (n[2].z - n[0].z) * rz;
            len = 1.0f / sqrtf(out->normal.x * out->normal.x + out->normal.y * out->normal.y + out->normal.z * out->normal.z);
            out->normal.x *= len;
            out->normal.y *= len;
            out->normal.z *= len;
        }
    } else {
        tx = h[2][2] - h21;
        ht = rx * (f32)tx;
        w = 1.0f - rz;
        tz = h[1][1] - h21;
        ht += w * (f32)tz;
        ht += (f32)h21;
        if (out != NULL) {
            dx = (f32)(h[2][0] - h[2][2]);
            dz = (f32)(h[1][1] - h[3][1]);
            len = sqrtf(dx * dx + invScaleSq + dz * dz);
            n[0].x = dx / len;
            n[0].y = invScale / len;
            n[0].z = dz / len;
            out->normal.x = n[0].x + (n[2].x - n[0].x) * rx + (n[1].x - n[0].x) * w;
            out->normal.y = n[0].y + (n[2].y - n[0].y) * rx + (n[1].y - n[0].y) * w;
            out->normal.z = n[0].z + (n[2].z - n[0].z) * rx + (n[1].z - n[0].z) * w;
            len = 1.0f / sqrtf(out->normal.x * out->normal.x + out->normal.y * out->normal.y + out->normal.z * out->normal.z);
            out->normal.x *= len;
            out->normal.y *= len;
            out->normal.z *= len;
        }
    }

    ht *= scaleY;
    ht += world_hmap.baseHeight;
    if (out != NULL) {
        out->pos.x = x;
        out->pos.y = ht;
        out->pos.z = z;
    }
    return ht;
}

f32 World_LosStep(f32 x0, f32 y0, f32 z0, f32 dx, f32 dy, f32 dz, TileHeights *tile) {
    s32 row, col;
    f32 bestT;

    if (x0 + dx < -0.001f) {
        x0 += 4.0f;
    }
    if (z0 + dz < -0.001f) {
        z0 += 4.0f;
    }

    bestT = 1.0f;
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            f32 nx, nz, num, den, t;

            nx = (f32)(tile->heights[row + 1][col] - tile->heights[row + 1][col + 1]);
            nz = (f32)(tile->heights[row][col + 1] - tile->heights[row + 1][col + 1]);
            num = ((f32)col + 1.0f - x0) * nx + ((f32)tile->heights[row + 1][col + 1] - y0) + ((f32)row + 1.0f - z0) * nz;
            den = nx * dx + dy + nz * dz;
            if (num >= 0.0f && num < den) {
                t = num / den;
                if (t < bestT && (s32)(x0 + dx * t) == col && (s32)(z0 + dz * t) == row) {
                    bestT = t;
                }
            }

            nx = (f32)(tile->heights[row][col] - tile->heights[row][col + 1]);
            nz = (f32)(tile->heights[row][col] - tile->heights[row + 1][col]);
            num = ((f32)col - x0) * nx + ((f32)tile->heights[row][col] - y0) + ((f32)row - z0) * nz;
            den = nx * dx + dy + nz * dz;
            if (num >= 0.0f && num < den) {
                t = num / den;
                if (t < bestT && (s32)(x0 + dx * t) == col && (s32)(z0 + dz * t) == row) {
                    bestT = t;
                }
            }
        }
    }
    return bestT;
}

s32 World_LineOfSight(Vec3 *from, Vec3 *delta, s32 cache, WorldLosHit *out) {
    extern WorldLosMap world_hmap;

    f32 x, y, z;
    f32 dx, dy, dz;
    f32 t;
    f32 stepX, stepZ;
    f32 tx, tz;
    u16 *cell;
    s32 oob;
    TerrainLosTile *tile;

    x = (from->x - world_hmap.minX) * 0.5f;
    t = 0.0f;
    if (x == 0.0f) {
        x = 0.1f;
    }
    z = (from->z - world_hmap.minZ) * 0.5f;
    if (z == 0.0f) {
        z = 0.1f;
    }
    dx = delta->x * 0.5f;
    dz = delta->z * 0.5f;
    {
        f32 hScale = world_hmap.heightScale;
        dy = (delta->y / hScale) * 256.0f;
        oob = 0;
        y = ((from->y - world_hmap.baseHeight) / hScale) * 256.0f;
    }

    if (x < 0.0f) {
        cell = world_hmap.grid;
        oob = 1;
    } else if (x >= (f32)world_hmap.width) {
        oob = 1;
        cell = &world_hmap.grid[world_hmap.width - 1];
    } else if (dx < 0.0f && (x - (f32)(s32)x) == 0.0f) {
        cell = &world_hmap.grid[(s32)x - 1];
    } else {
        cell = &world_hmap.grid[(s32)x];
    }

    if (z >= (f32)world_hmap.height) {
        oob = 1;
        cell += world_hmap.width * (world_hmap.height - 1);
    } else if (z < 0.0f) {
        oob = 1;
    } else if (dz < 0.0f && (z - (f32)(s32)z) == 0.0f) {
        cell += world_hmap.width * ((s32)z - 1);
    } else {
        cell += world_hmap.width * (s32)z;
    }

    if (x + dx >= (f32)world_hmap.width || x + dx < 0.0f) {
        oob = 1;
    }
    if (z + dz >= (f32)world_hmap.height || z + dz < 0.0f) {
        oob = 1;
    }

    while (1) {
        if (x < 0.0f) {
            if (dx < 0.0f) {
                stepX = -1.0f - (x - (f32)(s32)x);
            } else {
                stepX = (1.0f - (f32)(s32)x) - x;
            }
        } else {
            if (dx < 0.0f) {
                stepX = (f32)(s32)x - x;
            } else {
                stepX = (f32)((s32)x + 1) - x;
            }
            if (stepX == 0.0f) {
                stepX = -1.0f;
            }
        }

        if (z < 0.0f) {
            if (dz < 0.0f) {
                stepZ = -1.0f - (z - (f32)(s32)z);
            } else {
                stepZ = (1.0f - (f32)(s32)z) - z;
            }
        } else {
            if (dz < 0.0f) {
                stepZ = (f32)(s32)z - z;
            } else {
                stepZ = (f32)((s32)z + 1) - z;
            }
            if (stepZ == 0.0f) {
                stepZ = -1.0f;
            }
        }

        tx = 1.0f;
        if (dx != 0.0f) {
            tx = stepX / dx;
        }
        tz = 1.0f;
        if (dz != 0.0f) {
            tz = stepZ / dz;
        }

        if ((f64)tx >= 1.0 && tz >= 1.0f) {
            if (dx != 0.0f || dz != 0.0f) {
                tile = &world_hmap.tiles[*cell & 0x1FFF];
                if ((f32)tile->maxH < y || (f32)tile->maxH < y + dy) {
                    f32 lx, lz;
                    if (x < 0.0f) {
                        lx = ((x + 1.0f) - (f32)(s32)x) * 4.0f;
                    } else {
                        lx = (x - (f32)(s32)x) * 4.0f;
                    }
                    if (z < 0.0f) {
                        lz = ((z + 1.0f) - (f32)(s32)z) * 4.0f;
                    } else {
                        lz = (z - (f32)(s32)z) * 4.0f;
                    }
                    tx = World_LosStep(lx, y, lz, dx * 4.0f, dy, dz * 4.0f, tile);
                    if (tx >= 1.0f) {
                        t = 1.0f;
                    } else {
                        t += tx - tx * t;
                    }
                } else {
                    t = 1.0f;
                }
            }
            break;
        } else if (tx < tz) {
            tile = &world_hmap.tiles[*cell & 0x1FFF];
            if ((f32)tile->maxH < y || (f32)tile->maxH < y + dy * tx) {
                f32 lx, lz;
                if (x < 0.0f) {
                    lx = ((x + 1.0f) - (f32)(s32)x) * 4.0f;
                } else {
                    lx = (x - (f32)(s32)x) * 4.0f;
                }
                if (z < 0.0f) {
                    lz = ((z + 1.0f) - (f32)(s32)z) * 4.0f;
                } else {
                    lz = (z - (f32)(s32)z) * 4.0f;
                }
                tz = World_LosStep(lx, y, lz, stepX * 4.0f, dy * tx, dz * tx * 4.0f, tile);
                if (tz < 1.0f) {
                    t += (tx * tz) * (1.0f - t);
                    break;
                }
            }
            {
                f32 dt = tx * (1.0f - t);
                f32 stepZ2 = dz * tx;
                f32 stepY2 = dy * tx;
                x += stepX;
                z += stepZ2;
                dx -= stepX;
                dz -= stepZ2;
                y += stepY2;
                dy -= stepY2;
                t += dt;
            }
            if (!oob || ((s32)x > 0 && (s32)x < (s32)world_hmap.width)) {
                if (dx >= 0.0f) {
                    cell++;
                } else {
                    cell--;
                }
            }
        } else {
            tile = &world_hmap.tiles[*cell & 0x1FFF];
            if ((f32)tile->maxH < y || (f32)tile->maxH < y + dy * tz) {
                f32 lx, lz;
                if (x < 0.0f) {
                    lx = ((x + 1.0f) - (f32)(s32)x) * 4.0f;
                } else {
                    lx = (x - (f32)(s32)x) * 4.0f;
                }
                if (z < 0.0f) {
                    lz = ((z + 1.0f) - (f32)(s32)z) * 4.0f;
                } else {
                    lz = (z - (f32)(s32)z) * 4.0f;
                }
                tx = World_LosStep(lx, y, lz, dx * tz * 4.0f, dy * tz, stepZ * 4.0f, tile);
                if (tx < 1.0f) {
                    t += (tz * tx) * (1.0f - t);
                    break;
                }
            }
            {
                f32 dt = tz * (1.0f - t);
                f32 stepX2 = dx * tz;
                f32 stepY2 = dy * tz;
                z += stepZ;
                dz -= stepZ;
                x += stepX2;
                dx -= stepX2;
                y += stepY2;
                dy -= stepY2;
                t += dt;
            }
            if (!oob || ((s32)z > 0 && (s32)z < (s32)world_hmap.height)) {
                if (dz >= 0.0f) {
                    cell += world_hmap.width;
                } else {
                    cell -= world_hmap.width;
                }
            }
        }
    }

    if (t < 1.0f) {
        if (out != NULL) {
            f32 dist;
            World_GetHeight(from->x + delta->x * t, from->z + delta->z * t, cache, out);
            dist = sqrtf(delta->x * delta->x + delta->y * delta->y + delta->z * delta->z) * t;
            out->t = t;
            out->dist = dist;
        }
        return 1;
    }
    return 0;
}

s32 World_GetSurfaceType(f32 x, f32 z) {
    extern World world_hmap;

    s32 ix, iz, subx, subz;
    Tile *tile;
    x -= world_hmap.boxMinX;
    if (x < 0.0f) {
        x = (x - (f32)(s32)(x * 0.5f) * 2.0f) + 2.0f;
    } else if (x >= world_hmap.boxMaxX) {
        x -= (f32)(s32)(x * 0.5f) * 2.0f;
    }
    x *= 2.0f;
    ix = (s32)x;
    subx = ix % 4;
    ix /= 4;

    z -= world_hmap.boxMinZ;
    if (z < 0.0f) {
        z = (z - (f32)(s32)(z * 0.5f) * 2.0f) + 2.0f;
    } else if (z >= world_hmap.boxMaxZ) {
        z -= (f32)(s32)(z * 0.5f) * 2.0f;
    }
    z *= 2.0f;
    iz = (s32)z;
    subz = iz % 4;
    iz /= 4;

    tile = &world_hmap.tiles[world_hmap.grid[ix + iz * world_hmap.width] & 0x1FFF];
    if ((tile->flags & 8) || ((tile->flags & 0x10) && tile->heights[subz][subx] >= g_WaterSampleLevel)) {
        return 1;
    }
    return 0;
}
