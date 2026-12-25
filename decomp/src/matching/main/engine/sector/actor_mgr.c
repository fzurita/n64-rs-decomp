/* Merged Pure-C TU: main/engine/sector/actor_mgr (28 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 unk0;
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
} PoolNode_u2;
typedef struct {
    void *obj;
    u16 next;
    u16 prev;
} PoolNode_u3;
typedef struct {
    s32 (*handler)(void *, u16, void *);
    u8 pad4[0x10];
    u16 flags;
    u16 id;
    u8 pad18[2];
    u8 lock;
    u8 pad1B;
} GameObj_80035cac;
typedef struct { GameObj_80035cac *obj; u16 next; u16 prev; } Node_80035cac;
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
} ObjNode_u5;
typedef struct M2cAutoStruct_func_80035fe0_arg0 { u8 pad_0[0x4]; s32 f_0x4; u8 pad_1[0xC]; u16 f_0x14; u8 pad_2[0x2]; u8 f_0x18; } M2cAutoStruct_func_80035fe0_arg0;
typedef struct M2cAutoStruct_func_80035fe0_temp_a1 { u8 f_0x0; u8 pad_0[0x43]; void *f_0x44; s32 f_0x48; } M2cAutoStruct_func_80035fe0_temp_a1;
typedef struct ObjNode_u7 {
    void (*cb)(struct ObjNode_u7 *, s32, s32);
    s32 unk4;
    s32 unk8;
    u8 padC[8];
    u16 flags;
    u8 pad16[4];
    u8 lock;
    u8 count;
    u16 items[1];
} ObjNode_u7;
typedef struct {
    ObjNode_u7 *obj;
    u16 next;
    u16 prev;
} PoolNode_u7;
typedef struct {
    u16 cur;
    u16 next;
    u16 next2;
} Iter_800362c4;
typedef struct {
    void *obj;
    u16 next;
    u16 prev;
} Node_800362c4;
typedef struct {
    u8 pad0[8];
    s32 unk8;
} ObjNode_u9;
typedef struct {
    ObjNode_u9 *obj;
    u16 next;
    u16 prev;
} PoolNode_u9;
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Iter;
typedef struct { void *obj; u16 next; u16 prev; } Node_80036498;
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
    u32 f4;
    u32 f8;
    void *inst;
    u32 f10;
    u16 flags;
    u16 id;
    u8 f18;
    s8 prio;
    u8 lock;
    u8 f1B;
} GameObj_att;
typedef struct { GameObj_att *obj; u16 next; u16 prev; } Node_att;
typedef struct {
    u16 mode;
    u16 parentId;
    void *frame;
    void *offset;
    void *inst;
    s32 index;
    u16 flags;
} AttachParams_att;
typedef struct {
    void *handler;
    u32 f4;
    u32 f8;
    void *inst;
    u32 f10;
    u16 flags;
    u16 id;
    u8 f18;
    s8 prio;
    u8 lock;
    u8 f1B;
} GameObj_80036de4;
typedef struct { GameObj_80036de4 *obj; u16 next; u16 prev; } Node_80036de4;
typedef struct {
    u16 mode;
    u16 parentId;
    void *frame;
    void *offset;
    void *inst;
    s32 index;
    u16 flags;
} AttachParams_80036de4;
typedef struct { u16 f0; u16 f2; u16 f4; } Iter_80036ff8;
typedef struct { void *ptr; u16 next; u16 unk6; } Ref_80036ff8;
typedef struct {
    u8 pad0[8];
    s32 unk8;
} ObjNode_u17;
typedef struct {
    ObjNode_u17 *obj;
    u16 next;
    u16 prev;
} PoolNode_u17;
typedef struct Node {
    u8 pad[0x48];
    struct Node *next;
} Node;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    u16 unk16;
    u8 pad18;
    s8 unk19;
    u8 lock;
    s8 unk1B;
} ObjNode_u20;
typedef struct {
    ObjNode_u20 *obj;
    u16 next;
    u16 prev;
} PoolNode_u20;
typedef struct {
    void *handler;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u16 flags;
    u16 id;
    u8 f18;
    s8 prio;
    u8 lock;
    u8 f1B;
} GameObj_800373bc;
typedef struct { GameObj_800373bc *obj; u16 next; u16 prev; } Node_800373bc;
typedef struct { void *ptr; u16 unk4; u16 unk6; } Ref_80037558;
typedef struct 
{
  void *ptr;
  u16 unk4;
  u16 unk6;
} Ref_800375e8;
typedef struct { void *ptr; u16 unk4; u16 unk6; } Ref_8003762c;
typedef struct { u8 pad[0x1A]; u8 lock; } GameObj_8003765c;
typedef struct { GameObj_8003765c *obj; u16 next; u16 prev; } Node_8003765c;

extern u16 g_nodeFreeHead;
extern s32 next_free_obj;
extern u16 g_ObjListAttached[];

extern void c_memcpy(void *, void *, s32);
extern void hal_MtxMul(Matrix *, Matrix *, Matrix *);
extern void hal_MtxTransformPoint(Matrix *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Matrix *, Matrix *);
extern void pose_to_mtx34_scaled(Matrix *, ObjFrame *, f32);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Matrix *);
void actor_destroy(u16 arg0);
void actor_evict_oldest_unlocked(void);

void actor_list_init(void) {
    extern void *heap_alloc(s32, s32);
    extern PoolNode *nodes_pool;

    s32 i;

    nodes_pool = heap_alloc(0x4000, 0);
    for (i = 0; i < 0x800; i++) {
        nodes_pool[i].unk0 = 0;
        nodes_pool[i].prev = i - 1;
        nodes_pool[i].next = i + 1;
    }
    g_nodeFreeHead = 2;
    nodes_pool[0].prev = 0xFFFF;
    nodes_pool[0].next = 1;
    nodes_pool[1].prev = 0;
    nodes_pool[1].next = 0xFFFF;
    nodes_pool[1].prev = 0xFFFF;
    nodes_pool[2].prev = 0xFFFF;
    nodes_pool[0x7FF].next = 0xFFFF;
}

s32 actor_list_alloc_node(Holder *arg0) {
    extern PoolNode *nodes_pool;

    u16 id = g_nodeFreeHead;

    if (id == 0xFFFF) {
        return 0xFFFF;
    }
    g_nodeFreeHead = nodes_pool[id].next;
    if (g_nodeFreeHead != 0xFFFF) {
        nodes_pool[g_nodeFreeHead].prev = 0xFFFF;
    }
    nodes_pool[id].prev = 0xFFFF;
    nodes_pool[id].next = 0xFFFF;
    nodes_pool[id].unk0 = 0;
    if (arg0 != NULL) {
        arg0->items[arg0->count++] = id;
    }
    return id;
}

u16 actor_list_add(u16 arg0, ObjNode *arg1) {
    extern PoolNode_u2 *nodes_pool;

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
    g_nodeFreeHead = nodes_pool[id].next;
    if (g_nodeFreeHead != 0xFFFF) {
        do { nodes_pool[g_nodeFreeHead].prev = 0xFFFF; } while (0);
    }
    if (((u32)arg0 << 1) & 1U) { do { g_nodeFreeHead = 0; } while (0); }
    cur = arg0;
    while (cur != 0xFFFF) {
        ObjNode *o = nodes_pool[cur].obj;
        if (o != NULL && prio >= o->prio) {
            break;
        }
        if (o != NULL) {
            arg0 = cur;
        }
        cur = nodes_pool[cur].next;
    }
    nodes_pool[id].next = nodes_pool[arg0].next;
    if (nodes_pool[id].next != 0xFFFF) {
        nodes_pool[nodes_pool[id].next].prev = id;
    }
    nodes_pool[id].prev = arg0;
    nodes_pool[arg0].next = id;
    nodes_pool[id].obj = arg1;
    if (arg1 != NULL) {
        arg1->items[arg1->count++] = id;
    }
    return id;
}

void actor_list_remove(u16 arg0, Holder *arg1) {
    extern PoolNode_u3 *nodes_pool;

    s32 i;

    for (i = arg1->count - 1; i >= 0; i--) {
        if (arg1->items[i] == arg0) {
            arg1->count--;
            for (; i < arg1->count; i++) {
                arg1->items[i] = arg1->items[i + 1];
            }
            if (nodes_pool[arg0].next != 0xFFFF) {
                nodes_pool[nodes_pool[arg0].next].prev = nodes_pool[arg0].prev;
            }
            if (nodes_pool[arg0].prev != 0xFFFF) {
                nodes_pool[nodes_pool[arg0].prev].next = nodes_pool[arg0].next;
            }
            nodes_pool[arg0].next = g_nodeFreeHead;
            if (g_nodeFreeHead != 0xFFFF) {
                nodes_pool[g_nodeFreeHead].prev = arg0;
            }
            g_nodeFreeHead = arg0;
            nodes_pool[arg0].prev = 0xFFFF;
            break;
        }
    }
}

s32 actor_send_msg(u16 list, u32 msg, void *data) {
    extern Node_80035cac *nodes_pool;

    u16 node = list;
    while (node != 0xFFFF) {
        u16 next;
        if (nodes_pool[node].obj != NULL) {
            GameObj_80035cac *obj = nodes_pool[node].obj;
            obj->lock++;
            if ((obj->flags & 8) == 0) {
                u16 prev = nodes_pool[node].prev;
                next = nodes_pool[node].next;
                if (obj->handler(obj, msg, data) == 0) {
                    next = 0xFFFF;
                } else if (nodes_pool[node].prev == prev) {
                    next = nodes_pool[node].next;
                } else if (next != 0xFFFF && nodes_pool[next].prev != prev) {
                    next = 0xFFFF;
                }
            } else {
                next = nodes_pool[node].next;
            }
            obj->lock--;
            if (obj->lock == 0 && (obj->flags & 8) != 0) {
                actor_destroy(node);
            }
        } else {
            next = nodes_pool[node].next;
        }
        node = next;
    }
    return 1;
}

void actor_buf_alloc(ObjNode_u5 *arg0) {
    extern void *heap_alloc(s32, s32);
    extern Slab *g_objMemPagesSmall;
    extern Slab *g_objMemPagesLarge;

    Slab **head;
    Slab *slab;

    if (arg0->flags & 4) {
        return;
    }
    if (arg0->flags & 1) {
        head = &g_objMemPagesSmall;
    } else {
        head = &g_objMemPagesLarge;
    }
    slab = *head;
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
        *head = slab;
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
            *head = slab->next;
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
            *head = slab;
        }
        slab->prev = slab->prev->prev;
        slab->next->prev = slab;
    }
}

void actor_buf_free(M2cAutoStruct_func_80035fe0_arg0 *arg0) {
    extern void heap_free();
    extern s32 g_objMemPagesSmall;
    extern s32 g_objMemPagesLarge;

    s32 *var_a3;
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_v0_2;
    s32 temp_v0_5;
    u16 temp_v1;
    u8 temp_v0;
    M2cAutoStruct_func_80035fe0_temp_a1 *temp_a1;
    void *temp_v0_3;
    void *temp_v0_4;

    temp_v1 = arg0->f_0x14;
    if (temp_v1 & 4) {
        temp_a0 = arg0->f_0x4;
        if (temp_a0 != 0) {
            heap_free(temp_a0);
        }
    } else {
        if (temp_v1 & 1) {
            var_a3 = &g_objMemPagesSmall;
        } else {
            var_a3 = &g_objMemPagesLarge;
        }
        if (arg0->f_0x14 & 1) {
            u32 base = (u32)arg0->f_0x4 - 0x4C;
            u32 off = (u32)arg0->f_0x18 << 7;
            temp_a1 = (M2cAutoStruct_func_80035fe0_temp_a1 *)(base - off);
        } else {
            u32 base = (u32)arg0->f_0x4 - 0x4C;
            u32 off = (u32)arg0->f_0x18 << 8;
            temp_a1 = (M2cAutoStruct_func_80035fe0_temp_a1 *)(base - off);
        }
        temp_v0 = temp_a1->f_0x0 + 1;
        temp_a1->f_0x0 = temp_v0;
        (*(u8 *)((s8 *)(((unsigned char *)(temp_a1) + (s8) temp_v0)) + (1))) = (u8) arg0->f_0x18;
        if (temp_a1->f_0x48 == 0) {
            if ((temp_a1->f_0x44 == NULL) && ((s8) temp_a1->f_0x0 == 0)) {
                temp_v0_2 = *var_a3;
                temp_a1->f_0x48 = temp_v0_2;
                if (temp_v0_2 != 0) {
                    (*(s32 **)((s8 *)(temp_v0_2) + (0x44))) = temp_a1;
                }
                *var_a3 = (s32) temp_a1;
            } else if (temp_a1->f_0x48 != 0) {
                goto block_16;
            }
        } else {
block_16:
            temp_a2 = temp_a1->f_0x48;
            if ((*(s8 *)(temp_a2)) < (s8) temp_a1->f_0x0) {
                temp_v0_3 = temp_a1->f_0x44;
                if (temp_v0_3 != NULL) {
                    (*(s32 *)((s8 *)(temp_v0_3) + (0x48))) = temp_a2;
                } else {
                    *var_a3 = temp_a2;
                }
                (*(s32 **)((s8 *)(temp_a1->f_0x48) + (0x44))) = (void *) temp_a1->f_0x44;
                temp_v0_4 = (*(s32 **)((s8 *)(temp_a1->f_0x48) + (0x48)));
                if (temp_v0_4 != NULL) {
                    (*(s32 **)((s8 *)(temp_v0_4) + (0x44))) = temp_a1;
                }
                temp_v0_5 = temp_a1->f_0x48;
                temp_a1->f_0x44 = (void *) temp_v0_5;
                temp_a1->f_0x48 = (s32) (*(s32 **)((s8 *)(temp_v0_5) + (0x48)));
                (*(s32 *)((s8 *)(temp_a1->f_0x44) + (0x48))) = (s32) temp_a1;
            }
        }
        arg0->f_0x4 = 0;
        arg0->f_0x14 = (u16) (arg0->f_0x14 & 0xFFFC);
    }
}

void actor_destroy(u16 arg0) {
    extern PoolNode_u7 *nodes_pool;
    extern ObjNode_u7 **free_obj;

    ObjNode_u7 *obj = nodes_pool[arg0].obj;

    if (obj != NULL) {
        s32 i;
        if (obj->lock != 0) {
            obj->flags |= 8;
            return;
        }
        obj->unk8 = 0;
        obj->lock++;
        if (obj->cb != NULL) {
            obj->cb(obj, 2, 0);
        }
        obj->lock--;
        actor_buf_free(obj);
        for (i = obj->count - 1; i >= 0; i--) {
            if (nodes_pool[obj->items[i]].next != 0xFFFF) {
                nodes_pool[nodes_pool[obj->items[i]].next].prev = nodes_pool[obj->items[i]].prev;
            }
            if (nodes_pool[obj->items[i]].prev != 0xFFFF) {
                nodes_pool[nodes_pool[obj->items[i]].prev].next = nodes_pool[obj->items[i]].next;
            }
            nodes_pool[obj->items[i]].next = g_nodeFreeHead;
            if (g_nodeFreeHead != 0xFFFF) {
                nodes_pool[g_nodeFreeHead].prev = obj->items[i];
            }
            nodes_pool[obj->items[i]].prev = 0xFFFF;
            g_nodeFreeHead = obj->items[i];
        }
        next_free_obj++;
        free_obj[next_free_obj] = obj;
    }
}

u16 List_Next(Iter_800362c4 *it) {
    extern Node_800362c4 *nodes_pool;

    u16 node = it->next;

    if (node != nodes_pool[it->cur].next) {
        if (node == 0xFFFF || it->next2 != nodes_pool[node].next ||
            (it->next2 != 0xFFFF && node != nodes_pool[it->next2].prev)) {
            return 0xFFFF;
        }
    }
    while (node != 0xFFFF) {
        if (nodes_pool[node].obj != NULL) {
            it->cur = node;
            it->next = nodes_pool[node].next;
            if (it->next != 0xFFFF) {
                it->next2 = nodes_pool[it->next].next;
            } else {
                it->next2 = 0xFFFF;
            }
            return *(u16 *)((u8 *)nodes_pool[node].obj + 0x16);
        }
        node = nodes_pool[node].next;
    }
    return 0xFFFF;
}

s32 actor_list_pose_iter_next(Iter *arg0) {
    extern PoolNode_u9 *nodes_pool;

    u16 id = arg0->unk2;

    if (id != nodes_pool[arg0->unk0].next) {
        if (id == 0xFFFF || arg0->unk4 != nodes_pool[id].next || (arg0->unk4 != 0xFFFF && id != nodes_pool[arg0->unk4].prev)) {
            return 0;
        }
    }
    while (id != 0xFFFF) {
        ObjNode_u9 *obj = nodes_pool[id].obj;
        if (obj != NULL && obj->unk8 != 0) {
            arg0->unk0 = id;
            arg0->unk2 = nodes_pool[id].next;
            if (arg0->unk2 != 0xFFFF) {
                arg0->unk4 = nodes_pool[arg0->unk2].next;
            } else {
                arg0->unk4 = 0xFFFF;
            }
            return obj->unk8;
        }
        id = nodes_pool[id].next;
    }
    return 0;
}

void List_Free(u16 node) {
    extern Node_80036498 *nodes_pool;

    while (node != 0xFFFF) {
        void *obj = nodes_pool[node].obj;
        u16 next = nodes_pool[node].next;
        if (obj != NULL) {
            actor_list_remove(node, obj);
        } else {
            if (nodes_pool[node].next != 0xFFFF) {
                nodes_pool[nodes_pool[node].next].prev = nodes_pool[node].prev;
            }
            if (nodes_pool[node].prev != 0xFFFF) {
                nodes_pool[nodes_pool[node].prev].next = nodes_pool[node].next;
            }
            nodes_pool[node].next = g_nodeFreeHead;
            if (g_nodeFreeHead != 0xFFFF) {
                nodes_pool[g_nodeFreeHead].prev = node;
            }
            g_nodeFreeHead = node;
            nodes_pool[node].prev = 0xFFFF;
        }
        node = next;
    }
}

#define GET_OBJ_FRAME(id) ((nodes_pool[(id)].obj != NULL) ? nodes_pool[(id)].obj->frame : NULL)
static inline u16 ref_get_id(u16 ref) {
    extern RefEntry *nodes_pool;

    if (nodes_pool[ref].next == 0xFFFF) return 0xFFFF; return nodes_pool[nodes_pool[ref].next].obj->id;
}

s32 Attach_Handler(GameObj *arg0, u32 arg1, void *arg2) {
    extern void hob_inst_get_hardpoint_indexed(void *, s32, s32, s32 *, ObjFrame *, s32, s32);
    extern RefEntry *nodes_pool;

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
        case 1: {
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
                case 0:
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
                case 1:
                    if (vars->flags & 1) {
                        vars->offset = *p->offset;
                    }
                    break;
                case 2:
                    pf = GET_OBJ_FRAME(p->parentId);
                    c_memcpy(&vars->frame, pf, sizeof(ObjFrame));
                    vars->offset = *p->offset;
                    break;
            }

            ref = 0xFFFF;
            if (vars->parentId != 0xFFFF) {
                u16 pid = vars->parentId;
                if (nodes_pool[pid].obj != NULL) {
                    ref = actor_list_alloc_node(0);
                    if (ref != 0xFFFF) {
                        actor_list_add(ref, nodes_pool[pid].obj);
                    }
                }
            }
            vars->refNode = ref;
            return 1;
        }

        case 2:
            if (vars->refNode != 0xFFFF) {
                List_Free(vars->refNode);
                return 1;
            }
            return 1;

        case 3: {
            u16 ref = vars->refNode;
            if (ref != 0xFFFF) {
                u16 id = ref_get_id(ref);
                if (id == vars->parentId) {
                    switch (vars->mode) {
                        case 0:
                            pf = GET_OBJ_FRAME(id);
                            pose_to_mtx34_scaled(&pm2, pf, 1.0f);
                            hal_MtxMul(&pm2, &vars->relMtx, &wm);
                            matrix_scatter_copy_orthonormalize(&vars->frame, &wm);
                            vars->frame.vel = pf->vel;
                            break;
                        case 1:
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
                        case 2:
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
    extern Node_att *nodes_pool;
    extern GameObj_att **free_obj;

    GameObj_att *obj;
    if (next_free_obj < 0) {
        u16 n = nodes_pool[1].prev;
        while (n != 0xFFFF) {
            if (nodes_pool[n].obj != NULL && nodes_pool[n].obj->lock == 0) {
                actor_destroy(n);
                break;
            }
            n = nodes_pool[n].prev;
        }
    }
    obj = free_obj[next_free_obj--];
    obj->f4 = 0;
    obj->f8 = 0;
    obj->inst = NULL;
    obj->handler = handler;
    obj->f10 = 0;
    obj->flags = flags;
    obj->f1B = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node(obj);
    nodes_pool[obj->id].obj = obj;
    actor_list_add(0, obj);
    actor_buf_alloc(obj);
    actor_send_msg(obj->id, 1, params);
    return obj->id;
}

u16 Attach_CreateOffset(u16 parentId, void *offset) {
    extern Node_att *nodes_pool;

    AttachParams_att p;
    u16 id;
    p.mode = 2;
    p.offset = offset;
    p.parentId = parentId;
    p.flags = 0;
    p.frame = NULL;
    id = obj_create(&Attach_Handler, &p, 1, nodes_pool[parentId].obj->prio + 1);
    if (id != 0xFFFF) {
        f32 dt = 1.0f / 30.0f;
        actor_send_msg(id, 3, &dt);
    }
    return id;
}

u16 Attach_CreateRelative(u16 parentId, void *frame) {
    extern Node_att *nodes_pool;

    AttachParams_att p;
    u16 id;
    p.mode = 0;
    p.frame = frame;
    p.parentId = parentId;
    p.flags = 0;
    id = obj_create(&Attach_Handler, &p, 1, nodes_pool[parentId].obj->prio + 1);
    if (id != 0xFFFF) {
        f32 dt = 1.0f / 30.0f;
        actor_send_msg(id, 3, &dt);
    }
    return id;
}

static inline u16 obj_create_u14(void *handler, void *params, s32 flags, s8 prio) {
    extern Node_80036de4 *nodes_pool;
    extern GameObj_80036de4 **free_obj;

    GameObj_80036de4 *obj;
    if (next_free_obj < 0) {
        u16 n = nodes_pool[1].prev;
        while (n != 0xFFFF) {
            if (nodes_pool[n].obj != NULL && nodes_pool[n].obj->lock == 0) {
                actor_destroy(n);
                break;
            }
            n = nodes_pool[n].prev;
        }
    }
    obj = free_obj[next_free_obj--];
    obj->f4 = 0;
    obj->f8 = 0;
    obj->inst = NULL;
    obj->handler = handler;
    obj->f10 = 0;
    obj->flags = flags;
    obj->f1B = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node(obj);
    nodes_pool[obj->id].obj = obj;
    actor_list_add(0, obj);
    actor_buf_alloc(obj);
    actor_send_msg(obj->id, 1, params);
    return obj->id;
}

u16 Attach_CreateAtLocator(u16 parentId, char *name, void *offset) {
    extern void hob_inst_get_hardpoint_indexed(void *, char *, s32, s32 *, void *, void *, s32);
    extern Node_80036de4 *nodes_pool;

    GameObj_80036de4 *parent = nodes_pool[parentId].obj;
    AttachParams_80036de4 p;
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
    id = obj_create_u14(&Attach_Handler, &p, 1, parent->prio + 1);
    if (id != 0xFFFF) {
        f32 dt = 1.0f / 30.0f;
        actor_send_msg(id, 3, &dt);
    }
    return id;
}

void actor_list_shutdown(void) {
    extern s32 heap_free();
    extern s32 nodes_pool;

    heap_free(nodes_pool);
    nodes_pool = 0;
}

u16 actor_list_iter_begin(u16 arg0, Iter_80036ff8 *arg1) {
    extern Ref_80036ff8 *nodes_pool;

    while (arg0 != 0xFFFF) {
        if (nodes_pool[arg0].ptr != NULL) {
            if (arg1 != NULL) {
                arg1->f0 = arg0;
                arg1->f2 = nodes_pool[arg0].next;
                if (arg1->f2 != 0xFFFF) {
                    arg1->f4 = nodes_pool[arg1->f2].next;
                } else {
                    arg1->f4 = 0xFFFF;
                }
            }
            return *(u16 *)((u8 *)nodes_pool[arg0].ptr + 0x16);
        }
        arg0 = nodes_pool[arg0].next;
    }
    return 0xFFFF;
}

s32 actor_list_pose_iter_begin(u16 arg0, Iter *arg1) {
    extern PoolNode_u17 *nodes_pool;

    while (arg0 != 0xFFFF) {
        ObjNode_u17 *obj = nodes_pool[arg0].obj;
        if (obj != NULL && obj->unk8 != 0) {
            if (arg1 != NULL) {
                arg1->unk0 = arg0;
                arg1->unk2 = nodes_pool[arg0].next;
                if (arg1->unk2 != 0xFFFF) {
                    arg1->unk4 = nodes_pool[arg1->unk2].next;
                } else {
                    arg1->unk4 = 0xFFFF;
                }
            }
            return obj->unk8;
        }
        arg0 = nodes_pool[arg0].next;
    }
    return 0;
}

void actor_pool_init(void) {
    extern s32 heap_alloc();
    extern s32 obj_pool;
    extern s32 free_obj;
    extern s32 g_objMemPagesSmall;
    extern s32 g_objMemPagesLarge;

    s32 *var_a1;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a2;

    obj_pool = heap_alloc(0x2D00, 0);
    temp_v0 = heap_alloc(0x300, 0);
    var_a2 = 0xBF;
    var_a1 = temp_v0 + 0x2FC;
    free_obj = temp_v0;
    var_a0 = obj_pool + 0x2CC4;
    do {
        *var_a1 = var_a0;
        var_a1 -= 1;
        var_a2 -= 1;
        var_a0 -= 0x3C;
    } while (var_a2 >= 0);
    next_free_obj = 0xBF;
    g_objMemPagesLarge = 0;
    g_objMemPagesSmall = 0;
}

void actor_pool_shutdown(void) {
    extern void heap_free(void *);
    extern void *obj_pool;
    extern void *free_obj;
    extern Node *g_objMemPagesSmall;
    extern Node *g_objMemPagesLarge;

    Node *p;

    while (next_free_obj < 0xBF) {
        actor_evict_oldest_unlocked();
    }
    while ((p = g_objMemPagesSmall) != NULL) {
        g_objMemPagesSmall = p->next;
        heap_free(p);
    }
    while ((p = g_objMemPagesLarge) != NULL) {
        g_objMemPagesLarge = p->next;
        heap_free(p);
    }
    heap_free(free_obj);
    heap_free(obj_pool);
    free_obj = NULL;
    obj_pool = NULL;
}

u16 Obj_CreateAlt(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern PoolNode_u20 *nodes_pool;
    extern ObjNode_u20 **free_obj;

    ObjNode_u20 *obj;

    if (next_free_obj < 0) {
        u16 id = nodes_pool[1].prev;
        while (id != 0xFFFF) {
            if (nodes_pool[id].obj != NULL && nodes_pool[id].obj->lock == 0) {
                actor_destroy(id);
                break;
            }
            id = nodes_pool[id].prev;
        }
    }
    obj = free_obj[next_free_obj];
    next_free_obj--;
    obj->unk4 = 0;
    obj->unk8 = 0;
    obj->unkC = 0;
    obj->unk0 = arg0;
    obj->unk10 = 0;
    obj->unk14 = arg2;
    obj->unk1B = 0;
    obj->lock = 0;
    obj->unk19 = arg3;
    obj->unk16 = actor_list_alloc_node(obj);
    nodes_pool[obj->unk16].obj = obj;
    actor_list_add(0, obj);
    actor_buf_alloc(obj);
    actor_send_msg(obj->unk16, 8, arg1);
    if (((u32)obj << 1) & 1U) {
        do {
            obj->unk19 = arg3;
        } while (0);
    }
    return obj->unk16;
}

u16 actor_create(void *handler, void *params, s32 flags, s8 prio) {
    extern Node_800373bc *nodes_pool;
    extern GameObj_800373bc **free_obj;

    GameObj_800373bc *obj;
    if (next_free_obj < 0) {
        u16 n = nodes_pool[1].prev;
        while (n != 0xFFFF) {
            if (nodes_pool[n].obj != NULL && nodes_pool[n].obj->lock == 0) {
                actor_destroy(n);
                break;
            }
            n = nodes_pool[n].prev;
        }
    }
    obj = free_obj[next_free_obj--];
    obj->f4 = 0;
    obj->f8 = 0;
    obj->fC = 0;
    obj->handler = handler;
    obj->f10 = 0;
    obj->flags = flags;
    obj->f1B = 0;
    obj->lock = 0;
    obj->prio = prio;
    obj->id = actor_list_alloc_node(obj);
    nodes_pool[obj->id].obj = obj;
    actor_list_add(0, obj);
    actor_buf_alloc(obj);
    actor_send_msg(obj->id, 1, params);
    return obj->id;
}

s32 Obj_Get(u16 arg0) {
    extern s32 nodes_pool;

    return (*(s32 *)(((arg0 * 8) + nodes_pool)));
}

s32 Obj_GetFrame(u16 arg0) {
    extern s32 nodes_pool;

    s32 var_v0;
    void *temp_a0;

    temp_a0 = (*(s32 **)(((arg0 * 8) + nodes_pool)));
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = (*(s32 *)((s8 *)(temp_a0) + (8)));
    }
    return var_v0;
}

u16 Obj_MakeRef(s32 arg0, u16 arg1) {
    extern Ref_80037558 *nodes_pool;

    u16 res = 0xFFFF;
    if (arg1 != 0xFFFF) {
        if (nodes_pool[arg1].ptr != NULL) {
            res = actor_list_alloc_node(0);
            if (res != 0xFFFF) {
                actor_list_add(res, nodes_pool[arg1].ptr);
            }
        }
    }
    return res;
}

u16 Ref_GetId(u16 arg0)
{
    extern Ref_800375e8 *nodes_pool;

  Ref_800375e8 *tbl;
  u16 id;
  if ((arg0 == 0xFFFF) || ((tbl = nodes_pool, (id = tbl[arg0].unk4) == 0xFFFF)))
  {
    return 0xFFFF;
  }
  return *((u16 *) (((u8 *) tbl[tbl[arg0].unk4].ptr) + 0x16));
}

u16 Node_Next(u16 arg0) {
    extern Ref_8003762c *nodes_pool;

    if (arg0 == 0xFFFF) {
        return 0xFFFF;
    }
    return nodes_pool[arg0].unk4;
}

void actor_evict_oldest_unlocked(void) {
    extern Node_8003765c *nodes_pool;

    u16 n = nodes_pool[1].prev;
    while (n != 0xFFFF) {
        if (nodes_pool[n].obj != NULL && nodes_pool[n].obj->lock == 0) {
            actor_destroy(n);
            return;
        }
        n = nodes_pool[n].prev;
    }
}
