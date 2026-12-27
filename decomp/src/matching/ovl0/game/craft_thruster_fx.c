/* Merged Pure-C TU: ovl0/game/craft_thruster_fx (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum ContrailState {
    CONTRAIL_IDLE     = 0,
    CONTRAIL_ACTIVE   = 1,
    CONTRAIL_DISABLED = 2
};

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} HalVec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} HalQuat;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} TrailGlowVert;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(u8) polys;
    u32 numPolys;
} HalMesh;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x10];
    F5_PTR_CELL(HalMesh) prims;
    F5_PTR_CELL(TrailGlowVert) verts;
} HalObject;
typedef struct {
    F5_PTR_CELL(HalObject) fn;
} ModelNamedObj;
typedef struct {
    F5_PTR_CELL(ModelNamedObj) entries[4];
    u8 count;
    u8 quads;
    u8 pad12[2];
    F5_PTR_CELL(TrailGlowVert) verts[4][4];
    TrailGlowVert rest[4][4];
    TrailGlowVert center[4];
    f32 prevSpeed;
    f32 glowScale;
} TrailGlowState;
typedef struct {
    f32 minSpeed;
    f32 maxSpeed;
    f32 baseScale;
    f32 scaleRange;
    f32 accelGain;
    f32 decelGain;
    f32 growRate;
    f32 shrinkRate;
    f32 maxAccel;
} TrailGlowTuning;
typedef struct {
    F5_PTR_CELL(void) inst;
    u8 pad4[0x18];
    HalVec3 up;
    u8 pad28[0x8C];
    u16 craftType;
    u16 objId;
    u8 padB8[0x30];
    f32 speed;
} CraftVars;
typedef struct {
    F5_PTR_CELL(void) node;
    u8 sub;
    u8 flags;
    u16 pad6;
    f32 width;
    f32 life;
} TrailDef;
typedef struct {
    u8 count;
    u8 pad1[3];
    F5_PTR_CELL(TrailDef) defs;
} TrailParams;
typedef struct {
    F5_PTR_CELL(CraftVars) cv;
    F5_PTR_CELL(TrailParams) params;
    F5_PTR_CELL(u16) loc[2];
    u8 state;
    u8 boostOn;
    u8 sfoilSet;
    u8 sfoil;
    f32 sfoilTime;
} TrailSet;

extern TrailGlowTuning g_TrailGlowTuning[];
extern HalVec3 g_TrailWorldUp;
extern u32 g_TrailBoostColour;
extern u32 g_TrailColoursA[];
extern u32 g_TrailColoursB[];
extern u32 g_CurrentLevelId;

extern void * hob_inst_find_tag_by_name(void *, void *);
extern void hal_VecCross(HalVec3 *, HalVec3 *, HalVec3 *);
extern void quat_rotate_vector(void *, void *, void *);
extern void drive_trig_pair_step(HalQuat *, HalVec3 *, f32);
extern f32 three_component_dot_product(HalVec3 *, HalVec3 *);
extern u16 *heap_alloc(s32, s32);
extern F5_RET_ABI(u16, s32) ribbon_trail_spawn_hardpoint(u16, f32, u8, void *, u8, u32 *, s32);
extern void ribbon_trail_stop(u16);
extern u8 Craft_IsBoosting(s32);
extern void heap_free(void *);
extern void actor_destroy(u16);

extern TrailGlowState g_TrailGlowState;
extern TrailSet g_CraftTrails[];

void Trails_SetupGlow(CraftVars *cv) {

    u8 g;

    switch (cv->craftType) {
    case CRAFT_XWING:
        F5_PTR_SET(g_TrailGlowState.entries[0], ModelNamedObj, (ModelNamedObj *)hob_inst_find_tag_by_name(F5_PTR_GET(cv->inst, void), "glw_a"));
        F5_PTR_SET(g_TrailGlowState.entries[1], ModelNamedObj, (ModelNamedObj *)hob_inst_find_tag_by_name(F5_PTR_GET(cv->inst, void), "glw_b"));
        g_TrailGlowState.count = 2;
        break;
    case CRAFT_YWING:
    case CRAFT_AWING:
    case CRAFT_VWING:
    case CRAFT_T16:
        F5_PTR_SET(g_TrailGlowState.entries[0], ModelNamedObj, (ModelNamedObj *)hob_inst_find_tag_by_name(F5_PTR_GET(cv->inst, void), "glw_a"));
        g_TrailGlowState.count = 1;
        break;
    default:
        g_TrailGlowState.count = 0;
        break;
    }

    g_TrailGlowState.quads = 0;
    for (g = 0; g < g_TrailGlowState.count; g++) {
        HalObject *obj = F5_PTR_GET(F5_PTR_GET(g_TrailGlowState.entries[g], ModelNamedObj)->fn, HalObject);
        u8 *poly;
        u32 p;

        obj->flags &= ~8;
        poly = F5_PTR_GET(F5_PTR_GET(obj->prims, HalMesh)->polys, u8);
        for (p = 0; p < F5_PTR_GET(obj->prims, HalMesh)->numPolys; p++) {
#ifdef PC_PORT
            /* On N64 BE, poly+4..+7 is a u32 layout word whose upper halfword
             * (poly+4..+5) holds vtx_off (bits 23..18) and top byte (poly+4)
             * holds stride/4 (bits 29..24). pc_asset_endian.c byte-swaps poly+4
             * as a u32, so extract vtx_off and stride from *(u32 *)(poly + 4). */
            u32 layout = *(u32 *)(poly + 4);
            u16 *idx = (u16 *)(poly + ((layout >> 16) & 0xFC));
