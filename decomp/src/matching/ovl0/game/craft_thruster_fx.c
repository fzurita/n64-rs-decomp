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
    u8 *polys;
    u32 numPolys;
} HalMesh;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x10];
    HalMesh *prims;
    TrailGlowVert *verts;
} HalObject;
typedef struct {
    HalObject *fn;
} ModelNamedObj;
typedef struct {
    ModelNamedObj *entries[4];
    u8 count;
    u8 quads;
    u8 pad12[2];
    TrailGlowVert *verts[4][4];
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
    s32 inst;
    u8 pad4[0x18];
    HalVec3 up;
    u8 pad28[0x8C];
    u16 craftType;
    u16 objId;
    u8 padB8[0x30];
    f32 speed;
} CraftVars;
typedef struct {
    void *node;
    u8 sub;
    u8 flags;
    u16 pad6;
    f32 width;
    f32 life;
} TrailDef;
typedef struct {
    u8 count;
    u8 pad1[3];
    TrailDef *defs;
} TrailParams;
typedef struct {
    CraftVars *cv;
    TrailParams *params;
    u16 *loc[2];
    u8 state;
    u8 boostOn;
    u8 sfoilSet;
    u8 sfoil;
    f32 sfoilTime;
} TrailSet;
typedef struct {
    u8 pad[0x12];
    s8 sfoilSet;
    u8 sfoil;
    s32 sfoilTimeBits;
} TrailSetTrigger;

extern TrailGlowTuning g_TrailGlowTuning[];
extern HalVec3 g_TrailWorldUp;
extern u32 g_TrailBoostColour;
extern u32 g_TrailColoursA[];
extern u32 g_TrailColoursB[];
extern u32 g_CurrentLevelId;

extern ModelNamedObj *hob_inst_find_tag_by_name(s32, void *);
extern void hal_VecCross(HalVec3 *, HalVec3 *, HalVec3 *);
extern s32 quat_rotate_vector(HalQuat *, HalVec3 *, HalVec3 *);
extern void drive_trig_pair_step(HalQuat *, HalVec3 *, f32);
extern f32 three_component_dot_product(HalVec3 *, HalVec3 *);
extern u16 *heap_alloc(s32, s32);
extern s32 ribbon_trail_spawn_hardpoint(u16, f32, u8, void *, u8, u32 *, s32);
extern void ribbon_trail_stop(u16);
extern u8 Craft_IsBoosting(s32);
extern void heap_free(void *);

void Trails_SetupGlow(CraftVars *cv) {
    extern TrailGlowState g_TrailGlowState;

    u8 g;

    switch (cv->craftType) {
    case CRAFT_XWING:
        g_TrailGlowState.entries[0] = hob_inst_find_tag_by_name(cv->inst, "glw_a");
        g_TrailGlowState.entries[1] = hob_inst_find_tag_by_name(cv->inst, "glw_b");
        g_TrailGlowState.count = 2;
        break;
    case CRAFT_YWING:
    case CRAFT_AWING:
    case CRAFT_VWING:
    case CRAFT_T16:
        g_TrailGlowState.entries[0] = hob_inst_find_tag_by_name(cv->inst, "glw_a");
        g_TrailGlowState.count = 1;
        break;
    default:
        g_TrailGlowState.count = 0;
        break;
    }

    g_TrailGlowState.quads = 0;
    for (g = 0; g < g_TrailGlowState.count; g++) {
        HalObject *obj = g_TrailGlowState.entries[g]->fn;
        u8 *poly;
        u32 p;

        obj->flags &= ~8;
        poly = obj->prims->polys;
        for (p = 0; p < obj->prims->numPolys; p++) {
            u16 *idx = (u16 *)(poly + (*(u16 *)(poly + 4) & 0xFC));

            g_TrailGlowState.verts[g_TrailGlowState.quads][0] = &obj->verts[idx[0]];
            g_TrailGlowState.rest[g_TrailGlowState.quads][0] = obj->verts[idx[0]];
            g_TrailGlowState.verts[g_TrailGlowState.quads][1] = &obj->verts[idx[1]];
            g_TrailGlowState.rest[g_TrailGlowState.quads][1] = obj->verts[idx[1]];
            g_TrailGlowState.verts[g_TrailGlowState.quads][2] = &obj->verts[idx[2]];
            g_TrailGlowState.rest[g_TrailGlowState.quads][2] = obj->verts[idx[2]];
            g_TrailGlowState.verts[g_TrailGlowState.quads][3] = &obj->verts[idx[3]];
            g_TrailGlowState.rest[g_TrailGlowState.quads][3] = obj->verts[idx[3]];

            g_TrailGlowState.center[g_TrailGlowState.quads].x = (u32)(g_TrailGlowState.verts[g_TrailGlowState.quads][0]->x + g_TrailGlowState.verts[g_TrailGlowState.quads][1]->x +
                                                g_TrailGlowState.verts[g_TrailGlowState.quads][2]->x + g_TrailGlowState.verts[g_TrailGlowState.quads][3]->x) >> 2;
            g_TrailGlowState.center[g_TrailGlowState.quads].y = (u32)(g_TrailGlowState.verts[g_TrailGlowState.quads][0]->y + g_TrailGlowState.verts[g_TrailGlowState.quads][1]->y +
                                                g_TrailGlowState.verts[g_TrailGlowState.quads][2]->y + g_TrailGlowState.verts[g_TrailGlowState.quads][3]->y) >> 2;
            g_TrailGlowState.center[g_TrailGlowState.quads].z = (u32)(g_TrailGlowState.verts[g_TrailGlowState.quads][0]->z + g_TrailGlowState.verts[g_TrailGlowState.quads][1]->z +
                                                g_TrailGlowState.verts[g_TrailGlowState.quads][2]->z + g_TrailGlowState.verts[g_TrailGlowState.quads][3]->z) >> 2;
            poly += (*(u8 *)(poly + 4) & 0x3F) * 4;
            g_TrailGlowState.quads++;
        }
    }
    g_TrailGlowState.prevSpeed = cv->speed;
    g_TrailGlowState.glowScale = 1.0f;
}

