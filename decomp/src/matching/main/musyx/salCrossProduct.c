#include "musyx_types.h"
#include "types.h"

void salCrossProduct(SND_FVECTOR *out, SND_FVECTOR *a, SND_FVECTOR *b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}
