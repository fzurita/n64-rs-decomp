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
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad[3];
    s8 maxH;
    u8 pad4;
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
} WorldMap;

typedef struct {
    Vec3 pos;           /* 0x00 */
    Vec3 normal;        /* 0x0C */
    f32 t;              /* 0x18 */
    f32 dist;           /* 0x1C */
} WorldHit;

extern f32 func_8005c7e0(f32, f32, s32, WorldHit *);
extern f32 func_8005d4d4(f32, f32, f32, f32, f32, f32, TerrainTile *);
extern WorldMap D_80127990;

s32 func_8005d7a0(Vec3 *from, Vec3 *delta, s32 cache, WorldHit *out) {
    f32 x, y, z;
    f32 dx, dy, dz;
    f32 t;
    f32 stepX, stepZ;
    f32 tx, tz;
    u16 *cell;
    s32 oob;
    TerrainTile *tile;

    x = (from->x - D_80127990.minX) * 0.5f;
    t = 0.0f;
    if (x == 0.0f) {
        x = 0.1f;
    }
    z = (from->z - D_80127990.minZ) * 0.5f;
    if (z == 0.0f) {
        z = 0.1f;
    }
    dx = delta->x * 0.5f;
    dz = delta->z * 0.5f;
    {
        f32 hScale = D_80127990.heightScale;
        dy = (delta->y / hScale) * 256.0f;
        oob = 0;
        y = ((from->y - D_80127990.baseHeight) / hScale) * 256.0f;
    }

    if (x < 0.0f) {
        cell = D_80127990.grid;
        oob = 1;
    } else if (x >= (f32)D_80127990.width) {
        oob = 1;
        cell = &D_80127990.grid[D_80127990.width - 1];
    } else if (dx < 0.0f && (x - (f32)(s32)x) == 0.0f) {
        cell = &D_80127990.grid[(s32)x - 1];
    } else {
        cell = &D_80127990.grid[(s32)x];
    }

    if (z >= (f32)D_80127990.height) {
        oob = 1;
        cell += D_80127990.width * (D_80127990.height - 1);
    } else if (z < 0.0f) {
        oob = 1;
    } else if (dz < 0.0f && (z - (f32)(s32)z) == 0.0f) {
        cell += D_80127990.width * ((s32)z - 1);
    } else {
        cell += D_80127990.width * (s32)z;
    }

    if (x + dx >= (f32)D_80127990.width || x + dx < 0.0f) {
        oob = 1;
    }
    if (z + dz >= (f32)D_80127990.height || z + dz < 0.0f) {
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
                tile = &D_80127990.tiles[*cell & 0x1FFF];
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
                    tx = func_8005d4d4(lx, y, lz, dx * 4.0f, dy, dz * 4.0f, tile);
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
            tile = &D_80127990.tiles[*cell & 0x1FFF];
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
                tz = func_8005d4d4(lx, y, lz, stepX * 4.0f, dy * tx, dz * tx * 4.0f, tile);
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
            if (!oob || ((s32)x > 0 && (s32)x < (s32)D_80127990.width)) {
                if (dx >= 0.0f) {
                    cell++;
                } else {
                    cell--;
                }
            }
        } else {
            tile = &D_80127990.tiles[*cell & 0x1FFF];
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
                tx = func_8005d4d4(lx, y, lz, dx * tz * 4.0f, dy * tz, stepZ * 4.0f, tile);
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
            if (!oob || ((s32)z > 0 && (s32)z < (s32)D_80127990.height)) {
                if (dz >= 0.0f) {
                    cell += D_80127990.width;
                } else {
                    cell -= D_80127990.width;
                }
            }
        }
    }

    if (t < 1.0f) {
        if (out != NULL) {
            f32 dist;
            func_8005c7e0(from->x + delta->x * t, from->z + delta->z * t, cache, out);
            dist = sqrtf(delta->x * delta->x + delta->y * delta->y + delta->z * delta->z) * t;
            out->t = t;
            out->dist = dist;
        }
        return 1;
    }
    return 0;
}
