/* @rodata_f32 0x41280000=ovl1_D_8009981c */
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

typedef struct TileBuf {
    u8 pad00[0x8];
    u16 w;
    u16 h;
    u16 *tiles;
} TileBuf;

typedef struct ImgObj {
    u8 pad00[0xC];
    TileBuf *buf;
    u8 pad10[0x4];
    u16 *aux;
} ImgObj;

typedef struct WipeState {
    f32 pos;
    ImgObj *imgA;
    ImgObj *imgB;
    u8 dir;
    u8 pad0D[3];
    s32 lastCol;
} WipeState;

extern void ovl1_func_800b3518(WipeState *);

s32 ovl1_func_800b3150(WipeState *st, f32 dt) {
    s32 w = st->imgA->buf->w;
    u8 done = 0;
    s32 col;
    u16 row;

    ovl1_func_800b3518(st);
    st->pos += dt * 10.5f;

    switch (st->dir) {
    case 0:
        col = (s32)st->pos - 2;
        if (col != st->lastCol && col >= 0 && col < w) {
            for (row = 0; row < st->imgA->buf->h; row++) {
                s32 idx = (row * w) + col;
                u16 tmp;
                tmp = st->imgA->buf->tiles[idx];
                st->imgA->buf->tiles[idx] = st->imgB->buf->tiles[idx];
                st->imgB->buf->tiles[idx] = tmp;
                tmp = st->imgA->aux[idx];
                st->imgA->aux[idx] = st->imgB->aux[idx];
                st->imgB->aux[idx] = tmp;
            }
            st->lastCol = col;
        }
        if (col >= (s32)st->imgA->buf->w) {
            done = 1;
        }
        break;

    case 1:
        { s32 w1 = w + 1; col = w1 - (s32)st->pos; }
        if (col != st->lastCol && col >= 0 && col < w) {
            for (row = 0; row < st->imgA->buf->h; row++) {
                s32 idx = (row * w) + col;
                u16 tmp;
                tmp = st->imgA->buf->tiles[idx];
                st->imgA->buf->tiles[idx] = st->imgB->buf->tiles[idx];
                st->imgB->buf->tiles[idx] = tmp;
                tmp = st->imgA->aux[idx];
                st->imgA->aux[idx] = st->imgB->aux[idx];
                st->imgB->aux[idx] = tmp;
            }
            st->lastCol = col;
        }
        if (col < 0) {
            done = 1;
        }
        break;
    }
    return done;
}