#else
            u16 *idx = (u16 *)(poly + (*(u16 *)(poly + 4) & 0xFC));
#endif

            F5_PTR_SET(g_TrailGlowState.verts[g_TrailGlowState.quads][0], TrailGlowVert, &F5_PTR_GET(obj->verts, TrailGlowVert)[idx[0]]);
            g_TrailGlowState.rest[g_TrailGlowState.quads][0] = F5_PTR_GET(obj->verts, TrailGlowVert)[idx[0]];
            F5_PTR_SET(g_TrailGlowState.verts[g_TrailGlowState.quads][1], TrailGlowVert, &F5_PTR_GET(obj->verts, TrailGlowVert)[idx[1]]);
            g_TrailGlowState.rest[g_TrailGlowState.quads][1] = F5_PTR_GET(obj->verts, TrailGlowVert)[idx[1]];
            F5_PTR_SET(g_TrailGlowState.verts[g_TrailGlowState.quads][2], TrailGlowVert, &F5_PTR_GET(obj->verts, TrailGlowVert)[idx[2]]);
            g_TrailGlowState.rest[g_TrailGlowState.quads][2] = F5_PTR_GET(obj->verts, TrailGlowVert)[idx[2]];
            F5_PTR_SET(g_TrailGlowState.verts[g_TrailGlowState.quads][3], TrailGlowVert, &F5_PTR_GET(obj->verts, TrailGlowVert)[idx[3]]);
            g_TrailGlowState.rest[g_TrailGlowState.quads][3] = F5_PTR_GET(obj->verts, TrailGlowVert)[idx[3]];

            g_TrailGlowState.center[g_TrailGlowState.quads].x = (u32)(F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][0], TrailGlowVert)->x + F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][1], TrailGlowVert)->x +
                                                F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][2], TrailGlowVert)->x + F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][3], TrailGlowVert)->x) >> 2;
            g_TrailGlowState.center[g_TrailGlowState.quads].y = (u32)(F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][0], TrailGlowVert)->y + F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][1], TrailGlowVert)->y +
                                                F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][2], TrailGlowVert)->y + F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][3], TrailGlowVert)->y) >> 2;
            g_TrailGlowState.center[g_TrailGlowState.quads].z = (u32)(F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][0], TrailGlowVert)->z + F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][1], TrailGlowVert)->z +
                                                F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][2], TrailGlowVert)->z + F5_PTR_GET(g_TrailGlowState.verts[g_TrailGlowState.quads][3], TrailGlowVert)->z) >> 2;
#ifdef PC_PORT
            poly += (layout >> 22) & 0xFC;
