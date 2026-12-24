#ifndef _MBI_H_
#define _MBI_H_

/* Clean-room N64 RSP 4x4 fixed-point matrix ABI (64 bytes). */

#include <PR/ultratypes.h>

typedef long Mtx_t[4][4];

typedef union {
    Mtx_t m;
    long long int force_structure_alignment;
} Mtx;

#define FTOFIX32(x) ((long)((x) * (float)0x00010000))
#define FIX32TOF(x) ((float)(x) * (1.0f / (float)0x00010000))

#endif /* _MBI_H_ */
