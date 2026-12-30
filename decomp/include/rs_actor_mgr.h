#ifndef RS_ACTOR_MGR_H
#define RS_ACTOR_MGR_H

/* Core actor list, lifecycle, messaging, and lookup prototypes (actor_mgr.c) */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern u16 Attach_CreateAtLocator(u16, void *, void *);
extern u16 Attach_CreateOffset(u16, Vec3f *);
extern u16 Attach_CreateRelative(u16, void *);
extern void List_Free(u16);
extern u16 List_Next(void *);
extern u16 Obj_CreateAlt(void *, void *, s32, s32);
extern GameObj *Obj_Get(u16);
extern Vec3f *Obj_GetFrame(u16);
extern u16 Obj_MakeRef(u16, u16);
extern u16 actor_create(void *, void *, s32, s32);
extern void actor_destroy(u16);
extern u16 actor_list_add(u16, void *);
extern s32 actor_list_alloc_node(void *);
extern void actor_list_init(void);
extern u16 actor_list_iter_begin(u16, void *);
extern void actor_list_remove(u16, void *);
extern void actor_list_shutdown(void);
extern void actor_pool_init(void);
extern void actor_pool_shutdown(void);
extern s32 actor_send_msg(u16, u32, void *);

#endif /* RS_ACTOR_MGR_H */
