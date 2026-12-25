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
    ObjNode *obj;
    u16 next;
    u16 prev;
} ObjPoolNode;
typedef struct {
    void *obj;
    u16 next;
    u16 prev;
} VoidPoolNode;
typedef struct {
    s32 (*handler)(void *, u16, void *);
    u8 pad4[0x10];
    u16 flags;
    u16 id;
    u8 pad18[2];
    u8 lock;
    u8 pad1B;
} MsgGameObj;
typedef struct { MsgGameObj *obj; u16 next; u16 prev; } MsgPoolNode;
typedef struct Slab {
    s8 top;
    s8 freeIds[64];
    u8 pad41[3];
    struct Slab *prev;
    struct Slab *next;
    u8 data[0x2000];
} Slab;
typedef struct {
    u8 pad0[4];
    void *mem;
    u8 pad8[0xC];
    u16 flags;
    u16 pad16;
    u8 slotId;
} MemGameObj;
typedef struct DestroyGameObj {
    void (*cb)(struct DestroyGameObj *, s32, s32);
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
    DestroyGameObj *obj;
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
    FrameGameObj *obj;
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
    ObjFrame *initFrame;
    Vec3f *offset;
    void *model;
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
    void *model;
    s16 partIdx;
    s16 mode;
    u16 flags;
} AttachVars;
typedef struct {
    u32 pad0;
    AttachVars *vars;
    ObjFrame *frame;
    u32 padC;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct {
    GameObj *obj;
    u16 next;
    u16 pad6;
} RefEntry;
typedef struct {
    void *handler;
    u32 data;
    u32 frame;
    void *inst;
    u32 ai;
    u16 flags;
    u16 id;
    u8 memSlot;
    s8 prio;
    u8 lock;
    u8 groupCount;
} AttachGameObj;
typedef struct { AttachGameObj *obj; u16 next; u16 prev; } AttachPoolNode;
typedef struct {
    u16 mode;
    u16 parentId;
    void *frame;
    void *offset;
    void *inst;
    s32 index;
    u16 flags;
} AttachCreateParams;
typedef struct MemPageLink {
    u8 pad[0x48];
    struct MemPageLink *next;
} MemPageLink;
typedef struct {
    void *handler;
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
    AltGameObj *obj;
    u16 next;
    u16 prev;
} AltPoolNode;
typedef struct {
    void *handler;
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
typedef struct { CreateGameObj *obj; u16 next; u16 prev; } CreatePoolNode;
typedef struct { u8 pad[0x1A]; u8 lock; } EvictGameObj;
typedef struct { EvictGameObj *obj; u16 next; u16 prev; } EvictPoolNode;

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
void actor_destroy(u16 arg0);
void actor_evict_oldest_unlocked(void);

void actor_list_init(void) {
    s32 i;

    F5_PTR_SET(nodes_pool, VoidPoolNode, heap_alloc(0x4000, 0));
    for (i = 0; i < 0x800; i++) {
        F5_PTR_GET(nodes_pool, VoidPoolNode)[i].obj = NULL;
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

s32 actor_list_alloc_node(Holder *arg0) {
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
    F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj = NULL;
    if (arg0 != NULL) {
        arg0->items[arg0->count++] = id;
    }
    return id;
}

u16 actor_list_add(u16 arg0, ObjNode *arg1) {
    u8 prio;
    u16 id;
    u16 cur;

    if (arg1 != NULL && arg1->count >= 16) {
        return 0xFFFF;
    }
    if (arg1 != NULL) {
        prio = arg1->prio;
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
    if (((u32)arg0 << 1) & 1U) { do { g_nodeFreeHead = 0; } while (0); }
    cur = arg0;
    while (cur != 0xFFFF) {
        ObjNode *o = F5_PTR_GET(nodes_pool, VoidPoolNode)[cur].obj;
        if (o != NULL && prio >= o->prio) {
            break;
        }
        if (o != NULL) {
            arg0 = cur;
        }
        cur = F5_PTR_GET(nodes_pool, VoidPoolNode)[cur].next;
    }
    F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next;
    if (F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next != 0xFFFF) {
        F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next].prev = id;
    }
    F5_PTR_GET(nodes_pool, VoidPoolNode)[id].prev = arg0;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next = id;
    F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj = arg1;
    if (arg1 != NULL) {
        arg1->items[arg1->count++] = id;
    }
    return id;
}

void actor_list_remove(u16 arg0, Holder *arg1) {
    s32 i;

    for (i = arg1->count - 1; i >= 0; i--) {
        if (arg1->items[i] == arg0) {
            arg1->count--;
            for (; i < arg1->count; i++) {
                arg1->items[i] = arg1->items[i + 1];
            }
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next].prev = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].prev;
            }
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].prev != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].prev].next = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next;
            }
            F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next = g_nodeFreeHead;
            if (g_nodeFreeHead != 0xFFFF) {
                F5_PTR_GET(nodes_pool, VoidPoolNode)[g_nodeFreeHead].prev = arg0;
            }
            g_nodeFreeHead = arg0;
            F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].prev = 0xFFFF;
            break;
        }
    }
}

