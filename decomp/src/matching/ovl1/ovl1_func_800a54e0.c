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
    u8 pad0[0xC];
    u16 *mats;
} SpriteInner;

typedef struct {
    u8 pad0[8];
    u32 count;
    SpriteInner *sprite;
    u8 pad10[4];
    u16 *mats;
} SpriteWrap;

void ovl1_func_800a54e0(SpriteWrap *dst, SpriteWrap *src, u16 offset) {
    u32 i;

    for (i = 0; i < dst->count; i++) {
        dst->sprite->mats[i] = dst->mats[i] = src->mats[i + offset];
    }
}