void craft_thruster_glow_update(CraftVars *cv, f32 dt) {
    extern TrailGlowState g_TrailGlowState;

    HalQuat rot;
    HalVec3 off[4];
    HalVec3 tmp;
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
        hal_VecCross(&tmp, &off[0], &off[1]);
        drive_trig_pair_step(&rot, &tmp, angle);
        for (v = 0; v < 4; v++) {
            quat_rotate_vector(&rot, &off[v], &tmp);
            g_TrailGlowState.verts[q][v]->x = c->x + (u16)(u32)tmp.x;
            g_TrailGlowState.verts[q][v]->y = c->y + (u16)(u32)tmp.y;
            g_TrailGlowState.verts[q][v]->z = c->z + (u16)(u32)tmp.z;
        }
    }
    g_TrailGlowState.prevSpeed = cv->speed;
}

void craft_contrail_stop_all(u8 arg0) {
    extern void actor_destroy(u16);
    extern TrailSet g_CraftTrails[];

    u8 i, j;
    g_CraftTrails[arg0].state = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < g_CraftTrails[arg0].params->count; j++) {
            if (g_CraftTrails[arg0].loc[i][j] != 0xFFFF) {
                actor_destroy(g_CraftTrails[arg0].loc[i][j]);
                g_CraftTrails[arg0].loc[i][j] = 0xFFFF;
            }
        }
    }
}

void craft_contrail_disable(u8 arg0) {
    extern s32 actor_destroy(u16);
    extern TrailSet g_CraftTrails[];

    u8 i;
    u8 j;

    g_CraftTrails[arg0].state = 2;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < g_CraftTrails[arg0].params->count; j++) {
            if (g_CraftTrails[arg0].loc[i][j] != 0xFFFF) {
                actor_destroy(g_CraftTrails[arg0].loc[i][j]);
                g_CraftTrails[arg0].loc[i][j] = 0xFFFF;
            }
        }
    }
}

void Trails_Create(CraftVars *arg0, u8 arg1, TrailParams *arg2) {
    extern TrailSet g_CraftTrails[];
    extern TrailGlowState g_TrailGlowState;

    g_CraftTrails[arg1].params = arg2;
    g_CraftTrails[arg1].cv = arg0;
    if (arg2->count != 0) {
        u8 i, j;
        g_CraftTrails[arg1].loc[0] = heap_alloc(arg2->count * 2, 0);
        g_CraftTrails[arg1].loc[1] = heap_alloc(arg2->count * 2, 0);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < g_CraftTrails[arg1].params->count; j++) {
                g_CraftTrails[arg1].loc[i][j] = 0xFFFF;
            }
        }
        craft_contrail_stop_all(arg1);
        g_CraftTrails[arg1].state = 0;
        g_CraftTrails[arg1].boostOn = 0;
        g_CraftTrails[arg1].sfoilSet = 0;
        g_CraftTrails[arg1].sfoil = 0;
        g_TrailGlowState.prevSpeed = g_CraftTrails[arg1].cv->speed;
        g_TrailGlowState.glowScale = 1.0f;
    }
    Trails_SetupGlow(arg0);
}