#else
            poly += (*(u8 *)(poly + 4) & 0x3F) * 4;
#endif
            g_TrailGlowState.quads++;
        }
    }
    g_TrailGlowState.prevSpeed = cv->speed;
    g_TrailGlowState.glowScale = 1.0f;
}

void craft_thruster_glow_update(CraftVars *cv, f32 dt) {

    HalQuat rot;
    HalVec3 off[4];
    HalVec3 vec;
    TrailGlowTuning *k;
    f32 base;
    f32 target;
    u32 q;
    u32 v;

    if (g_TrailGlowState.quads == 0) {
        return;
    }
    k = &g_TrailGlowTuning[cv->craftType];
    base = k->baseScale + (k->scaleRange * (cv->speed - k->minSpeed)) / (k->maxSpeed - k->minSpeed);
    if (g_TrailGlowState.prevSpeed < cv->speed) {
        f32 accel = (cv->speed - g_TrailGlowState.prevSpeed) / dt;
        if (accel > k->maxAccel) {
            accel = k->maxAccel;
        }
        target = base + accel * (k->accelGain / k->maxAccel);
    } else if (cv->speed < g_TrailGlowState.prevSpeed) {
        f32 decel = (g_TrailGlowState.prevSpeed - cv->speed) / dt;
        if (decel > k->maxAccel) {
            decel = k->maxAccel;
        }
        target = base - decel * (k->decelGain / k->maxAccel);
    } else {
        target = base;
    }

    if (g_TrailGlowState.glowScale < target) {
        g_TrailGlowState.glowScale += k->growRate * dt;
        if (g_TrailGlowState.glowScale > target) {
            g_TrailGlowState.glowScale = target;
        }
    } else {
        g_TrailGlowState.glowScale -= k->shrinkRate * dt;
        if (g_TrailGlowState.glowScale < target) {
            g_TrailGlowState.glowScale = target;
        }
    }
    target = (g_TrailGlowState.glowScale < 2.2f) ? g_TrailGlowState.glowScale : 2.2f;

    for (q = 0; q < g_TrailGlowState.quads; q++) {
        TrailGlowVert *c = &g_TrailGlowState.center[q];
        f32 angle;
        for (v = 0; v < 4; v++) {
            off[v].x = (f32)(g_TrailGlowState.rest[q][v].x - c->x) * target;
            off[v].y = (f32)(g_TrailGlowState.rest[q][v].y - c->y) * target;
            off[v].z = (f32)(g_TrailGlowState.rest[q][v].z - c->z) * target;
        }
        angle = three_component_dot_product(&g_TrailWorldUp, &cv->up) * 90.0f;
        hal_VecCross(&vec, &off[0], &off[1]);
        drive_trig_pair_step(&rot, &vec, angle);
        for (v = 0; v < 4; v++) {
            quat_rotate_vector(&rot, &off[v], &vec);
#ifdef PC_PORT
            /* On N64 MIPS, trunc.w.s converts negative floats to signed 32-bit
             * before truncating to 16 bits; avoid C UB from (u32)vec on x86-64. */
            F5_PTR_GET(g_TrailGlowState.verts[q][v], TrailGlowVert)->x = c->x + (s16)(s32)vec.x;
            F5_PTR_GET(g_TrailGlowState.verts[q][v], TrailGlowVert)->y = c->y + (s16)(s32)vec.y;
            F5_PTR_GET(g_TrailGlowState.verts[q][v], TrailGlowVert)->z = c->z + (s16)(s32)vec.z;
#else
            F5_PTR_GET(g_TrailGlowState.verts[q][v], TrailGlowVert)->x = c->x + (u16)(u32)vec.x;
            F5_PTR_GET(g_TrailGlowState.verts[q][v], TrailGlowVert)->y = c->y + (u16)(u32)vec.y;
            F5_PTR_GET(g_TrailGlowState.verts[q][v], TrailGlowVert)->z = c->z + (u16)(u32)vec.z;
#endif
        }
    }
    g_TrailGlowState.prevSpeed = cv->speed;
}

