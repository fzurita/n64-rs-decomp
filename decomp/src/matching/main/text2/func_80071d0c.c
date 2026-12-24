#include "types.h"

typedef struct {
    f32 m[4][3];
} Mat43;

typedef struct {
    u8 pad_0x00[0x28];
    f32 scale;
    u8 pad_0x2c[0x90];
    u8 shieldCfg[0x10];
    u8 pad_0xcc[0x18];
    s32 hpOff[5];
} ShipVars;

typedef struct {
    u8 pad_0x00[0x198];
    u16 actorId;
} AiState;

typedef struct {
    u8 pad_0x00[0x30];
    void *model;
    ShipVars *vars;
    AiState *ai;
    u8 pad_0x3c[0x178];
    s16 numHardpoints;
    u16 hardpoints[0x20];
    u16 shieldId;
} ShipObj;

typedef struct {
    void *hpData;
    Mat43 mtx;
    f32 scale;
    u16 parentId;
    s16 type;
} HardpointArg;

typedef struct {
    Mat43 mtx;
    f32 scale;
    u8 cfg[0x10];
    u16 parentId;
    u16 pad_0x46;
} ShieldArg;

typedef struct {
    u8 pad_0x00[0x19];
    u8 prio;
} ActorInfo;

extern void *func_8003eed8(void *);
extern u8 func_800510cc(void *, char *);
extern void func_8004fbc4(void *, char *, s32, Mat43 *, s32, s32);
extern ActorInfo *func_8003750c(u16);
extern u16 func_800373bc(void *, void *, s32, u8);
extern void func_80035cac(u16, s32, f32 *);
extern u8 func_80051154(char *);
extern void c_memcpy(void *, void *, s32);
extern void func_80074c34(void);
extern void func_80075ed0(void);

void func_80071d0c(ShipObj *obj) {
    char name[16];
    HardpointArg hpArg;
    ShieldArg shldArg;
    void *hpPtrs[5];
    f32 dt;
    s32 i;
    u16 id;

    dt = 1.0f / 30.0f;
    if (((u32)obj << 1) & 1U) { dt = 0.0f; }
    hpArg.scale = obj->vars->scale;
    hpPtrs[0] = func_8003eed8((void *)((u32)obj->vars->hpOff[0] + (u32)obj->vars));
    hpPtrs[1] = func_8003eed8((void *)((u32)obj->vars->hpOff[1] + (u32)obj->vars));
    hpPtrs[2] = func_8003eed8((void *)((u32)obj->vars->hpOff[2] + (u32)obj->vars));
    hpPtrs[3] = func_8003eed8((void *)((u32)obj->vars->hpOff[3] + (u32)obj->vars));
    hpPtrs[4] = func_8003eed8((void *)((u32)obj->vars->hpOff[4] + (u32)obj->vars));
    hpArg.parentId = obj->ai->actorId;

    for (i = 0; i < 5; i++) {
        if (hpPtrs[i] == NULL) {
            return;
        }
    }

    obj->numHardpoints = 0;
    if (func_800510cc(obj->model, name)) {
        HardpointArg *hp = &hpArg;
        do {
            u32 tag;
            func_8004fbc4(obj->model, name, 0, &hpArg.mtx, 0, 0);
            if ((*(u32 *)name << 1) & 1U) { func_800373bc(func_80074c34, hp, 2, 0); }
            tag = *(u32 *)name & 0xFFFFFF00;
            if (tag == 0x73707400) {
                hpArg.type = 3;
                hpArg.hpData = hpPtrs[4];
            } else if (tag == 0x62746D00) {
                hpArg.type = 4;
                hpArg.hpData = hpPtrs[3];
            } else if (tag == 0x73646800) {
                hpArg.type = 2;
                hpArg.hpData = hpPtrs[1];
            } else if (tag == 0x74707400) {
                hpArg.type = 0;
                hpArg.hpData = hpPtrs[0];
            } else if (tag == 0x62746700) {
                hpArg.type = 1;
                hpArg.hpData = hpPtrs[2];
            } else {
                continue;
            }
            id = func_800373bc(func_80074c34, hp, 2, (u8)(func_8003750c(obj->ai->actorId)->prio + 1));
            if (id != 0xFFFF) {
                func_80035cac(id, 3, &dt);
                obj->hardpoints[obj->numHardpoints++] = id;
            }
        } while (func_80051154(name));
    }

    c_memcpy(shldArg.cfg, obj->vars->shieldCfg, 0x10);
    shldArg.scale = obj->vars->scale;
    shldArg.parentId = obj->ai->actorId;
    func_8004fbc4(obj->model, "shld", 0, &shldArg.mtx, 0, 0);
    obj->shieldId = func_800373bc(func_80075ed0, &shldArg, 2, (u8)(func_8003750c(obj->ai->actorId)->prio + 1));
    func_80035cac(obj->shieldId, 3, &dt);
}
