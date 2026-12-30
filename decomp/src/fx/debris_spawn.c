#include "types.h"
#include "rs_fx.h"
#include "rs_objects.h"

typedef struct {
    f32 x;
    f32 z;
    f32 halfWidth;
    f32 halfLength;
    s16 type;
} ScorchDecalParams;

u16 debris_chunk_spawn(f32 x, f32 z, f32 halfWidth, f32 halfLength, s16 type) {
    ScorchDecalParams args;
    args.x = x;
    args.z = z;
    args.halfWidth = halfWidth;
    args.halfLength = halfLength;
    args.type = type;
    return actor_create(actor_scorch_decal_handler, &args, 1, 10);
}
