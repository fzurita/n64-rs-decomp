/* Merged Pure-C TU: main/engine/game/shockwave_fx_4 (14 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 flags;
    u32 offsets;
    u16 material;
    u16 pad_0x0a;
    u8 pad_0x0c[8];
    s16 uv[4][2];
    u8 rgba[4][4];
} SfxTrailQuad;
typedef struct {
    void *next;
    void *prev;
    void *parent;
    void *children;
    void *objects;
    u32 unk_14;
    u8 pad_0x18[4];
    u8 local[0x30];
    void *obj_prev;
    void *obj_next;
    void *obj_source;
    u32 obj_flags;
    u32 obj_fogDist;
    void *obj_lights;
    u32 obj_numVerts;
    u32 obj_numNormals;
    void *obj_prims;
    void *obj_verts;
    void *obj_normals;
    u8 pad_0x78[0x30];
    void *mesh_prev;
    void *mesh_next;
    SfxTrailQuad *mesh_polys;
    u32 mesh_numPolys;
    SfxTrailQuad quads[7];
} SfxTrailBody;
typedef struct {
    char *name;
    u32 glows;
} GlowModelEntry;
typedef struct {
    u8 pad_0x00[0x18];
    u32 glowFlags;
} ModelRoot;
typedef struct {
    u8 pad_0x00[0x10];
    ModelRoot *root;
} ModelDef;
typedef struct {
    ModelDef *def;
} ModelInst;
typedef struct { f32 m[4][3]; } Mat43;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    f32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
} UnkArgs;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 pos; Vec3 min; Vec3 max; Vec3 scale; } Box;
typedef struct {
    Box *f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
} UnkArgs_u5;
typedef struct { f32 x, y, z; } Vec3_80067050;
typedef struct {
    Vec3_80067050 pos;
    Vec3_80067050 right;
    Vec3_80067050 up;
    Vec3_80067050 scale;
} Frame_80067050;
typedef struct {
    Frame_80067050 *frame;
    s32 f4;
    s32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
} Param_80067050;
typedef struct { f32 x, y, z; } Vec3_80067184;
typedef struct {
    Vec3_80067184 pos;
    Vec3_80067184 right;
    Vec3_80067184 up;
    Vec3_80067184 scale;
} Frame_80067184;
typedef struct {
    Frame_80067184 *frame;
    s32 f4;
    s32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
} Param_80067184;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
} UnkArgs_u8;
typedef struct {
    u16 f0;
    s16 f2;
    u32 f4;
    s32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
    u8 f18;
    u8 f19;
} Param_80067370;
typedef struct { u8 pad[0x19]; u8 prio; } Obj_80067370;
typedef struct {
    u16 f0;
    s16 f2;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
    u8 f18;
    u8 f19;
} Param_80067488;
typedef struct { u8 pad[0xC]; void *inst; u8 pad10[9]; u8 prio; } Obj_80067488;
typedef struct Glow_800675f8 {
    u8 type;
    u8 pad1[3];
    u8 count;
    u8 pad5;
    u8 frameSlot;
    u8 pad7;
    struct Glow_800675f8 *more;
    u8 padC[0x2C];
} Glow_800675f8;
typedef struct UnkNode {
    u8 f_0x0;
    u8 f_0x1;
    s16 f_0x2;
    u8 f_0x4;
    u8 pad_5[3];
    struct UnkNode *f_0x8;
    u8 pad_c[0x2c];
} UnkNode;

extern SfxTrailBody g_sfxTrailTemplate;
extern u16 *g_ParticleSprites;
extern GlowModelEntry k_sfx_glow_model_entries[];
extern u8 g_ExpansionPakPresent;
extern s32 g_CurrentLevelId;
extern u8 g_glowFreeCount;
extern u8 *g_glowFreeList;
extern void *g_glowFrames;
extern u16 k_sfx_glow_anim_speeds[][4];

extern void hob_model_load(char *, void *, s32, s32);
extern void hal_MtxIdentity(void *);
extern void node_pending_pair_clear(void *);
extern u8 Model_Exists(char *);
extern ModelInst *hob_inst_create(char *);
extern void hob_inst_destroy(ModelInst *);
extern void *heap_alloc(s32, s32);
extern void sincos_rotate_buffer_apply(Mat43 *, f32);
extern void rot_matrix_angle_neg_call(Mat43 *, f32);
extern void sincos_rotate_buffer_scaled(Mat43 *, f32);
extern u32 heap_largest_free_cell_size(void);
extern void actor_debris_chunk_handler(void);
extern s32 coldtbl_record_bytes_total(void);
extern void actor_shockwave_handler(void);
extern u16 Player_GetObjId(s32);
extern void actor_ribbon_trail_handler(void);
extern s32 hob_inst_get_hardpoint_indexed(void *, char *, u8, s32 *, void *, void *, s32);
extern s32 actor_send_msg();
extern void heap_free(void *);

void Sfx_Init(void) {
    extern u32 g_sfxTrailCount;

    SfxTrailQuad *q;
    u16 tex;
    s32 i;
    s32 j;

    hob_model_load("gnrc_stuff/sfx", NULL, 0, 0);
    g_sfxTrailTemplate.next = g_sfxTrailTemplate.prev = g_sfxTrailTemplate.parent = g_sfxTrailTemplate.children = NULL;
    g_sfxTrailTemplate.objects = &g_sfxTrailTemplate.obj_prev;
    g_sfxTrailTemplate.unk_14 = 0;
    hal_MtxIdentity(g_sfxTrailTemplate.local);

    g_sfxTrailTemplate.obj_prev = g_sfxTrailTemplate.obj_next = NULL;
    g_sfxTrailTemplate.obj_source = NULL;
    g_sfxTrailTemplate.obj_flags = 0x100000;
    g_sfxTrailTemplate.obj_fogDist = g_sfxTrailTemplate.obj_numNormals = 0;
    g_sfxTrailTemplate.obj_lights = NULL;
    g_sfxTrailTemplate.obj_numVerts = 0;
    g_sfxTrailTemplate.obj_prims = &g_sfxTrailTemplate.mesh_prev;
    g_sfxTrailTemplate.obj_verts = NULL;
    g_sfxTrailTemplate.obj_normals = NULL;
    node_pending_pair_clear(&g_sfxTrailTemplate.obj_prev);

    g_sfxTrailTemplate.mesh_prev = g_sfxTrailTemplate.mesh_next = NULL;
    g_sfxTrailTemplate.mesh_polys = g_sfxTrailTemplate.quads;
    g_sfxTrailTemplate.mesh_numPolys = 0;

    q = g_sfxTrailTemplate.quads;
    tex = g_ParticleSprites[0x22 / 2];
    for (i = 0; i < 7; i++) {
        q->flags = 0x9E;
        q->offsets = 0x0d0c9005;
        *(u32 *)&q->material = (u32)tex << 16;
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
    for (j = 0; k_sfx_glow_model_entries[j].name != NULL; j++) {
        if (Model_Exists(k_sfx_glow_model_entries[j].name)) {
            ModelInst *mi = hob_inst_create(k_sfx_glow_model_entries[j].name);
            mi->def->root->glowFlags |= k_sfx_glow_model_entries[j].glows;
            hob_inst_destroy(mi);
        }
    }

    if (g_ExpansionPakPresent != 0) {
        g_glowFreeCount = 0xFF;
    } else {
        switch (g_CurrentLevelId) {
            case 0:
            case 4:
            case 9:
            case 10:
                g_glowFreeCount = 0xAA;
                break;
            default:
                g_glowFreeCount = 0;
                break;
        }
    }

    if (g_glowFreeCount != 0) {
        g_glowFreeList = (u8 *)heap_alloc(g_glowFreeCount, 0);
        g_glowFrames = heap_alloc(g_glowFreeCount * 0x30, 0);
        for (i = 0; i < g_glowFreeCount; i++) {
            g_glowFreeList[i] = (u8)i;
        }
    }
}

void random_cone_dir(f32 *arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern s16 Rand_Next(void);

    Mat43 m;
    f32 angle;
    if (arg3 != 0) {
        angle = (f32)(Rand_Next() % arg3);
    } else {
        angle = 0.0f;
    }
    sincos_rotate_buffer_apply(&m, angle);
    rot_matrix_angle_neg_call(&m, (f32)Rand_Next());
    if (arg4 != 0) {
        sincos_rotate_buffer_scaled(&m, (f32)arg4);
    }
    if (arg5 != 0) {
        rot_matrix_angle_neg_call(&m, (f32)arg5);
    }
    arg1[0] = -m.m[0][1];
    arg1[1] = -m.m[1][1];
    arg1[2] = -m.m[2][1];
    arg0[0] = arg1[0] * arg2;
    arg0[1] = arg1[1] * arg2;
    arg0[2] = arg1[2] * arg2;
}

void random_cone_dir_offset(f32 *arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern s16 Rand_Next(void);

    Mat43 m;
    f32 angle;
    if (arg3 != 0) {
        angle = (f32)(arg4 + (Rand_Next() % arg3));
    } else {
        angle = (f32)arg4;
    }
    sincos_rotate_buffer_apply(&m, angle);
    rot_matrix_angle_neg_call(&m, (f32)Rand_Next());
    if (arg5 != 0) {
        sincos_rotate_buffer_scaled(&m, (f32)arg5);
    }
    if (arg6 != 0) {
        rot_matrix_angle_neg_call(&m, (f32)arg6);
    }
    arg1[0] = -m.m[0][1];
    arg1[1] = -m.m[1][1];
    arg1[2] = -m.m[2][1];
    arg0[0] = arg1[0] * arg2;
    arg0[1] = arg1[1] * arg2;
    arg0[2] = arg1[2] * arg2;
}

void vec3_scale_random_range(void *arg0, f32 arg1, f32 arg2) {
    extern s32 Rand_Next();

    f32 temp_f0;

    temp_f0 = (((f32) (Rand_Next() & 0xFFF) * (arg2 - arg1)) / 4095.0f) + arg1;
    (*(f32 *)(arg0)) = (f32) ((*(f32 *)(arg0)) * temp_f0);
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((*(f32 *)((s8 *)(arg0) + (4))) * temp_f0);
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((*(f32 *)((s8 *)(arg0) + (8))) * temp_f0);
}

void Sfx_SpawnDebris(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    extern u16 actor_create(void *, void *, s32, s32);

    UnkArgs args;
    if (g_ExpansionPakPresent != 0 || heap_largest_free_cell_size() >= 15000U) {
        args.f_0x0 = arg0;
        args.f_0x4 = arg1;
        args.f_0x10 = arg3;
        args.f_0xc = arg2;
        args.f_0x8 = arg4;
        actor_create(actor_debris_chunk_handler, &args, 1, 15);
    }
}

void shockwave_spawn_flat(Vec3 *arg0, Vec3 *arg1, s32 arg2, f32 arg3, f32 arg4) {
    extern void basis_orthonormalize(Box *);
    extern u16 actor_create(void *, void *, s32, s32);

    Box box;
    UnkArgs_u5 args;
    Box *p;
    f32 c;
    box.pos = *arg0;
    if (arg1 != NULL) {
        box.max = *arg1;
    } else {
        box.max.x = 0.0f;
        box.max.z = 0.0f;
        box.max.y = 1.0f;
    }
    box.min.x = 1.0f - box.max.x;
    box.min.y = 1.0f - box.max.y;
    box.min.z = 1.0f - box.max.z;
    box.scale.x = box.scale.y = box.scale.z = 1.0f;
    c = 0.0001f;
    basis_orthonormalize(&box);
    p = &box;
    if (g_ExpansionPakPresent != 0 || (heap_largest_free_cell_size() >= 15000U && coldtbl_record_bytes_total() >= 20000)) {
        args.f_0xc = c;
        args.f_0x0 = p;
        args.f_0x4 = arg2;
        args.f_0x8 = 0;
        args.f_0x14 = arg4;
        args.f_0x10 = arg3;
        actor_create(actor_shockwave_handler, &args, 1, 15);
    }
}

static inline void spawn_shockwave(s32 type, Frame_80067050 *fr, s32 color, f32 s0, f32 s1, f32 life) {
    extern u16 actor_create(void *, void *, s32, u8);

    Param_80067050 p;
    if (g_ExpansionPakPresent != 0 || (heap_largest_free_cell_size() >= 15000U && coldtbl_record_bytes_total() >= 20000)) {
        p.f10 = s1;
        p.frame = fr;
        p.f4 = color;
        p.f8 = type;
        p.fC = s0;
        p.f14 = life;
        actor_create(&actor_shockwave_handler, &p, 1, 15);
    }
}

void shockwave_spawn_oriented(Vec3_80067050 *arg0, Vec3_80067050 *arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    extern void basis_orthonormalize(Frame_80067050 *);

    Frame_80067050 frame;
    frame.pos = *arg0;
    if (arg1 != NULL) {
        frame.up = *arg1;
    } else {
        frame.up.x = 0.0f;
        frame.up.z = 0.0f;
        frame.up.y = 1.0f;
    }
    frame.right.x = 1.0f - frame.up.x;
    frame.right.y = 1.0f - frame.up.y;
    frame.right.z = 1.0f - frame.up.z;
    frame.scale.z = 1.0f;
    frame.scale.y = 1.0f;
    frame.scale.x = 1.0f;
    basis_orthonormalize(&frame);
    spawn_shockwave(0, &frame, arg2, arg3, arg4, arg5);
}

static inline void spawn_shockwave_u7(s32 type, Frame_80067184 *fr, s32 color, f32 s0, f32 s1, f32 life) {
    extern u16 actor_create(void *, void *, s32, u8);

    Param_80067184 p;
    if (g_ExpansionPakPresent != 0 || (heap_largest_free_cell_size() >= 15000U && coldtbl_record_bytes_total() >= 20000)) {
        p.fC = s0;
        p.f10 = s1;
        p.frame = fr;
        p.f4 = color;
        p.f8 = type;
        p.f14 = life;
        actor_create(&actor_shockwave_handler, &p, 1, 15);
    }
}

void shockwave_spawn(s32 arg0, Vec3_80067184 *arg1, Vec3_80067184 *arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    extern void basis_orthonormalize(Frame_80067184 *);

    Frame_80067184 frame;
    frame.pos = *arg1;
    if (arg2 != NULL) {
        frame.up = *arg2;
    } else {
        frame.up.x = 0.0f;
        frame.up.z = 0.0f;
        frame.up.y = 1.0f;
    }
    frame.right.x = 1.0f - frame.up.x;
    frame.right.y = 1.0f - frame.up.y;
    frame.right.z = 1.0f - frame.up.z;
    frame.scale.y = arg6;
    frame.scale.x = 1.0f;
    frame.scale.z = 1.0f;
    basis_orthonormalize(&frame);
    spawn_shockwave_u7(arg0, &frame, arg3, arg4, arg5, arg7);
}

void shockwave_spawn_raw(s32 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    extern u16 actor_create(void *, void *, s32, s32);

    UnkArgs_u8 args;
    if (g_ExpansionPakPresent != 0 || (heap_largest_free_cell_size() >= 15000U && coldtbl_record_bytes_total() >= 20000)) {
        args.f_0x10 = arg4;
        args.f_0x0 = arg1;
        args.f_0x4 = arg2;
        args.f_0x8 = arg0;
        args.f_0xc = arg3;
        args.f_0x14 = arg5;
        actor_create(actor_shockwave_handler, &args, 1, 15);
    }
}

u16 ribbon_trail_spawn(u16 arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, u8 arg6) {
    extern u16 actor_create(void *, void *, s32, u8);
    extern Obj_80067370 *Obj_Get(u16);
    extern s32 g_sfxTrailCount;

    Param_80067370 p;
    Obj_80067370 *obj = Obj_Get(arg0);
    if (obj != NULL) {
        if (g_ExpansionPakPresent == 0) {
            if (arg0 != Player_GetObjId(0) && g_sfxTrailCount >= 11) {
                return 0xFFFF;
            }
        }
        p.f0 = arg0;
        p.f18 = arg5;
        p.f19 = arg6;
        p.f10 = arg3;
        p.f2 = arg2;
        if ((s16)arg2 <= 0) {
            p.f2 = 1;
        }
        p.f8 = -1;
        p.fC = arg1;
        p.f14 = arg4;
        return actor_create(&actor_ribbon_trail_handler, &p, 4, obj->prio + 1);
    }
    return 0xFFFF;
}

u16 ribbon_trail_spawn_hardpoint(u16 arg0, f32 arg1, s32 arg2, char *arg3, u8 arg4, s32 arg5, u8 arg6) {
    extern u16 actor_create(void *, void *, s32, u8);
    extern Obj_80067488 *Obj_Get(u16);
    extern s32 g_sfxTrailCount;

    Param_80067488 p;
    u8 loc[0x30];
    Obj_80067488 *obj = Obj_Get(arg0);
    if (obj != NULL) {
        if (g_ExpansionPakPresent == 0 && arg0 != Player_GetObjId(0) && g_sfxTrailCount >= 11) {
            return 0xFFFF;
        }
        if (obj->inst != NULL && hob_inst_get_hardpoint_indexed(obj->inst, arg3, arg4, &p.f8, loc, NULL, 0) != 0) {
            p.f4 = arg4;
            p.f0 = arg0;
            p.f18 = arg6;
            p.f19 = 0;
            p.f10 = 0;
            p.f2 = arg2;
            if ((s16)arg2 <= 0) {
                p.f2 = 1;
            }
            p.fC = arg1;
            p.f14 = arg5;
            return actor_create(&actor_ribbon_trail_handler, &p, 4, obj->prio + 1);
        }
    }
    return 0xFFFF;
}

void ribbon_trail_stop(u16 arg0) {
    s32 temp_a0;

    temp_a0 = arg0;
    if (temp_a0 != 0xFFFF) {
        actor_send_msg(temp_a0, 0xC, 0);
    }
}

void Sfx_FreeGlows(Glow_800675f8 *glow) {
    if (glow->type == 0xFF) return;
    if (glow->type & 0x80) {
        s32 i;
        for (i = 0; i < glow->count; i++) {
            if (glow->more[i].frameSlot != 0) {
                g_glowFreeList[g_glowFreeCount++] = glow->more[i].frameSlot;
            }
        }
        heap_free(glow->more);
        glow->type = 0xFF;
    } else if (glow->frameSlot != 0) {
        g_glowFreeList[g_glowFreeCount++] = glow->frameSlot;
    }
}

void Sfx_AnimateGlows(UnkNode *arg0, s32 arg1, f32 arg2) {
    s32 i;
    if (arg0->f_0x0 & 0x80) {
        for (i = 0; i < arg0->f_0x4; i++) {
            Sfx_AnimateGlows(&arg0->f_0x8[i], arg1, arg2);
        }
    } else {
        arg0->f_0x2 = (s16)((f32)arg0->f_0x2 + (f32)k_sfx_glow_anim_speeds[arg0->f_0x0 & 0x1F][arg0->f_0x1] * arg2);
        if (arg0->f_0x2 > 0x100) {
            arg0->f_0x2 = 0;
            arg0->f_0x1 = (arg0->f_0x1 + 1) & 3;
        }
    }
}
