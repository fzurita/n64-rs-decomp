/* Merged Pure-C TU: main/musyx/runtime/snd_math (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "musyx_types.h"
#include "types.h"

extern float sqrtf(float);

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

void salApplyMatrix(SND_FMATRIX *mat, SND_FVECTOR *in, SND_FVECTOR *out) {
    out->x = mat->m[0][0] * in->x + mat->m[0][1] * in->y + mat->m[0][2] * in->z + mat->t[0];
    out->y = mat->m[1][0] * in->x + mat->m[1][1] * in->y + mat->m[1][2] * in->z + mat->t[1];
    out->z = mat->m[2][0] * in->x + mat->m[2][1] * in->y + mat->m[2][2] * in->z + mat->t[2];
}

f32 salNormalizeVector(SND_FVECTOR *v) {
    f32 len = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x /= len;
    v->y /= len;
    v->z /= len;
    return len;
}

void salCrossProduct(SND_FVECTOR *out, SND_FVECTOR *a, SND_FVECTOR *b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}