void craft_contrail_stop_all(u8 player) {
    u8 i, j;
    g_CraftTrails[player].state = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < F5_PTR_GET(g_CraftTrails[player].params, TrailParams)->count; j++) {
            if (F5_PTR_GET(g_CraftTrails[player].loc[i], u16)[j] != 0xFFFF) {
                actor_destroy(F5_PTR_GET(g_CraftTrails[player].loc[i], u16)[j]);
                F5_PTR_GET(g_CraftTrails[player].loc[i], u16)[j] = 0xFFFF;
            }
        }
    }
}

void craft_contrail_disable(u8 player) {
    u8 i;
    u8 j;

    g_CraftTrails[player].state = 2;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < F5_PTR_GET(g_CraftTrails[player].params, TrailParams)->count; j++) {
            if (F5_PTR_GET(g_CraftTrails[player].loc[i], u16)[j] != 0xFFFF) {
                actor_destroy(F5_PTR_GET(g_CraftTrails[player].loc[i], u16)[j]);
                F5_PTR_GET(g_CraftTrails[player].loc[i], u16)[j] = 0xFFFF;
            }
        }
    }
}

void Trails_Create(CraftVars *cv, u8 player, TrailParams *params) {
    F5_PTR_SET(g_CraftTrails[player].params, TrailParams, params);
    F5_PTR_SET(g_CraftTrails[player].cv, CraftVars, cv);
    if (params->count != 0) {
        u8 i, j;
        F5_PTR_SET(g_CraftTrails[player].loc[0], u16, heap_alloc(params->count * 2, 0));
        F5_PTR_SET(g_CraftTrails[player].loc[1], u16, heap_alloc(params->count * 2, 0));
        for (i = 0; i < 2; i++) {
            for (j = 0; j < F5_PTR_GET(g_CraftTrails[player].params, TrailParams)->count; j++) {
                F5_PTR_GET(g_CraftTrails[player].loc[i], u16)[j] = 0xFFFF;
            }
        }
        craft_contrail_stop_all(player);
        g_CraftTrails[player].state = 0;
        g_CraftTrails[player].boostOn = 0;
        g_CraftTrails[player].sfoilSet = 0;
        g_CraftTrails[player].sfoil = 0;
        g_TrailGlowState.prevSpeed = F5_PTR_GET(g_CraftTrails[player].cv, CraftVars)->speed;
        g_TrailGlowState.glowScale = 1.0f;
    }
    Trails_SetupGlow(cv);
}

