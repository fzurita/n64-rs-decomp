/* Clean-room N64 gu 4x4 fixed-to-float matrix conversion (16.16 split layout). */
#include "guint.h"

void guMtxL2F(float mf[4][4], Mtx *m) {
    int r, c;
    unsigned int a, b;
    unsigned int *hi = (unsigned int *)&m->m[0][0];
    unsigned int *lo = (unsigned int *)&m->m[2][0];
    int sa, sb;

    for (r = 0; r < 4; r++) {
        for (c = 0; c < 2; c++) {
            a = (*hi & 0xffff0000) | ((*lo >> 16) & 0xffff);
            b = ((*(hi++) << 16) & 0xffff0000) | (*(lo++) & 0xffff);
            sa = *((int *)&a);
            sb = *((int *)&b);
            mf[r][c * 2] = FIX32TOF(sa);
            mf[r][c * 2 + 1] = FIX32TOF(sb);
        }
    }
}
