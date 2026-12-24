/* @rodata_f32 0x3f800000=ovl1_D_80096d5c */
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
    u8 pad0[0x3C];
    u16 w;
    u16 h;
} JpegHdr;

typedef struct {
    u8 pad0[0x6C];
    JpegHdr *jpeg;
    u8 pad70[8];
} LoadCtx;

typedef struct {
    u8 pad0[8];
    s16 cols;
    s16 rows;
    u16 *mats;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} Sprite;

typedef struct {
    u8 pad0[8];
    u32 count;
    Sprite *sprite;
    u8 pad10[4];
    u16 *mats;
} Backdrop;

extern s32 ovl1_func_800a3760(Backdrop *, LoadCtx *, s32, s32);
extern s32 ovl1_func_800a4e44(Backdrop *, LoadCtx *, u16);
extern s32 ovl1_func_800a4f8c(Backdrop *, LoadCtx *);
extern Backdrop *ovl1_func_800a5428(s32, s16, s16, s32);

Backdrop *ovl1_func_800a4c2c(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    LoadCtx ctx;
    Backdrop *bd;
    Sprite *s;
    u32 i;

    bd = ovl1_func_800a5428(arg1, arg2, arg3, arg4);
    ovl1_func_800a3760(bd, &ctx, arg0, arg5);
    ovl1_func_800a4e44(bd, &ctx, (u16)bd->count);
    s = bd->sprite;
    s->cols = ctx.jpeg->w / arg2;
    s->rows = ctx.jpeg->h / arg3;
    s->scaleX = 1.0f;
    s->scaleY = 1.0f;
    s->r = 0xFF;
    s->g = 0xFF;
    s->b = 0xFF;
    s->a = 0xFF;
    for (i = 0; i < bd->count; i++) {
        s->mats[i] = bd->mats[i];
    }
    ovl1_func_800a4f8c(bd, &ctx);
    return bd;
}
