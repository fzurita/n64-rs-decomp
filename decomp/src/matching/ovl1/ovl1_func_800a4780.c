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

typedef struct TileSurf {
    u8 pad00[0xC];
    u16 *tiles;
} TileSurf;

typedef struct Backdrop {
    u8 pad00[8];
    u32 numTiles;
    TileSurf *surf;
    void *fmt;
    u16 *aux;
    u8 pad18[4];
    u32 flags;
} Backdrop;

typedef struct LoadReq {
    u8 pad00[0x14];
    Backdrop *bd;
    char name[0x40];
    s32 replyQueue;
    s32 replyVal;
} LoadReq;

typedef struct ReplyMsg {
    u8 pad00[0x14];
    s32 val;
} ReplyMsg;

typedef struct LoadState {
    char matName[8];
    char texName[8];
    u32 tileIdx;
    u8 mat[0x14];
    char matStr[0x10];
    void *texData;
    void *alphaData;
    u8 pad40[0x1C];
    char *texNamePtr;
    u8 pad60[0xC];
    void *dec;
    void *alphaDec;
} LoadState;

extern void func_8000227c(void *);
extern LoadReq *func_80007654(s32);
extern void func_800076a8(s32, s32, ReplyMsg *, s32);
extern void func_800079dc(s32);
extern u16 func_8001cc38(s32, void *, void *, s32);
extern u16 func_8001d284(void *, void *, s32);
extern void ovl1_func_800a3760(Backdrop *, LoadState *, char *, s32);
extern void ovl1_func_800a5d98(void *);
extern void ovl1_func_800a7c0c(void *, void *);
extern s32 sprintf(char *, char *, ...);

extern char ovl1_D_80096c10[];

static __inline__ void Backdrop_DecodeTiles(Backdrop *bd, LoadState *st, u16 numTiles) {
    u32 i;
    for (i = 0; i < numTiles; i++) {
        sprintf(&st->matStr[2], ovl1_D_80096c10, st->tileIdx);
        sprintf(&st->texNamePtr[2], ovl1_D_80096c10, st->tileIdx);
        ovl1_func_800a7c0c(st->dec, st->texData);
        if (bd->flags & 6) {
            ovl1_func_800a7c0c(st->alphaDec, st->alphaData);
        }
        {
            u16 *slot = (u16 *)((u32)(st->tileIdx * 2) + (u32)bd->aux);
            *slot = (*slot == 0xFFFF)
                ? func_8001d284(st->mat, &st->texData, 0)
                : func_8001cc38(*slot, st->mat, &st->texData, 0);
        }
        bd->surf->tiles[st->tileIdx] = bd->aux[st->tileIdx];
        st->tileIdx++;
    }
}

static __inline__ void Backdrop_CloseImages(Backdrop *bd, LoadState *st) {
    if (bd->flags & 6) {
        func_8000227c(st->alphaData);
        ovl1_func_800a5d98(st->alphaDec);
    }
    func_8000227c(st->texData);
    ovl1_func_800a5d98(st->dec);
}

void ovl1_func_800a4780(s32 *threadId) {
    ReplyMsg msg;
    LoadState st;
    LoadReq *req;
    u32 i;

    for (;;) {
        req = func_80007654(*threadId);
        ovl1_func_800a3760(req->bd, &st, req->name, *threadId);
        for (i = 0; i < req->bd->numTiles; i++) {
            Backdrop_DecodeTiles(req->bd, &st, 1);
            func_800079dc(*threadId);
        }
        Backdrop_CloseImages(req->bd, &st);
        msg.val = req->replyVal;
        func_800076a8(*threadId, req->replyQueue, &msg, 0);
        func_8000227c(req);
    }
}
