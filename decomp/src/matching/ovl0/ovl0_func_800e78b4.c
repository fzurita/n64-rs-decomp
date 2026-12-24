/* @rodata_f32 0x437f0000=ovl0_D_80099fac 0x3fc90fdb=ovl0_D_80099fb0 0x3f800000=ovl0_D_80099fb4 0x4f000000=ovl0_D_80099fb8,ovl0_D_80099fbc,ovl0_D_80099fc0,ovl0_D_80099fc8,ovl0_D_80099fcc,ovl0_D_80099fd4,ovl0_D_80099fd8,ovl0_D_80099fdc,ovl0_D_80099fe0,ovl0_D_80099fe4,ovl0_D_80099fe8,ovl0_D_80099fec,ovl0_D_80099ff0,ovl0_D_80099ff8,ovl0_D_80099ffc,ovl0_D_8009a000,ovl0_D_8009a008,ovl0_D_8009a00c,ovl0_D_8009a014,ovl0_D_8009a018,ovl0_D_8009a01c,ovl0_D_8009a020,ovl0_D_8009a024,ovl0_D_8009a028,ovl0_D_8009a030,ovl0_D_8009a034,ovl0_D_8009a038,ovl0_D_8009a040,ovl0_D_8009a044,ovl0_D_8009a04c,ovl0_D_8009a050,ovl0_D_8009a054 0x3f000000=ovl0_D_80099fc4,ovl0_D_80099fd0,ovl0_D_80099ff4,ovl0_D_8009a004,ovl0_D_8009a010,ovl0_D_8009a02c,ovl0_D_8009a03c,ovl0_D_8009a048 */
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
} Vec3_800e78b4;

typedef struct {
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
} AiSense_800e78b4;

extern f32 func_80016ce0(f32);

void ovl0_func_800e78b4(s32 probe, Vec3_800e78b4 *n, f32 dist, AiSense_800e78b4 *s) {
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
        s->grid[3][0] = (u8)(dirs[0] * toByte);
        s->grid[3][2] = (u8)(dirs[4] * toByte);
        if (s->grid[1][1] == 0xFF) {
            s->grid[2][1] = (u8)(dirs[6] * toByte);
        } else {
            s->grid[2][1] = (u8)(((f32)s->grid[1][1] + (f32)s->grid[3][1]) * 0.5f);
        }
        if (s->grid[5][1] == 0xFF) {
            s->grid[4][1] = (u8)(dirs[2] * toByte);
        } else {
            s->grid[4][1] = (u8)(((f32)s->grid[5][1] + (f32)s->grid[3][1]) * 0.5f);
        }
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[2][0] = (u8)(dirs[7] * toByte);
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[4][0] = (u8)(dirs[1] * toByte);
        dirs[5] = dirs[4] * (dirs[6] / dist);
        if (dirs[5] > range) {
            dirs[5] = range;
        }
        s->grid[2][2] = (u8)(dirs[5] * toByte);
        dirs[3] = dirs[4] * (dirs[2] / dist);
        if (dirs[3] > range) {
            dirs[3] = range;
        }
        s->grid[4][2] = (u8)(dirs[3] * toByte);
        break;
    case 1:
        s->grid[1][0] = (u8)(dirs[0] * toByte);
        s->grid[1][2] = (u8)(dirs[4] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[2][1] = (u8)(dirs[2] * toByte);
        } else {
            s->grid[2][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[1][1]) * 0.5f);
        }
        s->grid[0][1] = (u8)(dirs[6] * toByte);
        if (s->grid[2][0] == 0xFF) {
            dirs[1] = dirs[0] * (dirs[2] / dist);
            if (dirs[1] > range) {
                dirs[1] = range;
            }
            s->grid[2][0] = (u8)(dirs[1] * toByte);
        } else {
            s->grid[2][0] = (u8)(((f32)s->grid[1][0] + (f32)s->grid[3][0]) * 0.5f);
        }
        if (s->grid[2][2] == 0xFF) {
            dirs[3] = dirs[4] * (dirs[2] / dist);
            if (dirs[3] > range) {
                dirs[3] = range;
            }
            s->grid[2][2] = (u8)(dirs[3] * toByte);
        } else {
            s->grid[2][2] = (u8)(((f32)s->grid[1][2] + (f32)s->grid[3][2]) * 0.5f);
        }
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[0][0] = (u8)(dirs[7] * toByte);
        dirs[5] = dirs[4] * (dirs[6] / dist);
        if (dirs[5] > range) {
            dirs[5] = range;
        }
        s->grid[0][2] = (u8)(dirs[5] * toByte);
        break;
    case 2:
        s->grid[5][0] = (u8)(dirs[0] * toByte);
        s->grid[5][2] = (u8)(dirs[4] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[4][1] = (u8)(dirs[6] * toByte);
        } else {
            s->grid[4][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[5][1]) * 0.5f);
        }
        s->grid[6][1] = (u8)(dirs[2] * toByte);
        if (s->grid[4][0] == 0xFF) {
            dirs[7] = dirs[0] * (dirs[6] / dist);
            if (dirs[7] > range) {
                dirs[7] = range;
            }
            s->grid[4][0] = (u8)(dirs[7] * toByte);
        } else {
            s->grid[4][0] = (u8)(((f32)s->grid[5][0] + (f32)s->grid[3][0]) * 0.5f);
        }
        if (s->grid[4][2] == 0xFF) {
            dirs[5] = dirs[4] * (dirs[6] / dist);
            if (dirs[5] > range) {
                dirs[5] = range;
            }
            s->grid[4][2] = (u8)(dirs[5] * toByte);
        } else {
            s->grid[4][2] = (u8)(((f32)s->grid[5][2] + (f32)s->grid[3][2]) * 0.5f);
        }
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[6][0] = (u8)(dirs[1] * toByte);
        dirs[3] = dirs[4] * (dirs[2] / dist);
        if (dirs[3] > range) {
            dirs[3] = range;
        }
        s->grid[6][2] = (u8)(dirs[3] * toByte);
        break;
    }
}
