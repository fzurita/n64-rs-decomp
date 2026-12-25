typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 anim;
    u8 flags;
    u8 minH;
    u8 maxH;
    s8 h[25];
} TileRec;

typedef struct {
    u16 *tiles;
    TileRec *recs;
    u16 *omap;
    u16 *tcache;
    u8 pad10[0x28];
    u16 width;
} WorldMap;

typedef struct {
    u16 prev;
    u16 next;
    u16 kind;
    u16 cell;
    void *data;
} MapNode;

typedef struct {
    u16 prev;
    u16 next;
    u16 prevCopy;
    u16 nextCopy;
    u16 owner;
    u8 pad0A[10];
    u16 flags;
    u16 index;
    s16 x;
    s16 z;
    u16 anim;
    u16 mapNode;
    u8 pad20[16];
    u8 edgeLod[4];
    u8 lod;
    u8 pad35;
    s16 morph[5];
    u32 pad40;
    s8 *heights;
    u32 pad48;
    u16 material;
    u8 pad4E[9];
    u8 baked03;
    u8 pad58[96];
} CachedTile;

typedef struct {
    u16 prev;
    u16 next;
    u16 material;
    u16 pad06;
    u16 codeIdx;
    u8 ready;
    u8 pad0B;
} TexSlot;

typedef struct {
    u8 pad0[20];
    TexSlot *slot;
    u32 texId;
    u32 pad1C;
} DmaReq;

extern void func_800076a8(void *, void *, DmaReq *, s32);

extern s32 D_80091fa0;
extern WorldMap D_80127990;
extern u16 D_80127b90;
extern MapNode *D_80127b9c;
extern TexSlot *D_801281e4;
extern DmaReq D_801281f0[32];
extern u8 D_801285f0[32];
extern void *D_80128610;
extern CachedTile *D_8012862c;
extern void *D_801294f0;

