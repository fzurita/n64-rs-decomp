#include "musyx_types.h"
#include "types.h"

void salInvertMatrix(SND_FMATRIX *out, SND_FMATRIX *in) {
    f32 c0 = in->m[1][1] * in->m[2][2] - in->m[2][1] * in->m[1][2];
    f32 c1 = -(in->m[1][0] * in->m[2][2] - in->m[2][0] * in->m[1][2]);
    f32 c2 = in->m[1][0] * in->m[2][1] - in->m[2][0] * in->m[1][1];
    f32 inv = 1.0f / (in->m[0][0] * c0 + in->m[0][1] * c1 + in->m[0][2] * c2);

    out->m[0][0] = inv * c0;
    out->m[1][0] = inv * c1;
    out->m[2][0] = inv * c2;
    out->m[0][1] = (-inv) * (in->m[0][1] * in->m[2][2] - in->m[2][1] * in->m[0][2]);
    out->m[1][1] = inv * (in->m[0][0] * in->m[2][2] - in->m[2][0] * in->m[0][2]);
    out->m[2][1] = (-inv) * (in->m[0][0] * in->m[2][1] - in->m[2][0] * in->m[0][1]);
    out->m[0][2] = inv * (in->m[0][1] * in->m[1][2] - in->m[1][1] * in->m[0][2]);
    out->m[1][2] = (-inv) * (in->m[0][0] * in->m[1][2] - in->m[1][0] * in->m[0][2]);
    out->m[2][2] = inv * (in->m[0][0] * in->m[1][1] - in->m[1][0] * in->m[0][1]);
    out->t[0] = -in->t[0] * out->m[0][0] - in->t[1] * out->m[0][1] - in->t[2] * out->m[0][2];
    out->t[1] = -in->t[0] * out->m[1][0] - in->t[1] * out->m[1][1] - in->t[2] * out->m[1][2];
    out->t[2] = -in->t[0] * out->m[2][0] - in->t[1] * out->m[2][1] - in->t[2] * out->m[2][2];
}
