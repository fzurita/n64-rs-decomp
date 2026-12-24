/* @rodata_f32 0x437f0000=ovl0_D_8009a118,ovl0_D_8009a11c 0xbf800000=ovl0_D_8009a120,ovl0_D_8009a124 0x40400000=ovl0_D_8009a128 */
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
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
} AiSense_800e97f4;

typedef struct {
    u8 pad0[0x50];
    AiSense_800e97f4 sense;
} Ai_800e97f4;

extern s32 func_80003b60(void);

s32 ovl0_func_800e97f4(Ai_800e97f4 *ai, f32 dt, f32 *outPitch, f32 *outYaw) {
    AiSense_800e97f4 *s = &ai->sense;
    s32 row = 0;
    s32 pitchSign = 0;
    f32 pitch = 0.0f;
    f32 yaw = 0.0f;
    s32 code = 8;
    f32 ahead;

    if (s->grid[3][1] != 0xFF && (ahead = ((f32)s->grid[3][1] / 255.0f) * s->range) < s->minClear) {
        f32 bestLV[3];
        f32 bestRV[3];
        f32 firstLV[3];
        f32 firstRV[3];
        s32 bestL[3];
        s32 bestR[3];
        s32 firstL[3];
        s32 firstR[3];
        s32 i, j;
        f32 best;

        for (i = 0; i < 3; i++) {
            bestR[i] = 3;
            bestL[i] = 3;
            firstR[i] = -1;
            firstL[i] = -1;
        }
        bestLV[1] = bestRV[1] = firstLV[1] = firstRV[1] = ahead;
        bestLV[0] = bestRV[0] = firstLV[0] = firstRV[0] = ((f32)s->grid[3][0] / 255.0f) * s->range;
        bestLV[2] = bestRV[2] = firstLV[2] = firstRV[2] = ((f32)s->grid[3][2] / 255.0f) * s->range;

        for (i = 2; i >= 0; i--) {
            for (j = 0; j < 3; j++) {
                f32 v = ((f32)s->grid[i][j] / 255.0f) * s->range;
                if (v > s->minClear && firstL[j] == -1) {
                    firstL[j] = i;
                    firstLV[j] = v;
                }
                if (v > bestLV[j]) {
                    bestLV[j] = v;
                    bestL[j] = i;
                }
                v = ((f32)s->grid[6 - i][j] / 255.0f) * s->range;
                if (v > s->minClear && firstR[j] == -1) {
                    firstR[j] = 6 - i;
                    firstRV[j] = v;
                }
                if (v > bestRV[j]) {
                    bestRV[j] = v;
                    bestR[j] = 6 - i;
                }
            }
        }

        if (firstL[1] != -1 || firstR[1] != -1 || firstL[0] != -1 || firstR[0] != -1) {
            best = -1.0f;
            if (firstL[1] != -1 && firstLV[1] > best) {
                row = firstL[1];
                best = firstLV[1];
                pitchSign = 0;
            }
            if (firstR[1] != -1 && (firstRV[1] > best || (firstRV[1] == best && (func_80003b60() & 1)))) {
                row = firstR[1];
                best = firstRV[1];
                pitchSign = 0;
            }
            if (firstL[0] != -1 && (firstLV[0] > best || (firstLV[0] == best && (func_80003b60() & 1)))) {
                row = firstL[0];
                best = firstLV[0];
                pitchSign = 1;
            }
            if (firstR[0] != -1 && (firstRV[0] > best || (firstRV[0] == best && (func_80003b60() & 1)))) {
                row = firstR[0];
                best = firstRV[0];
                pitchSign = 1;
            }
        } else {
            best = -1.0f;
            if (bestLV[1] > best) {
                row = bestL[1];
                best = bestLV[1];
                pitchSign = 0;
            }
            if (bestRV[1] > best || (bestRV[1] == best && (func_80003b60() & 1))) {
                row = bestR[1];
                best = bestRV[1];
                pitchSign = 0;
            }
            if (bestLV[0] > best || (bestLV[0] == best && (func_80003b60() & 1))) {
                row = bestL[0];
                best = bestLV[0];
                pitchSign = 1;
            }
            if (bestRV[0] > best || (bestRV[0] == best && (func_80003b60() & 1))) {
                row = bestR[0];
                best = bestRV[0];
                pitchSign = 1;
            }
            if (best < s->minClear) {
                if (firstL[2] != -1 && firstLV[2] > best) {
                    row = firstL[2];
                    best = firstLV[2];
                    pitchSign = -1;
                }
                if (firstR[2] != -1 && (firstRV[2] > best || (firstRV[2] == best && (func_80003b60() & 1)))) {
                    row = firstR[2];
                    best = firstRV[2];
                    pitchSign = -1;
                }
                if (best < s->minClear) {
                    if (bestLV[2] > best || (bestLV[2] == best && (func_80003b60() & 1))) {
                        row = bestL[2];
                        best = bestLV[2];
                        pitchSign = -1;
                    }
                    if (bestRV[2] > best || (bestRV[2] == best && (func_80003b60() & 1))) {
                        row = bestR[2];
                        best = bestRV[2];
                        pitchSign = -1;
                    }
                }
            }
        }

        yaw = (s->yawSpread / 3.0f) * (f32)(row - 3);
        pitch = s->pitchSpread * (f32)pitchSign;
        if (pitch == 0.0f) {
            if (yaw == 0.0f) {
                code = 8;
            } else if (yaw < 0.0f) {
                code = 6;
            } else {
                code = 2;
            }
        } else if (pitch > 0.0f) {
            if (yaw == 0.0f) {
                code = 0;
            } else if (yaw < 0.0f) {
                code = 7;
            } else {
                code = 1;
            }
        } else {
            if (yaw == 0.0f) {
                code = 4;
            } else if (yaw < 0.0f) {
                code = 5;
            } else {
                code = 3;
            }
        }
    }
    *outPitch = pitch;
    *outYaw = yaw;
    return code;
}
