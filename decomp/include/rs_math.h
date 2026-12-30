/* rs_math.h - Canonical Rogue Squadron vector, matrix, and color primitives. */
#ifndef RS_MATH_H
#define RS_MATH_H

#include "types.h"

typedef struct Vec3f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} Vec3f; /* sizeof == 0x0C */

typedef Vec3f Vec3;

typedef struct Vec3s {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} Vec3s; /* sizeof == 0x06 */

/* 8-byte aligned HOB / RSP vertex position or normal */
typedef struct Vec3sPad {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ s16 pad;
} Vec3sPad; /* sizeof == 0x08 */

typedef struct Color4 {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} Color4; /* sizeof == 0x04 */

typedef struct Mat3x4 {
    /* 0x00 */ f32 m[12];
} Mat3x4; /* sizeof == 0x30 */

#endif /* RS_MATH_H */
