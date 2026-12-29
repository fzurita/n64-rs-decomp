/* Clean-room N64 gu 3D point transform by fixed-point 4x4 matrix. */
#include "PR/gu.h"

void guMtxXFML(Mtx *m, float x, float y, float z, float *ox, float *oy, float *oz) {
    float mf[4][4];

    guMtxL2F(mf, m);
    guMtxXFMF(mf, x, y, z, ox, oy, oz);
}
