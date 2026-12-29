/* Clean-room N64 gu 4x4 float-to-fixed matrix conversion (16.16 split layout). */
#include "guint.h"

void guMtxF2L(float mf[4][4], Mtx *m) {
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
