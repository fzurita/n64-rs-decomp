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
    f32 f_0x0;
    f32 f_0x4;
    s32 f_0x8;
    s32 f_0xc;
    s16 f_0x10;
} UnkArgs;

extern u16 actor_create(void *, void *, s32, s32);
extern void actor_scorch_decal_handler(void);

u16 debris_chunk_spawn(f32 arg0, f32 arg1, s32 arg2, s32 arg3, s16 arg4) {
    UnkArgs args;
    args.f_0x0 = arg0;
    args.f_0x4 = arg1;
    args.f_0x8 = arg2;
    args.f_0xc = arg3;
    args.f_0x10 = arg4;
    return actor_create(actor_scorch_decal_handler, &args, 1, 10);
}
