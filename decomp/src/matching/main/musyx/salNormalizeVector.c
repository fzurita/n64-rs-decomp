#include "musyx_types.h"
#include "types.h"

extern float sqrtf(float);

f32 salNormalizeVector(SND_FVECTOR *v) {
    f32 len = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x /= len;
    v->y /= len;
    v->z /= len;
    return len;
}
