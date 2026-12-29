/* Merged Pure-C TU: ovl0/hud/hud_craft_overlay (28 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"
#include "f5_fpu_intrinsics.h"

typedef enum HudSpriteSlot {
    HUDSPR_WIPE        = 0,
    HUDSPR_LIVES       = 1,
    HUDSPR_CRAFT       = 2,
    HUDSPR_CRAFT_GLOW  = 3,
    HUDSPR_AMMO        = 4,
    HUDSPR_SECONDARY   = 5,
    HUDSPR_SEC_LEVEL   = 6,
    HUDSPR_RADAR_FRAME = 7,
    HUDSPR_PLAYER_ID   = 8
} HudSpriteSlot;

typedef enum PauseInputAction {
    PAUSEIN_UP     = 0,
    PAUSEIN_DOWN   = 1,
    PAUSEIN_LEFT   = 2,
    PAUSEIN_RIGHT  = 3,
    PAUSEIN_BACK   = 4,
    PAUSEIN_START  = 5,
    PAUSEIN_SELECT = 6
} PauseInputAction;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vtx3s;
typedef struct {
    u8 c[4];
} Rgba;
typedef struct {
    Rgba craft;
    Rgba glow;
} HealthPalEntry;
typedef s16 Pos2s[2];
typedef struct HudSprite {
    F5_PTR_CELL(struct HudSprite) next;
    F5_PTR_CELL(struct HudSprite) prev;
    u16 cols;
    s16 rows;
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(Pos2s) positions;
    s32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
    Rgba rgba;
} HudSprite;
typedef struct {
    u8 pad00[0x20];
    u32 flags;
    u32 offsets;
    u32 texShift;
    s16 c0;
    s16 c1;
    s16 c2;
    s16 c3;
    s16 uv[8];
    Rgba rgba;
} CockpitFace;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) polys;
    u32 numPolys;
} HalMesh;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) src;
    u32 flags;
    s32 fog;
    s32 numVerts;
    s32 numNorms;
    union { s32 i; f32 f; } lights;
    F5_PTR_CELL(HalMesh) prims;
    F5_PTR_CELL(Vtx3s) verts;
    F5_PTR_CELL(void) norms;
    u8 pad2C[0x30];
} HalObj;
typedef struct {
    F5_PTR_CELL(HalObj) obj;
} NamedNode;
typedef struct {
    u8 pad00[0xC];
    ModelNode node;
} LogoModelInst;
typedef struct {
    u8 pad00[0x10];
    F5_PTR_CELL(void) lights;
} LogoWndFn;
typedef struct {
    F5_PTR_CELL(LogoWndFn) fn;
} LogoWnd;
typedef struct {
    u32 flags;
    u32 offsets;
    u32 mat;
    s16 v0;
    s16 v1;
    s16 v2;
    s16 pad12;
    s16 uv0_u;
    s16 uv0_v;
    s16 uv1_u;
    s16 uv1_v;
    s16 uv2_u;
    s16 uv2_v;
    Color4 rgba;
} RadarTri;
typedef struct {
    u16 ofs;
    u8 saved[4];
} RadarBlip;
typedef struct {
    s16 flags;
    s16 pad02;
    f32 scaleU;
    f32 scaleV;
    s32 blend;
    s8 alphaMode;
    s8 pad11[3];
    char name[0x10];
} RadarMatDef;
typedef struct {
    F5_PTR_CELL(void) mip[8];
    F5_PTR_CELL(void) pal;
    F5_PTR_CELL(char) name;
    s16 w;
    s16 h;
    s8 mipCount;
    s8 pad2D;
    s16 flags;
    u32 colorKey;
} RadarTexDef;
typedef struct {
    u8 image[0x800];
    RadarMatDef mat;
    RadarTexDef tex;
    u16 material;
    u16 dirMaterial;
    s16 cellX;
    s16 cellZ;
    Mat3x4 screenMtx;
    ModelNode node;
    HalObj obj;
    HalMesh mesh;
    Vtx3s verts[11];
    Vtx3s ckpVerts[11];
    RadarTri tris[16];
    RadarBlip blips[0x40];
    u16 numBlips;
    f32 markerAngle;
    f32 markerSpread;
    f32 markerAlpha;
    s16 marker;
    f32 markerFade;
    u8 hasCockpitRim;
} RadarState;
typedef struct {
    s32 flags;
    s32 off;
    s32 mat;
    s16 v0;
    s16 v1;
    s16 v2;
    s16 v3;
    u8 rgba[4];
} MenuQuad;
typedef struct {
    u16 radarTex[4];
    u16 playerIdTex;
    u16 pad0A[2];
    u16 craftTex;
    u16 secTex;
    u16 secLevelTex;
    u16 ammoTex[2];
    u16 font[16];
    u16 wipeTex[2];
    HudSprite spr[9];
    s16 ammoPos[2][2];
    s16 radarPos[4][2];
    Rgba colour[9];
    u16 introTime;
    F5_PTR_CELL(ModelNode) radarNode;
    F5_PTR_CELL(RadarState) radar;
    s32 player;
    f32 pulse;
    f32 flash;
    f32 lastHealth;
    f32 healthFlash;
    f32 wipeRate;
    f32 wipe;
    F5_PTR_CELL(LogoModelInst) logo;
    F5_PTR_CELL(LogoWnd) logoWnd;
    u8 menuState;
    f32 menuFade;
    f32 logoSpin;
    HudSprite menuSpr[16];
    u16 menuTex[300];
    u16 savedSnd[4];
    u8 hintIdx;
    u8 activeHint;
    s16 menuPos[300][2];
    ModelNode menuNode;
    HalObj menuObj;
    HalMesh menuMesh;
    MenuQuad menuPoly;
    Vtx3s menuVerts[4];
    s16 sel;
    u8 menuId;
    u8 btnLock;
    u8 saveTimer;
    f32 blinkT;
    f32 animT;
    f32 repeatT;
    f32 repeatT2;
    f32 hintT;
    CockpitFace faces[7];
    u8 hasCockpit;
    u8 secIcon;
    u8 secLevel;
    u8 wipeRand;
} Hud;
typedef struct {
    s8 lives;
    u8 pad01;
    u8 profileSecondary;
    u8 pad03;
    u8 result;
    u8 goalsDone;
    u8 goalsHidden;
} GoalState;
typedef struct {
    u16 flags;
    s16 label;
    s16 param;
} MenuItem;
typedef struct {
    u8 pad00[0x28];
    Mat3x4 view;
} HudMenuCamera;
typedef struct {
    u32 active;
    F5_PTR_CELL(HudMenuCamera) cam0;
} Viewport;
typedef struct {
    u8 pad00[0x70];
    Vec3f dir;
} LogoLights;
typedef struct {
    F5_PTR_CELL(u16) tile_map;
    F5_PTR_CELL(u8) tile_records;
    u8 pad08[0x30];
    u16 map_width;
    u16 map_height;
} WorldMap;
typedef struct {
    u8 pad00[6];
    u16 objId;
    u8 pad08[8];
    Vec3f pos;
} LevelActor;
typedef struct {
    u8 pad00[0x10];
    Vec3f pos;
    u8 pad1C[0x10];
    F5_PTR_CELL(LevelActor) link;
    s32 flagOn;
    s32 cntOn;
    s32 cntOnVal;
    s32 flagOff;
    s32 cntOff;
    s32 cntOffVal;
} MarkerActor;

extern HealthPalEntry g_HudHealthPal[];
extern HealthPalEntry g_hud_health_pal_steps[];
extern HealthPalEntry g_hud_health_pal_critical[];
extern u8 g_ProfileSecondary;
extern s32 g_PlayerCtrlFlags;
extern f32 g_HudAlpha;
extern s16 g_HudVariant;
extern F5_PTR_CELL(const char) g_hud_craft_icon_names[];
extern F5_PTR_CELL(const char) g_hud_sec_icon_names[];
extern Rgba g_HudSecColour[];
extern Rgba g_HudSecLvColour[];
extern u16 g_ObjListHud[1];
extern F5_PTR_CELL(CamMode) g_ViewCamera;
extern PadState g_PadStates[];
extern f32 g_CtrlAxes[][2];
extern u8 g_LevelGoalSpeech[][4];
extern u16 g_CtrlKeyLatch_ovl0[4];
extern u32 g_LoopEvents;
extern u8 g_PauseKeepMenu;
extern s32 g_LoopMode;
extern u8 g_PlayerDying;
extern u32 g_HalRenderEnableMask;
extern u8 g_MissionOver;
extern u32 g_HalRenderDisableMask;
extern u16 g_subtitleWindow;
extern Viewport g_Viewports;
extern LogoLights g_LogoLights;
extern u16 g_HudObj;
extern u8 g_HudNumGoals;
extern WorldMap world_hmap;
extern u8 g_RadarPalette[];
extern u8 g_RadarPaletteAlt[];
extern u8 g_radar_palette_bonus[];
extern u8 g_RadarLists[];
extern u16 g_ObjListIds[];
extern f32 g_RadarNearDist;
extern s16 g_RadarMarkerCount;
extern u8 g_ScriptFlags[];
extern s32 g_GameCounters[];
extern u16 g_PlayerStatusFlags;
extern PlayerEntry g_Players[];
extern F5_PTR_CELL(void) g_data_drive;
extern Rgba g_WipeColour;
extern u32 g_GameInfoFlags;
extern const s32 g_CurrentLevelId;
extern GoalState g_GameState;
extern union {
    GameInfo info;
    struct { u32 hdr[3]; s32 ctrlFlags[1]; } ctrl;
} g_GameInfo;
extern u32 g_LoopFlags;
extern MenuItem g_hud_menu_main[];
extern MenuItem g_hud_menu_options[];
extern MenuItem g_HudMenuAudio[];
extern MenuItem g_hud_menu_confirm[];
extern u8 g_LevelGoalSlots[][4];
extern F5_PTR_CELL(RadarState) g_Radar;
extern u16 g_RadarNearCounts[];
extern F5_PTR_CELL(MarkerActor) g_RadarMarkers[];

extern void *heap_alloc(s32, s32);
extern void *Cockpit_FindNamed(const char *);
extern s32 actor_send_msg(u16, u32, void *);
extern s32 drive_entry_kind_lookup(s32, void *);
extern u16 hal_MaterialReload(u16, void *, void *, s32);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern void * name_table_entry_walk(void *, void *);
extern s32 node_pending_pair_clear(void *);
extern s32 sprintf(void *, const char *, ...);
extern u16 tex_load_single(const void *, void *, s32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern void heap_free(void *);
extern u16 Subtitles_LayoutWidth(void);
extern u16 Subtitles_LayoutHeight(void);
extern void * tex_load_pack(void *, void *, void *, s32, s32);
extern s32 Player_GetCraftType(s32);
extern void tex_load_strip_frames(const u8 *, const char *, s32, u16 *, s32, s32);
extern void hob_model_load(void *, void *, u16, u32);
extern void *hob_inst_create(const char *);
extern void Model_SetDrawFlags(void *, void *, s32, s32);
extern void *hob_inst_find_tag_by_name(void *, const char *);
extern u16 actor_list_add(u16, void *);
extern s16 Rand_Next(void);
extern void hob_inst_destroy(void *);
extern u8 Secondary_GetAmmo(void);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void speech_queue_front(s32, s32, f32, s32);
extern s32 speech_get_current_remaining(void *);
extern void save_options_commit(void);
extern void audio_options_apply(void);
extern void sndVolume(s32, s32, s32);
extern s32 sndFXStart(s32, s32, s32);
extern void sndFXAssignVolGroup2FXId(s32, s32);
extern void Font_Layout(u16, HudSprite *, s32, const void *, s32, s32);
extern const char *string_table_get(s32);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Mat3x4 *);
extern void pose_to_mtx34_scaled(void *, ObjFrame *, f32);
extern void c_memcpy(void *, void *, s32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void Glow_MapCanopy(LogoWndFn *, void *, Vec3f *);
extern u16 actor_create(void *, void *, s32, s8);
extern char *strcpy(char *, const char *);
extern f32 math_scalar_util_1(f32, f32);
extern u16 hal_MaterialCreateAuto(void *, void *, s32);
extern u16 actor_list_iter_begin(u16, void *);
extern u16 List_Next(void *);
extern GameObj *Obj_Get(u16);
extern Vec3f *Obj_GetFrame(u16);
extern f32 math_scalar_util(f32);
extern f32 float_fmod_wrap(f32, f32);
extern ObjFrame *Player_GetFrame2(s32);
extern f32 Cockpit_GetHideTimer(void);
extern void Cockpit_GetMatrix(void *);
extern u8 Secondary_IsType4Active(void);
extern LevelActor *Actor_Find(u8 *);
extern void * Player_GetFrame(s32);
void hud_craft_pause_init(Hud *pm, f32 dt);
void hud_craft_pause_render(DrawMsgArgs *args, Hud *h);
f32 hud_craft_player_bit(s32 player);
RadarState *hud_craft_radar_assets_init(void *outNode, Mat3x4 **outMtx);
void hud_craft_radar_reset(RadarState *r);
void hud_craft_radar_clear(void);
void hud_craft_radar_emit_update(RadarState *radar, f32 dt);
u8 hud_craft_radar_flags_b(RadarState *radar);

void hud_craft_gauge_update(Hud *hud, f32 dt) {
    f32 health;
    f32 flashG;
    f32 flashB;
    f32 flashA;
    f32 nextFlash;
    f32 craftR;
    f32 craftG;
    f32 craftB;
    f32 glowR;
    f32 glowG;
    f32 glowB;
    f32 pulseA;
    f32 flashR;
    f32 flash;
    f32 shield;
    f32 frac;
    HealthPalEntry *pal;
    s32 stepIdx;
    s32 flashRu;
    s32 flashGu;
    s32 craftBu;
    s32 glowBu;
    s32 flashBu;
    s32 flashAu;
    u8 baseCraftR;
    u8 baseCraftG;
    u8 baseCraftB;
    u8 baseGlowR;
    u8 baseGlowG;
    u8 baseGlowB;
    u8 curR;
    u8 curG;
    u8 curB;

    health = hud_craft_player_bit(hud->player);
    if (health < 0.25f) {
        frac = (0.25f - health) * 4.0f;
        pal = g_hud_health_pal_critical;
    } else {
        shield = g_Players[hud->player].craft.crashGrace;
        if (shield > 0.0f) {
            pal = g_HudHealthPal;
            hud->lastHealth = health;
            frac = 1.0f - shield;
        } else {
            frac = (1.0f - health) * 4.0f;
            stepIdx = (s32) frac;
            pal = &g_hud_health_pal_steps[stepIdx];
            frac = frac - (f32) stepIdx;
        }
    }
    if (health < hud->lastHealth) {
        hud->flash = 1.0f;
    }
    hud->lastHealth = health;
    baseCraftR = pal[0].craft.c[0];
    craftR = (f32) (s32) baseCraftR + ((f32) (pal[1].craft.c[0] - baseCraftR) * frac);
    hud->colour[HUDSPR_CRAFT].c[0] = (u8) (u32) craftR;
    baseCraftG = pal[0].craft.c[1];
    craftG = (f32) (s32) baseCraftG + ((f32) (pal[1].craft.c[1] - baseCraftG) * frac);
    hud->colour[HUDSPR_CRAFT].c[1] = (u8) (u32) craftG;
    baseCraftB = pal[0].craft.c[2];
    craftB = (f32) (s32) baseCraftB + ((f32) (pal[1].craft.c[2] - baseCraftB) * frac);
    craftBu = (u32) craftB;
    hud->colour[HUDSPR_CRAFT].c[2] = (u8) craftBu;
    hud->colour[HUDSPR_CRAFT].c[3] = 0xB9U;
    baseGlowR = pal[0].glow.c[0];
    glowR = (f32) (s32) baseGlowR + ((f32) (pal[1].glow.c[0] - baseGlowR) * frac);
    hud->colour[HUDSPR_CRAFT_GLOW].c[0] = (u8) (u32) glowR;
    baseGlowG = pal[0].glow.c[1];
    glowG = (f32) (s32) baseGlowG + ((f32) (pal[1].glow.c[1] - baseGlowG) * frac);
    hud->colour[HUDSPR_CRAFT_GLOW].c[1] = (u8) (u32) glowG;
    baseGlowB = pal[0].glow.c[2];
    glowB = (f32) (s32) baseGlowB + ((f32) (pal[1].glow.c[2] - baseGlowB) * frac);
    glowBu = (u32) glowB;
    hud->colour[HUDSPR_CRAFT_GLOW].c[2] = (u8) glowBu;
    hud->colour[HUDSPR_CRAFT_GLOW].c[3] = 0x5C;
    if (health < 0.25f) {
        pulseA = (f32) (s32) hud->colour[HUDSPR_CRAFT].c[3] * ((__cosf(2.0f * (hud->pulse * 3.1415927f)) + 1.0f) * 0.5f);
        hud->colour[HUDSPR_CRAFT].c[3] = (u8) (u32) pulseA;
        frac = (2.0f * frac) * dt;
        hud->pulse += frac + dt;
    }
    flash = hud->flash;
    if (flash > 0.0f) {
        frac = (__sinf((2.0f * (2.0f * flash * 3.1415927f)) - 1.5707964f) + 1.0f) * 0.5f;
        curR = hud->colour[HUDSPR_CRAFT].c[0];
        flashR = (f32) (s32) curR + ((f32) (0xFF - curR) * frac);
        flashRu = (u32) flashR;
        curG = hud->colour[HUDSPR_CRAFT].c[1];
        flashG = (f32) (s32) curG + ((f32) (0xFF - curG) * frac);
        hud->colour[HUDSPR_CRAFT].c[0] = (u8) flashRu;
        flashGu = (u32) flashG;
        curB = hud->colour[HUDSPR_CRAFT].c[2];
        flashB = (f32) (s32) curB + ((f32) (0xFF - curB) * frac);
        hud->colour[HUDSPR_CRAFT].c[1] = (u8) flashGu;
        flashBu = (u32) flashB;
        hud->colour[HUDSPR_CRAFT].c[2] = (u8) flashBu;
        flashA = (f32) (s32) hud->colour[HUDSPR_CRAFT].c[3] * ((__cosf(2.0f * (2.0f * hud->flash * 3.1415927f)) + 1.0f) * 0.5f);
        flashAu = (u32) flashA;
        nextFlash = hud->flash - dt;
        hud->colour[HUDSPR_CRAFT].c[3] = (u8) flashAu;
        hud->flash = nextFlash;
        if (nextFlash < 0.0f) {
            hud->flash = 0.0f;
        }
    }
}

void hud_craft_sprite_init(Hud *hud) {
    s8 secLevel;
    s8 secIcon;

    switch (g_ProfileSecondary) {
    case SECONDARY_MISSILE:
        secIcon = 0;
        secLevel = ((u32) g_PlayerCtrlFlags >> 0xA) & 1;
        break;
    case SECONDARY_HOMING_MISSILE:
        secIcon = 0;
        secLevel = 2;
        break;
    case SECONDARY_CLUSTER:
        secIcon = 1;
        secLevel = ((u32) g_PlayerCtrlFlags >> 0xE) & 1;
        break;
    case SECONDARY_HOMING_CLUSTER:
        secIcon = 1;
        secLevel = 2;
        break;
    case SECONDARY_TORPEDO:
        secIcon = 2;
        if (!(g_PlayerCtrlFlags & 0x1000)) {
            secLevel = ((g_PlayerCtrlFlags & 0x2000) != 0) * 2;
        } else {
            secLevel = 1;
        }
        break;
    case SECONDARY_HOMING_TORPEDO:
        secIcon = 2;
        secLevel = 2;
        break;
    case SECONDARY_BOMB:
        secIcon = 3;
        secLevel = ((u32) g_PlayerCtrlFlags >> 0xF) & 1;
        break;
    default:
        secIcon = 0;
        secLevel = 0;
        break;
    }
    hud->secIcon = secIcon;
    hud->secLevel = secLevel;
}

void Hud_SetupFace(CockpitFace *quad, NamedNode *holder, u8 translucent) {
    Vtx3s *verts;
    u32 best;
    u32 i;

    F5_PTR_GET(holder->obj, HalObj)->flags &= ~8U;
    F5_PTR_GET(holder->obj, HalObj)->flags |= 0x20000U;
    quad->flags = 0xC;
    quad->offsets = 0x0A0C9005U;
    quad->texShift = 0;

    verts = F5_PTR_GET(F5_PTR_GET(holder->obj, HalObj)->verts, Vtx3s);

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x <= verts[best].x && verts[i].y <= verts[best].y) {
            best = i;
        }
    }
    quad->c0 = best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x >= verts[best].x && verts[i].y <= verts[best].y) {
            best = i;
        }
    }
    quad->c1 = best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x >= verts[best].x && verts[i].y >= verts[best].y) {
            best = i;
        }
    }
    quad->c2 = best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x <= verts[best].x && verts[i].y >= verts[best].y) {
            best = i;
        }
    }
    quad->c3 = best;

    quad->uv[0] = 0;
    quad->uv[1] = 0;
    quad->uv[2] = 0x1000;
    quad->uv[3] = 0;
    quad->uv[4] = 0x1000;
    quad->uv[5] = 0x1000;
    quad->uv[6] = 0;
    quad->uv[7] = 0x1000;

    quad->flags |= 0x180;
    if (translucent != 0) {
        quad->flags |= 2;
    }
    F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(holder->obj, HalObj)->prims, HalMesh)->polys, void, &quad->flags);
}

static __inline__ void Hud_Layout(Hud *h, s32 slot, u16 *tex, s16 (*pos)[2], s16 x, s16 y, f64 scale, u32 flags) {
    u32 sflags = 0;
    HudSprite *s = &h->spr[slot];
    f32 sx = (f32)Subtitles_LayoutWidth() / 320.0f;
    f32 sy = (f32)Subtitles_LayoutHeight() / 224.0f;

    F5_PTR_SET(s->prev, struct HudSprite, NULL);
    F5_PTR_SET(s->next, struct HudSprite, NULL);
    s->rows = 1;
    s->cols = 1;
    F5_PTR_SET(s->tiles, u16, tex);
    F5_PTR_SET(s->positions, Pos2s, pos);
    if (pos != NULL) {
        sflags |= 0x10;
    }
    s->flags = sflags;
    s->x = x;
    s->y = y;
    s->fog = 0.0f;
    s->scaleY = scale;
    s->scaleX = scale;
    if (!(flags & 1)) {
        s->scaleX *= sx;
        s->scaleY *= sy;
    } else {
        s->scaleX *= (f32)Subtitles_LayoutWidth() / 512.0f;
    }
    if (!(flags & 2)) {
        s->x *= sx;
        s->y *= sy;
    }
    h->colour[slot].c[3] = 0xFF;
    h->colour[slot].c[2] = 0xFF;
    h->colour[slot].c[1] = 0xFF;
    h->colour[slot].c[0] = 0xFF;
}

static __inline__ s32 Hud_Resolve(u8 *name, const char *src, s32 lang) {
    s32 i;
    u8 *p;
    u8 saved;
    if (src != NULL) {
        name_table_entry_walk(name, src);
    }
    i = 0;
    p = name;
    for (; name[i] != 0; i++) {
        if (name[i] == '/') {
            p = &name[i + 1];
        }
    }
    saved = *p;
    *p = (u8)(lang + '0');
    if (drive_entry_kind_lookup(F5_PTR_ADDR(F5_PTR_GET(g_data_drive, void)), name) != 1) {
        *p = saved;
        return 0;
    }
    return 1;
}

static __inline__ void Hud_SetText(CockpitFace *f, u16 tex, Rgba *rgba) {
    if (tex != 0xFFFF) {
        f->texShift = (u32)tex << 16;
        f->flags &= ~0x100;
        f->rgba = *rgba;
    } else {
        f->flags |= 0x100;
    }
}

s32 hud_craft_actor_handler(GameObj *obj, u16 msg, void *data) {
    u8 name[20];
    Mat3x4 *mtx;
    s32 inCockpit;
    Hud *sv = F5_PTR_GET(obj->data, Hud);
    s32 i;

    switch (msg) {
        case MSG_CREATE: {
            void *o;

            sv = heap_alloc(0xF80, 0);
            F5_PTR_SET(obj->data, void, sv);
            Hud_Layout(sv, 0, &sv->wipeTex[1], NULL, 0, 0, 1.0f, 0);
            sv->spr[0].flags |= 0x02400003;
            g_WipeColour.c[0] = g_WipeColour.c[1] = g_WipeColour.c[2] = g_WipeColour.c[3] = 0;
            sv->wipe = 0.0f;
            sv->wipeRate = 0.0f;

            i = Hud_Resolve(name, "ov/radar", g_HudVariant);
            tex_load_pack(name, 0, sv->radarTex, 0, 0);
            if (i) {
                Hud_Layout(sv, 7, sv->radarTex, sv->radarPos, 76, -104, 1.0f, 1);
                sv->spr[7].rows = 4;
            } else {
                Hud_Layout(sv, 7, sv->radarTex, NULL, 76, -104, 1.0f, 0);
            }
            for (i = 0; i < 4; i++) {
                sv->radarPos[i][0] = 0;
                sv->radarPos[i][1] = (s16)(i << 5);
            }
            sv->colour[7].c[0] = 0xBE;
            sv->colour[7].c[1] = 5;
            sv->colour[7].c[2] = 0;
            sv->spr[7].flags |= 0x02400003;

            Hud_Layout(sv, 8, &sv->playerIdTex, NULL, 106, -73, 1.0f, 0);
            if (g_GameInfoFlags & 1) {
                sv->spr[8].x = (f32)Subtitles_LayoutWidth() * 177.0f / 512.0f;
            }
            sv->playerIdTex = tex_load_single("ov/ov_player_id", 0, 0);
            sv->colour[8].c[0] = 0x1F;
            sv->colour[8].c[1] = 0xA5;
            sv->colour[8].c[2] = 0xC;
            sv->spr[8].flags |= 0x02400003;

            F5_PTR_SET(sv->radar, RadarState, hud_craft_radar_assets_init(&sv->radarNode, &mtx));
            hal_MtxSetScale(mtx, 0.13f, 0.13f, 0.2f);
            vec3_add_inplace(mtx, 0.55f, -0.372f, 0.9f);

            name_table_entry_walk(name, (void *)F5_PTR_GET(g_hud_craft_icon_names[Player_GetCraftType(0)], const char));
            i = Hud_Resolve(name, NULL, g_HudVariant);
            sv->craftTex = tex_load_single(name, 0, 0);
            Hud_Layout(sv, 2, &sv->craftTex, NULL, -140, -100, 1.0f, i != 0);
            sv->spr[2].flags |= 0x02400003;
            Hud_Layout(sv, 3, &sv->craftTex, NULL, -142, -102, 1.125f, i != 0);
            sv->spr[3].flags |= 0x02400003;

            i = Hud_Resolve(name, "ov/ov_font", g_HudVariant);
            tex_load_strip_frames(name, "o_fn", i ? 0x14 : 0xA, sv->font, 1000, 0);
            Hud_Layout(sv, 1, sv->font, NULL, -128, -88, 1.0f, i != 0);
            sv->colour[1].c[3] = 100;
            sv->spr[1].flags |= 0x02400003;
            Hud_Layout(sv, 4, sv->ammoTex, sv->ammoPos, -127, i ? 0x50 : 0x51, 1.0f, i != 0);
            sv->ammoPos[0][0] = 0;
            sv->ammoPos[1][0] = 8;
            sv->ammoPos[1][1] = 0;
            sv->ammoPos[0][1] = 0;
            sv->spr[4].flags |= 0x02400003;

            hud_craft_sprite_init(sv);
            sprintf(name, "ov/ov_2_%s", F5_PTR_GET(g_hud_sec_icon_names[sv->secIcon], const char));
            i = Hud_Resolve(name, NULL, g_HudVariant);
            Hud_Layout(sv, 5, &sv->secTex, NULL, -140, 70, 1.0f, i != 0);
            sv->secTex = tex_load_single(name, 0, 0);
            sv->spr[5].flags |= 0x02400003;
            sv->colour[5] = g_HudSecColour[sv->secLevel];

            sprintf(name, "ov/ov_2_lv%c", sv->secLevel + '1');
            i = Hud_Resolve(name, NULL, g_HudVariant);
            Hud_Layout(sv, 6, &sv->secLevelTex, NULL, -140, 70, 1.0f, i != 0);
            sv->secLevelTex = tex_load_single(name, 0, 0);
            sv->spr[6].flags |= 0x02400003;
            sv->colour[6] = g_HudSecLvColour[sv->secLevel];

            sv->introTime = 0;
            sv->pulse = 0.0f;
            sv->healthFlash = 1.0f;
            o = Cockpit_FindNamed("ckp_sy");
            if (o != NULL) {
                Hud_SetupFace(&sv->faces[0], o, 1);
                o = Cockpit_FindNamed("ckp_kr");
                if (o != NULL) {
                    Hud_SetupFace(&sv->faces[6], o, 1);
                    Hud_SetupFace(&sv->faces[1], Cockpit_FindNamed("ckp_n0"), 1);
                    Hud_SetupFace(&sv->faces[2], Cockpit_FindNamed("ckp_n1"), 1);
                    Hud_SetupFace(&sv->faces[3], Cockpit_FindNamed("ckp_n3"), 1);
                    Hud_SetupFace(&sv->faces[4], Cockpit_FindNamed("ckp_li"), 1);
                    Hud_SetupFace(&sv->faces[5], Cockpit_FindNamed("ckp_sh"), 1);
                    sv->hasCockpit = 1;
                }
            } else {
                sv->hasCockpit = 0;
            }

            if (1) {
                hob_model_load("gnrc_stuff/r_logo_ref", 0, 0, 0);
                F5_PTR_SET(sv->logo, LogoModelInst, hob_inst_create("r_logo_ref"));
                Model_SetDrawFlags(F5_PTR_GET(sv->logo, void), 0, 0x30440000, 0x100008);
                if (g_GameInfoFlags & 1) {
                    Model_SetDrawFlags(F5_PTR_GET(sv->logo, void), 0, 0x10420000, 0x31C00000);
                }
            } else {
                hob_model_load("gnrc_stuff/r_logo", 0, 1, 0x30440000);
                F5_PTR_SET(sv->logo, LogoModelInst, hob_inst_create("r_logo_ref"));
            }
            F5_PTR_SET(sv->logoWnd, LogoWnd, hob_inst_find_tag_by_name(F5_PTR_GET(sv->logo, void), "wnd_a"));
            sv->menuState = 0;
            sv->wipeTex[0] = tex_load_single("ov/ov_wb", 0, 0);
            sv->wipeTex[1] = tex_load_single("ov/ov_wp", 0, 0);
            g_HudAlpha = 1.0f;
            actor_list_add(g_ObjListHud[0], obj);
            sv->player = 0;
            break;
        }
        case MSG_RESET:
            F5_PTR_SET(sv->spr[1].tiles, u16, &sv->font[g_GameState.lives]);
            sv->introTime = 0;
            sv->pulse = 0.0f;
            sv->flash = 0.0f;
            sv->lastHealth = 0.0f;
            break;
        case MSG_HIT:
            sv->wipe = 1.0f;
            sv->wipeRate = *(f32 *)data;
            sv->wipeRand = (u8)(Rand_Next() & 1);
            break;
        case MSG_DESTROY:
            hob_inst_destroy(F5_PTR_GET(sv->logo, void));
            heap_free(F5_PTR_GET(sv->radar, void));
            break;
        case MSG_UPDATE: {
            f32 *dtp = (f32 *)data;
            u16 step = (u16)(u32)(*dtp * 256.0f);

            if (g_LoopFlags & 0x180) {
                g_HudAlpha -= *dtp / 0.5f;
                if (g_HudAlpha < 0.0f) {
                    g_HudAlpha = 0.0f;
                }
            } else {
                g_HudAlpha += *dtp / 0.5f;
                if (g_HudAlpha > 1.0f) {
                    g_HudAlpha = 1.0f;
                }
            }
            if (sv->introTime < 0xFFFF) {
                sv->introTime += step;
                if (sv->introTime < 0x100) {
                    sv->colour[1].c[3] = 0;
                } else if (sv->introTime < 0x180) {
                    sv->colour[1].c[3] = (u8)((sv->introTime - 0x100) * 0xFF / 0x80);
                } else {
                    sv->introTime += step;
                    if (sv->introTime < 0x680) {
                        sv->colour[1].c[3] = 0xFF;
                    } else if (sv->introTime < 0x780) {
                        sv->colour[1].c[3] = (u8)((0x780 - sv->introTime) * 0xFF / 0x100);
                    } else {
                        sv->colour[1].c[3] = 0;
                        sv->introTime = 0xFFFF;
                    }
                }
            }
            hud_craft_gauge_update(sv, *dtp);
            hud_craft_pause_init(sv, *dtp);
            i = Secondary_GetAmmo();
            if (i > 99) {
                i = 99;
            }
            sv->ammoTex[0] = sv->font[i / 10];
            sv->ammoTex[1] = sv->font[i % 10];
            F5_PTR_SET(sv->spr[4].tiles, u16, (i >= 10) ? &sv->ammoTex[0] : &sv->ammoTex[1]);
            if ((sv->spr[4].cols = (i >= 10) ? 2 : 1) == 1) {
                sv->spr[4].x = (f32)Subtitles_LayoutWidth() * -127.0f / 320.0f;
            } else if (g_GameInfoFlags & 1) {
                sv->spr[4].x = (f32)Subtitles_LayoutWidth() * -129.0f / 320.0f;
            } else {
                sv->spr[4].x = (f32)Subtitles_LayoutWidth() * -131.0f / 320.0f;
            }
            hud_craft_radar_emit_update(F5_PTR_GET(sv->radar, RadarState), *dtp);
            if (sv->wipe > 0.0f) {
                sv->wipe -= sv->wipeRate * *dtp;
                if (sv->wipe <= 0.0f) {
                    sv->wipe = g_WipeColour.c[3] ? 0.001f : 0.0f;
                }
            }
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            inCockpit = 0;
            if (g_CurrentLevelId != 0x14) {
                hud_craft_radar_reset(F5_PTR_GET(sv->radar, RadarState));
                if (F5_PTR_GET(g_ViewCamera, CamMode)->mode == 3 && (g_PlayerCtrlFlags & 0x10) && hud_craft_radar_flags_b(F5_PTR_GET(sv->radar, RadarState))) {
                    ModelNode *node = F5_PTR_GET(sv->radarNode, ModelNode);
                    if (F5_PTR_SET(node->next, ModelNode, F5_PTR_LOAD(F5_PTR_GET(args->drawList[2], F5Ptr32), ModelNode)) != NULL) {
                        F5_PTR_SET(F5_PTR_GET(node->next, ModelNode)->prev, ModelNode, node);
                    }
                    F5_PTR_SET(node->prev, ModelNode, NULL);
                    F5_PTR_STORE(F5_PTR_GET(args->drawList[2], F5Ptr32), ModelNode, node);
                    inCockpit = 1;
                }
                if (!(g_LoopFlags & 0x180) || !(g_HudAlpha <= 0.0f) || F5_PTR_GET(g_ViewCamera, CamMode)->mode == 3) {
                    if (!inCockpit) {
                        ModelNode *node = F5_PTR_GET(sv->radarNode, ModelNode);
                        if (F5_PTR_SET(node->next, ModelNode, F5_PTR_LOAD(F5_PTR_GET(args->drawList[3], F5Ptr32), ModelNode)) != NULL) {
                            F5_PTR_SET(F5_PTR_GET(node->next, ModelNode)->prev, ModelNode, node);
                        }
                        F5_PTR_SET(node->prev, ModelNode, NULL);
                        F5_PTR_STORE(F5_PTR_GET(args->drawList[3], F5Ptr32), ModelNode, node);
                    }
                    for (i = 8; i >= 0; i--) {
                        s32 slot;
                        switch (i) {
                            case HUDSPR_LIVES:
                                slot = (!inCockpit && sv->introTime < 0xFFFF) ? i : -1;
                                break;
                            case HUDSPR_AMMO:
                            case HUDSPR_SECONDARY:
                            case HUDSPR_SEC_LEVEL:
                                if (!((Player_GetCraftType(0) == 0 && g_GameState.profileSecondary == 1) ||
                                    Player_GetCraftType(0) == 4 ||
                                    g_GameState.profileSecondary == 0xFF) &&
                                    !inCockpit) {
                                    slot = i;
                                } else {
                                    slot = -1;
                                }
                                break;
                            case HUDSPR_CRAFT:
                            case HUDSPR_CRAFT_GLOW:
                            case HUDSPR_RADAR_FRAME:
                            case HUDSPR_PLAYER_ID:
                                slot = inCockpit ? -1 : i;
                                break;
                            case HUDSPR_WIPE:
                                slot = -1;
                                break;
                            default:
                                slot = i;
                                break;
                        }
                        if (slot >= 0) {
                            sv->spr[i].rgba.c[0] = sv->colour[i].c[0];
                            sv->spr[i].rgba.c[1] = sv->colour[i].c[1];
                            sv->spr[i].rgba.c[2] = sv->colour[i].c[2];
                            sv->spr[i].rgba.c[3] = (u8)(u32)((f32)sv->colour[i].c[3] * g_HudAlpha);
                            if (F5_PTR_SET(sv->spr[slot].next, struct HudSprite, F5_PTR_GET(F5_PTR_GET(args->view, HalView)->bitmaps, HudSprite)) != NULL) {
                                F5_PTR_SET(F5_PTR_GET(sv->spr[slot].next, struct HudSprite)->prev, struct HudSprite, &sv->spr[slot]);
                            }
                            F5_PTR_SET(sv->spr[slot].prev, struct HudSprite, NULL);
                            F5_PTR_SET(F5_PTR_GET(args->view, HalView)->bitmaps, void, &sv->spr[slot]);
                        }
                        if (sv->hasCockpit && F5_PTR_GET(g_ViewCamera, CamMode)->mode == 3) {
                            switch (i) {
                                case HUDSPR_SECONDARY:
                                    if (Player_GetCraftType(0) != 4 && g_GameState.profileSecondary != 0xFF) {
                                        Hud_SetText(&sv->faces[0], F5_PTR_GET(sv->spr[i].tiles, u16)[0], &sv->colour[i]);
                                    } else {
                                        Hud_SetText(&sv->faces[0], 0xFFFF, &sv->colour[i]);
                                    }
                                    break;
                                case HUDSPR_AMMO:
                                    if (Player_GetCraftType(0) != 4 && g_GameState.profileSecondary != 0xFF) {
                                        if (sv->spr[i].cols > 1) {
                                            Hud_SetText(&sv->faces[1], F5_PTR_GET(sv->spr[i].tiles, u16)[0], &sv->colour[i]);
                                            Hud_SetText(&sv->faces[2], F5_PTR_GET(sv->spr[i].tiles, u16)[1], &sv->colour[i]);
                                            Hud_SetText(&sv->faces[3], 0xFFFF, &sv->colour[i]);
                                        } else {
                                            Hud_SetText(&sv->faces[1], 0xFFFF, &sv->colour[i]);
                                            Hud_SetText(&sv->faces[2], 0xFFFF, &sv->colour[i]);
                                            Hud_SetText(&sv->faces[3], F5_PTR_GET(sv->spr[i].tiles, u16)[0], &sv->colour[i]);
                                        }
                                    } else {
                                        Hud_SetText(&sv->faces[1], 0xFFFF, &sv->colour[i]);
                                        Hud_SetText(&sv->faces[2], 0xFFFF, &sv->colour[i]);
                                        Hud_SetText(&sv->faces[3], 0xFFFF, &sv->colour[i]);
                                    }
                                    break;
                                case HUDSPR_SEC_LEVEL:
                                    if (Player_GetCraftType(0) != 4 && g_GameState.profileSecondary != 0xFF) {
                                        Hud_SetText(&sv->faces[6], F5_PTR_GET(sv->spr[i].tiles, u16)[0], &sv->colour[i]);
                                    } else {
                                        Hud_SetText(&sv->faces[6], 0xFFFF, &sv->colour[i]);
                                    }
                                    break;
                                case HUDSPR_LIVES:
                                    Hud_SetText(&sv->faces[4], F5_PTR_GET(sv->spr[i].tiles, u16)[0], &sv->colour[i]);
                                    break;
                                case HUDSPR_CRAFT:
                                    Hud_SetText(&sv->faces[5], F5_PTR_GET(sv->spr[i].tiles, u16)[0], &sv->colour[i]);
                                    break;
                            }
                        }
                    }
                }
            }
            if (sv->menuState != 0) {
                hud_craft_pause_render(args, sv);
            }
            if (sv->wipe > 0.0f) {
                sv->spr[0].rgba = g_WipeColour;
                sv->spr[0].rgba.c[3] = 0xFF;
                sv->spr[0].x = (f32)(-F5_PTR_GET(args->view, HalView)->width / 2);
                sv->spr[0].y = (f32)(-F5_PTR_GET(args->view, HalView)->height / 2);
                sv->spr[0].x = (f32)(F5_PTR_GET(args->view, HalView)->width / 2) - (f32)F5_PTR_GET(args->view, HalView)->width * ((g_WipeColour.c[3] == 0) ? sv->wipe : (1.0f - sv->wipe));
                if (sv->spr[0].x <= (f32)(-F5_PTR_GET(args->view, HalView)->width / 2 + 1)) {
                    F5_PTR_SET(sv->spr[0].tiles, u16, &sv->wipeTex[0]);
                } else {
                    F5_PTR_SET(sv->spr[0].tiles, u16, &sv->wipeTex[1]);
                }
                sv->spr[0].scaleX = (f32)F5_PTR_GET(args->view, HalView)->width / 14.0f;
                sv->spr[0].scaleY = (f32)F5_PTR_GET(args->view, HalView)->height / 5.0f;
                if (F5_PTR_SET(sv->spr[0].next, struct HudSprite, F5_PTR_GET(F5_PTR_GET(args->view, HalView)->bitmaps, HudSprite)) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(sv->spr[0].next, struct HudSprite)->prev, struct HudSprite, &sv->spr[0]);
                }
                F5_PTR_SET(sv->spr[0].prev, struct HudSprite, NULL);
                F5_PTR_SET(F5_PTR_GET(args->view, HalView)->bitmaps, void, &sv->spr[0]);
            }
            break;
        }
    }
    return 1;
}

u8 hud_craft_menu_init(s32 player, u32 action) {
    u32 res = 0;

    switch (action) {
        case PAUSEIN_UP:
            res = (g_CtrlAxes[player][1] > 0.4f) | (g_PadStates[player].buttons & 0x800);
            break;
        case PAUSEIN_DOWN:
            res = (g_CtrlAxes[player][1] < -0.4f) | (g_PadStates[player].buttons & 0x400);
            break;
        case PAUSEIN_LEFT:
            res = (g_CtrlAxes[player][0] < -0.4f) | (g_PadStates[player].buttons & 0x200);
            break;
        case PAUSEIN_RIGHT:
            res = (g_CtrlAxes[player][0] > 0.4f) | (g_PadStates[player].buttons & 0x100);
            break;
        case PAUSEIN_BACK:
            res = g_PadStates[player].buttons & 0x4000;
            break;
        case PAUSEIN_START:
            res = g_PadStates[player].buttons & 0x1000;
            break;
        case PAUSEIN_SELECT:
            res = g_PadStates[player].buttons & 0x8000;
            break;
    }
    return res != 0;
}

void hud_craft_pause_init(Hud *pm, f32 dt) {
    s32 i;
    if (pm->menuState == 0) {
        if (g_LoopMode != 5) {
            return;
        }
        pm->menuState = 1;
        pm->sel = 0;
        pm->menuId = 0;
        pm->btnLock = 1;
        pm->saveTimer = 0;
        F5_PTR_SET(pm->menuNode.child, struct ModelNode, NULL);
        F5_PTR_SET(pm->menuNode.parent, ModelNode, NULL);
        F5_PTR_SET(pm->menuNode.prev, ModelNode, NULL);
        F5_PTR_SET(pm->menuNode.next, ModelNode, NULL);
        F5_PTR_SET(pm->menuNode.objects, void, &pm->menuObj);
        pm->menuNode.nodeFlags = 0;
        pm->repeatT2 = pm->repeatT = pm->animT = pm->blinkT = pm->logoSpin = pm->menuFade = 0.0f;
        cast_walk_rec_init_triple(pm->menuNode.local, 0.0f, 0.0f, 1.0f);
        pm->menuObj.flags = 0x02560000;
        pm->menuObj.numVerts = 4;
        F5_PTR_SET(pm->menuObj.prims, HalMesh, &pm->menuMesh);
        F5_PTR_SET(pm->menuObj.prev, void, NULL);
        F5_PTR_SET(pm->menuObj.next, void, NULL);
        F5_PTR_SET(pm->menuObj.src, void, NULL);
        pm->menuObj.lights.f = 0.0f;
        pm->menuObj.fog = 0;
        pm->menuObj.numNorms = 0;
        F5_PTR_SET(pm->menuObj.verts, Vtx3s, pm->menuVerts);
        F5_PTR_SET(pm->menuObj.norms, void, NULL);
        node_pending_pair_clear(&pm->menuObj);
        F5_PTR_SET(pm->menuMesh.polys, void, &pm->menuPoly);
        pm->menuMesh.numPolys = 1;
        pm->menuPoly.flags = 8;
        pm->menuPoly.v2 = 1;
        pm->menuPoly.v0 = 3;
        pm->menuPoly.v1 = 2;
        pm->menuVerts[3].x = -0x100;
        pm->menuVerts[1].y = -0x100;
        pm->menuVerts[0].y = -0x100;
        pm->menuVerts[0].x = -0x100;
        F5_PTR_SET(pm->menuMesh.prev, void, NULL);
        F5_PTR_SET(pm->menuMesh.next, void, NULL);
        pm->menuPoly.off = 0x060C5140;
        pm->menuPoly.mat = 0;
        pm->menuPoly.v3 = 0;
        pm->menuPoly.rgba[0] = 0;
        pm->menuPoly.rgba[1] = 0;
        pm->menuPoly.rgba[2] = 0;
        pm->menuPoly.rgba[3] = 0;
        pm->menuVerts[3].y = 0x100;
        pm->menuVerts[2].y = 0x100;
        pm->menuVerts[2].x = 0x100;
        pm->menuVerts[1].x = 0x100;
        pm->menuVerts[3].z = 0;
        pm->menuVerts[2].z = 0;
        pm->menuVerts[1].z = 0;
        pm->menuVerts[0].z = 0;
        pm->menuPoly.flags |= 2;
        sndFXAssignVolGroup2FXId(0x17, 0xA);
        sndFXAssignVolGroup2FXId(0x16, 0xA);
        sndVolume(0x7F, 0, 0xA);
        pm->hintIdx = 0;
        pm->hintT = 8.0f;
        for (i = 0; i < 4; i++) {
            pm->savedSnd[i] = g_CtrlKeyLatch_ovl0[i];
            g_CtrlKeyLatch_ovl0[i] = 0;
        }
        if (!(g_GameInfoFlags & 1)) {
            g_HalRenderEnableMask = (g_HalRenderEnableMask & ~0x11) | 4;
            g_HalRenderDisableMask = (g_HalRenderDisableMask | 0x11) & ~4;
        } else {
            g_HalRenderEnableMask |= 0xC;
            g_HalRenderDisableMask |= ~0xC;
        }
    }

    pm->logoSpin += dt * 0.25f * 3.1415927f;
    if (pm->menuState == 1) {
        pm->menuFade += dt;
        if (pm->menuFade >= 1.0f) {
            pm->menuState = 3;
            pm->menuFade = 1.0f;
        }
    } else if (pm->menuState == 2) {
        pm->menuFade -= dt;
        if (pm->menuFade <= 0.0f) {
            pm->menuState = 0;
            g_LoopEvents |= 0x20;
            sndFXAssignVolGroup2FXId(0x17, 0xFE);
            sndFXAssignVolGroup2FXId(0x16, 0xFE);
            for (i = 0; i < 4; i++) {
                g_CtrlKeyLatch_ovl0[i] = pm->savedSnd[i];
            }
            if (!(g_GameInfoFlags & 1)) {
                g_HalRenderEnableMask &= ~0x15;
                g_HalRenderDisableMask |= 0x15;
            } else {
                g_HalRenderEnableMask &= ~0xC;
                g_HalRenderDisableMask |= 0xC;
            }
        }
        if (g_PauseKeepMenu != 0 && (g_LoopFlags & 0x100) && pm->menuFade < 0.5f) {
            g_LoopFlags &= ~0x100;
        }
    } else if (pm->menuState == 3) {
            MenuItem *menu;
            MenuItem *cur;
            MenuItem *p;
            s32 count;

            cur = (pm->menuId == 0) ? g_hud_menu_main
                : (pm->menuId == 1) ? g_hud_menu_options
                : (pm->menuId == 2) ? g_HudMenuAudio
                : g_hud_menu_confirm;
            menu = cur;

            if (pm->menuId == 0) {
                if (pm->saveTimer != 0) {
                    pm->saveTimer--;
                    if (pm->saveTimer == 0) {
                        save_options_commit();
                    }
                }
            }

            count = 0;
            {
                s32 i;
                for (i = 0; menu[i].flags != 0xFFFF; i++) {
                    if (menu[i].flags & 1) {
                        if (count++ == pm->sel) {
                            cur = &menu[i];
                        }
                    }
                }
            }

            if (!(g_GameInfoFlags & 8) && pm->menuId == 0 && speech_get_current_remaining(0) < 0) {
                pm->hintT -= dt;
                if (pm->hintT <= 0.0f) {
                    if (g_LevelGoalSpeech[g_CurrentLevelId][pm->hintIdx] != 0xFF &&
                        !((g_GameState.goalsHidden >> pm->hintIdx) & 1) &&
                        !((g_GameState.goalsDone >> pm->hintIdx) & 1)) {
                        speech_queue_front(g_LevelGoalSpeech[g_CurrentLevelId][pm->hintIdx] + 0x2C0, 0x73, 0.0f, 0x80);
                        pm->activeHint = pm->hintIdx;
                        pm->hintIdx = (pm->hintIdx + 1) % 4;
                        pm->hintT = (pm->hintIdx == 0) ? 1000.0f : 0.5f;
                    } else {
                        pm->hintIdx = (pm->hintIdx + 1) % 4;
                        pm->hintT = (pm->hintIdx == 0) ? 1000.0f : 0.1f;
                        pm->activeHint = 0xFF;
                    }
                } else {
                    pm->activeHint = 0xFF;
                }
            }

            pm->blinkT += dt;
            pm->repeatT -= dt;
            pm->repeatT2 -= dt;
            pm->animT += dt * 0.75f;

            if (g_PlayerDying != 0) {
                g_HalRenderEnableMask &= ~0x1D;
                g_HalRenderDisableMask |= 0x1D;
                if (g_MissionOver != 0) {
                    g_LoopFlags &= ~1;
                } else {
                    g_LoopFlags |= 1;
                }
                return;
            }

            if (hud_craft_menu_init(pm->player, 4) && pm->menuId != 0 && pm->btnLock == 0) {
                pm->btnLock = 1;
                count = 1;
                pm->menuId = 0;
                pm->sel = 0;
                pm->hintIdx = 0;
                pm->hintT = 8.0f;
            } else if (hud_craft_menu_init(pm->player, 6) || hud_craft_menu_init(pm->player, 5)) {
                if (pm->btnLock == 0) {
                    pm->btnLock = 1;
                    if (cur->flags & 0x20) {
                        menu = (cur->param == 0) ? g_hud_menu_main
                             : (cur->param == 1) ? g_hud_menu_options
                             : (cur->param == 2) ? g_HudMenuAudio
                             : g_hud_menu_confirm;
                        count = 0;
                        for (i = 0; menu[i].flags != 0xFFFF; i++) {
                            if (menu[i].flags & 1) {
                                count++;
                                if ((menu[i].flags & 0x20) && menu[i].param == pm->menuId) {
                                    break;
                                }
                            }
                        }
                        pm->menuId = cur->param;
                        pm->sel = count - 1;
                        pm->hintIdx = 0;
                        pm->hintT = 8.0f;
                    } else if (cur->flags & 0x80) {
                        g_GameState.result = 0;
                        g_LoopEvents |= 1;
                    } else if (cur->flags & 4) {
                        g_GameInfo.ctrl.ctrlFlags[pm->player] ^= 1 << cur->param;
                        pm->saveTimer = 3;
                    } else if (cur->flags & 8) {
                        g_GameInfo.info.flags ^= 1 << cur->param;
                        pm->saveTimer = 3;
                        if (cur->param == 7) {
                            audio_options_apply();
                        }
                    } else if (cur->flags & 2) {
                        g_LoopFlags ^= 1 << cur->param;
                        pm->saveTimer = 3;
                    } else if (cur->flags & 0x40) {
                        pm->menuState = 2;
                    }
                    sndFXStart(0x17, 0x5F, 0x40);
                }
            } else {
                pm->btnLock = 0;
            }

            if (cur->flags & 0x200) {
                s32 changed = 0;
                f32 val;
                if (cur->param == 0) {
                    val = (f32)g_GameInfo.info.volume[0];
                } else if (cur->param == 1) {
                    val = (f32)g_GameInfo.info.volume[1];
                } else {
                    val = (f32)g_GameInfo.info.volume[2];
                }
                if (hud_craft_menu_init(pm->player, 2)) {
                    val -= dt * 32.0f;
                    if (val < 0.0f) {
                        val = 0.0f;
                    }
                    changed = 1;
                } else if (hud_craft_menu_init(pm->player, 3)) {
                    val += dt * 32.0f;
                    if (val > 127.0f) {
                        val = 127.0f;
                    }
                    changed = 1;
                }
                if (changed) {
                    if (cur->param == 0) {
                        g_GameInfo.info.volume[0] = (u8)val;
                    } else if (cur->param == 1) {
                        g_GameInfo.info.volume[1] = (u8)val;
                    } else {
                        g_GameInfo.info.volume[2] = (u8)val;
                    }
                    pm->saveTimer = 3;
                    audio_options_apply();
                }
            }

            if (hud_craft_menu_init(pm->player, 0) || (cur->label == 0x32 && hud_craft_menu_init(pm->player, 2))) {
                if (pm->repeatT <= 0.0f) {
                    pm->repeatT = 0.5f;
                    pm->blinkT = 0.25f;
                    if (--pm->sel < 0) {
                        pm->sel = count - 1;
                    }
                    sndFXStart(0x16, 0x5F, 0x40);
                }
            } else if (hud_craft_menu_init(pm->player, 1) || (cur->label == 0x31 && hud_craft_menu_init(pm->player, 3))) {
                if (pm->repeatT <= 0.0f) {
                    pm->repeatT = 0.5f;
                    pm->blinkT = 0.25f;
                    if (++pm->sel >= count) {
                        pm->sel = 0;
                    }
                    sndFXStart(0x16, 0x5F, 0x40);
                }
            } else {
                pm->repeatT = 0.0f;
            }

            if (g_GameInfo.ctrl.ctrlFlags[pm->player] & 8) {
                g_LoopFlags &= ~0x80;
            } else {
                g_LoopFlags |= 0x80;
            }
            if (g_LoopMode != 5) {
                pm->menuState = 2;
            }
    }
}

static __inline__ MenuItem *Hud_MenuItems(s32 id) {
    if (id != 0) {
        if (id != 1) {
            if (id == 2) {
                return g_HudMenuAudio;
            }
            return g_hud_menu_confirm;
        }
        return g_hud_menu_options;
    }
    return g_hud_menu_main;
}

void hud_craft_pause_render(DrawMsgArgs *args, Hud *h) {
    u8 buf[80];
    ObjFrame f;
    Vec3f v;
    s32 scratch = 0;
    s32 maxCol = 0x1B;
    s32 sel;
    s32 maxW;
    s32 lineH = 0;
    s32 barW = 0;
    s32 valW = 0;
    s32 goalEnd = 0;
    MenuItem *it;
    HudSprite *s;
    s32 y;
    s32 n;
    s32 j;
    f32 scale;
    f32 angle;

    if (g_PlayerDying != 0) {
        return;
    }

    if (g_GameInfo.info.volume[2] == 0) {
        g_HudMenuAudio[17].flags = (g_HudMenuAudio[17].flags & 0x1FFE) | 0x4000;
    } else {
        g_HudMenuAudio[17].flags = (g_HudMenuAudio[17].flags & 0x1FFF) | 0x4001;
    }

    it = Hud_MenuItems(h->menuId);

    y = 0;
    maxW = 0;
    sel = 0;
    for (n = 0; it->flags != 0xFFFF; n++, it++) {
        s = &h->menuSpr[n];
        F5_PTR_SET(s->prev, struct HudSprite, (n == 0) ? NULL : &h->menuSpr[n - 1]);
        F5_PTR_SET(s->next, struct HudSprite, &h->menuSpr[n + 1]);
        s->rows = 1;
        s->cols = 1;
        F5_PTR_SET(s->tiles, u16, (n == 0) ? h->menuTex : F5_PTR_GET(F5_PTR_GET(s->prev, struct HudSprite)->tiles, u16) + F5_PTR_GET(s->prev, struct HudSprite)->cols);
        F5_PTR_SET(s->positions, Pos2s, (n == 0) ? h->menuPos : F5_PTR_GET(F5_PTR_GET(s->prev, struct HudSprite)->positions, Pos2s) + F5_PTR_GET(s->prev, struct HudSprite)->cols);
        s->flags = 0x32;
        s->fog = F5_PTR_GET(args->view, HalView)->zNear;
        s->rgba.c[0] = 0xE1;
        s->scaleY = 1.0f;
        s->scaleX = 1.0f;
        s->rgba.c[1] = 0xAF;
        s->rgba.c[2] = 0;
        s->rgba.c[3] = 0xFF;

        if (lineH == 0) {
            Font_Layout(g_subtitleWindow, s, 0x50, "A\nA", 0, 0);
            lineH = F5_PTR_GET(s->positions, Pos2s)[s->cols - 1][1];
        }
        if (valW == 0) {
            sprintf(buf, "%sA", string_table_get(0x2C));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            valW = F5_PTR_GET(s->positions, Pos2s)[s->cols - 1][0];
            sprintf(buf, "%sA", string_table_get(0x2D));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            if (valW < F5_PTR_GET(s->positions, Pos2s)[s->cols - 1][0]) {
                valW = F5_PTR_GET(s->positions, Pos2s)[s->cols - 1][0];
            }
        }
        if (barW == 0) {
            barW = 100;
        }
        if (it->flags & 0x4000) {
            s->rgba.c[0] = 0xA0;
            s->rgba.c[1] = 0x7D;
            s->rgba.c[2] = 0;
        }
        if (it->flags & 0x8000) {
            s->rgba.c[0] = 0xFF;
            s->rgba.c[1] = 0xFF;
            s->rgba.c[2] = 0xFF;
        }
        if (it->flags & 1) {
            if (h->sel == sel) {
                s->rgba.c[0] = (u8)((f32)s->rgba.c[0] + __sinf(h->blinkT * 3.1415927f * 2.0f) * 40.0f);
                s->rgba.c[1] = (u8)((f32)s->rgba.c[1] + __sinf(h->blinkT * 3.1415927f * 2.0f) * 40.0f);
            }
            sel++;
        }

        if (it->flags & 0x10) {
            u8 slot = g_LevelGoalSlots[g_CurrentLevelId][it->label];
            if (slot == 0 || ((g_GameState.goalsHidden >> it->label) & 1)) {
                n--;
                continue;
            }
            if (h->activeHint == it->label) {
                s->rgba.c[0] = (u8)(__cosf(h->blinkT * 3.1415927f * 2.0f) * 30.0f + 160.0f);
                s->rgba.c[1] = (u8)(__cosf(h->blinkT * 3.1415927f * 2.0f) * 30.0f + 125.0f);
            }
            sprintf(buf, "# %s", string_table_get(g_LevelGoalSlots[g_CurrentLevelId][it->label]));
            {
                s32 col;
                for (j = 2, col = 0; buf[j] != 0; j++, col++) {
                    if (col > maxCol) {
                        for (col = j; col > 0; col--) {
                            if (buf[col] == ' ') {
                                for (scratch = col; buf[scratch] != 0; scratch++) {
                                }
                                for (; scratch > col; scratch--) {
                                    buf[scratch + 3] = buf[scratch];
                                }
                                buf[col++] = '\n';
                                buf[col++] = ' ';
                                buf[col++] = ' ';
                                buf[col] = ' ';
                                j += 3;
                                col = j - col;
                                break;
                            }
                        }
                    }
                }
                buf[j++] = 'A';
                buf[j++] = '\n';
                buf[j++] = 'A';
                buf[j++] = 0;
                if ((g_GameState.goalsDone >> it->label) & 1) {
                    buf[0] = '$';
                    s->rgba.c[0] = 0x46;
                    s->rgba.c[1] = 0xE1;
                    s->rgba.c[2] = 0x46;
                }
                Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
                s->y = (f32)y;
                s->cols -= 2;
                for (j = 0; j <= s->cols; j++) {
                    if (maxW < F5_PTR_GET(s->positions, Pos2s)[j][0]) {
                        maxW = F5_PTR_GET(s->positions, Pos2s)[j][0];
                    }
                }
                goalEnd = y + F5_PTR_GET(s->positions, Pos2s)[s->cols + 1][1];
                y += lineH / 3;
            }
        } else if (it->flags & 0x1000) {
            y += (it->label * lineH) / 2;
            n--;
            continue;
        } else if (it->flags & 0xE) {
            if (it->flags & 4) {
                scratch = g_GameInfo.ctrl.ctrlFlags[h->player] & (1 << it->param);
            } else if (it->flags & 8) {
                scratch = g_GameInfo.info.flags & (1 << it->param);
            } else if (it->flags & 2) {
                scratch = g_LoopFlags & (1 << it->param);
            } else {
                scratch = 1;
            }
            if (it->flags & 0x100) {
                scratch = (scratch == 0);
            }
            if ((it->flags & 8) && it->param == 4 && g_GameInfo.info.volume[2] == 0) {
                scratch = 0;
            }
            sprintf(buf, "%s  A", string_table_get(it->label));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            if (maxW < F5_PTR_GET(s->positions, Pos2s)[s->cols - 1][0] + valW) {
                maxW = F5_PTR_GET(s->positions, Pos2s)[s->cols - 1][0] + valW;
            }
            sprintf(buf, "%s\n%sAAA", string_table_get(it->label), string_table_get(scratch != 0 ? 0x2C : 0x2D));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            s->y = (f32)y;
            s->cols -= 2;
        } else if (it->flags & 0x400) {
            sprintf(buf, "%sAA\nA%sAA", string_table_get(0x36), string_table_get(0x37));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            s->y = (f32)y;
            s->cols -= 2;
            y -= F5_PTR_GET(s->positions, Pos2s)[s->cols + 1][1];
        } else if (it->flags & 0x800) {
            sprintf(buf, "O\nAA");
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            s->y = (f32)y;
            F5_PTR_GET(s->tiles, u16)[0] = h->wipeTex[0];
            if (it->param == 0) {
                if (it->label == 0) {
                    scratch = g_GameInfo.info.volume[0];
                } else if (it->label == 1) {
                    scratch = g_GameInfo.info.volume[1];
                } else {
                    scratch = g_GameInfo.info.volume[2];
                }
                s->rgba.c[3] = 0xFF;
                s->scaleX = ((f32)barW / 16.0f) / 127.0f * (f32)scratch;
                if (s->scaleX < 0.01f) {
                    s->scaleX = 1.0f;
                    s->rgba.c[3] = 0;
                }
                s->x = (f32)(-barW / 2);
                s->scaleY = 0.8f;
                s->flags |= 1;
                s->y += 1.0f;
                y -= F5_PTR_GET(s->positions, Pos2s)[s->cols - 1][1];
            } else {
                s->scaleX = ((f32)barW + 2.0f) / 16.0f;
                s->scaleY = 1.0f;
                s->rgba.c[2] = 0;
                s->rgba.c[1] = 0;
                s->rgba.c[0] = 0;
                s->rgba.c[3] = 0x7F;
                s->flags |= 1;
                s->x = (f32)(-(barW + 2) / 2);
            }
            s->cols -= 2;
        } else {
            sprintf(buf, "%sA\nA", string_table_get(it->label));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            s->cols -= 2;
            if (it->label == 49) {
                s->x = (f32)(-(Subtitles_LayoutWidth() * 50) / 320);
            } else if (it->label == 50) {
                s->x = (f32)((Subtitles_LayoutWidth() * 50) / 320 - F5_PTR_GET(s->positions, Pos2s)[s->cols][0]);
            } else {
                s->x = (f32)(-F5_PTR_GET(s->positions, Pos2s)[s->cols][0] / 2);
            }
            s->y = (f32)y;
        }
        y += F5_PTR_GET(s->positions, Pos2s)[s->cols + 1][1];
    }

    if (h->menuId == 0 && goalEnd == 0) {
        goalEnd = (s32)h->menuSpr[1].y;
    }
    if (goalEnd > 0) {
        y -= goalEnd;
        scratch = (F5_PTR_GET(args->view, HalView)->height / 2 - goalEnd) / 2 + F5_PTR_GET(args->view, HalView)->height / 10;
        if (scratch < 0x10) {
            scratch = 0x10;
        }
        scratch -= F5_PTR_GET(args->view, HalView)->height / 2;
    }

    it = Hud_MenuItems(h->menuId);

    for (n = 0; it->flags != 0xFFFF; n++, it++) {
        s = &h->menuSpr[n];
        if (it->flags & 0x1000) {
            n--;
            continue;
        }
        if (it->flags & 0x10) {
            if (g_LevelGoalSlots[g_CurrentLevelId][it->label] == 0 || ((g_GameState.goalsHidden >> it->label) & 1)) {
                n--;
                continue;
            }
            s->x = (f32)(-maxW / 2);
        } else if (it->flags & 0xE) {
            s->cols -= 1;
            for (j = 0; j < s->cols && F5_PTR_GET(s->positions, Pos2s)[0][1] >= F5_PTR_GET(s->positions, Pos2s)[j][1]; j++) {
            }
            for (; j < s->cols; j++) {
                F5_PTR_GET(s->positions, Pos2s)[j][0] = maxW - (F5_PTR_GET(s->positions, Pos2s)[s->cols][0] - F5_PTR_GET(s->positions, Pos2s)[j][0]);
                F5_PTR_GET(s->positions, Pos2s)[j][1] = F5_PTR_GET(s->positions, Pos2s)[0][1];
            }
            s->x = (f32)(-maxW / 2);
        } else if (it->flags & 0x400) {
            for (j = 0; j < s->cols && F5_PTR_GET(s->positions, Pos2s)[0][1] >= F5_PTR_GET(s->positions, Pos2s)[j][1]; j++) {
            }
            F5_PTR_GET(s->tiles, u16)[j - 2] = F5_PTR_GET(s->tiles, u16)[j - 1] = F5_PTR_GET(s->tiles, u16)[j] = 0xFFFF;
            s->x = (f32)(-barW / 2 - F5_PTR_GET(s->positions, Pos2s)[j - 1][0]);
            scratch = F5_PTR_GET(s->positions, Pos2s)[j - 1][0] + barW;
            for (; j < s->cols; j++) {
                F5_PTR_GET(s->positions, Pos2s)[j][0] += scratch;
                F5_PTR_GET(s->positions, Pos2s)[j][1] = F5_PTR_GET(s->positions, Pos2s)[0][1];
            }
        }
        if (goalEnd > 0 && s->y < (f32)goalEnd) {
            s->y = (f32)scratch + s->y;
        } else if (goalEnd > 0) {
            s->y = (f32)((F5_PTR_GET(args->view, HalView)->height / 2 - y) / 2 - goalEnd) + s->y;
        } else {
            s->y = s->y + (f32)(-y / 2);
        }
    }

    if (n > 0 && h->menuState == 3) {
        F5_PTR_SET(h->menuSpr[n - 1].next, struct HudSprite, F5_PTR_GET(F5_PTR_GET(args->view, HalView)->bitmaps, HudSprite));
        if (F5_PTR_GET(h->menuSpr[n - 1].next, struct HudSprite) != NULL) {
            F5_PTR_SET(F5_PTR_GET(h->menuSpr[n - 1].next, struct HudSprite)->prev, struct HudSprite, &h->menuSpr[n - 1]);
        }
        F5_PTR_SET(h->menuSpr[0].prev, struct HudSprite, NULL);
        F5_PTR_SET(F5_PTR_GET(args->view, HalView)->bitmaps, void, &h->menuSpr[0]);
    }

    matrix_scatter_copy_orthonormalize(&f, &F5_PTR_GET(g_Viewports.cam0, HudMenuCamera)->view);
    f.pos.x += f.fwd.x;
    f.pos.y += f.fwd.y;
    f.pos.z += f.fwd.z;
    pose_to_mtx34_scaled(h->menuNode.local, &f, 1.0f);
    c_memcpy(h->menuNode.local, &F5_PTR_GET(g_Viewports.cam0, HudMenuCamera)->view, 0x30);
    vec3_add_inplace(h->menuNode.local, h->menuNode.local[2], h->menuNode.local[5], h->menuNode.local[8]);
    scale = h->menuFade / 0.5f;
    if (scale > 1.0f) {
        scale = 1.0f;
    }
    h->menuPoly.rgba[3] = (u8)(scale * 128.0f);

    F5_PTR_SET(h->menuNode.next, ModelNode, F5_PTR_LOAD(F5_PTR_GET(args->drawList[2], F5Ptr32), ModelNode));
    if (F5_PTR_GET(h->menuNode.next, ModelNode) != NULL) {
        F5_PTR_SET(F5_PTR_GET(h->menuNode.next, ModelNode)->prev, ModelNode, &h->menuNode);
    }
    F5_PTR_SET(h->menuNode.prev, ModelNode, NULL);
    F5_PTR_STORE(F5_PTR_GET(args->drawList[2], F5Ptr32), ModelNode, &h->menuNode);

    scale = (1.0f - (__cosf(h->menuFade * 3.1415927f) + 1.0f) * 0.5f) * 0.18f;
    angle = (1.0f - (__cosf(h->menuFade * 3.1415927f) + 1.0f) * 0.5f) * 360.0f;
    if (scale > 0.01f) {
        ModelNode *node;

        g_LogoLights.dir.x = __sinf(h->logoSpin);
        g_LogoLights.dir.y = __cosf(h->logoSpin);
        g_LogoLights.dir.z = 0.0f;
        hal_VecNormalize(&g_LogoLights.dir);
        n = 0;
        if (angle > 90.0f && angle < 270.0f) {
            n = 1;
        }
        v.x = (__sinf(h->animT * 30.0f / 39.0f) * 2.5f + __sinf(h->animT * 30.0f / 67.0f) * 1.2f) * 0.8f;
        v.y = angle + (__sinf(h->animT * 30.0f / 47.0f) * 2.5f + __sinf(h->animT * 30.0f / 53.0f) * 1.1f) * 0.8f;
        v.z = 0.0f;
        node = &F5_PTR_GET(h->logo, LogoModelInst)->node;
        hal_MtxSetScale(node->local, scale, scale, scale);
        sincos_rotate_buffer_scaled(node->local, v.x);
        rot_matrix_angle_neg_call(node->local, v.y + (n ? 0.0f : 180.0f));
        vec3_add_inplace(node->local, 0.0f, 0.0f, 1.0f);
        if (F5_PTR_SET(F5_PTR_GET(h->logo, LogoModelInst)->node.next, ModelNode, F5_PTR_LOAD(F5_PTR_GET(args->drawList[3], F5Ptr32), ModelNode)) != NULL) {
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(h->logo, LogoModelInst)->node.next, ModelNode)->prev, ModelNode, &F5_PTR_GET(h->logo, LogoModelInst)->node);
        }
        F5_PTR_STORE(F5_PTR_GET(args->drawList[3], F5Ptr32), ModelNode, &F5_PTR_GET(h->logo, LogoModelInst)->node);
        F5_PTR_SET(F5_PTR_GET(h->logo, LogoModelInst)->node.prev, ModelNode, NULL);
        if (F5_PTR_GET(h->logoWnd, LogoWnd) != NULL) {
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(h->logoWnd, LogoWnd)->fn, LogoWndFn)->lights, void, &g_LogoLights);
            v.x = __cosf(h->animT * 30.0f * 1.1f * 3.1415927f / 180.0f) * 0.1f;
            v.y = __sinf(h->animT * 30.0f * 1.3f * 3.1415927f / 180.0f) * 0.1f;
            v.z = __sinf(h->animT * 30.0f * 3.1415927f / 180.0f) * 0.1f - 0.0f;
            Glow_MapCanopy(F5_PTR_GET(F5_PTR_GET(h->logoWnd, LogoWnd)->fn, LogoWndFn), F5_PTR_GET(h->logo, LogoModelInst)->node.local, &v);
        }
        F5_PTR_SET(F5_PTR_GET(args->view, HalView)->lights, void, NULL);
    }
}

void hud_craft_actor_create(void) {
    s32 i;
    s32 cnt = 0;
    for (i = 0; i < 4; i++) {
        if (g_LevelGoalSlots[g_CurrentLevelId][i] != 0) cnt++;
    }
    g_HudNumGoals = cnt;
    g_HudObj = actor_create(&hud_craft_actor_handler, 0, 4, 0x64);
}

void hud_craft_actor_message(void) {
    actor_send_msg(g_HudObj, 0xC, 0);
    hud_craft_radar_clear();
}

void hud_craft_color_set(Rgba *colour, f32 duration) {
    Rgba *col = colour;

    g_WipeColour = *col;
    actor_send_msg(g_HudObj, 5, &duration);
}

void hud_set_cockpit_face_tex(CockpitFace *face, u16 texId, Rgba *colour) {
    s32 id = texId;
    if (id != 0xFFFF) {
        face->texShift = id << 0x10;
        face->flags &= ~0x100;
        face->rgba = *colour;
        return;
    }
    face->flags |= 0x100;
}

f32 hud_craft_player_bit(s32 player) {
    if (g_Players[player].craft.health <= 0.0f) {
        return 0.0f;
    }
    return g_Players[player].craft.health / g_Players[player].craft.maxHealth;
}

s32 hud_craft_name_walk(u8 *dst, u8 *src, s32 variant) {
    u8 *last;
    s32 i;
    u8 saved;

    if (src != NULL) {
        name_table_entry_walk(dst, src);
    }
    last = dst;
    for (i = 0; dst[i] != '\0'; i++) {
        if (dst[i] == '/') {
            last = &dst[i + 1];
        }
    }
    saved = *last;
    *last = (u8)(variant + '0');
    if (drive_entry_kind_lookup(F5_PTR_ADDR(F5_PTR_GET(g_data_drive, void)), dst) != 1) {
        *last = saved;
        return 0;
    }
    return 1;
}

void hud_craft_layer_update_a(HudSprite *spr, f32 scale) {
    spr->scaleX = scale;
    spr->scaleY = scale;
    spr->x = (f32) (spr->x * scale);
    spr->y = (f32) (spr->y * scale);
}

static __inline__ u8 radar_texels(const u8 *rec, s32 i) {
    return (u8)((((((s8)rec[i] + 0x80) << 4) / 0x16) & 0xF0) | (((u32)((s32)rec[i + 2] - 0x80) & 0xFFU) / 0x16U));
}

void Radar_FillColumn(RadarState *r, s32 col) {
    s32 z = r->cellZ - 0x10;
    s32 end = r->cellZ + 0x10;
    s32 max_z = world_hmap.map_height - 1;
    u8 *dst = r->image + (col & 0x1F);
    u16 *cell;
    u8 *tiles;

    if (col < 0) {
        cell = F5_PTR_GET(world_hmap.tile_map, u16);
    } else if (col >= world_hmap.map_width) {
        cell = F5_PTR_GET(world_hmap.tile_map, u16) + (world_hmap.map_width - 1);
    } else {
        cell = F5_PTR_GET(world_hmap.tile_map, u16) + col;
    }

    if (z > 0) {
        if (z <= max_z) {
            cell += z * world_hmap.map_width;
        } else {
            cell += max_z * world_hmap.map_width;
        }
    }

    tiles = F5_PTR_GET(world_hmap.tile_records, u8);
    while (z < end) {
        u8 *rec = tiles + (*cell & 0x1FFF) * 0x1E;
        u8 *p = dst + ((z & 0x1F) << 6);
        p[0] = radar_texels(rec, 5);
        p[0x20] = radar_texels(rec, 0xF);
        z++;
        if (z > 0 && z < max_z) {
            cell += world_hmap.map_width;
        }
    }
}

void hud_craft_radar_init(RadarState *r, s32 row) {
    s32 x = r->cellX - 0x10;
    s32 end = r->cellX + 0x10;
    s32 max_x = world_hmap.map_width - 1;
    u8 *dst = r->image + ((row & 0x1F) << 6);
    u16 *cell;
    u8 *tiles;

    if (row < 0) {
        cell = F5_PTR_GET(world_hmap.tile_map, u16);
    } else if (row < world_hmap.map_height) {
        cell = F5_PTR_GET(world_hmap.tile_map, u16) + row * world_hmap.map_width;
    } else {
        cell = F5_PTR_GET(world_hmap.tile_map, u16) + (world_hmap.map_height - 1) * world_hmap.map_width;
    }

    if (x > 0) {
        if (x <= max_x) {
            cell += x;
        } else {
            cell += max_x;
        }
    }

    tiles = F5_PTR_GET(world_hmap.tile_records, u8);
    while (x < end) {
        u8 *rec = tiles + (*cell & 0x1FFF) * 0x1E;
        u8 *p = dst + (x & 0x1F);
        p[0] = radar_texels(rec, 5);
        p[0x20] = radar_texels(rec, 0xF);
        x++;
        if (x > 0 && x < max_x) {
            cell++;
        }
    }
}

RadarState *hud_craft_radar_assets_init(void *outNode, Mat3x4 **outMtx) {
    RadarState *r;
    s32 i;
    RadarTri *t;
    NamedNode *ckp;

    F5_PTR_SET(g_Radar, RadarState, (r = heap_alloc(sizeof(RadarState), 0)));
    r->cellZ = 0;
    r->cellX = 0;
    for (i = 0; i < 0x20; i++) {
        Radar_FillColumn(r, i);
    }

    r->mat.flags = 1;
    r->mat.alphaMode = 1;
    r->mat.blend = 0;
    r->mat.scaleU = 0.2f;
    r->mat.scaleV = 1.0f;
    strcpy(r->mat.name, "radar_disp");
    F5_PTR_SET(r->tex.mip[0], void, r->image);
    if (g_LoopFlags & 0x200) {
        F5_PTR_SET(r->tex.pal, void, g_RadarPaletteAlt);
    } else {
        F5_PTR_SET(r->tex.pal, void, g_RadarPalette);
    }
    if (g_CurrentLevelId == 0x14) {
        F5_PTR_SET(r->tex.pal, void, g_radar_palette_bonus);
    }
    r->tex.mipCount = 1;
    r->tex.h = 0x40;
    r->tex.w = 0x40;
    r->tex.flags = 0x300;
    F5_PTR_SET(r->tex.name, char, r->mat.name);
    r->material = hal_MaterialCreateAuto(&r->mat, &r->tex, 0);
    r->dirMaterial = tex_load_single("ov/ov_rdir", NULL, 0);

    F5_PTR_SET(r->node.child, struct ModelNode, NULL);
    F5_PTR_SET(r->node.parent, ModelNode, NULL);
    F5_PTR_SET(r->node.prev, ModelNode, NULL);
    F5_PTR_SET(r->node.next, ModelNode, NULL);
    F5_PTR_SET(r->node.objects, void, &r->obj);
    r->node.nodeFlags = 0;

    r->obj.flags = 0x02770000;
    r->obj.numVerts = 0xB;
    F5_PTR_SET(r->obj.prims, HalMesh, &r->mesh);
    F5_PTR_SET(r->obj.prev, void, NULL);
    F5_PTR_SET(r->obj.next, void, NULL);
    F5_PTR_SET(r->obj.src, void, NULL);
    r->obj.lights.i = 0;
    r->obj.fog = 0;
    r->obj.numNorms = 0;
    F5_PTR_SET(r->obj.verts, Vtx3s, r->verts);
    F5_PTR_SET(r->obj.norms, void, NULL);
    node_pending_pair_clear(&r->obj);

    F5_PTR_SET(r->mesh.prev, void, NULL);
    F5_PTR_SET(r->mesh.next, void, NULL);
    F5_PTR_SET(r->mesh.polys, void, r->tris);
    r->mesh.numPolys = 8;

    t = r->tris;
    for (i = 0; i < 0x10; t++, i++) {
        t->flags = 4;
        t->offsets = 0x090C8005;
        t->mat = 0;
        t->flags |= 0x82;
        t->v0 = 10;
        t->v1 = i % 8;
        t->v2 = (i + 1) % 8;
        t->uv0_u = 0x800;
        t->uv0_v = 0x1000;
        t->uv1_u = 0;
        t->uv1_v = 0;
        t->uv2_u = 0x1000;
        t->uv2_v = 0;
        if (i >= 8) {
            t->mat = (u32)r->material << 16;
            t->rgba.r = 0xFF;
            t->rgba.g = 0xFF;
            t->rgba.b = 0xFF;
            t->rgba.a = 0xD2;
        } else {
            t->mat = (u32)r->dirMaterial << 16;
            t->rgba.r = 0xFF;
            t->rgba.g = 0x8F;
            t->rgba.b = 0x20;
            t->rgba.a = 0xFF;
        }
    }

    for (i = 0; i < 8; i++) {
        f32 ang = (f32)i * 3.1415927f * 2.0f / 8.0f - 0.3926991f;
        r->verts[i].x = (s16)(__sinf(ang) * 256.0f);
        r->verts[i].y = (s16)(-__cosf(ang) * 256.0f);
        r->verts[i].z = 0;
    }
    r->verts[10].x = 0;
    r->verts[10].y = 0;
    r->verts[10].z = 0;

    ckp = Cockpit_FindNamed("ckp_ra");
    if (ckp != NULL) {
        Vec3f dv;
        Vec3f avg;
        Vec3f diff;
        Vtx3s last;
        f32 angles[8];
        f32 bestD;
        u32 centre;
        u32 u;
        u32 count;
        HalMesh *mesh;
        u32 *p;

        r->hasCockpitRim = 1;
        avg.x = avg.y = avg.z = 0.0f;
        for (u = 0; u < 9; u++) {
            avg.x += (f32)F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].x;
            avg.y += (f32)F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].y;
            avg.z += (f32)F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].z;
        }
        avg.x /= 9.0f;
        avg.y /= 9.0f;
        avg.z /= 9.0f;

        r->ckpVerts[10].x = F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[0].x;
        r->ckpVerts[10].y = F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[0].y;
        r->ckpVerts[10].z = F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[0].z;
        diff.x = (f32)F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[0].x - avg.x;
        diff.y = (f32)F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[0].y - avg.y;
        diff.z = (f32)F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[0].z - avg.z;
        bestD = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        centre = 0;
        for (u = 1; u < 9; u++) {
            f32 d;
            diff.x = (f32)F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].x - avg.x;
            diff.y = (f32)F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].y - avg.y;
            diff.z = (f32)F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].z - avg.z;
            d = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (d < bestD) {
                bestD = d;
                r->ckpVerts[10].x = F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].x;
                r->ckpVerts[10].y = F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].y;
                r->ckpVerts[10].z = F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].z;
                centre = u;
            }
        }

        count = 0;
        for (u = 0; u < 9; u++) {
            if (u != centre) {
                f32 a;
                u32 at;
                u32 k;
                dv.x = (f32)(F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].x - F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[centre].x);
                dv.y = (f32)(F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u].y - F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[centre].y);
                dv.z = 0.0f;
                hal_VecNormalize(&dv);
                a = math_scalar_util_1(dv.x, -dv.y);
                for (at = 0; at < count; at++) {
                    if (a < angles[at]) {
                        break;
                    }
                }
                for (k = count; k != at; k--) {
                    r->ckpVerts[k] = r->ckpVerts[k - 1];
                    angles[k] = angles[k - 1];
                }
                r->ckpVerts[at] = F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->verts, Vtx3s)[u];
                angles[at] = a;
                count++;
            }
        }

        last = r->ckpVerts[count - 1];
        for (u = count - 1; u != 0; u--) {
            r->ckpVerts[u] = r->ckpVerts[u - 1];
        }
        r->ckpVerts[0] = last;

        mesh = F5_PTR_GET(F5_PTR_GET(ckp->obj, HalObj)->prims, HalMesh);
        p = F5_PTR_GET(mesh->polys, u32);
        for (u = 0; u < mesh->numPolys; u++) {
            *p |= 0x100;
            p = (u32 *)((u8 *)p + ((p[1] & 0x3F000000) >> 0x16));
        }
    } else {
        r->hasCockpitRim = 0;
    }

    F5_PTR_STORE(outNode, void, &r->node);
    *outMtx = &r->screenMtx;
    hal_MtxSetScale(&r->screenMtx, 0.2f, 0.2f, 0.2f);
    vec3_add_inplace(&r->screenMtx, 0.0f, -0.25f, 1.0f);
    r->numBlips = 0;
    r->marker = -1;
    r->markerFade = 2.0f;
    return r;
}

void hud_craft_radar_rotate(RadarState *radar, Vec3f *pos, f32 fwdX, f32 fwdZ, f32 alpha) {
    f32 fx;
    s32 cx;
    s32 cz;
    f32 s;
    f32 c;
    s16 px;
    s16 pz;
    s32 i;
    RadarTri *tris = &radar->tris[8];

    fx = pos->x * 0.5f;
    fx = 2.0f * (fx - (f32)(s32)fx);
    cx = (((u32)(fx * 4096.0f * 0.015625f) + ((s16)(radar->cellX % 32) << 7)) & 0xFFF) | 0x1000;

    fx = pos->z * 0.5f;
    fx = 2.0f * (fx - (f32)(s32)fx);
    cz = (((u32)(fx * 4096.0f * 0.015625f) + ((s16)(radar->cellZ % 32) << 7)) & 0xFFF) | 0x1000;

    s = __sinf(-0.3926991f);
    c = __cosf(-0.3926991f);
    px = (u32)((f32)cx + (s * fwdZ + c * fwdX) * 0.45f * 4096.0f);
    pz = (u32)((f32)cz - (-(c * fwdZ - s * fwdX) * 0.45f * 4096.0f));

    for (i = 0; i < 8; i++, tris++) {
        f32 ang;
        u32 nx;
        u32 nz;
        tris->uv0_u = cx;
        tris->uv0_v = cz;
        tris->uv1_u = px;
        tris->uv1_v = pz;
        ang = (2.0f * ((f32)(i + 1) * 3.1415927f) * 0.125f) - 0.3926991f;
        s = __sinf(ang);
        c = __cosf(ang);
        nx = (u32)((f32)cx + (s * fwdZ + c * fwdX) * 0.45f * 4096.0f);
        px = nx;
        tris->uv2_u = nx;
        nz = (u32)((f32)cz - (-(c * fwdZ - s * fwdX) * 0.45f * 4096.0f));
        pz = nz;
        tris->uv2_v = nz;
        { u8 a = (u8)(u32)(alpha * 210.0f); tris->rgba.a = a; }
    }
}

void hud_craft_radar_blips_update(RadarState *r, Vec3f *player) {
    s32 minX = (s32)((player->x / 2.0f) * 2.0f - 28.8f);
    s32 maxX = (s32)((player->x / 2.0f) * 2.0f + 28.8f);
    s32 minZ = (s32)((player->z / 2.0f) * 2.0f - 28.8f);
    s32 maxZ = (s32)((player->z / 2.0f) * 2.0f + 28.8f);
    s32 i = 0;
    s32 n = 0;

    for (; g_RadarLists[i] != 0xFF && n < 0x40; i += 2) {
        u8 colour = g_RadarLists[i + 1];
        s32 it[2];
        s16 near = 0;
        u16 id;

        for (id = actor_list_iter_begin(g_ObjListIds[g_RadarLists[i]], it); id != 0xFFFF; id = List_Next(it)) {
            GameObj *o = Obj_Get(id);
            Vec3f *pos;
            s32 x;
            s32 z;
            u16 ofs;

            if (o == NULL) {
                continue;
            }
            pos = F5_PTR_GET(o->frame, Vec3f);
            if (pos == NULL) {
                continue;
            }
            x = (s32)((pos->x / 2.0f) * 2.0f - 1.0f);
            z = (s32)((pos->z / 2.0f) * 2.0f - 1.0f);
            if (x <= minX || x >= maxX || z <= minZ || z >= maxZ) {
                continue;
            }
            ofs = (u16)(((x & 0x3F) >> 1) + ((z & 0x3F) << 5));
            r->blips[n].ofs = ofs;
            r->blips[n].saved[0] = r->image[ofs];
            r->blips[n].saved[1] = r->image[(ofs + 1) & 0x7FF];
            r->blips[n].saved[2] = r->image[(ofs + 0x20) & 0x7FF];
            r->blips[n].saved[3] = r->image[(ofs + 0x21) & 0x7FF];
            if (colour == 0xE) {
                if (x & 1) {
                    r->image[ofs] = (r->image[ofs] & 0xF0) | colour;
                } else {
                    r->image[ofs] = (r->image[ofs] & 0x0F) | (u8)(colour << 4);
                }
            } else if (x & 1) {
                r->image[ofs] = (r->image[ofs] & 0xF0) | colour;
                ofs = (ofs + 1) & 0x7FF;
                r->image[ofs] = (r->image[ofs] & 0x0F) | (u8)(colour << 4);
                ofs = (ofs + 0x1F) & 0x7FF;
                r->image[ofs] = (r->image[ofs] & 0xF0) | colour;
                ofs = (ofs + 1) & 0x7FF;
                r->image[ofs] = (r->image[ofs] & 0x0F) | (u8)(colour << 4);
            } else {
                r->image[ofs] = colour | (u8)(colour << 4);
                r->image[(ofs + 0x20) & 0x7FF] = colour | (u8)(colour << 4);
            }
            n++;
            if (n >= 0x40) {
                break;
            }
            if ((pos->x - player->x) * (pos->x - player->x) +
                (pos->z - player->z) * (pos->z - player->z) < g_RadarNearDist * g_RadarNearDist) {
                near++;
            }
        }
        g_RadarNearCounts[i >> 1] = near;
    }
    r->numBlips = n;
}

void hud_craft_radar_object_update(RadarState *r, Vec3f *pos, Vec3f *fwd, f32 alpha) {
    s32 best = -1;
    f32 bestD;
    f32 d;
    s32 i;
    Vec3f diff;

    for (i = 0; i < g_RadarMarkerCount; i++) {
        MarkerActor *a = F5_PTR_GET(g_RadarMarkers[i], MarkerActor);
        s32 active = 1;

        if (a->flagOn > 0) {
            if (!g_ScriptFlags[a->flagOn - 1]) {
                active = 0;
            }
        }
        if (a->cntOn > 0) {
            if (g_GameCounters[a->cntOn - 1] < a->cntOnVal) {
                active = 0;
            }
        }
        if (a->flagOff > 0) {
            if (g_ScriptFlags[a->flagOff - 1]) {
                active = 0;
            }
        }
        if (a->cntOff > 0) {
            if (g_GameCounters[a->cntOff - 1] >= a->cntOffVal) {
                active = 0;
            }
        }

        if (active) {
            LevelActor *link = F5_PTR_GET(a->link, LevelActor);
            if (link != NULL) {
                if (link->objId != 0xFFFF) {
                    Vec3f *f = Obj_GetFrame(link->objId);
                    if (f != NULL) {
                        a->pos = *f;
                    } else {
                        a->pos = link->pos;
                    }
                } else {
                    a->pos = link->pos;
                }
            }
            diff.x = a->pos.x - pos->x;
            diff.z = a->pos.z - pos->z;
            d = diff.x * diff.x + diff.z * diff.z;
            if (best < 0 || d < bestD) {
                best = i;
                bestD = d;
            }
        } else if (i == r->marker) {
            r->marker = -1;
        }
    }

    if (r->marker >= 0 && best != r->marker) {
        diff.x = F5_PTR_GET(g_RadarMarkers[r->marker], MarkerActor)->pos.x - pos->x;
        diff.z = F5_PTR_GET(g_RadarMarkers[r->marker], MarkerActor)->pos.z - pos->z;
        d = diff.x * diff.x + diff.z * diff.z;
        d *= 1.5625f;
        if (best >= 0 && bestD < d) {
            r->marker = best;
            r->markerFade = 0.0f;
        }
    } else if (r->marker < 0 || best < 0) {
        r->marker = best;
        r->markerFade = 0.0f;
    } else {
        goto have_marker;
    }
    if (r->marker < 0) {
        r->markerAlpha = 0.0f;
        return;
    }
have_marker:

    diff.x = F5_PTR_GET(g_RadarMarkers[r->marker], MarkerActor)->pos.x - pos->x;
    diff.z = F5_PTR_GET(g_RadarMarkers[r->marker], MarkerActor)->pos.z - pos->z;
    d = sqrtf(diff.x * diff.x + diff.z * diff.z);
    if (d > 8.0f) {
        if (d > 20.0f) {
            d = 20.0f;
        }
        d = 1.0f - (d - 8.0f) / 12.0f;
        r->markerAngle = math_scalar_util_1(diff.x, diff.z) * 57.29578f;
        r->markerSpread = 145.0f * d + 15.0f;
        r->markerAlpha = (1.0f - d) * alpha;
    } else {
        r->markerAlpha = 0.0f;
    }
}

void hud_craft_shield_update(RadarState *hud, void *frame, f32 fwdX, f32 fwdZ) {
    Color4 col;
    RadarTri *tri = &hud->tris[7];
    Vtx3s *verts = F5_PTR_GET(hud->obj.verts, Vtx3s);
    s32 count = 0;

    if (hud->markerAlpha > 0.0f) {
        f32 view_ang;
        f32 a0;
        f32 a1;
        f32 u_acc;
        f32 s0;
        f32 s1;
        f32 span;

        if (hud->markerFade < 1.0f) {
            view_ang = (__sinf(2.0f * (hud->markerFade * 3.0f) * 3.1415927f - 1.5707964f) + 1.0f) * 0.5f;
            col.r = (u8)(view_ang * 0.0f + 255.0f);
            col.g = (u8)(view_ang * 77.0f + 143.0f);
            col.b = (u8)(view_ang * 188.0f + 32.0f);
            view_ang = hud->markerFade / (1.0f / 3.0f);
            if (view_ang < 1.0f) {
                col.a = (u8)(view_ang * 255.0f);
            } else {
                col.a = 0xFF;
            }
        } else {
            col.r = 0xFF;
            col.g = 0x8F;
            col.b = 0x20;
            col.a = 0xFF;
        }
        col.a = (u8)((f32)col.a * hud->markerAlpha);

        if (fwdZ > 0.0f) {
            view_ang = math_scalar_util(fwdX);
        } else {
            view_ang = 3.1415927f - math_scalar_util(fwdX);
        }
        a0 = float_fmod_wrap((hud->markerAngle - hud->markerSpread) * 0.017453292f + 12.566371f - view_ang, 6.2831855f);
        a1 = float_fmod_wrap((hud->markerAngle + hud->markerSpread) * 0.017453292f + 12.566371f - view_ang, 6.2831855f);
        if (a1 < a0) {
            a1 += 6.2831855f;
        }
        a0 = a0 / 0.7853982f;
        a1 = a1 / 0.7853982f;
        u_acc = 0.0f;
        span = a1 - a0;
        while (a0 < a1) {
            f32 frac = a0 + 0.5f;
            s32 i0;
            frac = frac - (f32)(s32)frac;
            i0 = (s32)(a0 + 0.5f) % 8;

            tri->v1 = i0;
            tri->v2 = (i0 + 1) % 8;
            if (count == 0) {
                verts[8].x = (s16)((f32)verts[i0].x + (f32)(verts[(i0 + 1) % 8].x - verts[i0].x) * frac);
                verts[8].y = (s16)((f32)verts[i0].y + (f32)(verts[(i0 + 1) % 8].y - verts[i0].y) * frac);
                verts[8].z = (s16)((f32)verts[i0].z + (f32)(verts[(i0 + 1) % 8].z - verts[i0].z) * frac);
                tri->v1 = 8;
            }
                tri->uv1_u = (u16)((u_acc / span) * 4096.0f);
                u_acc += 1.0f - frac;
                if (u_acc > span) {
                    u_acc = span;
                }
                tri->uv2_u = (u16)((u_acc / span) * 4096.0f);
                a0 += 1.0f - frac;
                if (a0 > a1) {
                    frac = a1 + 0.5f;
                    frac = frac - (f32)(s32)frac;
                    verts[9].x = (s16)((f32)verts[i0].x + (f32)(verts[(i0 + 1) % 8].x - verts[i0].x) * frac);
                    verts[9].y = (s16)((f32)verts[i0].y + (f32)(verts[(i0 + 1) % 8].y - verts[i0].y) * frac);
                    verts[9].z = (s16)((f32)verts[i0].z + (f32)(verts[(i0 + 1) % 8].z - verts[i0].z) * frac);
                    a0 = a1;
                    tri->v2 = 9;
                }
            tri->rgba = col;
            tri--;
            count++;
            if (count >= 8) {
                break;
            }
        }
    }
    F5_PTR_SET(hud->mesh.polys, void, tri + 1);
    hud->mesh.numPolys = count + 8;
}

void hud_craft_radar_reset(RadarState *r) {
    ObjFrame *f = Player_GetFrame2(0);
    s32 i;
    s32 cx;
    s32 cz;
    f32 len;
    f32 alpha;

    for (i = r->numBlips - 1; i >= 0; i--) {
        u16 ofs = r->blips[i].ofs;
        r->image[ofs] = r->blips[i].saved[0];
        r->image[(ofs + 1) & 0x7FF] = r->blips[i].saved[1];
        r->image[(ofs + 0x20) & 0x7FF] = r->blips[i].saved[2];
        r->image[(ofs + 0x21) & 0x7FF] = r->blips[i].saved[3];
    }
    r->numBlips = 0;

    cx = (s32)(f->pos.x / 2.0f);
    cz = (s32)(f->pos.z / 2.0f);
    if (cx != r->cellX || cz != r->cellZ) {
        if (cz < r->cellZ) {
            hud_craft_radar_init(r, r->cellZ - 0x10);
            r->cellZ--;
        } else if (cz > r->cellZ) {
            hud_craft_radar_init(r, r->cellZ + 0x10);
            r->cellZ++;
        }
        if (cx < r->cellX) {
            Radar_FillColumn(r, r->cellX - 0x10);
            r->cellX--;
        } else if (cx > r->cellX) {
            Radar_FillColumn(r, r->cellX + 0x10);
            r->cellX++;
        }
    }

    len = sqrtf(f->fwd.x * f->fwd.x + f->fwd.z * f->fwd.z);
    if (F5_PTR_GET(g_ViewCamera, CamMode)->mode != 3 || !(g_GameInfo.info.cheatFlags & 0x10) || !r->hasCockpitRim) {
        F5_PTR_SET(r->obj.verts, Vtx3s, r->verts);
        *(Mat3x4 *)r->node.local = r->screenMtx;
        alpha = g_HudAlpha;
    } else {
        Cockpit_GetMatrix(r->node.local);
        F5_PTR_SET(r->obj.verts, Vtx3s, r->ckpVerts);
        if ((g_GameInfo.info.cheatFlags & 0x10) && !(g_PlayerStatusFlags & 0x100) &&
            Cockpit_GetHideTimer() == 0.0f &&
            (!Secondary_IsType4Active() || !Secondary_GetAmmo())) {
            alpha = 1.0f;
        } else {
            alpha = 0.0f;
        }
    }

    hud_craft_radar_rotate(r, &f->pos, f->fwd.x / len, f->fwd.z / len, alpha);
    hud_craft_radar_object_update(r, &f->pos, &f->fwd, alpha);
    hud_craft_shield_update(r, f, f->fwd.x / len, f->fwd.z / len);
    hud_craft_radar_blips_update(r, &f->pos);
    hal_MaterialReload(r->material, &r->mat, &r->tex, 0);
}

u16 hud_craft_radar_flags_a(s32 listId) {
    s32 i;

    for (i = 0; g_RadarLists[i] != 0xFF; i += 2) {
        if (g_RadarLists[i] == listId) {
            break;
        }
    }
    if (g_RadarLists[i] != 0xFF) {
        return g_RadarNearCounts[i >> 1];
    }
    return 0;
}

void hud_craft_script_a(void) {
    g_RadarMarkerCount = 0;
}

void hud_craft_script_b(MarkerActor *marker) {
    u8 *off;
    LevelActor *res;
    u16 cnt;
    u8 *p;

    cnt = (u16)g_RadarMarkerCount;
    if (g_RadarMarkerCount < 0x20) {
        F5_PTR_SET(g_RadarMarkers[g_RadarMarkerCount], MarkerActor, marker);
        off = (u8 *)F5_PTR_GET(marker->link, LevelActor);
        g_RadarMarkerCount = cnt + 1;
        if (off != NULL) {
            p = off + (ulong)marker;
            if (*p == '-') {
                F5_PTR_SET(marker->link, LevelActor, NULL);
            } else {
                res = Actor_Find(p);
                if (res != NULL) {
                    F5_PTR_SET(marker->link, LevelActor, res);
                } else {
                    F5_PTR_SET(marker->link, LevelActor, NULL);
                }
            }
        }
    }
}

void hud_craft_radar_clear(void) {
    RadarState *r;
    s32 col;
    Vec3f *pos;

    r = F5_PTR_GET(g_Radar, RadarState);
    pos = (Vec3f *)Player_GetFrame(0);
    r->cellX = (s16) (s32) (pos->x * 0.5f);
    col = -0x10;
    r->cellZ = (s16) (s32) (pos->z * 0.5f);
    do {
        Radar_FillColumn(r, r->cellX + col);
        col += 1;
    } while (col < 0x10);
    r->numBlips = 0;
    hal_MaterialReload(r->material, &r->mat, &r->tex, 0);
    r->marker = -1;
    r->markerFade = 0.0f;
}

void hud_craft_radar_emit_update(RadarState *radar, f32 dt) {
    f32 fade;

    fade = radar->markerFade;
    if (fade < 1.0f) {
        radar->markerFade = (f32) (fade + dt);
    }
}

u8 hud_craft_radar_flags_b(RadarState *radar) {
    return (u8)radar->hasCockpitRim;
}
