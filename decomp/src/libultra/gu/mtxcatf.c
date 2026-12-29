/* Clean-room N64 gu 4x4 float matrix multiplication. */
#include "guint.h"

void guMtxCatF(float mf[4][4], float nf[4][4], float res[4][4]) {
    int r, c, k;
    float tmp[4][4];

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            tmp[r][c] = 0.0;
            for (k = 0; k < 4; k++) {
                tmp[r][c] += mf[r][k] * nf[k][c];
            }
        }
    }

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 4; c++) {
            res[r][c] = tmp[r][c];
        }
    }
}
