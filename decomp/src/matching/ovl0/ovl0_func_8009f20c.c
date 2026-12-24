/* @rodata_f32 0x447a0000=ovl0_D_800963fc */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    u8 padC[0x30 - 0xC];
} Corner;

extern f32 func_800188a4(Vec3f *);

s32 ovl0_func_8009f20c(Vec3f *pos, u8 *state, Corner *corners, f32 max_dist, u8 *laps) {
    Vec3f d;
    f32 best_dist = 1000.0f;
    u8 i;
    u8 best;

    for (i = 0; i < 4; i++) {
        f32 dist;
        d.x = corners[i].pos.x - pos->x;
        d.y = corners[i].pos.y - pos->y;
        d.z = corners[i].pos.z - pos->z;
        dist = func_800188a4(&d);
        if (dist < best_dist) {
            best_dist = dist;
            best = i;
        }
    }

    if (best_dist > max_dist) {
        return 0;
    }
    if (best == state[1]) {
        return 1;
    }

    switch (state[0]) {
        case 0:
            i = (state[1] == 3) ? 0 : (state[1] + 1);
            if (best == i) {
                state[1] = best;
                state[0] = 1;
                return 1;
            }
            i = (state[1] == 0) ? 3 : (state[1] - 1);
            if (best == i) {
                state[1] = best;
                state[0] = 2;
                return 1;
            }
            return 0;
        case 1:
            i = (state[1] == 3) ? 0 : (state[1] + 1);
            if (best == i) {
                if (best == 0) {
                    (*laps)++;
                }
                state[1] = i;
                return 1;
            }
            return 0;
        case 2:
            i = (state[1] == 0) ? 3 : (state[1] - 1);
            if (best == i) {
                if (best == 3) {
                    (*laps)++;
                }
                state[1] = i;
                return 1;
            }
            return 0;
    }
    return 0;
}
