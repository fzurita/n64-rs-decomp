/* @rodata_f32 0x437f0000=ovl0_D_8009a058 0x3fc90fdb=ovl0_D_8009a05c 0x3f800000=ovl0_D_8009a060 0x4f000000=ovl0_D_8009a064,ovl0_D_8009a068,ovl0_D_8009a06c,ovl0_D_8009a070,ovl0_D_8009a074,ovl0_D_8009a078,ovl0_D_8009a07c,ovl0_D_8009a080,ovl0_D_8009a088,ovl0_D_8009a090,ovl0_D_8009a094,ovl0_D_8009a098,ovl0_D_8009a09c,ovl0_D_8009a0a0,ovl0_D_8009a0a4,ovl0_D_8009a0ac,ovl0_D_8009a0b4,ovl0_D_8009a0b8,ovl0_D_8009a0bc 0x3f000000=ovl0_D_8009a084,ovl0_D_8009a08c,ovl0_D_8009a0a8,ovl0_D_8009a0b0 */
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
    f32 x, y, z;
} Vec3_800e84d4;

typedef struct {
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
} AiSense_800e84d4;

extern f32 func_80016ce0(f32);

void ovl0_func_800e84d4(s32 probe, Vec3_800e84d4 *n, f32 dist, AiSense_800e84d4 *s) {
    f32 dirs[8];
    f32 range = s->range;
    f32 toByte = 255.0f / range;
    f32 k;

    k = (1.0f - (func_80016ce0(n->z) / 1.5707964f)) * dist;
    dirs[0] = dist + k;
    if (dirs[0] < 0.0f) {
        dirs[0] = 0.0f;
    }
    if (dirs[0] > range) {
        dirs[0] = range;
    }
    dirs[4] = dist - k;
    if (dirs[4] < 0.0f) {
        dirs[4] = 0.0f;
    }
    if (dirs[4] > range) {
        dirs[4] = range;
    }
    k = (func_80016ce0(n->x) / 1.5707964f) * (range - dist);
    dirs[6] = dist + k;
    dirs[2] = dist - k;

    switch (probe) {
    case 0:
        s->grid[3][1] = (u8)(dirs[0] * toByte);
        s->grid[2][2] = (u8)(dirs[6] * toByte);
        s->grid[4][2] = (u8)(dirs[2] * toByte);
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[2][1] = (u8)(dirs[7] * toByte);
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[4][1] = (u8)(dirs[1] * toByte);
        break;
    case 1:
        s->grid[1][1] = (u8)(dirs[0] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[2][2] = (u8)(dirs[2] * toByte);
            dirs[1] = dirs[0] * (dirs[2] / dist);
            if (dirs[1] > range) {
                dirs[1] = range;
            }
            s->grid[2][1] = (u8)(dirs[1] * toByte);
        } else {
            s->grid[2][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[1][1]) * 0.5f);
            s->grid[2][2] = (u8)(((f32)s->grid[3][2] + (f32)s->grid[1][2]) * 0.5f);
        }
        s->grid[0][2] = (u8)(dirs[6] * toByte);
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[0][1] = (u8)(dirs[7] * toByte);
        break;
    case 2:
        s->grid[5][1] = (u8)(dirs[0] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[4][2] = (u8)(dirs[6] * toByte);
            dirs[7] = dirs[0] * (dirs[6] / dist);
            if (dirs[7] > range) {
                dirs[7] = range;
            }
            s->grid[4][1] = (u8)(dirs[7] * toByte);
        } else {
            s->grid[4][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[5][1]) * 0.5f);
            s->grid[4][2] = (u8)(((f32)s->grid[3][2] + (f32)s->grid[5][2]) * 0.5f);
        }
        s->grid[6][2] = (u8)(dirs[2] * toByte);
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[6][1] = (u8)(dirs[1] * toByte);
        break;
    }
}