s32 actor_send_msg(u16 list, u32 msg, void *data) {
    u16 node = list;
    while (node != 0xFFFF) {
        u16 next;
        if (F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj != NULL) {
            MsgGameObj *obj = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj;
            obj->lock++;
            if ((obj->flags & 8) == 0) {
                u16 prev = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].prev;
                next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
                if (obj->handler(obj, msg, data) == 0) {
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

void actor_buf_alloc(MemGameObj *arg0) {
    F5_PTR_CELL(Slab) *head;
    Slab *slab;

    if (arg0->flags & 4) {
        return;
    }
    if (arg0->flags & 1) {
        head = &g_objMemPagesSmall;
    } else {
        head = &g_objMemPagesLarge;
    }
    slab = F5_PTR_GET(*head, Slab);
    if (slab == NULL) {
        s32 i;
        u8 *q;
        slab = (Slab *)heap_alloc(0x204C, 0);
        slab->prev = NULL;
        slab->next = NULL;
        i = 63;
        q = (u8 *)slab + i;
        do {
            q[1] = i--;
            q--;
        } while (i >= 0);
        slab->top = (arg0->flags & 1) ? 63 : 31;
        F5_PTR_SET(*head, Slab, slab);
    }
    arg0->slotId = slab->freeIds[slab->top];
    if (arg0->flags & 1) {
        arg0->mem = &slab->data[slab->freeIds[slab->top--] << 7];
    } else {
        arg0->mem = &slab->data[slab->freeIds[slab->top--] << 8];
    }
    if (slab->top < 0) {
        if (slab->prev != NULL) {
            slab->prev->next = slab->next;
        } else {
            F5_PTR_SET(*head, Slab, slab->next);
        }
        if (slab->next != NULL) {
            slab->next->prev = slab->prev;
        }
        slab->prev = NULL;
        slab->next = NULL;
    } else if (slab->prev != NULL && slab->top < slab->prev->top) {
        if (slab->next != NULL) {
            slab->next->prev = slab->prev;
        }
        slab->prev->next = slab->next;
        slab->next = slab->prev;
        if (slab->prev->prev != NULL) {
            slab->prev->prev->next = slab;
        } else {
            F5_PTR_SET(*head, Slab, slab);
        }
        slab->prev = slab->prev->prev;
        slab->next->prev = slab;
    }
}

void actor_buf_free(void *arg0) {
    MemGameObj *obj = (MemGameObj *)arg0;
    F5_PTR_CELL(Slab) *head;
    Slab *page;

    if (obj->flags & 4) {
        if (obj->mem != NULL) {
            heap_free(obj->mem);
        }
    } else {
        if (obj->flags & 1) {
            head = &g_objMemPagesSmall;
        } else {
            head = &g_objMemPagesLarge;
        }
        if (obj->flags & 1) {
            u32 base = (u32)obj->mem - 0x4C;
            u32 off = (u32)obj->slotId << 7;
            page = (Slab *)(base - off);
        } else {
            u32 base = (u32)obj->mem - 0x4C;
            u32 off = (u32)obj->slotId << 8;
            page = (Slab *)(base - off);
        }
        page->top++;
        page->freeIds[page->top] = (s8)obj->slotId;
        if (page->next == NULL && page->prev == NULL && page->top == 0) {
            page->next = F5_PTR_GET(*head, Slab);
            if (page->next != NULL) {
                page->next->prev = page;
            }
            F5_PTR_SET(*head, Slab, page);
        } else if (page->next != NULL && page->next->top < page->top) {
            Slab *next;
            if (page->prev != NULL) {
                page->prev->next = page->next;
            } else {
                F5_PTR_SET(*head, Slab, page->next);
            }
            page->next->prev = page->prev;
            if (page->next->next != NULL) {
                page->next->next->prev = page;
            }
            next = page->next;
            page->prev = next;
            page->next = next->next;
            page->prev->next = page;
        }
        obj->mem = NULL;
        obj->flags &= 0xFFFC;
    }
}

void actor_destroy(u16 arg0) {
    DestroyGameObj *obj = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].obj;

    if (obj != NULL) {
        s32 i;
        if (obj->lock != 0) {
            obj->flags |= 8;
            return;
        }
        obj->frame = 0;
        obj->lock++;
        if (obj->cb != NULL) {
            obj->cb(obj, 2, 0);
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
        if (F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj != NULL) {
            it->cur = node;
            it->next = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
            if (it->next != 0xFFFF) {
                it->nextNext = F5_PTR_GET(nodes_pool, VoidPoolNode)[it->next].next;
            } else {
                it->nextNext = 0xFFFF;
            }
            return *(u16 *)((u8 *)F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj + 0x16);
        }
        node = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].next;
    }
    return 0xFFFF;
}

s32 actor_list_pose_iter_next(ObjListIter *arg0) {
    u16 id = arg0->next;

    if (id != F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0->cur].next) {
        if (id == 0xFFFF || arg0->nextNext != F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next || (arg0->nextNext != 0xFFFF && id != F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0->nextNext].prev)) {
            return 0;
        }
    }
    while (id != 0xFFFF) {
        FrameGameObj *obj = F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj;
        if (obj != NULL && obj->frame != 0) {
            arg0->cur = id;
            arg0->next = F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next;
            if (arg0->next != 0xFFFF) {
                arg0->nextNext = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0->next].next;
            } else {
                arg0->nextNext = 0xFFFF;
            }
            return obj->frame;
        }
        id = F5_PTR_GET(nodes_pool, VoidPoolNode)[id].next;
    }
    return 0;
}