void func_8003ff7c(CachedTile *t, f32 use) {
    u32 cell;
    u16 n;
    if (use < 0.8f && (t->prev == 3 || use < 0.5f)) {
        return;
    }

    if (t->mapNode != 0xFFFF) {
        if (t->next != 0xFFFF) {
            D_8012862c[t->next].prev = t->prev;
        }
        D_8012862c[t->prev].next = t->next;
        t->next = D_8012862c[0].next;
        if (t->next != 0xFFFF) {
            D_8012862c[t->next].prev = t->index;
        }
        t->prev = 0;
        D_8012862c[0].next = t->index;
        if (t->flags & 0x20) {
            func_8003ff7c(&D_8012862c[t->owner], 1.0f);
        }
    } else {
        TileRec *rec;
        cell = t->x + t->z * D_80127990.width;
        n = D_80127b90;

        D_8012862c[t->next].prev = t->prev;
        D_8012862c[t->prev].next = t->next;
        t->next = D_8012862c[0].next;
        if (t->next != 0xFFFF) {
            D_8012862c[t->next].prev = t->index;
        }
        t->prev = 0;
        D_8012862c[0].next = t->index;

        if (t->flags & 0x20) {
            CachedTile *owner = &D_8012862c[t->owner];
            cell = owner->x + owner->z * D_80127990.width;
            t->mapNode = owner->mapNode;
            func_8003ff7c(owner, 1.0f);
        } else {
            u16 next;
            t->owner = 0xFFFF;
            t->nextCopy = 0xFFFF;
            t->prevCopy = 0xFFFF;
            next = D_80127b9c[n].next;
            if (next != 0xFFFF) {
                D_80127b9c[next].prev = D_80127b9c[n].prev;
            }
            next = D_80127b9c[n].prev;
            if (next != 0xFFFF) {
                D_80127b9c[next].next = D_80127b9c[n].next;
            } else {
                D_80127b90 = D_80127b9c[n].next;
            }
            D_80127b9c[n].next = D_80127990.omap[cell];
            if (D_80127b9c[n].next != 0xFFFF) {
                D_80127b9c[D_80127990.omap[cell]].prev = n;
            }
            D_80127b9c[n].prev = 0xFFFF;
            D_80127b9c[n].kind = 0;
            do { do { D_80127b9c[n].cell = (u16)cell; } while (0); } while (0);
            D_80127990.omap[cell] = n | 0x8000;
            D_80127b9c[n].data = t;
            t->mapNode = n;
        }

        rec = &D_80127990.recs[D_80127990.tiles[cell] & 0x1FFF];
        if (D_80127990.tiles[cell] & 0x8000) {
            t->flags |= 4;
        }
        if (D_80127990.tiles[cell] & 0x4000) {
            t->flags |= 8;
        }
        if (rec->flags & 8) {
            t->flags |= 0x40;
        }
        if (rec->flags & 0x10) {
            t->flags |= 0x80;
        }
        t->lod = 0;
        t->edgeLod[3] = 0;
        t->edgeLod[2] = 0;
        t->edgeLod[1] = 0;
        t->edgeLod[0] = 0;
        t->morph[4] = 0;
        t->morph[3] = 0;
        t->morph[2] = 0;
        t->morph[1] = 0;
        t->morph[0] = 0;
        t->heights = rec->h;
        t->baked03 = 1;
        t->material = 0;
        t->anim = rec->anim;
    }

    {
        u16 anim = t->anim;
        u32 anim2 = anim * 2;
        if (anim != 0xFFFF) {
            u16 slotIdx;
            TexSlot *s;
            n = anim2;
        if (D_80127990.tcache[n] & 0x8000) {
            if (anim2 & 1) {
                u32 q0 = t->flags;
                u32 q1 = t->index;
                do {
                    if (q0 != 0xFFFF && q1 != 0xFFFF) {
                        D_80127990.tcache[n] = (u16)(D_80127990.tcache[n] + q0 + q1 + (anim2 ^ (anim2 >> 1) ^ (anim2 >> 2) ^ (anim2 >> 3) ^ (anim2 >> 4)));
                    }
                } while (0);
                return;
            }
            D_80127990.tcache[n] |= 0x4000;
            n = (D_80127990.tcache[n] & 0x3FFF) * 2;
            if (D_80127990.tcache[n | 1] != 0xFFFF) {
                s = &D_801281e4[D_80127990.tcache[n | 1] & 0x3FFF];
                if (s->ready != 0) {
                    do { D_80127990.tcache[(t->anim * 2) | 1] = s->material; } while (0);
                }
            }
        }
        slotIdx = D_80127990.tcache[n | 1];
        if (slotIdx != 0xFFFF) {
            s = &D_801281e4[slotIdx & ~0xC000];
            if (s->ready != 0) {
                if (s->next != 0xFFFF) {
                    D_801281e4[s->next].prev = s->prev;
                }
                D_801281e4[s->prev].next = s->next;
                s->next = D_801281e4[0].next;
                if (s->next != 0xFFFF) {
                    D_801281e4[s->next].prev = slotIdx;
                }
                s->prev = 0;
                D_801281e4[0].next = slotIdx;
                t->material = s->material;
            }
        } else {
            u16 victimIdx;
            cell = 0;
            while (cell < 32 && D_801285f0[cell] != 0) {
                cell++;
            }
            victimIdx = D_801281e4[3].next;
            if (victimIdx != 4 && cell < 32) {
                s = &D_801281e4[victimIdx];
                D_80127990.tcache[n | 1] = victimIdx;
                if (s->codeIdx != 0xFFFF) {
                    D_80127990.tcache[s->codeIdx | 1] = 0xFFFF;
                }
                D_801281e4[s->next].prev = s->prev;
                D_801281e4[s->prev].next = s->next;
                s->next = D_801281e4[0].next;
                if (s->next != 0xFFFF) {
                    D_801281e4[s->next].prev = victimIdx;
                }
                s->prev = 0;
                D_801281e4[0].next = victimIdx;
                s->codeIdx = n;
                s->ready = 0;
                D_801285f0[cell] = 1;
                D_801281f0[cell].slot = s;
                D_801281f0[cell].texId = D_80127990.tcache[s->codeIdx];
                func_800076a8(D_801294f0, D_80128610, &D_801281f0[cell], 0);
                D_80091fa0++;
            }
        }
    }
    }
}
