#include "types.h"

typedef struct {
    f32 x;
    f32 z;
    f32 halfWidth;
    f32 halfLength;
    s16 type;
} ScorchDecalParams;

extern u16 actor_create(void *, void *, s32, s32);
extern s32 actor_scorch_decal_handler(void *, u16, void *);

u16 debris_chunk_spawn(f32 x, f32 z, f32 halfWidth, f32 halfLength, s16 type) {
    ScorchDecalParams args;
    args.x = x;
    args.z = z;
    args.halfWidth = halfWidth;
    args.halfLength = halfLength;
    args.type = type;
    return actor_create(actor_scorch_decal_handler, &args, 1, 10);
}