void List_Free(u16 node) {
    while (node != 0xFFFF) {
        void *obj = F5_PTR_GET(nodes_pool, VoidPoolNode)[node].obj;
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

#define GET_OBJ_FRAME(id) ((F5_PTR_GET(nodes_pool, VoidPoolNode)[(id)].obj != NULL) ? ((GameObj *)F5_PTR_GET(nodes_pool, VoidPoolNode)[(id)].obj)->frame : NULL)
static inline u16 ref_get_id(u16 ref) {
    if (F5_PTR_GET(nodes_pool, VoidPoolNode)[ref].next == 0xFFFF) return 0xFFFF; return ((GameObj *)F5_PTR_GET(nodes_pool, VoidPoolNode)[F5_PTR_GET(nodes_pool, VoidPoolNode)[ref].next].obj)->id;
}

s32 Attach_Handler(GameObj *arg0, u32 arg1, void *arg2) {
    AttachVars *vars = arg0->vars;
    u16 msg = (u16)arg1;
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
            AttachParams *p = (AttachParams *)arg2;
            u16 ref;

            if (p->initFrame != NULL) {
                c_memcpy(&vars->frame, p->initFrame, sizeof(ObjFrame));
            }
            vars->frame.vel.x = vars->frame.vel.y = vars->frame.vel.z = 0.0f;
            arg0->frame = &vars->frame;
            arg0->padC = 0;
            actor_list_add(g_ObjListAttached[0], arg0);
            vars->flags = p->flags;
            vars->mode = p->mode;
            vars->model = p->model;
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
                        vars->offset = *p->offset;
                    }
                    break;
                case ATTACH_OFFSET:
                    pf = GET_OBJ_FRAME(p->parentId);
                    c_memcpy(&vars->frame, pf, sizeof(ObjFrame));
                    vars->offset = *p->offset;
                    break;
            }

            ref = 0xFFFF;
            if (vars->parentId != 0xFFFF) {
                u16 pid = vars->parentId;
                if (F5_PTR_GET(nodes_pool, VoidPoolNode)[pid].obj != NULL) {
                    ref = actor_list_alloc_node(0);
                    if (ref != 0xFFFF) {
                        actor_list_add(ref, F5_PTR_GET(nodes_pool, VoidPoolNode)[pid].obj);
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
                            hob_inst_get_hardpoint_indexed(vars->model, 0, 0, &part, &vars->frame, 0, 0);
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
            actor_destroy(arg0->id);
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
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj != NULL && ((AttachGameObj *)F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj)->lock == 0) {
                actor_destroy(n);
                break;
            }
            n = F5_PTR_GET(nodes_pool, VoidPoolNode)[n].prev;
        }
    }
    obj = F5_PTR_IDX_LOAD(F5_PTR_GET(free_obj, F5Ptr32), next_free_obj--, AttachGameObj);
    obj->data = 0;
    obj->frame = 0;
    obj->inst = NULL;
    obj->handler = handler;
    obj->ai = 0;
    obj->flags = flags;
    obj->groupCount = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node((Holder *)obj);
    F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->id].obj = obj;
    actor_list_add(0, (ObjNode *)obj);
    actor_buf_alloc((MemGameObj *)obj);
    actor_send_msg(obj->id, 1, params);
    return obj->id;
}