void craft_contrail_update(u8 player, f32 dt) {
    u8 enabled;
    TrailSet *t;
    u8 i;

    if (g_CurrentLevelId == 5 || g_CurrentLevelId == 0x11) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    t = &g_CraftTrails[player];
    if (F5_PTR_GET(t->params, TrailParams)->count != 0) {
        switch (t->state) {
        case CONTRAIL_IDLE:
            if (t->sfoilSet != 0) {
                for (i = 0; i < F5_PTR_GET(t->params, TrailParams)->count; i++) {
                    if ((F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].flags & 1) && (enabled || (F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].flags & 0xF0))) {
                        if (t->sfoilSet == 1) {
                            F5_PTR_GET(t->loc[0], u16)[i] = ribbon_trail_spawn_hardpoint(F5_PTR_GET(t->cv, CraftVars)->objId, F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].width * 0.0035f, (u8)(F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].life * 6.0f), F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].node, void), F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].sub, &g_TrailColoursA[(F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].flags & 0xF0) >> 4], 1);
                        } else {
                            F5_PTR_GET(t->loc[0], u16)[i] = ribbon_trail_spawn_hardpoint(F5_PTR_GET(t->cv, CraftVars)->objId, F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].width * 0.0035f, (u8)(F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].life * 7.0f), F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].node, void), F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].sub, &g_TrailColoursB[(F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].flags & 0xF0) >> 4], 1);
                        }
                    }
                }
                t->state = 1;
                t->sfoil = t->sfoilSet;
            }
            break;
        case CONTRAIL_ACTIVE:
            if (t->sfoilTime != 0.0f) {
                t->sfoilTime -= dt;
                if (t->sfoilTime <= 0.0f) {
                    t->sfoilSet = 0;
                    goto kill;
                }
            }
            if (t->sfoilSet != t->sfoil) {
            kill:
                for (i = 0; i < F5_PTR_GET(t->params, TrailParams)->count; i++) {
                    if ((F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].flags & 1) && F5_PTR_GET(t->loc[0], u16)[i] != 0xFFFF) {
                        ribbon_trail_stop(F5_PTR_GET(t->loc[0], u16)[i]);
                        F5_PTR_GET(t->loc[0], u16)[i] = 0xFFFF;
                    }
                }
                t->sfoil = 0;
                t->state = 0;
            }
            break;
        case CONTRAIL_DISABLED:
            break;
        }

        if (enabled) {
            u8 boost;
            switch (F5_PTR_GET(t->cv, CraftVars)->craftType) {
            case CRAFT_XWING:
                boost = Craft_IsBoosting(0) == 0;
                break;
            case CRAFT_AWING:
                boost = F5_PTR_GET(t->cv, CraftVars)->speed > 4.5f;
                break;
            case CRAFT_VWING:
                boost = F5_PTR_GET(t->cv, CraftVars)->speed > 3.6000001f;
                break;
            case CRAFT_T16:
                boost = F5_PTR_GET(t->cv, CraftVars)->speed > 3.8999999f;
                break;
            case CRAFT_NABOO:
                boost = F5_PTR_GET(t->cv, CraftVars)->speed > 4.8f;
                break;
            default:
                boost = 0;
                break;
            }
            if (boost) {
                if (!t->boostOn) {
                    for (i = 0; i < F5_PTR_GET(t->params, TrailParams)->count; i++) {
                        if (F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].flags & 2) {
                            F5_PTR_GET(t->loc[1], u16)[i] = ribbon_trail_spawn_hardpoint(F5_PTR_GET(t->cv, CraftVars)->objId, F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].width * 0.008f, (u8)(F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].life * 3.0f), F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].node, void), F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].sub, &g_TrailBoostColour, 1);
                        }
                    }
                    t->boostOn = 1;
                }
            } else if (t->boostOn) {
                for (i = 0; i < F5_PTR_GET(t->params, TrailParams)->count; i++) {
                    if ((F5_PTR_GET(F5_PTR_GET(t->params, TrailParams)->defs, TrailDef)[i].flags & 2) && F5_PTR_GET(t->loc[1], u16)[i] != 0xFFFF) {
                        ribbon_trail_stop(F5_PTR_GET(t->loc[1], u16)[i]);
                        F5_PTR_GET(t->loc[1], u16)[i] = 0xFFFF;
                    }
                }
                t->boostOn = 0;
            }
        }
    }
    craft_thruster_glow_update(F5_PTR_GET(t->cv, CraftVars), dt);
}

void craft_contrail_free(s32 player) {
    if (F5_PTR_GET(g_CraftTrails[(u8)player].params, TrailParams)->count != 0) {
        craft_contrail_stop_all(player);
        heap_free(F5_PTR_GET(g_CraftTrails[(u8)player].loc[0], u16));
        heap_free(F5_PTR_GET(g_CraftTrails[(u8)player].loc[1], u16));
    }
}

void craft_contrail_reset(u8 player) {
    craft_contrail_stop_all(player);
    g_CraftTrails[player].state = 0;
    g_CraftTrails[player].boostOn = 0;
    g_CraftTrails[player].sfoilSet = 0;
    g_CraftTrails[player].sfoil = 0;
    g_TrailGlowState.prevSpeed = F5_PTR_GET(g_CraftTrails[player].cv, CraftVars)->speed;
    g_TrailGlowState.glowScale = 1.0f;
}

void craft_contrail_set_trigger(s32 player, s8 trigger, f32 duration) {
    g_CraftTrails[(u8)player].sfoilSet = trigger;
    g_CraftTrails[(u8)player].sfoilTime = duration;
}

u8 craft_contrail_get_prev_trigger(s32 player) {
    return g_CraftTrails[(u8)player].sfoil;
}

f32 craft_contrail_get_timer(s32 player) {
    return g_CraftTrails[(u8)player].sfoilTime;
}
