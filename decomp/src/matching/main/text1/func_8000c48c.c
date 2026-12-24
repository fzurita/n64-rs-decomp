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

typedef struct NodeLink {
    struct NodeLink *next;
} NodeLink;

typedef struct PolyBlock {
    struct PolyBlock *prev;
    struct PolyBlock *next;
    u32 *entries[64];
} PolyBlock;

typedef struct BufChunk {
    struct BufChunk *prev;
    struct BufChunk *next;
    u8 data[1];
} BufChunk;

typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    NodeLink *nodes;
    u8 pad14[0x18];
    u32 f2C;
    u32 lastFrame;
    u8 pad34[0x10];
    BufChunk *vtxChunks[2];
    BufChunk *colChunks[2];
    PolyBlock *blocks;
} MeshObj;

typedef struct {
    u8 pad00[0x61];
    u8 bufIdx;
} HalCtx;

extern u8 *func_80008418(void);
extern u8 *func_800084cc(void);
extern void func_8000b1b4(u32 *, void *, void *, void *, void *, s32, MeshObj *, u8, u8);
extern void func_8000b4c8(NodeLink *, s32);
extern u8 func_8000c260(u32 *, u8 *, u8);

extern u16 D_80105eb0;
extern u32 D_80105ef0[32];
extern BufChunk *D_8010c048[];
extern BufChunk **D_8010c09c;
extern BufChunk *D_8010c0a0[];
extern BufChunk **D_8010c0b4;
extern HalCtx D_8010c430;
extern u32 D_8010c48c;

s32 func_8000c48c(s32 arg0, s32 arg1, MeshObj *obj, s32 arg3) {
    u8 mask;
    PolyBlock *blk;
    u8 *colBuf;
    u8 *vtxBuf;
    BufChunk *curVtx;
    BufChunk *curCol;
    u16 colIdx;
    u16 vtxIdx;
    u16 nColors;
    u8 nVerts;
    u32 i;
    NodeLink *node;
    u8 bank;

    obj->lastFrame = D_8010c48c;
    for (i = 0; i < 32; i++) {
        D_80105ef0[i] = 0;
    }

    for (node = obj->nodes; node != NULL; node = node->next) {
        func_8000b4c8(node, arg1);
    }

    bank = obj->f2C >> 31;
    blk = obj->blocks;
    obj->f2C ^= 0x80000000;
    if (blk != NULL) {
        while (blk->prev != NULL) {
            blk = blk->prev;
        }
        if (obj->vtxChunks[bank] != NULL) {
            u8 f8;
            u8 f7;

            if (obj->flags & 0x40) {
                curVtx = obj->vtxChunks[bank];
                while (curVtx->prev != NULL) {
                    curVtx = curVtx->prev;
                }
            }
            if (obj->flags & 0x20) {
                curCol = obj->colChunks[bank];
                while (curCol->prev != NULL) {
                    curCol = curCol->prev;
                }
            }
            colIdx = 0;
            vtxIdx = 0;
            f8 = (obj->flags >> 8) & 1;
            f7 = (obj->flags >> 7) & 1;
            while (blk != NULL) {
                u32 **p;
                for (i = 0, p = blk->entries; i < 64 && *p != NULL; i++, p++) {
                    if (*p != (u32 *)-1) {
                        if (obj->flags & 0x20) {
                            if (**p & 0x30) {
                                nColors = (**p & 8) ? 4 : 3;
                            } else {
                                nColors = 1;
                            }
                        }
                        if (obj->flags & 0x40) {
                            nVerts = func_8000c260(*p, &mask, vtxIdx);
                        }
                        if ((obj->flags & 0x20) && colIdx + nColors > 64) {
                            colIdx = 0;
                            curCol = curCol->next;
                        }
                        if ((obj->flags & 0x40) && vtxIdx + nVerts > 32) {
                            vtxIdx = 0;
                            curVtx = curVtx->next;
                        }
                        if ((f8 && (**p & 0x200)) || (f7 && (**p & 0x400)) || (f8 == f7)) {
                            func_8000b1b4(*p,
                                          curCol->data + colIdx * 4,
                                          NULL,
                                          curVtx->data + vtxIdx * 8,
                                          NULL,
                                          arg3, obj, mask, nVerts);
                        }
                        colIdx += nColors;
                        vtxIdx += nVerts;
                    } else {
                        if (obj->flags & 0x20) {
                            colIdx = 0;
                            curCol = curCol->next;
                        }
                        if (obj->flags & 0x40) {
                            curVtx = curVtx->next;
                            D_80105eb0++;
                            vtxIdx = 0;
                            if (D_80105eb0 == 0) {
                                D_80105eb0 = 1;
                            }
                        }
                    }
                }
                blk = blk->next;
            }
        } else {
            D_8010c0b4 = &obj->vtxChunks[bank];
            D_8010c09c = &obj->colChunks[bank];
            vtxBuf = func_80008418();
            colBuf = func_800084cc();
            curVtx = obj->vtxChunks[bank ^ 1];
            while (curVtx->prev != NULL) {
                curVtx = curVtx->prev;
            }
            curCol = obj->colChunks[bank ^ 1];
            while (curCol->prev != NULL) {
                curCol = curCol->prev;
            }
            colIdx = 0;
            vtxIdx = 0;
            while (blk != NULL) {
                u32 **p;
                for (i = 0, p = blk->entries; i < 64 && *p != NULL; i++, p++) {
                    if (*p != (u32 *)-1) {
                        if (**p & 0x30) {
                            nColors = (**p & 8) ? 4 : 3;
                        } else {
                            nColors = 1;
                        }
                        nVerts = func_8000c260(*p, &mask, vtxIdx);
                        if (colIdx + nColors > 64) {
                            colIdx = 0;
                            colBuf = func_800084cc();
                            curCol = curCol->next;
                        }
                        if (vtxIdx + nVerts > 32) {
                            vtxIdx = 0;
                            vtxBuf = func_80008418();
                            curVtx = curVtx->next;
                        }
                        func_8000b1b4(*p,
                                      colBuf + colIdx * 4,
                                      curCol->data + colIdx * 4,
                                      vtxBuf + vtxIdx * 8,
                                      curVtx->data + vtxIdx * 8,
                                      arg3, obj, mask, nVerts);
                        colIdx += nColors;
                        vtxIdx += nVerts;
                    } else {
                        colIdx = 0;
                        colBuf = func_800084cc();
                        curCol = curCol->next;
                        vtxIdx = 0;
                        vtxBuf = func_80008418();
                        curVtx = curVtx->next;
                        D_80105eb0++;
                        if (D_80105eb0 == 0) {
                            D_80105eb0 = 1;
                        }
                    }
                }
                blk = blk->next;
            }
            D_80105eb0++;
            if (D_80105eb0 == 0) {
                D_80105eb0 = 1;
            }
            D_8010c0b4 = &D_8010c0a0[D_8010c430.bufIdx];
            D_8010c09c = &D_8010c048[D_8010c430.bufIdx];
        }
    }
    return 1;
}
