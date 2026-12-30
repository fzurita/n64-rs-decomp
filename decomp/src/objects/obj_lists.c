#include "types.h"
#include "rs_objects.h"

extern s16 g_ObjListIds[];
void ObjLists_Create(void) {
    s16 *slot;
    s32 i;

    i = 0;
    slot = g_ObjListIds;
    do {
        *slot = actor_list_alloc_node(0);
        i += 1;
        slot += 1;
    } while (i < 0x20);
}
