typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 z;
    f32 halfWidth;
    f32 halfLength;
    s16 type;
} ScorchDecalParams;

extern u16 actor_create(void *, void *, s32, s32);
extern s32 actor_scorch_decal_handler(void *, u16, void *);

u16 debris_chunk_spawn(f32 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4) {
    ScorchDecalParams args;
    args.x = arg0;
    args.z = arg1;
    args.halfWidth = arg2;
    args.halfLength = arg3;
    args.type = arg4;
    return actor_create(actor_scorch_decal_handler, &args, 1, 10);
}
