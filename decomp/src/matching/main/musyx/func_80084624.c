#include "musyx_types.h"

typedef struct GroupRS {
    s32 size;
    u16 groupId;
    u16 type;
    s32 macroList;
    s32 sdirList;
    s32 tableList;
    s32 keymapList;
    s32 layerList;
    s32 fxTable;
} GroupRS;

extern u8 D_80095660;
extern s16 D_80138f40;
extern GroupRS *D_80138f50[128];

extern void dataRemoveMacro(u16 id);
extern void func_80089048(u16 id);
extern void dataRemoveCurve(u16 id);
extern void dataRemoveKeymap(u16 id);
extern void dataRemoveLayer(u16 id);
extern void dataRemoveFX(u16 gid);

static __inline__ void RemoveMacros(u16 *ids) {
    while (*ids != 0xFFFF) {
        dataRemoveMacro(*ids++);
    }
}

static __inline__ void RemoveSDir(u16 *ids) {
    u16 *p = ids;
    while (*p != 0xFFFF) {
        p++;
    }
    p--;
    while (p >= ids) {
        func_80089048(*p--);
    }
}

static __inline__ void RemoveTables(u16 *ids) {
    while (*ids != 0xFFFF) {
        dataRemoveCurve(*ids++);
    }
}

static __inline__ void RemoveKeymaps(u16 *ids) {
    while (*ids != 0xFFFF) {
        dataRemoveKeymap(*ids++);
    }
}

static __inline__ void RemoveLayers(u16 *ids) {
    while (*ids != 0xFFFF) {
        dataRemoveLayer(*ids++);
    }
}

u8 func_80084624(void) {
    GroupRS *g;
    if (D_80095660 != 0 && D_80138f40 != 0) {
        g = D_80138f50[--D_80138f40];
        RemoveMacros((u16 *)((u32)g->macroList + (u32)g + 8));
        RemoveSDir((u16 *)((u32)g->sdirList + (u32)g + 8));
        RemoveTables((u16 *)((u32)g->tableList + (u32)g + 8));
        RemoveKeymaps((u16 *)((u32)g->keymapList + (u32)g + 8));
        RemoveLayers((u16 *)((u32)g->layerList + (u32)g + 8));
        if (g->type == 1) {
            dataRemoveFX(g->groupId);
        }
        return 1;
    }
    return 0;
}
