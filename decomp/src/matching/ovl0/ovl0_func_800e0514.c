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

typedef struct {
    u16 resId;
    u16 unk2;
    u8 unk4;
    u8 prio;
} ResEntry_800e0514;

typedef struct {
    s16 idx;
    s16 prio;
    u16 resId;
    s16 next;
} SortNode_800e0514;

typedef struct {
    u8 pad0[0x34];
    s32 flags;
    u8 pad38[4];
    u32 deps[4];
} LevelObj_800e0514;

typedef struct {
    u8 pad0[0x30];
    u32 count;
    LevelObj_800e0514 **objs;
} LevelData_800e0514;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern s32 func_80007ff0(void *, s32, s32);
extern s32 func_8005afcc(s32, u16);
extern u8 func_8005b368(s16);
extern ResEntry_800e0514 ovl0_D_800fcdb0[];
extern u8 ovl0_D_800fcedc[];
extern s32 D_80121740;
extern LevelData_800e0514 *D_801281a8;
extern s32 D_801294f0;

void ovl0_func_800e0514(void) {
    s32 total;
    u8 *used;
    s32 i;
    u8 craftType;
    s32 usedCount;

    total = 0;
    while (ovl0_D_800fcdb0[total].resId != 0xFFFF) {
        total++;
    }
    used = func_800020c0(total, 0);
    func_80007ff0(used, 0, total);
    for (i = 0; (u32)i < D_801281a8->count; i++) {
        LevelObj_800e0514 *obj = D_801281a8->objs[i];
        if ((obj->flags & 0x80) != 0) {
            if (obj->deps[0] >= 2) {
                used[obj->deps[0] - 2] = 1;
            }
            if (obj->deps[1] >= 2) {
                used[obj->deps[1] - 2] = 1;
            }
            if (obj->deps[2] >= 2) {
                used[obj->deps[2] - 2] = 1;
            }
            if (obj->deps[3] >= 2) {
                used[obj->deps[3] - 2] = 1;
            }
        }
    }
    {
        s32 craftIdx = D_80121740;
        s32 idx = 0;
        while (ovl0_D_800fcdb0[idx].unk2 != ovl0_D_800fcedc[craftIdx]) {
            idx++;
        }
        used[idx] = 1;
    }
    usedCount = 0;
    for (i = 0; i < total; i++) {
        if (used[i] != 0) {
            usedCount++;
        }
    }
    if (usedCount > 0) {
        SortNode_800e0514 *nodes = func_800020c0((usedCount + 1) * sizeof(SortNode_800e0514), 0);
        s32 nextFree = 1;
        SortNode_800e0514 *cur;

        nodes[0].prio = -1;
        nodes[0].next = -1;
        for (i = 0; i < usedCount + 1; i++) {
            nodes[i].idx = i;
        }
        for (i = 0; i < total; i++) {
            if (used[i] != 0) {
                SortNode_800e0514 *n = &nodes[nextFree++];
                cur = &nodes[0];

                n->prio = ovl0_D_800fcdb0[i].prio;
                n->resId = ovl0_D_800fcdb0[i].resId;
                while (cur->next != -1) {
                    SortNode_800e0514 *nxt = (SortNode_800e0514 *)((u32)(cur->next * 8) + (u32)nodes);
                    if (n->prio < nxt->prio) {
                        break;
                    }
                    cur = nxt;
                }
                n->next = cur->next;
                cur->next = n->idx;
            }
        }
        cur = &nodes[0];
        while (cur->next != -1) {
            cur = &nodes[cur->next];
            func_8005b368(cur->resId);
        }
        for (i = 0; i < total; i++) {
            if (used[i] != 0) {
                func_8005afcc(D_801294f0, ovl0_D_800fcdb0[i].unk2);
            }
        }
        func_8000227c(nodes);
    }
    func_8000227c(used);
}
