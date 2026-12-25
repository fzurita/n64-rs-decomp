/* Merged Pure-C TU: ovl0/game/craft_thruster_fx (11 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} GlowVert_800f19c0;
typedef struct {
    u8 pad0[8];
    u8 *polys;
    u32 numPolys;
} HalMesh_800f19c0;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x10];
    HalMesh_800f19c0 *prims;
    GlowVert_800f19c0 *verts;
} HalObj_800f19c0;
typedef struct {
    HalObj_800f19c0 *fn;
} GlowEntry_800f19c0;
typedef struct {
    GlowEntry_800f19c0 *entries[4];
    u8 count;
    u8 quads;
    u8 pad12[2];
    GlowVert_800f19c0 *verts[4][4];
    GlowVert_800f19c0 rest[4][4];
    GlowVert_800f19c0 center[4];
    f32 prevSpeed;
    f32 glowScale;
} GlowState_800f19c0;
typedef struct {
    s32 inst;
    u8 pad4[0xB0];
    u16 craftType;
    u8 padB6[0x32];
    f32 speed;
} CraftVars_800f19c0;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800f1d88;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat_800f1d88;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} GlowVert_800f1d88;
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
} GlowTuning_800f1d88;
typedef struct {
    void *entries[4];
    u8 count;
    u8 quads;
    u8 pad12[2];
    GlowVert_800f1d88 *verts[4][4];
    GlowVert_800f1d88 rest[4][4];
    GlowVert_800f1d88 center[4];
    f32 prevSpeed;
    f32 glowScale;
} GlowState_800f1d88;
typedef struct {
    u8 pad0[0x1C];
    Vec3_800f1d88 up;
    u8 pad28[0x8C];
    u16 craftType;
    u8 padB6[0x32];
    f32 speed;
} CraftVars_800f1d88;
typedef struct {
    void *f0;
    u8 *count;
    u16 *ids[2];
    s8 f10;
    u8 pad[7];
} Trail18;
typedef struct {
    s32 unk0;
    u8 *countPtr;
    u16 *ids[2];
    u8 state;
    u8 pad[7];
} Trail_800f2268;
typedef struct { u8 pad[0xE8]; f32 fE8; } CraftE8;
typedef struct {
    CraftE8 *f0;
    u8 *count;
    u16 *ids[2];
    s8 f10;
    s8 f11;
    s8 f12;
    s8 f13;
    u8 pad[4];
} Trail18_u4;
typedef struct { u8 pad[0xF4]; f32 fF4; f32 fF8; } S_feb28;
typedef struct {
    void *node;
    u8 sub;
    u8 flags;
    u16 pad6;
    f32 width;
    f32 life;
} TrailDef_800f2510;
typedef struct {
    u8 count;
    u8 pad1[3];
    TrailDef_800f2510 *defs;
} TrailParams_800f2510;
typedef struct {
    u8 pad0[0xB4];
    u16 craftType;
    u16 objId;
    u8 padB8[0x30];
    f32 speed;
} CraftVars_800f2510;
typedef struct {
    CraftVars_800f2510 *cv;
    TrailParams_800f2510 *params;
    u16 *loc[2];
    u8 state;
    u8 boostOn;
    u8 sfoilSet;
    u8 sfoil;
    f32 sfoilTime;
} TrailSet_800f2510;
typedef struct { u32 f0; u8 *f4; void *f8; void *fC; u8 pad[8]; } Elem2b00;
typedef struct { CraftE8 *f0; u8 pad[0xC]; u8 f10; u8 f11; u8 f12; u8 f13; u8 pad2[4]; } S_feb10;
typedef struct { u8 pad[0x12]; s8 f12; u8 f13; s32 f14; } Elem2bd8;
typedef struct { u8 pad_0[0x13]; u8 f_0x13; u8 pad_end[0x4]; } Elem2c00;
typedef struct { u8 pad_0[0x14]; f32 f_0x14; } Elem2c28;

extern GlowTuning_800f1d88 ovl0_D_800fd124[];
extern Vec3_800f1d88 ovl0_D_800fd268;
extern u32 ovl0_D_800fd100;
extern u32 ovl0_D_800fd104[];
extern u32 ovl0_D_800fd114[];
extern u32 D_80121740;

extern GlowEntry_800f19c0 *hob_inst_find_tag_by_name(s32, void *);
extern void func_80013f98(Vec3_800f1d88 *, Vec3_800f1d88 *, Vec3_800f1d88 *);
extern s32 quat_rotate_vector(Quat_800f1d88 *, Vec3_800f1d88 *, Vec3_800f1d88 *);
extern void drive_trig_pair_step(Quat_800f1d88 *, Vec3_800f1d88 *, f32);
extern f32 three_component_dot_product(Vec3_800f1d88 *, Vec3_800f1d88 *);
extern u16 *heap_alloc(s32, s32);
extern s32 ribbon_trail_spawn_hardpoint(u16, f32, u8, void *, u8, u32 *, s32);
extern void ribbon_trail_stop(u16);
extern u8 Craft_IsBoosting(s32);
extern void heap_free(void *);

void Trails_SetupGlow(CraftVars_800f19c0 *cv) {
    extern GlowState_800f19c0 ovl0_D_800feb28;

    u8 g;

    switch (cv->craftType) {
    case 0:
        ovl0_D_800feb28.entries[0] = hob_inst_find_tag_by_name(cv->inst, "glw_a");
        ovl0_D_800feb28.entries[1] = hob_inst_find_tag_by_name(cv->inst, "glw_b");
        ovl0_D_800feb28.count = 2;
        break;
    case 1:
    case 2:
    case 3:
    case 7:
        ovl0_D_800feb28.entries[0] = hob_inst_find_tag_by_name(cv->inst, "glw_a");
        ovl0_D_800feb28.count = 1;
        break;
    default:
        ovl0_D_800feb28.count = 0;
        break;
    }

    ovl0_D_800feb28.quads = 0;
    for (g = 0; g < ovl0_D_800feb28.count; g++) {
        HalObj_800f19c0 *obj = ovl0_D_800feb28.entries[g]->fn;
        u8 *poly;
        u32 p;

        obj->flags &= ~8;
        poly = obj->prims->polys;
        for (p = 0; p < obj->prims->numPolys; p++) {
            u16 *idx = (u16 *)(poly + (*(u16 *)(poly + 4) & 0xFC));

            ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][0] = &obj->verts[idx[0]];
            ovl0_D_800feb28.rest[ovl0_D_800feb28.quads][0] = obj->verts[idx[0]];
            ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][1] = &obj->verts[idx[1]];
            ovl0_D_800feb28.rest[ovl0_D_800feb28.quads][1] = obj->verts[idx[1]];
            ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][2] = &obj->verts[idx[2]];
            ovl0_D_800feb28.rest[ovl0_D_800feb28.quads][2] = obj->verts[idx[2]];
            ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][3] = &obj->verts[idx[3]];
            ovl0_D_800feb28.rest[ovl0_D_800feb28.quads][3] = obj->verts[idx[3]];

            ovl0_D_800feb28.center[ovl0_D_800feb28.quads].x = (u32)(ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][0]->x + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][1]->x +
                                                ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][2]->x + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][3]->x) >> 2;
            ovl0_D_800feb28.center[ovl0_D_800feb28.quads].y = (u32)(ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][0]->y + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][1]->y +
                                                ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][2]->y + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][3]->y) >> 2;
            ovl0_D_800feb28.center[ovl0_D_800feb28.quads].z = (u32)(ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][0]->z + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][1]->z +
                                                ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][2]->z + ovl0_D_800feb28.verts[ovl0_D_800feb28.quads][3]->z) >> 2;
            poly += (*(u8 *)(poly + 4) & 0x3F) * 4;
            ovl0_D_800feb28.quads++;
        }
    }
    ovl0_D_800feb28.prevSpeed = cv->speed;
    ovl0_D_800feb28.glowScale = 1.0f;
}

void craft_thruster_glow_update(CraftVars_800f1d88 *cv, f32 dt) {
    extern GlowState_800f1d88 ovl0_D_800feb28;

    Quat_800f1d88 rot;
    Vec3_800f1d88 off[4];
    Vec3_800f1d88 tmp;
    GlowTuning_800f1d88 *k;
    f32 base;
    f32 target;
    u32 q;
    u32 v;

    if (ovl0_D_800feb28.quads == 0) {
        return;
    }
    k = &ovl0_D_800fd124[cv->craftType];
    base = k->baseScale + (k->scaleRange * (cv->speed - k->minSpeed)) / (k->maxSpeed - k->minSpeed);
    if (ovl0_D_800feb28.prevSpeed < cv->speed) {
        f32 accel = (cv->speed - ovl0_D_800feb28.prevSpeed) / dt;
        if (accel > k->maxAccel) {
            accel = k->maxAccel;
        }
        target = base + accel * (k->accelGain / k->maxAccel);
    } else if (cv->speed < ovl0_D_800feb28.prevSpeed) {
        f32 decel = (ovl0_D_800feb28.prevSpeed - cv->speed) / dt;
        if (decel > k->maxAccel) {
            decel = k->maxAccel;
        }
        target = base - decel * (k->decelGain / k->maxAccel);
    } else {
        target = base;
    }

    if (ovl0_D_800feb28.glowScale < target) {
        ovl0_D_800feb28.glowScale += k->growRate * dt;
        if (ovl0_D_800feb28.glowScale > target) {
            ovl0_D_800feb28.glowScale = target;
        }
    } else {
        ovl0_D_800feb28.glowScale -= k->shrinkRate * dt;
        if (ovl0_D_800feb28.glowScale < target) {
            ovl0_D_800feb28.glowScale = target;
        }
    }
    target = (ovl0_D_800feb28.glowScale < 2.2f) ? ovl0_D_800feb28.glowScale : 2.2f;

    for (q = 0; q < ovl0_D_800feb28.quads; q++) {
        GlowVert_800f1d88 *c = &ovl0_D_800feb28.center[q];
        f32 angle;
        for (v = 0; v < 4; v++) {
            off[v].x = (f32)(ovl0_D_800feb28.rest[q][v].x - c->x) * target;
            off[v].y = (f32)(ovl0_D_800feb28.rest[q][v].y - c->y) * target;
            off[v].z = (f32)(ovl0_D_800feb28.rest[q][v].z - c->z) * target;
        }
        angle = three_component_dot_product(&ovl0_D_800fd268, &cv->up) * 90.0f;
        func_80013f98(&tmp, &off[0], &off[1]);
        drive_trig_pair_step(&rot, &tmp, angle);
        for (v = 0; v < 4; v++) {
            quat_rotate_vector(&rot, &off[v], &tmp);
            ovl0_D_800feb28.verts[q][v]->x = c->x + (u16)(u32)tmp.x;
            ovl0_D_800feb28.verts[q][v]->y = c->y + (u16)(u32)tmp.y;
            ovl0_D_800feb28.verts[q][v]->z = c->z + (u16)(u32)tmp.z;
        }
    }
    ovl0_D_800feb28.prevSpeed = cv->speed;
}

void craft_contrail_stop_all(u8 arg0) {
    extern void actor_destroy(u16);
    extern Trail18 ovl0_D_800feb10[];

    u8 i, j;
    ovl0_D_800feb10[arg0].f10 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < *ovl0_D_800feb10[arg0].count; j++) {
            if (ovl0_D_800feb10[arg0].ids[i][j] != 0xFFFF) {
                actor_destroy(ovl0_D_800feb10[arg0].ids[i][j]);
                ovl0_D_800feb10[arg0].ids[i][j] = 0xFFFF;
            }
        }
    }
}

void craft_contrail_disable(u8 arg0) {
    extern s32 actor_destroy(u16);
    extern Trail_800f2268 ovl0_D_800feb10[];

    u8 i;
    u8 j;

    ovl0_D_800feb10[arg0].state = 2;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < *ovl0_D_800feb10[arg0].countPtr; j++) {
            if (ovl0_D_800feb10[arg0].ids[i][j] != 0xFFFF) {
                actor_destroy(ovl0_D_800feb10[arg0].ids[i][j]);
                ovl0_D_800feb10[arg0].ids[i][j] = 0xFFFF;
            }
        }
    }
}

void Trails_Create(CraftE8 *arg0, u8 arg1, u8 *arg2) {
    extern Trail18_u4 ovl0_D_800feb10[];
    extern S_feb28 ovl0_D_800feb28;

    ovl0_D_800feb10[arg1].count = arg2;
    ovl0_D_800feb10[arg1].f0 = arg0;
    if (*arg2 != 0) {
        u8 i, j;
        ovl0_D_800feb10[arg1].ids[0] = heap_alloc(*arg2 * 2, 0);
        ovl0_D_800feb10[arg1].ids[1] = heap_alloc(*arg2 * 2, 0);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < *ovl0_D_800feb10[arg1].count; j++) {
                ovl0_D_800feb10[arg1].ids[i][j] = 0xFFFF;
            }
        }
        craft_contrail_stop_all(arg1);
        ovl0_D_800feb10[arg1].f10 = 0;
        ovl0_D_800feb10[arg1].f11 = 0;
        ovl0_D_800feb10[arg1].f12 = 0;
        ovl0_D_800feb10[arg1].f13 = 0;
        ovl0_D_800feb28.fF4 = ovl0_D_800feb10[arg1].f0->fE8;
        ovl0_D_800feb28.fF8 = 1.0f;
    }
    Trails_SetupGlow(arg0);
}

void craft_contrail_update(u8 arg0, f32 arg1) {
    extern TrailSet_800f2510 ovl0_D_800feb10[];

    u8 enabled;
    TrailSet_800f2510 *t;
    u8 i;

    if (D_80121740 == 5 || D_80121740 == 0x11) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    t = &ovl0_D_800feb10[arg0];
    if (t->params->count != 0) {
        switch (t->state) {
        case 0:
            if (t->sfoilSet != 0) {
                for (i = 0; i < t->params->count; i++) {
                    if ((t->params->defs[i].flags & 1) && (enabled || (t->params->defs[i].flags & 0xF0))) {
                        if (t->sfoilSet == 1) {
                            t->loc[0][i] = ribbon_trail_spawn_hardpoint(t->cv->objId, t->params->defs[i].width * 0.0035f, (u8)(t->params->defs[i].life * 6.0f), t->params->defs[i].node, t->params->defs[i].sub, &ovl0_D_800fd104[(t->params->defs[i].flags & 0xF0) >> 4], 1);
                        } else {
                            t->loc[0][i] = ribbon_trail_spawn_hardpoint(t->cv->objId, t->params->defs[i].width * 0.0035f, (u8)(t->params->defs[i].life * 7.0f), t->params->defs[i].node, t->params->defs[i].sub, &ovl0_D_800fd114[(t->params->defs[i].flags & 0xF0) >> 4], 1);
                        }
                    }
                }
                t->state = 1;
                t->sfoil = t->sfoilSet;
            }
            break;
        case 1:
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
        case 2:
            break;
        }

        if (enabled) {
            u8 boost;
            switch (t->cv->craftType) {
            case 0:
                boost = Craft_IsBoosting(0) == 0;
                break;
            case 2:
                boost = t->cv->speed > 4.5f;
                break;
            case 3:
                boost = t->cv->speed > 3.6000001f;
                break;
            case 7:
                boost = t->cv->speed > 3.8999999f;
                break;
            case 8:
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
                            t->loc[1][i] = ribbon_trail_spawn_hardpoint(t->cv->objId, t->params->defs[i].width * 0.008f, (u8)(t->params->defs[i].life * 3.0f), t->params->defs[i].node, t->params->defs[i].sub, &ovl0_D_800fd100, 1);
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
    extern Elem2b00 ovl0_D_800feb10[];

    if (*ovl0_D_800feb10[(u8)arg0].f4 != 0) {
        craft_contrail_stop_all(arg0);
        heap_free(ovl0_D_800feb10[(u8)arg0].f8);
        heap_free(ovl0_D_800feb10[(u8)arg0].fC);
    }
}

void craft_contrail_reset(u8 arg0) {
    extern S_feb10 ovl0_D_800feb10[];
    extern S_feb28 ovl0_D_800feb28;

    craft_contrail_stop_all(arg0);
    ovl0_D_800feb10[arg0].f10 = 0;
    ovl0_D_800feb10[arg0].f11 = 0;
    ovl0_D_800feb10[arg0].f12 = 0;
    ovl0_D_800feb10[arg0].f13 = 0;
    ovl0_D_800feb28.fF4 = ovl0_D_800feb10[arg0].f0->fE8;
    ovl0_D_800feb28.fF8 = 1.0f;
}

void craft_contrail_set_trigger(s32 arg0, s8 arg1, s32 arg2) {
    extern Elem2bd8 ovl0_D_800feb10[];

    ovl0_D_800feb10[(u8)arg0].f12 = arg1;
    ovl0_D_800feb10[(u8)arg0].f14 = arg2;
}

u8 craft_contrail_get_prev_trigger(s32 arg0) {
    extern Elem2c00 ovl0_D_800feb10[];

    return ovl0_D_800feb10[(u8)arg0].f_0x13;
}

f32 craft_contrail_get_timer(s32 arg0) {
    extern Elem2c28 ovl0_D_800feb10[];

    return ovl0_D_800feb10[(u8)arg0].f_0x14;
}