void craft_contrail_update(u8 arg0, f32 arg1) {
    extern TrailSet g_CraftTrails[];

    u8 enabled;
    TrailSet *t;
    u8 i;

    if (g_CurrentLevelId == 5 || g_CurrentLevelId == 0x11) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    t = &g_CraftTrails[arg0];
    if (t->params->count != 0) {
        switch (t->state) {
        case CONTRAIL_IDLE:
            if (t->sfoilSet != 0) {
                for (i = 0; i < t->params->count; i++) {
                    if ((t->params->defs[i].flags & 1) && (enabled || (t->params->defs[i].flags & 0xF0))) {
                        if (t->sfoilSet == 1) {
                            t->loc[0][i] = ribbon_trail_spawn_hardpoint(t->cv->objId, t->params->defs[i].width * 0.0035f, (u8)(t->params->defs[i].life * 6.0f), t->params->defs[i].node, t->params->defs[i].sub, &g_TrailColoursA[(t->params->defs[i].flags & 0xF0) >> 4], 1);
                        } else {
                            t->loc[0][i] = ribbon_trail_spawn_hardpoint(t->cv->objId, t->params->defs[i].width * 0.0035f, (u8)(t->params->defs[i].life * 7.0f), t->params->defs[i].node, t->params->defs[i].sub, &g_TrailColoursB[(t->params->defs[i].flags & 0xF0) >> 4], 1);
                        }
                    }
                }
                t->state = 1;
                t->sfoil = t->sfoilSet;
            }
            break;
        case CONTRAIL_ACTIVE:
            if (t->sfoilTime != 0.0f) {
                t->sfoilTime -= arg1;
                if (t->sfoilTime <= 0.0f) {
                    t->sfoilSet = 0;
                    goto kill;
                }
            }
            if (t->sfoilSet != t->sfoil) {
            kill:
                for (i = 0; i < t->params->count; i++) {
                    if ((t->params->defs[i].flags & 1) && t->loc[0][i] != 0xFFFF) {
                        ribbon_trail_stop(t->loc[0][i]);
                        t->loc[0][i] = 0xFFFF;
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
            switch (t->cv->craftType) {
            case CRAFT_XWING:
                boost = Craft_IsBoosting(0) == 0;
                break;
            case CRAFT_AWING:
                boost = t->cv->speed > 4.5f;
                break;
            case CRAFT_VWING:
                boost = t->cv->speed > 3.6000001f;
                break;
            case CRAFT_T16:
                boost = t->cv->speed > 3.8999999f;
                break;
            case CRAFT_NABOO:
                boost = t->cv->speed > 4.8f;
                break;
            default:
                boost = 0;
                break;
            }
            if (boost) {
                if (!t->boostOn) {
                    for (i = 0; i < t->params->count; i++) {
                        if (t->params->defs[i].flags & 2) {
                            t->loc[1][i] = ribbon_trail_spawn_hardpoint(t->cv->objId, t->params->defs[i].width * 0.008f, (u8)(t->params->defs[i].life * 3.0f), t->params->defs[i].node, t->params->defs[i].sub, &g_TrailBoostColour, 1);
                        }
                    }
                    t->boostOn = 1;
                }
            } else if (t->boostOn) {
                for (i = 0; i < t->params->count; i++) {
                    if ((t->params->defs[i].flags & 2) && t->loc[1][i] != 0xFFFF) {
                        ribbon_trail_stop(t->loc[1][i]);
                        t->loc[1][i] = 0xFFFF;
                    }
                }
                t->boostOn = 0;
            }
        }
    }
    craft_thruster_glow_update(t->cv, arg1);
}

void craft_contrail_free(s32 arg0) {
    extern TrailSet g_CraftTrails[];

    if (g_CraftTrails[(u8)arg0].params->count != 0) {
        craft_contrail_stop_all(arg0);
        heap_free(g_CraftTrails[(u8)arg0].loc[0]);
        heap_free(g_CraftTrails[(u8)arg0].loc[1]);
    }
}

void craft_contrail_reset(u8 arg0) {
    extern TrailSet g_CraftTrails[];
    extern TrailGlowState g_TrailGlowState;

    craft_contrail_stop_all(arg0);
    g_CraftTrails[arg0].state = 0;
    g_CraftTrails[arg0].boostOn = 0;
    g_CraftTrails[arg0].sfoilSet = 0;
    g_CraftTrails[arg0].sfoil = 0;
    g_TrailGlowState.prevSpeed = g_CraftTrails[arg0].cv->speed;
    g_TrailGlowState.glowScale = 1.0f;
}

void craft_contrail_set_trigger(s32 arg0, s8 arg1, s32 arg2) {
    extern TrailSetTrigger g_CraftTrails[];

    g_CraftTrails[(u8)arg0].sfoilSet = arg1;
    g_CraftTrails[(u8)arg0].sfoilTimeBits = arg2;
}

u8 craft_contrail_get_prev_trigger(s32 arg0) {
    extern TrailSet g_CraftTrails[];

    return g_CraftTrails[(u8)arg0].sfoil;
}

f32 craft_contrail_get_timer(s32 arg0) {
    extern TrailSet g_CraftTrails[];

    return g_CraftTrails[(u8)arg0].sfoilTime;
}
