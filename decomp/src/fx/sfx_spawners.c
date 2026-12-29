/* Merged Pure-C TU: main/engine/game/sfx_spawners (14 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    u32 flags;
    u32 offsets;
    union {
        struct {
            u16 id;
            u16 pad;
        } parts;
        u32 packed;
    } material;
    u8 pad_0x0c[8];
    s16 uv[4][2];
    u8 rgba[4][4];
} SfxTrailQuad;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) parent;
    F5_PTR_CELL(void) children;
    F5_PTR_CELL(void) objects;
    u32 nodeFlags;
    u8 pad_0x18[4];
    u8 local[0x30];
    F5_PTR_CELL(void) obj_prev;
    F5_PTR_CELL(void) obj_next;
    F5_PTR_CELL(void) obj_source;
    u32 obj_flags;
    u32 obj_fogDist;
    F5_PTR_CELL(void) obj_lights;
    u32 obj_numVerts;
    u32 obj_numNormals;
    F5_PTR_CELL(void) obj_prims;
    F5_PTR_CELL(void) obj_verts;
    F5_PTR_CELL(void) obj_normals;
    u8 pad_0x78[0x30];
    F5_PTR_CELL(void) mesh_prev;
    F5_PTR_CELL(void) mesh_next;
    F5_PTR_CELL(SfxTrailQuad) mesh_polys;
    u32 mesh_numPolys;
    SfxTrailQuad quads[7];
} SfxTrailBody;
typedef struct {
    F5_PTR_CELL(char) name;
    u32 glows;
} GlowModelEntry;
typedef struct {
    u8 pad_0x00[0x18];
    u32 glowFlags;
} ModelRoot;
typedef struct {
    u8 pad_0x00[0x10];
    F5_PTR_CELL(ModelRoot) root;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
} ModelInst;
typedef struct { f32 m[4][3]; } Mat43;
typedef struct { f32 x, y, z; } Vec3f;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(Vec3f) vel;
    f32 scale;
    f32 spin;
    f32 life;
} DebrisSpawnParams;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f scale;
} SfxFrame;
typedef struct {
    F5_PTR_CELL(SfxFrame) frame;
    F5_PTR_CELL(void) color;
    s32 type;
    f32 startScale;
    f32 endScale;
    f32 life;
} ShockwaveParams;
typedef struct {
    u16 parent;
    s16 count;
    u8 sub;
    u8 pad5[3];
    s32 index;
    f32 width;
    F5_PTR_CELL(Vec3f) offset;
    F5_PTR_CELL(void) colors;
    u8 parentCantDie;
    u8 flagB;
} TrailNewMsg;
typedef struct {
    u8 pad[0xC];
    F5_PTR_CELL(void) inst;
    u8 pad10[9];
    u8 prio;
} TrailParentObj;
typedef struct SfxGlow {
    u8 type;
    u8 animPhase;
    s16 animCounter;
    u8 count;
    u8 sub;
    u8 frameSlot;
    u8 pad7;
    F5_PTR_CELL(struct SfxGlow) more;
    u8 padC[0x2C];
} SfxGlow;

extern SfxTrailBody g_sfxTrailTemplate;
extern F5_PTR_CELL(u16) g_ParticleSprites;
extern GlowModelEntry k_sfx_glow_model_entries[];
extern u8 g_ExpansionPakPresent;
extern s32 g_CurrentLevelId;
extern u8 g_glowFreeCount;
extern F5_PTR_CELL(u8) g_glowFreeList;
extern F5_PTR_CELL(void) g_glowFrames;
extern u16 k_sfx_glow_anim_speeds[][4];

extern void hob_model_load(char *, void *, s32, s32);
extern void hal_MtxIdentity(void *);
extern s32 node_pending_pair_clear(void *);
extern u8 Model_Exists(char *);
extern ModelInst *hob_inst_create(char *);
extern void hob_inst_destroy(ModelInst *);
extern void *heap_alloc(s32, s32);
extern void sincos_rotate_buffer_apply(Mat43 *, f32);
extern void rot_matrix_angle_neg_call(Mat43 *, f32);
extern void sincos_rotate_buffer_scaled(Mat43 *, f32);
extern u32 heap_largest_free_cell_size(void);
extern s32 actor_debris_chunk_handler(void *, u16, void *);
extern s32 coldtbl_record_bytes_total(void);
extern s32 actor_shockwave_handler(void *, u16, void *);
extern u16 Player_GetObjId(s32);
extern s32 actor_ribbon_trail_handler(void *, u16, void *);
extern s32 hob_inst_get_hardpoint_indexed(void *, char *, u8, s32 *, void *, void *, s32);
extern s32 actor_send_msg(u16, u32, void *);
extern void heap_free(void *);

extern void basis_orthonormalize(SfxFrame *);
extern TrailParentObj *Obj_Get(u16);
extern s32 g_sfxTrailCount;
extern s16 Rand_Next(void);
extern u16 actor_create(void *, void *, s32, u8);

void Sfx_Init(void) {
    SfxTrailQuad *q;
    u16 tex;
    s32 i;
    s32 j;

    hob_model_load("gnrc_stuff/sfx", NULL, 0, 0);
    F5_PTR_SET(g_sfxTrailTemplate.next, void, F5_PTR_SET(g_sfxTrailTemplate.prev, void, F5_PTR_SET(g_sfxTrailTemplate.parent, void, F5_PTR_SET(g_sfxTrailTemplate.children, void, NULL))));
    F5_PTR_SET(g_sfxTrailTemplate.objects, void, &g_sfxTrailTemplate.obj_prev);
    g_sfxTrailTemplate.nodeFlags = 0;
    hal_MtxIdentity(g_sfxTrailTemplate.local);

    F5_PTR_SET(g_sfxTrailTemplate.obj_prev, void, F5_PTR_SET(g_sfxTrailTemplate.obj_next, void, NULL));
    F5_PTR_SET(g_sfxTrailTemplate.obj_source, void, NULL);
    g_sfxTrailTemplate.obj_flags = 0x100000;
    g_sfxTrailTemplate.obj_fogDist = g_sfxTrailTemplate.obj_numNormals = 0;
    F5_PTR_SET(g_sfxTrailTemplate.obj_lights, void, NULL);
    g_sfxTrailTemplate.obj_numVerts = 0;
    F5_PTR_SET(g_sfxTrailTemplate.obj_prims, void, &g_sfxTrailTemplate.mesh_prev);
    F5_PTR_SET(g_sfxTrailTemplate.obj_verts, void, NULL);
    F5_PTR_SET(g_sfxTrailTemplate.obj_normals, void, NULL);
    node_pending_pair_clear(&g_sfxTrailTemplate.obj_prev);

    F5_PTR_SET(g_sfxTrailTemplate.mesh_prev, void, F5_PTR_SET(g_sfxTrailTemplate.mesh_next, void, NULL));
    F5_PTR_SET(g_sfxTrailTemplate.mesh_polys, SfxTrailQuad, g_sfxTrailTemplate.quads);
    g_sfxTrailTemplate.mesh_numPolys = 0;

    q = g_sfxTrailTemplate.quads;
    tex = F5_PTR_GET(g_ParticleSprites, u16)[0x22 / 2];
    for (i = 0; i < 7; i++) {
        q->flags = 0x9E;
        q->offsets = 0x0d0c9005;
        q->material.packed = (u32)tex << 16;
        q->uv[0][1] = q->uv[1][1] = ((7 - i) << 12) / 7;
        q->uv[2][1] = q->uv[3][1] = ((7 - i - 1) << 12) / 7;
        q->uv[0][0] = q->uv[3][0] = 0;
        q->uv[1][0] = q->uv[2][0] = 0x1000;
        q->rgba[0][0] = 0xFF;
        q->rgba[0][1] = 0xFF;
        q->rgba[0][2] = 0xFF;
        q->rgba[0][3] = 0xFF;
        q->rgba[1][0] = 0xFF;
        q->rgba[1][1] = 0xFF;
        q->rgba[1][2] = 0xFF;
        q->rgba[1][3] = 0xFF;
        q->rgba[2][0] = 0xFF;
        q->rgba[2][1] = 0xFF;
        q->rgba[2][2] = 0xFF;
        q->rgba[2][3] = 0xFF;
        q->rgba[3][0] = 0xFF;
        q->rgba[3][1] = 0xFF;
        q->rgba[3][2] = 0xFF;
        q->rgba[3][3] = 0xFF;
        q++;
    }

    g_sfxTrailCount = 0;
    for (j = 0; F5_PTR_GET(k_sfx_glow_model_entries[j].name, char) != NULL; j++) {
        if (Model_Exists(F5_PTR_GET(k_sfx_glow_model_entries[j].name, char))) {
            ModelInst *mi = hob_inst_create(F5_PTR_GET(k_sfx_glow_model_entries[j].name, char));
            F5_PTR_GET(F5_PTR_GET(mi->def, ModelDef)->root, ModelRoot)->glowFlags |= k_sfx_glow_model_entries[j].glows;
            hob_inst_destroy(mi);
        }
    }

    if (g_ExpansionPakPresent != 0) {
        g_glowFreeCount = 0xFF;
    } else {
        switch (g_CurrentLevelId) {
            case LEVEL_MOS_EISLEY:
            case LEVEL_GERRARD_V:
            case LEVEL_KESSEL_2:
            case LEVEL_TALORAAN:
                g_glowFreeCount = 0xAA;
                break;
            default:
                g_glowFreeCount = 0;
                break;
        }
    }

    if (g_glowFreeCount != 0) {
        F5_PTR_SET(g_glowFreeList, u8, (u8 *)heap_alloc(g_glowFreeCount, 0));
        F5_PTR_SET(g_glowFrames, void, heap_alloc(g_glowFreeCount * 0x30, 0));
        for (i = 0; i < g_glowFreeCount; i++) {
            F5_PTR_GET(g_glowFreeList, u8)[i] = (u8)i;
        }
    }
}

void random_cone_dir(f32 *outVec, f32 *outDir, f32 mag, s32 coneAngle, s32 pitchAngle, s32 yawAngle) {
    Mat43 m;
    f32 angle;
    if (coneAngle != 0) {
        angle = (f32)(Rand_Next() % coneAngle);
    } else {
        angle = 0.0f;
    }
    sincos_rotate_buffer_apply(&m, angle);
    rot_matrix_angle_neg_call(&m, (f32)Rand_Next());
    if (pitchAngle != 0) {
        sincos_rotate_buffer_scaled(&m, (f32)pitchAngle);
    }
    if (yawAngle != 0) {
        rot_matrix_angle_neg_call(&m, (f32)yawAngle);
    }
    outDir[0] = -m.m[0][1];
    outDir[1] = -m.m[1][1];
    outDir[2] = -m.m[2][1];
    outVec[0] = outDir[0] * mag;
    outVec[1] = outDir[1] * mag;
    outVec[2] = outDir[2] * mag;
}

void random_cone_dir_offset(f32 *outVec, f32 *outDir, f32 mag, s32 coneRange, s32 coneOffset, s32 pitchAngle, s32 yawAngle) {
    Mat43 m;
    f32 angle;
    if (coneRange != 0) {
        angle = (f32)(coneOffset + (Rand_Next() % coneRange));
    } else {
        angle = (f32)coneOffset;
    }
    sincos_rotate_buffer_apply(&m, angle);
    rot_matrix_angle_neg_call(&m, (f32)Rand_Next());
    if (pitchAngle != 0) {
        sincos_rotate_buffer_scaled(&m, (f32)pitchAngle);
    }
    if (yawAngle != 0) {
        rot_matrix_angle_neg_call(&m, (f32)yawAngle);
    }
    outDir[0] = -m.m[0][1];
    outDir[1] = -m.m[1][1];
    outDir[2] = -m.m[2][1];
    outVec[0] = outDir[0] * mag;
    outVec[1] = outDir[1] * mag;
    outVec[2] = outDir[2] * mag;
}

void vec3_scale_random_range(Vec3f *vec, f32 minScale, f32 maxScale) {
    f32 scale;

    scale = (((f32) (Rand_Next() & 0xFFF) * (maxScale - minScale)) / 4095.0f) + minScale;
    vec->x = vec->x * scale;
    vec->y = vec->y * scale;
    vec->z = vec->z * scale;
}

void Sfx_SpawnDebris(Vec3f *pos, Vec3f *vel, f32 spin, f32 life, f32 scale) {
    DebrisSpawnParams args;
    if (g_ExpansionPakPresent != 0 || heap_largest_free_cell_size() >= 15000U) {
        F5_PTR_SET(args.pos, Vec3f, pos);
        F5_PTR_SET(args.vel, Vec3f, vel);
        args.life = life;
        args.spin = spin;
        args.scale = scale;
        actor_create(actor_debris_chunk_handler, &args, 1, 15);
    }
}

void shockwave_spawn_flat(Vec3f *pos, Vec3f *up, void *color, f32 endScale, f32 life) {
    SfxFrame frame;
    ShockwaveParams args;
    SfxFrame *p;
    f32 c;
    frame.pos = *pos;
    if (up != NULL) {
        frame.up = *up;
    } else {
        frame.up.x = 0.0f;
        frame.up.z = 0.0f;
        frame.up.y = 1.0f;
    }
    frame.fwd.x = 1.0f - frame.up.x;
    frame.fwd.y = 1.0f - frame.up.y;
    frame.fwd.z = 1.0f - frame.up.z;
    frame.scale.x = frame.scale.y = frame.scale.z = 1.0f;
    c = 0.0001f;
    basis_orthonormalize(&frame);
    p = &frame;
    if (g_ExpansionPakPresent != 0 || (heap_largest_free_cell_size() >= 15000U && coldtbl_record_bytes_total() >= 20000)) {
        args.startScale = c;
        F5_PTR_SET(args.frame, SfxFrame, p);
        F5_PTR_SET(args.color, void, color);
        args.type = 0;
        args.life = life;
        args.endScale = endScale;
        actor_create(actor_shockwave_handler, &args, 1, 15);
    }
}

static inline void spawn_shockwave_oriented(s32 type, SfxFrame *fr, void *color, f32 s0, f32 s1, f32 life) {
    ShockwaveParams p;
    if (g_ExpansionPakPresent != 0 || (heap_largest_free_cell_size() >= 15000U && coldtbl_record_bytes_total() >= 20000)) {
        p.endScale = s1;
        F5_PTR_SET(p.frame, SfxFrame, fr);
        F5_PTR_SET(p.color, void, color);
        p.type = type;
        p.startScale = s0;
        p.life = life;
        actor_create(&actor_shockwave_handler, &p, 1, 15);
    }
}

void shockwave_spawn_oriented(Vec3f *pos, Vec3f *up, void *color, f32 startScale, f32 endScale, f32 life) {

    SfxFrame frame;
    frame.pos = *pos;
    if (up != NULL) {
        frame.up = *up;
    } else {
        frame.up.x = 0.0f;
        frame.up.z = 0.0f;
        frame.up.y = 1.0f;
    }
    frame.fwd.x = 1.0f - frame.up.x;
    frame.fwd.y = 1.0f - frame.up.y;
    frame.fwd.z = 1.0f - frame.up.z;
    frame.scale.z = 1.0f;
    frame.scale.y = 1.0f;
    frame.scale.x = 1.0f;
    basis_orthonormalize(&frame);
    spawn_shockwave_oriented(0, &frame, color, startScale, endScale, life);
}

static inline void spawn_shockwave_typed(s32 type, SfxFrame *fr, void *color, f32 s0, f32 s1, f32 life) {
    ShockwaveParams p;
    if (g_ExpansionPakPresent != 0 || (heap_largest_free_cell_size() >= 15000U && coldtbl_record_bytes_total() >= 20000)) {
        p.startScale = s0;
        p.endScale = s1;
        F5_PTR_SET(p.frame, SfxFrame, fr);
        F5_PTR_SET(p.color, void, color);
        p.type = type;
        p.life = life;
        actor_create(&actor_shockwave_handler, &p, 1, 15);
    }
}

void shockwave_spawn(s32 type, Vec3f *pos, Vec3f *up, void *color, f32 startScale, f32 endScale, f32 heightScale, f32 life) {

    SfxFrame frame;
    frame.pos = *pos;
    if (up != NULL) {
        frame.up = *up;
    } else {
        frame.up.x = 0.0f;
        frame.up.z = 0.0f;
        frame.up.y = 1.0f;
    }
    frame.fwd.x = 1.0f - frame.up.x;
    frame.fwd.y = 1.0f - frame.up.y;
    frame.fwd.z = 1.0f - frame.up.z;
    frame.scale.y = heightScale;
    frame.scale.x = 1.0f;
    frame.scale.z = 1.0f;
    basis_orthonormalize(&frame);
    spawn_shockwave_typed(type, &frame, color, startScale, endScale, life);
}

void shockwave_spawn_raw(s32 type, SfxFrame *frame, void *color, f32 startScale, f32 endScale, f32 life) {
    ShockwaveParams args;
    if (g_ExpansionPakPresent != 0 || (heap_largest_free_cell_size() >= 15000U && coldtbl_record_bytes_total() >= 20000)) {
        args.endScale = endScale;
        F5_PTR_SET(args.frame, SfxFrame, frame);
        F5_PTR_SET(args.color, void, color);
        args.type = type;
        args.startScale = startScale;
        args.life = life;
        actor_create(actor_shockwave_handler, &args, 1, 15);
    }
}

u16 ribbon_trail_spawn(u16 parentId, f32 width, s32 count, Vec3f *offset, void *colors, u8 parentCantDie, u8 flagB) {
    TrailNewMsg p;
    TrailParentObj *obj = Obj_Get(parentId);
    if (obj != NULL) {
        if (g_ExpansionPakPresent == 0) {
            if (parentId != Player_GetObjId(0) && g_sfxTrailCount >= 11) {
                return 0xFFFF;
            }
        }
        p.parent = parentId;
        p.parentCantDie = parentCantDie;
        p.flagB = flagB;
        F5_PTR_SET(p.offset, Vec3f, offset);
        p.count = count;
        if ((s16)count <= 0) {
            p.count = 1;
        }
        p.index = -1;
        p.width = width;
        F5_PTR_SET(p.colors, void, colors);
        return actor_create(&actor_ribbon_trail_handler, &p, 4, obj->prio + 1);
    }
    return 0xFFFF;
}

u16 ribbon_trail_spawn_hardpoint(u16 parentId, f32 width, s32 count, char *hpName, u8 subIndex, void *colors, u8 parentCantDie) {
    TrailNewMsg p;
    u8 loc[0x30];
    TrailParentObj *obj = Obj_Get(parentId);
    if (obj != NULL) {
        if (g_ExpansionPakPresent == 0 && parentId != Player_GetObjId(0) && g_sfxTrailCount >= 11) {
            return 0xFFFF;
        }
        if (F5_PTR_GET(obj->inst, void) != NULL && hob_inst_get_hardpoint_indexed(F5_PTR_GET(obj->inst, void), hpName, subIndex, &p.index, loc, NULL, 0) != 0) {
            p.sub = subIndex;
            p.parent = parentId;
            p.parentCantDie = parentCantDie;
            p.flagB = 0;
            F5_PTR_SET(p.offset, Vec3f, NULL);
            p.count = count;
            if ((s16)count <= 0) {
                p.count = 1;
            }
            p.width = width;
            F5_PTR_SET(p.colors, void, colors);
            return actor_create(&actor_ribbon_trail_handler, &p, 4, obj->prio + 1);
        }
    }
    return 0xFFFF;
}

void ribbon_trail_stop(u16 trailId) {
    s32 id;

    id = trailId;
    if (id != 0xFFFF) {
        actor_send_msg(id, 0xC, 0);
    }
}

void Sfx_FreeGlows(SfxGlow *glow, ModelInst *unused) {
    if (glow->type == 0xFF) return;
    if (glow->type & 0x80) {
        s32 i;
        for (i = 0; i < glow->count; i++) {
            if (F5_PTR_GET(glow->more, SfxGlow)[i].frameSlot != 0) {
                F5_PTR_GET(g_glowFreeList, u8)[g_glowFreeCount++] = F5_PTR_GET(glow->more, SfxGlow)[i].frameSlot;
            }
        }
        heap_free(F5_PTR_GET(glow->more, SfxGlow));
        glow->type = 0xFF;
    } else if (glow->frameSlot != 0) {
        F5_PTR_GET(g_glowFreeList, u8)[g_glowFreeCount++] = glow->frameSlot;
    }
}

void Sfx_AnimateGlows(SfxGlow *glow, ModelInst *unused, f32 dt) {
    s32 i;
    if (glow->type & 0x80) {
        for (i = 0; i < glow->count; i++) {
            Sfx_AnimateGlows(&F5_PTR_GET(glow->more, SfxGlow)[i], unused, dt);
        }
    } else {
        glow->animCounter = (s16)((f32)glow->animCounter + (f32)k_sfx_glow_anim_speeds[glow->type & 0x1F][glow->animPhase] * dt);
        if (glow->animCounter > 0x100) {
            glow->animCounter = 0;
            glow->animPhase = (glow->animPhase + 1) & 3;
        }
    }
}
