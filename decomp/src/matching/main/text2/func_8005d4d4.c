#include "types.h"

typedef struct {
    u8 pad0[5];
    s8 heights[5][5];
} TileHeights;

f32 func_8005d4d4(f32 x0, f32 y0, f32 z0, f32 dx, f32 dy, f32 dz, TileHeights *tile) {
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
