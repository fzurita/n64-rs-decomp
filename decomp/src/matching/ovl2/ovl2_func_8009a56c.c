#include "types.h"

typedef struct {
    u16 key;
    u16 val;
} Pair16;

typedef struct {
    u32 kind;
    u32 frame;
    u32 arg[4];
} CsEvent;

typedef struct {
    u8 pad0[0x4E];
    u16 numEvents;
    u8 pad1[0x8];
    CsEvent events[1];
} CsScript;

extern s32 func_8005afcc(s32, u32);
extern u8 func_8005b368(s32);
extern void func_8008d91c(u8, u16, u8);
extern Pair16 ovl2_D_800a0794[];
extern u32 ovl2_D_800a2e80[];
extern u32 ovl2_D_800a2ec0;
extern u32 ovl2_D_800a2ec4;
extern s32 D_801294f0;

static __inline__ s32 find_group(u32 id) {
    u16 ret = 0xFFFF;
    u16 i;

    for (i = 0; i < 94; i++) {
        if (ovl2_D_800a0794[i].key == id) {
            ret = ovl2_D_800a0794[i].val;
            break;
        }
    }
    return ret;
}

void ovl2_func_8009a56c(CsScript *script) {
    u32 i, j;
    u32 snd;
    s32 group;

    ovl2_D_800a2ec4 = 0;
    ovl2_D_800a2ec0 = 0;
    for (i = 0; i < script->numEvents; i++) {
        if (script->events[i].kind == 1) {
            script->events[i].arg[0] &= 0xFFFF;
        }
    }
    for (i = 0; i < script->numEvents; i++) {
        CsEvent *r = &script->events[i];
        if (r->kind == 1) {
            if ((r->arg[0] & 0x10000) != 0x10000) {
                snd = ovl2_D_800a0794[r->arg[0] & 0xFFFF].key;
                group = find_group(snd);
                func_8005b368(group);
                ovl2_D_800a2ec0++;
                for (j = i + 1; j < script->numEvents; j++) {
                    if (script->events[j].kind == 1) {
                        if (find_group(ovl2_D_800a0794[script->events[j].arg[0] & 0xFFFF].key) == group) {
                            script->events[j].arg[0] |= 0x10000;
                        }
                    }
                }
            }
            if ((r->arg[0] & 0x20000) != 0x20000) {
                snd = ovl2_D_800a0794[r->arg[0] & 0xFFFF].key;
                func_8005afcc(D_801294f0, snd);
                ovl2_D_800a2e80[ovl2_D_800a2ec4] = snd;
                ovl2_D_800a2ec4++;
                for (j = i + 1; j < script->numEvents; j++) {
                    if (script->events[j].kind == 1) {
                        if ((script->events[j].arg[0] & 0xFFFF) == (r->arg[0] & 0xFFFF)) {
                            script->events[j].arg[0] |= 0x20000;
                        }
                    }
                }
            }
        }
    }
    func_8008d91c(0x7B, 0xFA, 0xFE);
    func_8008d91c(0x7F, 0xFA, 0xFD);
    for (i = 0; i < script->numEvents; i++) {
        if (script->events[i].kind == 1) {
            script->events[i].arg[0] &= 0xFFFF;
        }
    }
}