u16 Attach_CreateOffset(u16 parentId, void *offset) {
    AttachCreateParams p;
    u16 id;
    p.mode = 2;
    p.offset = offset;
    p.parentId = parentId;
    p.flags = 0;
    p.frame = NULL;
    id = obj_create(&Attach_Handler, &p, 1, ((AttachGameObj *)F5_PTR_GET(nodes_pool, VoidPoolNode)[parentId].obj)->prio + 1);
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
    p.frame = frame;
    p.parentId = parentId;
    p.flags = 0;
    id = obj_create(&Attach_Handler, &p, 1, ((AttachGameObj *)F5_PTR_GET(nodes_pool, VoidPoolNode)[parentId].obj)->prio + 1);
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
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj != NULL && ((AttachGameObj *)F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj)->lock == 0) {
                actor_destroy(n);
                break;
            }
            n = F5_PTR_GET(nodes_pool, VoidPoolNode)[n].prev;
        }
    }
    obj = F5_PTR_IDX_LOAD(F5_PTR_GET(free_obj, F5Ptr32), next_free_obj--, AttachGameObj);
    obj->data = 0;
    obj->frame = 0;
    obj->inst = NULL;
    obj->handler = handler;
    obj->ai = 0;
    obj->flags = flags;
    obj->groupCount = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node((Holder *)obj);
    F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->id].obj = obj;
    actor_list_add(0, (ObjNode *)obj);
    actor_buf_alloc((MemGameObj *)obj);
    actor_send_msg(obj->id, 1, params);
    return obj->id;
}

u16 Attach_CreateAtLocator(u16 parentId, char *name, void *offset) {
    AttachGameObj *parent = F5_PTR_GET(nodes_pool, VoidPoolNode)[parentId].obj;
    AttachCreateParams p;
    u8 frame[0x30];
    s32 index;
    u16 id;
    hob_inst_get_hardpoint_indexed(parent->inst, name, 0, &index, frame, NULL, 0);
    p.mode = 1;
    p.parentId = parentId;
    p.inst = parent->inst;
    p.frame = frame;
    p.index = index;
    if (offset != NULL) {
        p.flags = 1;
        p.offset = offset;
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

u16 actor_list_iter_begin(u16 arg0, ObjListIter *arg1) {
    while (arg0 != 0xFFFF) {
        if (F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].obj != NULL) {
            if (arg1 != NULL) {
                arg1->cur = arg0;
                arg1->next = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next;
                if (arg1->next != 0xFFFF) {
                    arg1->nextNext = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg1->next].next;
                } else {
                    arg1->nextNext = 0xFFFF;
                }
            }
            return *(u16 *)((u8 *)F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].obj + 0x16);
        }
        arg0 = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next;
    }
    return 0xFFFF;
}

s32 actor_list_pose_iter_begin(u16 arg0, ObjListIter *arg1) {
    while (arg0 != 0xFFFF) {
        FrameGameObj *obj = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].obj;
        if (obj != NULL && obj->frame != 0) {
            if (arg1 != NULL) {
                arg1->cur = arg0;
                arg1->next = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next;
                if (arg1->next != 0xFFFF) {
                    arg1->nextNext = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg1->next].next;
                } else {
                    arg1->nextNext = 0xFFFF;
                }
            }
            return obj->frame;
        }
        arg0 = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next;
    }
    return 0;
}

