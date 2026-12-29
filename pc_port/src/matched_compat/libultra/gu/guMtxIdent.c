/* Clean-room N64 gu 4x4 fixed-point identity matrix initializer. */
#include "guint.h"

static inline void _pc_guMtxIdentF(float mf[4][4]) {
    int r, c;

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            if (r == c) {
                mf[r][c] = 1.0;
            } else {
                mf[r][c] = 0.0;
            }
        }
    }
}

static inline void _pc_guMtxF2L(float mf[4][4], Mtx *m) {
    int r, c;
    int a, b;
    int *hi = (int *)&m->m[0][0];
    int *lo = (int *)&m->m[2][0];

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 2; c++) {
            a = FTOFIX32(mf[r][c * 2]);
            b = FTOFIX32(mf[r][c * 2 + 1]);
            *(hi++) = (a & 0xffff0000) | ((b >> 16) & 0xffff);
            *(lo++) = ((a << 16) & 0xffff0000) | (b & 0xffff);
        }
    }
}

void guMtxIdent(Mtx *m) {
    float mf[4][4];

    _pc_guMtxIdentF(mf);
    _pc_guMtxF2L(mf, m);
}
