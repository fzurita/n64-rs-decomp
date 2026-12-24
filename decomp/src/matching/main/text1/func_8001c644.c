typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct DLChunk {
    struct DLChunk *next;
} DLChunk;

typedef struct TexCacheNode {
    struct TexCacheNode *next;
    struct TexCacheNode *prev;
    u16 f8;
    u16 tex_id;
    u8 f_c;
    u8 f_d;
    u16 f_e;
    u32 flags;
    DLChunk *chunk;
} TexCacheNode;

typedef struct HalCtx {
    u8 pad0[0x61];
    u8 parity;
} HalCtx;

extern Gfx *func_80008338(void);
extern void *func_8001c560(void);
extern void func_80012b40(void *);
extern Gfx *func_8001c104(Gfx *, u16, u32, u16 *);

extern u8 D_8010c491;
extern DLChunk **D_80107fec;
extern DLChunk *D_80107fb8[2];
extern DLChunk **D_8010c3d4;
extern DLChunk *D_8010c3d8[2];
extern Gfx *D_80107fc4;
extern HalCtx D_8010c430;
extern u8 D_8010c500;
extern u8 D_80105f98;
extern TexCacheNode *D_8011aaf8;
extern TexCacheNode **D_8011ab00;

static __inline__ TexCacheNode *alloc_cache_node(u16 tex_id) {
    TexCacheNode *n = D_8011aaf8;
    if (n != NULL) {
        D_8011aaf8 = n->next;
        if (D_8011aaf8 != NULL) {
            D_8011aaf8->prev = NULL;
        }
        n->next = D_8011ab00[tex_id];
        if (n->next != NULL) {
            n->next->prev = n;
        }
        D_8011ab00[tex_id] = n;
    }
    return n;
}

Gfx *func_8001c644(Gfx *dl, u16 tex_id, u32 flags) {
    DLChunk *saved_tail;
    u16 dummy_e;
    if (D_80107fec == &D_80107fb8[D_8010c491]) {
        TexCacheNode *node = alloc_cache_node(tex_id);
        if (node == NULL) {
            void *blk = func_8001c560();
            if (blk != NULL) {
                func_80012b40(blk);
                node = alloc_cache_node(tex_id);
            }
        }
        if (node != NULL) {
            Gfx *saved_end = D_80107fc4;
            Gfx *sub_start;
            Gfx *sub_dl;

            D_80107fec = &node->chunk;
            node->chunk = NULL;
            D_8010c3d4 = &saved_tail;
            sub_start = func_80008338();
            sub_dl = func_8001c104(sub_start, tex_id, flags, &node->f_e);
            if (sub_dl >= D_80107fc4) {
                sub_dl->w0 = 0xB5000000;
                sub_dl->w1 = 0;
                sub_dl = func_80008338();
            }
            sub_dl->w0 = 0xB8000000;
            sub_dl->w1 = 0;

            D_80107fc4 = saved_end;
            D_80107fec = &D_80107fb8[D_8010c430.parity];
            D_8010c3d4 = &D_8010c3d8[D_8010c430.parity];
            node->f_c = D_8010c500;
            node->f8 = 0;
            node->tex_id = tex_id;
            node->f_d = D_80105f98;
            node->flags = flags & 7;
            if (dl >= D_80107fc4) {
                dl->w0 = 0xB5000000;
                dl->w1 = 0;
                dl = func_80008338();
            }
            {
                Gfx *p = dl++;
                p->w0 = 0x06000000;
                p->w1 = (u32)(sub_start - 1);
            }
            return dl;
        }
    }
    return func_8001c104(dl, tex_id, flags, &dummy_e);
}