void actor_pool_init(void) {
    s32 *var_a1;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a2;

    F5_PTR_SET(obj_pool, void, heap_alloc(0x2D00, 0));
    temp_v0 = (s32)heap_alloc(0x300, 0);
    var_a2 = 0xBF;
    var_a1 = (s32 *)(temp_v0 + 0x2FC);
    F5_PTR_SET(free_obj, F5Ptr32, F5_PTR(F5Ptr32, temp_v0));
    var_a0 = (s32)F5_PTR_GET(obj_pool, void) + 0x2CC4;
    do {
        *var_a1 = var_a0;
        var_a1 -= 1;
        var_a2 -= 1;
        var_a0 -= 0x3C;
    } while (var_a2 >= 0);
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
        F5_PTR_SET(g_objMemPagesSmall, Slab, p->next);
        heap_free(p);
    }
    while ((p = F5_PTR_GET(g_objMemPagesLarge, Slab)) != NULL) {
        F5_PTR_SET(g_objMemPagesLarge, Slab, p->next);
        heap_free(p);
    }
    heap_free(F5_PTR_GET(free_obj, F5Ptr32));
    heap_free(F5_PTR_GET(obj_pool, void));
    F5_PTR_SET(free_obj, F5Ptr32, NULL);
    F5_PTR_SET(obj_pool, void, NULL);
}

u16 Obj_CreateAlt(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    AltGameObj *obj;

    if (next_free_obj < 0) {
        u16 id = F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev;
        while (id != 0xFFFF) {
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj != NULL && ((AltGameObj *)F5_PTR_GET(nodes_pool, VoidPoolNode)[id].obj)->lock == 0) {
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
    obj->handler = arg0;
    obj->ai = 0;
    obj->flags = arg2;
    obj->groupCount = 0;
    obj->lock = 0;
    obj->prio = arg3;
    obj->id = actor_list_alloc_node((Holder *)obj);
    F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->id].obj = obj;
    actor_list_add(0, (ObjNode *)obj);
    actor_buf_alloc((MemGameObj *)obj);
    actor_send_msg(obj->id, 8, arg1);
    if (((u32)obj << 1) & 1U) {
        do {
            obj->prio = arg3;
        } while (0);
    }
    return obj->id;
}

u16 actor_create(void *handler, void *params, s32 flags, s8 prio) {
    CreateGameObj *obj;
    if (next_free_obj < 0) {
        u16 n = F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev;
        while (n != 0xFFFF) {
            if (F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj != NULL && ((CreateGameObj *)F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj)->lock == 0) {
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
    obj->handler = handler;
    obj->ai = 0;
    obj->flags = flags;
    obj->groupCount = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node((Holder *)obj);
    F5_PTR_GET(nodes_pool, VoidPoolNode)[obj->id].obj = obj;
    actor_list_add(0, (ObjNode *)obj);
    actor_buf_alloc((MemGameObj *)obj);
    actor_send_msg(obj->id, 1, params);
    return obj->id;
}

void *Obj_Get(u16 arg0) {
    return F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].obj;
}

ObjFrame *Obj_GetFrame(u16 arg0) {
    ObjFrame *var_v0;
    GameObj *temp_a0;

    temp_a0 = F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].obj;
    var_v0 = NULL;
    if (temp_a0 != NULL) {
        var_v0 = temp_a0->frame;
    }
    return var_v0;
}

u16 Obj_MakeRef(s32 arg0, u16 arg1) {
    u16 res = 0xFFFF;
    if (arg1 != 0xFFFF) {
        if (F5_PTR_GET(nodes_pool, VoidPoolNode)[arg1].obj != NULL) {
            res = actor_list_alloc_node(0);
            if (res != 0xFFFF) {
                actor_list_add(res, F5_PTR_GET(nodes_pool, VoidPoolNode)[arg1].obj);
            }
        }
    }
    return res;
}

u16 Ref_GetId(u16 arg0)
{
  VoidPoolNode *tbl;
  u16 id;
  if ((arg0 == 0xFFFF) || ((tbl = F5_PTR_GET(nodes_pool, VoidPoolNode), (id = tbl[arg0].next) == 0xFFFF)))
  {
    return 0xFFFF;
  }
  return *((u16 *) (((u8 *) tbl[tbl[arg0].next].obj) + 0x16));
}

u16 Node_Next(u16 arg0) {
    if (arg0 == 0xFFFF) {
        return 0xFFFF;
    }
    return F5_PTR_GET(nodes_pool, VoidPoolNode)[arg0].next;
}

void actor_evict_oldest_unlocked(void) {
    u16 n = F5_PTR_GET(nodes_pool, VoidPoolNode)[1].prev;
    while (n != 0xFFFF) {
        if (F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj != NULL && ((EvictGameObj *)F5_PTR_GET(nodes_pool, VoidPoolNode)[n].obj)->lock == 0) {
            actor_destroy(n);
            return;
        }
        n = F5_PTR_GET(nodes_pool, VoidPoolNode)[n].prev;
    }
}
