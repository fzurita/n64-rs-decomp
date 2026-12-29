/* Merged Pure-C TU: main/engine/sector/actor_mgr (28 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum AttachMode {
    ATTACH_RELATIVE  = 0,
    ATTACH_HARDPOINT = 1,
    ATTACH_OFFSET    = 2
} AttachMode;

typedef struct {
    s32 obj;
    u16 next;
    u16 prev;
} PoolNode;
typedef struct {
    u8 pad0[0x1B];
    u8 count;
    u16 items[1];
} Holder;
typedef struct {
    u8 pad0[0x19];
    u8 prio;
    u8 lock;
    u8 count;
    u16 items[16];
} ObjNode;
typedef struct {
    F5_PTR_CELL(ObjNode) obj;
    u16 next;
    u16 prev;
} ObjPoolNode;
typedef struct {
    F5_PTR_CELL(void) obj;
    u16 next;
    u16 prev;
} VoidPoolNode;
typedef s32 (*MsgHandlerFn)(void *, u16, void *);
typedef struct {
    F5_FPTR_CELL(MsgHandlerFn) handler;
    u8 pad4[0x10];
    u16 flags;
    u16 id;
    u8 pad18[2];
    u8 lock;
    u8 pad1B;
} MsgGameObj;
typedef struct { F5_PTR_CELL(MsgGameObj) obj; u16 next; u16 prev; } MsgPoolNode;
typedef struct Slab {
    s8 top;
    s8 freeIds[64];
    u8 pad41[3];
    F5_PTR_CELL(struct Slab) prev;
    F5_PTR_CELL(struct Slab) next;
    u8 data[0x2000];
} Slab;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(void) mem;
    u8 pad8[0xC];
    u16 flags;
    u16 pad16;
    u8 slotId;
} MemGameObj;
struct DestroyGameObj;
typedef void (*DestroyCbFn)(struct DestroyGameObj *, s32, s32);
typedef struct DestroyGameObj {
    F5_FPTR_CELL(DestroyCbFn) cb;
    s32 data;
    s32 frame;
    u8 padC[8];
    u16 flags;
    u8 pad16[4];
    u8 lock;
    u8 count;
    u16 items[1];
} DestroyGameObj;
typedef struct {
    F5_PTR_CELL(DestroyGameObj) obj;
    u16 next;
    u16 prev;
} DestroyPoolNode;
typedef struct {
    u16 cur;
    u16 next;
    u16 nextNext;
} ObjListIter;
typedef struct {
    u8 pad0[8];
    s32 frame;
} FrameGameObj;
typedef struct {
    F5_PTR_CELL(FrameGameObj) obj;
    u16 next;
    u16 prev;
} FramePoolNode;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjFrame;
typedef struct {
    f32 m[9];
    Vec3f t;
} Matrix;
typedef struct {
    u16 mode;
    u16 parentId;
    F5_PTR_CELL(ObjFrame) initFrame;
    F5_PTR_CELL(Vec3f) offset;
    F5_PTR_CELL(void) model;
    u16 pad10;
    s16 partIdx;
    u16 flags;
} AttachParams;
typedef struct {
    ObjFrame frame;
    Matrix relMtx;
    Vec3f offset;
    u16 parentId;
    u16 refNode;
    F5_PTR_CELL(void) model;
    s16 partIdx;
    s16 mode;
    u16 flags;
} AttachVars;
typedef struct {
    u32 pad0;
    F5_PTR_CELL(AttachVars) vars;
    F5_PTR_CELL(ObjFrame) frame;
    u32 padC;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(GameObj) obj;
    u16 next;
    u16 pad6;
} RefEntry;
typedef struct {
    F5_PTR_CELL(void) handler;
    u32 data;
    u32 frame;
    F5_PTR_CELL(void) inst;
    u32 ai;
    u16 flags;
    u16 id;
    u8 memSlot;
    s8 prio;
    u8 lock;
    u8 groupCount;
} AttachGameObj;
typedef struct { F5_PTR_CELL(AttachGameObj) obj; u16 next; u16 prev; } AttachPoolNode;
typedef struct {
    u16 mode;
    u16 parentId;
    F5_PTR_CELL(void) frame;
    F5_PTR_CELL(void) offset;
    F5_PTR_CELL(void) inst;
    s32 index;
    u16 flags;
} AttachCreateParams;
typedef struct MemPageLink {
    u8 pad[0x48];
    F5_PTR_CELL(struct MemPageLink) next;
} MemPageLink;
typedef struct {
    F5_PTR_CELL(void) handler;
    s32 data;
    s32 frame;
    s32 inst;
    s32 ai;
    s16 flags;
    u16 id;
    u8 pad18;
    s8 prio;
    u8 lock;
    s8 groupCount;
} AltGameObj;
typedef struct {
    F5_PTR_CELL(AltGameObj) obj;
    u16 next;
    u16 prev;
} AltPoolNode;
typedef struct {
    F5_PTR_CELL(void) handler;
    u32 data;
    u32 frame;
    u32 inst;
    u32 ai;
    u16 flags;
    u16 id;
    u8 memSlot;
    s8 prio;
    u8 lock;
    u8 groupCount;
} CreateGameObj;
typedef struct { F5_PTR_CELL(CreateGameObj) obj; u16 next; u16 prev; } CreatePoolNode;
typedef struct { u8 pad[0x1A]; u8 lock; } EvictGameObj;
typedef struct { F5_PTR_CELL(EvictGameObj) obj; u16 next; u16 prev; } EvictPoolNode;

extern u16 g_nodeFreeHead;
extern s32 next_free_obj;
extern u16 g_ObjListAttached[];
extern F5_PTR_CELL(VoidPoolNode) nodes_pool;
extern F5_PTR_CELL(void) obj_pool;
extern F5_PTR_CELL(F5Ptr32) free_obj;
extern F5_PTR_CELL(Slab) g_objMemPagesSmall;
extern F5_PTR_CELL(Slab) g_objMemPagesLarge;

extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern s32 hob_inst_get_hardpoint_indexed(void *, void *, s32, void *, void *, void *, s32);
extern void c_memcpy(void *, void *, s32);
extern void hal_MtxMul(Matrix *, Matrix *, Matrix *);
extern void hal_MtxTransformPoint(Matrix *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Matrix *, Matrix *);
extern void pose_to_mtx34_scaled(Matrix *, ObjFrame *, f32);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Matrix *);
void actor_destroy(u16 nodeId);
void actor_evict_oldest_unlocked(void);

void actor_list_init(void) {
    s32 i;

    F5_PTR_SET(nodes_pool, VoidPoolNode, heap_alloc(0x4000, 0));
    for (i = 0; i < 0x800; i++) {
        F5_PTR_SET(F5_PTR_GET(nodes_pool, VoidPoolNode)[i].obj, void, NULL);
        F5_PTR_GET(nodes_pool, VoidPoolNode)[i].prev = i - 1;
        F5_PTR_GET(nodes_pool, VoidPoolNode)[i].next = i + 1;
    }
    g_nodeFreeHead = 2;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[0].prev = 0xFFFF;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[0].next = 1;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev = 0;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[1].next = 0xFFFF;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev = 0xFFFF;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[2].prev = 0xFFFF;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[0x7FF].next = 0xFFFF;
}

s32 actor_list_alloc_node(Holder *holder) {
    u16 id = g_nodeFreeHead;

    if (id == 0xFFFF) {
        return 0xFFFF;
    }
    g_nodeFreeHead = F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next;
    if (g_nodeFreeHead != 0xFFFF) {
        F5_PTR_GET(nodes_pool, VoidPoolNode)[g_nodeFreeHead].prev = 0xFFFF;
    }
    F5_PTR_GET(nodes_pool, VoidPoolNode)[id].prev = 0xFFFF;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next = 0xFFFF;
    F5_PTR_SET(F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj, void, NULL);
    if (holder != NULL) {
        holder->items[holder->count++] = id;
    }
    return id;
}

u16 actor_list_add(u16 listHead, ObjNode *obj) {
    u8 prio;
    u16 id;
    u16 cur;

    if (obj != NULL && obj->count >= 16) {
        return 0xFFFF;
    }
    if (obj != NULL) {
        prio = obj->prio;
    } else {
        prio = 0;
    }
    id = g_nodeFreeHead;
    if (id == 0xFFFF) {
        return 0xFFFF;
    }
    g_nodeFreeHead = F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next;
    if (g_nodeFreeHead != 0xFFFF) {
        do { F5_PTR_GET(nodes_pool, VoidPoolNode)[g_nodeFreeHead].prev = 0xFFFF; } while (0);
    }
    if (((u32)listHead << 1) & 1U) { do { g_nodeFreeHead = 0; } while (0); }
    cur = listHead;
    while (cur != 0xFFFF) {
        ObjNode *o = F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[cur].obj, ObjNode);
        if (o != NULL && prio >= o->prio) {
            break;
        }
        if (o != NULL) {
            listHead = cur;
        }
        cur = F5_PTR_GET(nodes_pool, VoidPoolNode)[cur].next;
    }
    F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next = F5_PTR_GET(nodes_pool, VoidPoolNode)[listHead].next;
    if (F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next != 0xFFFF) {
        F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next].prev = id;
    }
    F5_PTR_GET(nodes_pool, VoidPoolNode)[id].prev = listHead;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[listHead].next = id;
    F5_PTR_SET(F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj, void, obj);
    if (obj != NULL) {
        obj->items[obj->count++] = id;
    }
    return id;
}

void actor_list_remove(u16 nodeId, Holder *holder) {
    s32 i;

    for (i = holder->count - 1; i >= 0; i--) {
        if (holder->items[i] == nodeId) {
            holder->count--;
            for (; i < holder->count; i++) {
                holder->items[i] = holder->items[i + 1];
            }
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].next != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].next].prev = F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].prev;
            }
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].prev != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].prev].next = F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].next;
            }
            F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].next = g_nodeFreeHead;
            if (g_nodeFreeHead != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[g_nodeFreeHead].prev = nodeId;
            }
            g_nodeFreeHead = nodeId;
            F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].prev = 0xFFFF;
            break;
        }
    }
}

s32 actor_send_msg(u16 list, u32 msg, void *data) {
    u16 node = list;
    while (node != 0xFFFF) {
        u16 next;
        if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj, void) != NULL) {
            MsgGameObj *obj = F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj, MsgGameObj);
            obj->lock++;
            if ((obj->flags & 8) == 0) {
                u16 prev = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].prev;
                next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
                if (F5_FPTR_GET(obj->handler, MsgHandlerFn)(obj, msg, data) == 0) {
                    next = 0xFFFF;
                } else if (F5_PTR_GET(nodes_pool, VoidPoolNode)[node].prev == prev) {
                    next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
                } else if (next != 0xFFFF && F5_PTR_GET(nodes_pool, VoidPoolNode)[next].prev != prev) {
                    next = 0xFFFF;
                }
            } else {
                next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
            }
            obj->lock--;
            if (obj->lock == 0 && (obj->flags & 8) != 0) {
                actor_destroy(node);
            }
        } else {
            next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
        }
        node = next;
    }
    return 1;
}

void actor_buf_alloc(MemGameObj *obj) {
    F5_PTR_CELL(Slab) *head;
    Slab *slab;

    if (obj->flags & 4) {
        return;
    }
    if (obj->flags & 1) {
        head = &g_objMemPagesSmall;
    } else {
        head = &g_objMemPagesLarge;
    }
    slab = F5_PTR_GET(*head, Slab);
    if (slab == NULL) {
        s32 i;
        s8 *slot;
        slab = (Slab *)heap_alloc(0x204C, 0);
        F5_PTR_SET(slab->prev, Slab, NULL);
        F5_PTR_SET(slab->next, Slab, NULL);
        i = 63;
        slot = &slab->top + i;
        do {
            slot[1] = i--;
            slot--;
        } while (i >= 0);
        slab->top = (obj->flags & 1) ? 63 : 31;
        F5_PTR_SET(*head, Slab, slab);
    }
    obj->slotId = slab->freeIds[slab->top];
    if (obj->flags & 1) {
        F5_PTR_SET(obj->mem, void, &slab->data[slab->freeIds[slab->top--] << 7]);
    } else {
        F5_PTR_SET(obj->mem, void, &slab->data[slab->freeIds[slab->top--] << 8]);
    }
    if (slab->top < 0) {
        if (F5_PTR_GET(slab->prev, Slab) != NULL) {
            F5_PTR_SET(F5_PTR_GET(slab->prev, Slab)->next, Slab, F5_PTR_GET(slab->next, Slab));
        } else {
            F5_PTR_SET(*head, Slab, F5_PTR_GET(slab->next, Slab));
        }
        if (F5_PTR_GET(slab->next, Slab) != NULL) {
            F5_PTR_SET(F5_PTR_GET(slab->next, Slab)->prev, Slab, F5_PTR_GET(slab->prev, Slab));
        }
        F5_PTR_SET(slab->prev, Slab, NULL);
        F5_PTR_SET(slab->next, Slab, NULL);
    } else if (F5_PTR_GET(slab->prev, Slab) != NULL && slab->top < F5_PTR_GET(slab->prev, Slab)->top) {
        if (F5_PTR_GET(slab->next, Slab) != NULL) {
            F5_PTR_SET(F5_PTR_GET(slab->next, Slab)->prev, Slab, F5_PTR_GET(slab->prev, Slab));
        }
        F5_PTR_SET(F5_PTR_GET(slab->prev, Slab)->next, Slab, F5_PTR_GET(slab->next, Slab));
        F5_PTR_SET(slab->next, Slab, F5_PTR_GET(slab->prev, Slab));
        if (F5_PTR_GET(F5_PTR_GET(slab->prev, Slab)->prev, Slab) != NULL) {
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(slab->prev, Slab)->prev, Slab)->next, Slab, slab);
        } else {
            F5_PTR_SET(*head, Slab, slab);
        }
        F5_PTR_SET(slab->prev, Slab, F5_PTR_GET(F5_PTR_GET(slab->prev, Slab)->prev, Slab));
        F5_PTR_SET(F5_PTR_GET(slab->next, Slab)->prev, Slab, slab);
    }
}

void actor_buf_free(void *actor) {
    MemGameObj *obj = (MemGameObj *)actor;
    F5_PTR_CELL(Slab) *head;
    Slab *page;

    if (obj->flags & 4) {
        if (F5_PTR_GET(obj->mem, void) != NULL) {
            heap_free(F5_PTR_GET(obj->mem, void));
        }
    } else {
        if (obj->flags & 1) {
            head = &g_objMemPagesSmall;
        } else {
            head = &g_objMemPagesLarge;
        }
        if (obj->flags & 1) {
            u32 base = F5_PTR_ADDR(F5_PTR_GET(obj->mem, void)) - 0x4C;
            u32 off = (u32)obj->slotId << 7;
            page = F5_PTR(Slab, base - off);
        } else {
            u32 base = F5_PTR_ADDR(F5_PTR_GET(obj->mem, void)) - 0x4C;
            u32 off = (u32)obj->slotId << 8;
            page = F5_PTR(Slab, base - off);
        }
        page->top++;
        page->freeIds[page->top] = (s8)obj->slotId;
        if (F5_PTR_GET(page->next, Slab) == NULL && F5_PTR_GET(page->prev, Slab) == NULL && page->top == 0) {
            F5_PTR_SET(page->next, Slab, F5_PTR_GET(*head, Slab));
            if (F5_PTR_GET(page->next, Slab) != NULL) {
                F5_PTR_SET(F5_PTR_GET(page->next, Slab)->prev, Slab, page);
            }
            F5_PTR_SET(*head, Slab, page);
        } else if (F5_PTR_GET(page->next, Slab) != NULL && F5_PTR_GET(page->next, Slab)->top < page->top) {
            Slab *next;
            if (F5_PTR_GET(page->prev, Slab) != NULL) {
                F5_PTR_SET(F5_PTR_GET(page->prev, Slab)->next, Slab, F5_PTR_GET(page->next, Slab));
            } else {
                F5_PTR_SET(*head, Slab, F5_PTR_GET(page->next, Slab));
            }
            F5_PTR_SET(F5_PTR_GET(page->next, Slab)->prev, Slab, F5_PTR_GET(page->prev, Slab));
            if (F5_PTR_GET(F5_PTR_GET(page->next, Slab)->next, Slab) != NULL) {
                F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(page->next, Slab)->next, Slab)->prev, Slab, page);
            }
            next = F5_PTR_GET(page->next, Slab);
            F5_PTR_SET(page->prev, Slab, next);
            F5_PTR_SET(page->next, Slab, F5_PTR_GET(next->next, Slab));
            F5_PTR_SET(F5_PTR_GET(page->prev, Slab)->next, Slab, page);
        }
        F5_PTR_SET(obj->mem, void, NULL);
        obj->flags &= 0xFFFC;
    }
}

void actor_destroy(u16 nodeId) {
    DestroyGameObj *obj = F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].obj, DestroyGameObj);

    if (obj != NULL) {
        s32 i;
        if (obj->lock != 0) {
            obj->flags |= 8;
            return;
        }
        obj->frame = 0;
        obj->lock++;
        if (F5_FPTR_GET(obj->cb, DestroyCbFn) != NULL) {
            F5_FPTR_GET(obj->cb, DestroyCbFn)(obj, 2, 0);
        }
        obj->lock--;
        actor_buf_free(obj);
        for (i = obj->count - 1; i >= 0; i--) {
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->items[i]].next != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->items[i]].next].prev = F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->items[i]].prev;
            }
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->items[i]].prev != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->items[i]].prev].next = F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->items[i]].next;
            }
            F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->items[i]].next = g_nodeFreeHead;
            if (g_nodeFreeHead != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[g_nodeFreeHead].prev = obj->items[i];
            }
            F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->items[i]].prev = 0xFFFF;
            g_nodeFreeHead = obj->items[i];
        }
        next_free_obj++;
        F5_PTR_IDX_STORE(F5_PTR_GET(free_obj, F5Ptr32), next_free_obj, void, obj);
    }
}

u16 List_Next(ObjListIter *it) {
    u16 node = it->next;

    if (node != F5_PTR_GET(nodes_pool, VoidPoolNode)[it->cur].next) {
        if (node == 0xFFFF || it->nextNext != F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next ||
            (it->nextNext != 0xFFFF && node != F5_PTR_GET(nodes_pool, VoidPoolNode)[it->nextNext].prev)) {
            return 0xFFFF;
        }
    }
    while (node != 0xFFFF) {
        if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj, void) != NULL) {
            it->cur = node;
            it->next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
            if (it->next != 0xFFFF) {
                it->nextNext = F5_PTR_GET(nodes_pool, VoidPoolNode)[it->next].next;
            } else {
                it->nextNext = 0xFFFF;
            }
            return F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj, GameObj)->id;
        }
        node = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
    }
    return 0xFFFF;
}

s32 actor_list_pose_iter_next(ObjListIter *it) {
    u16 id = it->next;

    if (id != F5_PTR_GET(nodes_pool, VoidPoolNode)[it->cur].next) {
        if (id == 0xFFFF || it->nextNext != F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next || (it->nextNext != 0xFFFF && id != F5_PTR_GET(nodes_pool, VoidPoolNode)[it->nextNext].prev)) {
            return 0;
        }
    }
    while (id != 0xFFFF) {
        FrameGameObj *obj = F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj, FrameGameObj);
        if (obj != NULL && obj->frame != 0) {
            it->cur = id;
            it->next = F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next;
            if (it->next != 0xFFFF) {
                it->nextNext = F5_PTR_GET(nodes_pool, VoidPoolNode)[it->next].next;
            } else {
                it->nextNext = 0xFFFF;
            }
            return obj->frame;
        }
        id = F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next;
    }
    return 0;
}

void List_Free(u16 node) {
    while (node != 0xFFFF) {
        void *obj = F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj, void);
        u16 next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
        if (obj != NULL) {
            actor_list_remove(node, obj);
        } else {
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next].prev = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].prev;
            }
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[node].prev != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[node].prev].next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
            }
            F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next = g_nodeFreeHead;
            if (g_nodeFreeHead != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[g_nodeFreeHead].prev = node;
            }
            g_nodeFreeHead = node;
            F5_PTR_GET(nodes_pool, VoidPoolNode)[node].prev = 0xFFFF;
        }
        node = next;
    }
}

#define GET_OBJ_FRAME(id) ((F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[(id)].obj, void) != NULL) ? F5_PTR_GET(((GameObj *)F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[(id)].obj, void))->frame, ObjFrame) : NULL)
static inline u16 ref_get_id(u16 ref) {
    if (F5_PTR_GET(nodes_pool, VoidPoolNode)[ref].next == 0xFFFF) return 0xFFFF; return F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[ref].next].obj, GameObj)->id;
}

s32 Attach_Handler(GameObj *obj, u32 msgId, void *param) {
    AttachVars *vars = F5_PTR_GET(obj->vars, AttachVars);
    u16 msg = (u16)msgId;
    ObjFrame *pf;
    Matrix pm;
    Matrix inv;
    Vec3f diff;
    ObjFrame rel;
    Matrix pm2;
    Matrix wm;
    s32 part;

    switch (msg) {
        case MSG_CREATE: {
            AttachParams *p = (AttachParams *)param;
            u16 ref;

            if (F5_PTR_GET(p->initFrame, ObjFrame) != NULL) {
                c_memcpy(&vars->frame, F5_PTR_GET(p->initFrame, ObjFrame), sizeof(ObjFrame));
            }
            vars->frame.vel.x = vars->frame.vel.y = vars->frame.vel.z = 0.0f;
            F5_PTR_SET(obj->frame, ObjFrame, &vars->frame);
            obj->padC = 0;
            actor_list_add(g_ObjListAttached[0], (ObjNode *)obj);
            vars->flags = p->flags;
            vars->mode = p->mode;
            F5_PTR_SET(vars->model, void, F5_PTR_GET(p->model, void));
            vars->partIdx = p->partIdx;
            vars->parentId = p->parentId;

            switch (vars->mode) {
                case ATTACH_RELATIVE:
                    pf = GET_OBJ_FRAME(p->parentId);

                    pose_to_mtx34_scaled(&pm, pf, 1.0f);
                    pm.t.x = pm.t.y = pm.t.z = 0.0f;
                    hal_MtxInverse(&inv, &pm);
                    diff.x = vars->frame.pos.x - pf->pos.x;
                    diff.y = vars->frame.pos.y - pf->pos.y;
                    diff.z = vars->frame.pos.z - pf->pos.z;
                    hal_MtxTransformPoint(&inv, &diff, &rel.pos);
                    hal_MtxTransformPoint(&inv, &vars->frame.fwd, &rel.fwd);
                    hal_MtxTransformPoint(&inv, &vars->frame.up, &rel.up);
                    pose_to_mtx34_scaled(&vars->relMtx, &rel, 1.0f);
                    break;
                case ATTACH_HARDPOINT:
                    if (vars->flags & 1) {
                        vars->offset = *F5_PTR_GET(p->offset, Vec3f);
                    }
                    break;
                case ATTACH_OFFSET:
                    pf = GET_OBJ_FRAME(p->parentId);
                    c_memcpy(&vars->frame, pf, sizeof(ObjFrame));
                    vars->offset = *F5_PTR_GET(p->offset, Vec3f);
                    break;
            }

            ref = 0xFFFF;
            if (vars->parentId != 0xFFFF) {
                u16 pid = vars->parentId;
                if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[pid].obj, void) != NULL) {
                    ref = actor_list_alloc_node(0);
                    if (ref != 0xFFFF) {
                        actor_list_add(ref, F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[pid].obj, ObjNode));
                    }
                }
            }
            vars->refNode = ref;
            return 1;
        }

        case MSG_DESTROY:
            if (vars->refNode != 0xFFFF) {
                List_Free(vars->refNode);
                return 1;
            }
            return 1;

        case MSG_UPDATE: {
            u16 ref = vars->refNode;
            if (ref != 0xFFFF) {
                u16 id = ref_get_id(ref);
                if (id == vars->parentId) {
                    switch (vars->mode) {
                        case ATTACH_RELATIVE:
                            pf = GET_OBJ_FRAME(id);
                            pose_to_mtx34_scaled(&pm2, pf, 1.0f);
                            hal_MtxMul(&pm2, &vars->relMtx, &wm);
                            matrix_scatter_copy_orthonormalize(&vars->frame, &wm);
                            vars->frame.vel = pf->vel;
                            break;
                        case ATTACH_HARDPOINT:
                            part = vars->partIdx;
                            hob_inst_get_hardpoint_indexed(F5_PTR_GET(vars->model, void), 0, 0, &part, &vars->frame, 0, 0);
                            if (vars->flags & 1) {
                                vars->frame.pos.x += vars->frame.fwd.x * vars->offset.x;
                                vars->frame.pos.y += vars->frame.fwd.y * vars->offset.y;
                                vars->frame.pos.z += vars->frame.fwd.z * vars->offset.z;
                            }
                            pf = GET_OBJ_FRAME(vars->parentId);
                            vars->frame.vel = pf->vel;
                            break;
                        case ATTACH_OFFSET:
                            pf = GET_OBJ_FRAME(id);
                            pose_to_mtx34_scaled(&pm2, pf, 1.0f);
                            hal_MtxTransformPoint(&pm2, &vars->offset, &vars->frame.pos);
                            vars->frame.fwd = pf->fwd;
                            vars->frame.up = pf->up;
                            vars->frame.vel = pf->vel;
                            break;
                        default:
                            return 1;
                    }
                    return 1;
                }
            }
            actor_destroy(obj->id);
            return 1;
        }
    }
    return 1;
}

static inline u16 obj_create(void *handler, void *params, s32 flags, s8 prio) {
    AttachGameObj *obj;
    if (next_free_obj < 0) {
        u16 n = F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev;
        while (n != 0xFFFF) {
            if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj, void) != NULL && F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj, AttachGameObj)->lock == 0) {
                actor_destroy(n);
                break;
            }
            n = F5_PTR_GET(nodes_pool, VoidPoolNode)[n].prev;
        }
    }
    obj = F5_PTR_IDX_LOAD(F5_PTR_GET(free_obj, F5Ptr32), next_free_obj--, AttachGameObj);
    obj->data = 0;
    obj->frame = 0;
    F5_PTR_SET(obj->inst, void, NULL);
    F5_PTR_SET(obj->handler, void, handler);
    obj->ai = 0;
    obj->flags = flags;
    obj->groupCount = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node((Holder *)obj);
    F5_PTR_SET(F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->id].obj, void, obj);
    actor_list_add(0, (ObjNode *)obj);
    actor_buf_alloc((MemGameObj *)obj);
    actor_send_msg(obj->id, 1, params);
    return obj->id;
}

u16 Attach_CreateOffset(u16 parentId, void *offset) {
    AttachCreateParams p;
    u16 id;
    p.mode = 2;
    F5_PTR_SET(p.offset, void, offset);
    p.parentId = parentId;
    p.flags = 0;
    F5_PTR_SET(p.frame, void, NULL);
    id = obj_create(&Attach_Handler, &p, 1, F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[parentId].obj, AttachGameObj)->prio + 1);
    if (id != 0xFFFF) {
        f32 dt = 1.0f / 30.0f;
        actor_send_msg(id, 3, &dt);
    }
    return id;
}

u16 Attach_CreateRelative(u16 parentId, void *frame) {
    AttachCreateParams p;
    u16 id;
    p.mode = 0;
    F5_PTR_SET(p.frame, void, frame);
    p.parentId = parentId;
    p.flags = 0;
    id = obj_create(&Attach_Handler, &p, 1, F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[parentId].obj, AttachGameObj)->prio + 1);
    if (id != 0xFFFF) {
        f32 dt = 1.0f / 30.0f;
        actor_send_msg(id, 3, &dt);
    }
    return id;
}

static inline u16 obj_create_locator(void *handler, void *params, s32 flags, s8 prio) {
    AttachGameObj *obj;
    if (next_free_obj < 0) {
        u16 n = F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev;
        while (n != 0xFFFF) {
            if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj, void) != NULL && F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj, AttachGameObj)->lock == 0) {
                actor_destroy(n);
                break;
            }
            n = F5_PTR_GET(nodes_pool, VoidPoolNode)[n].prev;
        }
    }
    obj = F5_PTR_IDX_LOAD(F5_PTR_GET(free_obj, F5Ptr32), next_free_obj--, AttachGameObj);
    obj->data = 0;
    obj->frame = 0;
    F5_PTR_SET(obj->inst, void, NULL);
    F5_PTR_SET(obj->handler, void, handler);
    obj->ai = 0;
    obj->flags = flags;
    obj->groupCount = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node((Holder *)obj);
    F5_PTR_SET(F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->id].obj, void, obj);
    actor_list_add(0, (ObjNode *)obj);
    actor_buf_alloc((MemGameObj *)obj);
    actor_send_msg(obj->id, 1, params);
    return obj->id;
}

u16 Attach_CreateAtLocator(u16 parentId, char *name, void *offset) {
    AttachGameObj *parent = F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[parentId].obj, AttachGameObj);
    AttachCreateParams p;
    u8 frame[0x30];
    s32 index;
    u16 id;
    hob_inst_get_hardpoint_indexed(F5_PTR_GET(parent->inst, void), name, 0, &index, frame, NULL, 0);
    p.mode = 1;
    p.parentId = parentId;
    F5_PTR_SET(p.inst, void, F5_PTR_GET(parent->inst, void));
    F5_PTR_SET(p.frame, void, frame);
    p.index = index;
    if (offset != NULL) {
        p.flags = 1;
        F5_PTR_SET(p.offset, void, offset);
    } else {
        p.flags = 0;
    }
    id = obj_create_locator(&Attach_Handler, &p, 1, parent->prio + 1);
    if (id != 0xFFFF) {
        f32 dt = 1.0f / 30.0f;
        actor_send_msg(id, 3, &dt);
    }
    return id;
}

void actor_list_shutdown(void) {
    heap_free(F5_PTR_GET(nodes_pool, VoidPoolNode));
    F5_PTR_SET(nodes_pool, VoidPoolNode, NULL);
}

u16 actor_list_iter_begin(u16 node, ObjListIter *it) {
    while (node != 0xFFFF) {
        if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj, void) != NULL) {
            if (it != NULL) {
                it->cur = node;
                it->next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
                if (it->next != 0xFFFF) {
                    it->nextNext = F5_PTR_GET(nodes_pool, VoidPoolNode)[it->next].next;
                } else {
                    it->nextNext = 0xFFFF;
                }
            }
            return F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj, GameObj)->id;
        }
        node = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
    }
    return 0xFFFF;
}

s32 actor_list_pose_iter_begin(u16 node, ObjListIter *it) {
    while (node != 0xFFFF) {
        FrameGameObj *obj = F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj, FrameGameObj);
        if (obj != NULL && obj->frame != 0) {
            if (it != NULL) {
                it->cur = node;
                it->next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
                if (it->next != 0xFFFF) {
                    it->nextNext = F5_PTR_GET(nodes_pool, VoidPoolNode)[it->next].next;
                } else {
                    it->nextNext = 0xFFFF;
                }
            }
            return obj->frame;
        }
        node = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
    }
    return 0;
}

void actor_pool_init(void) {
    s32 *freeSlot;
    s32 freeListAddr;
    s32 objAddr;
    s32 idx;

    F5_PTR_SET(obj_pool, void, heap_alloc(0x2D00, 0));
    freeListAddr = (s32)F5_PTR_ADDR(heap_alloc(0x300, 0));
    idx = 0xBF;
    freeSlot = F5_PTR(s32, freeListAddr + 0x2FC);
    F5_PTR_SET(free_obj, F5Ptr32, F5_PTR(F5Ptr32, freeListAddr));
    objAddr = (s32)F5_PTR_ADDR(F5_PTR_GET(obj_pool, void)) + 0x2CC4;
    do {
        *freeSlot = objAddr;
        freeSlot -= 1;
        idx -= 1;
        objAddr -= 0x3C;
    } while (idx >= 0);
    next_free_obj = 0xBF;
    F5_PTR_SET(g_objMemPagesLarge, Slab, NULL);
    F5_PTR_SET(g_objMemPagesSmall, Slab, NULL);
}

void actor_pool_shutdown(void) {
    Slab *p;

    while (next_free_obj < 0xBF) {
        actor_evict_oldest_unlocked();
    }
    while ((p = F5_PTR_GET(g_objMemPagesSmall, Slab)) != NULL) {
        F5_PTR_SET(g_objMemPagesSmall, Slab, F5_PTR_GET(p->next, Slab));
        heap_free(p);
    }
    while ((p = F5_PTR_GET(g_objMemPagesLarge, Slab)) != NULL) {
        F5_PTR_SET(g_objMemPagesLarge, Slab, F5_PTR_GET(p->next, Slab));
        heap_free(p);
    }
    heap_free(F5_PTR_GET(free_obj, F5Ptr32));
    heap_free(F5_PTR_GET(obj_pool, void));
    F5_PTR_SET(free_obj, F5Ptr32, NULL);
    F5_PTR_SET(obj_pool, void, NULL);
}

u16 Obj_CreateAlt(void *handler, void *params, s32 flags, s32 prio) {
    AltGameObj *obj;

    if (next_free_obj < 0) {
        u16 id = F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev;
        while (id != 0xFFFF) {
            if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj, void) != NULL && F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj, AltGameObj)->lock == 0) {
                actor_destroy(id);
                break;
            }
            id = F5_PTR_GET(nodes_pool, VoidPoolNode)[id].prev;
        }
    }
    obj = F5_PTR_IDX_LOAD(F5_PTR_GET(free_obj, F5Ptr32), next_free_obj, AltGameObj);
    next_free_obj--;
    obj->data = 0;
    obj->frame = 0;
    obj->inst = 0;
    F5_PTR_SET(obj->handler, void, handler);
    obj->ai = 0;
    obj->flags = flags;
    obj->groupCount = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node((Holder *)obj);
    F5_PTR_SET(F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->id].obj, void, obj);
    actor_list_add(0, (ObjNode *)obj);
    actor_buf_alloc((MemGameObj *)obj);
    actor_send_msg(obj->id, 8, params);
    if ((F5_PTR_ADDR(obj) << 1) & 1U) {
        do {
            obj->prio = prio;
        } while (0);
    }
    return obj->id;
}

u16 actor_create(void *handler, void *params, s32 flags, s8 prio) {
    CreateGameObj *obj;
    if (next_free_obj < 0) {
        u16 n = F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev;
        while (n != 0xFFFF) {
            if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj, void) != NULL && F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj, CreateGameObj)->lock == 0) {
                actor_destroy(n);
                break;
            }
            n = F5_PTR_GET(nodes_pool, VoidPoolNode)[n].prev;
        }
    }
    obj = F5_PTR_IDX_LOAD(F5_PTR_GET(free_obj, F5Ptr32), next_free_obj--, CreateGameObj);
    obj->data = 0;
    obj->frame = 0;
    obj->inst = 0;
    F5_PTR_SET(obj->handler, void, handler);
    obj->ai = 0;
    obj->flags = flags;
    obj->groupCount = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node((Holder *)obj);
    F5_PTR_SET(F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->id].obj, void, obj);
    actor_list_add(0, (ObjNode *)obj);
    actor_buf_alloc((MemGameObj *)obj);
    actor_send_msg(obj->id, 1, params);
    return obj->id;
}

void *Obj_Get(u16 nodeId) {
    return F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].obj, void);
}

ObjFrame *Obj_GetFrame(u16 nodeId) {
    ObjFrame *frame;
    GameObj *obj;

    obj = F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].obj, GameObj);
    frame = NULL;
    if (obj != NULL) {
        frame = F5_PTR_GET(obj->frame, ObjFrame);
    }
    return frame;
}

u16 Obj_MakeRef(s32 unused, u16 objId) {
    u16 res = 0xFFFF;
    if (objId != 0xFFFF) {
        if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[objId].obj, void) != NULL) {
            res = actor_list_alloc_node(0);
            if (res != 0xFFFF) {
                actor_list_add(res, F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[objId].obj, ObjNode));
            }
        }
    }
    return res;
}

u16 Ref_GetId(u16 ref)
{
  VoidPoolNode *tbl;
  u16 id;
  if ((ref == 0xFFFF) || ((tbl = F5_PTR_GET(nodes_pool, VoidPoolNode), (id = tbl[ref].next) == 0xFFFF)))
  {
    return 0xFFFF;
  }
  return F5_PTR_GET(tbl[tbl[ref].next].obj, GameObj)->id;
}

u16 Node_Next(u16 nodeId) {
    if (nodeId == 0xFFFF) {
        return 0xFFFF;
    }
    return F5_PTR_GET(nodes_pool, VoidPoolNode)[nodeId].next;
}

void actor_evict_oldest_unlocked(void) {
    u16 n = F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev;
    while (n != 0xFFFF) {
        if (F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj, void) != NULL && F5_PTR_GET(F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj, EvictGameObj)->lock == 0) {
            actor_destroy(n);
            return;
        }
        n = F5_PTR_GET(nodes_pool, VoidPoolNode)[n].prev;
    }
}
