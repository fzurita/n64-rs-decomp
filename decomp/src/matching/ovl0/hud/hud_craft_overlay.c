/* Merged Pure-C TU: ovl0/hud/hud_craft_overlay (28 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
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

typedef struct { u8 pad0[0xCC]; f32 fCC; u8 pad1[0x2A0 - 0xD0]; } CraftB0;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} Vert8;
typedef struct {
    u8 pad0[8];
    void *f8;
} SubObj;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x20 - 0x10];
    SubObj *sub;
    Vert8 *verts;
} MeshObj;
typedef struct {
    MeshObj *mesh;
} Holder;
typedef struct {
    u8 pad0[0x20];
    u32 f20;
    u32 f24;
    u32 f28;
    s16 c0;
    s16 c1;
    s16 c2;
    s16 c3;
    s16 uv[8];
} QuadInfo;
typedef struct {
    u8 c[4];
} Rgba;
typedef struct HudSprite {
    struct HudSprite *next;
    struct HudSprite *prev;
    u16 cols;
    s16 rows;
    u16 *tiles;
    s16 (*positions)[2];
    s32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
    Rgba rgba;
} HudSprite;
typedef struct {
    u8 pad0[0x20];
    s32 flags;
    u32 offsets;
    u32 texShift;
    u8 pad2C[0x18];
    Rgba rgba;
} CockpitFace;
typedef struct DrawNode {
    struct DrawNode *next;
    struct DrawNode *prev;
} DrawNode;
typedef struct {
    u32 root;
    void *lights;
    HudSprite *bitmaps;
    u32 backBitmaps;
    s32 width;
    s32 height;
} HalView;
typedef struct {
    HalView *view;
    void *drawListWorld;
    void *drawListFx;
    DrawNode **drawListCockpit;
    DrawNode **drawListScreen;
} DrawMsgArgs;
typedef struct {
    u32 handler;
    void *data;
} GameObj;
typedef struct {
    u8 pad0[4];
    u16 mode;
} Camera;
typedef struct {
    u16 radarTex[4];
    u16 playerIdTex;
    u16 padA[2];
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
    u16 pad22A;
    DrawNode *radarNode;
    void *radar;
    s32 player;
    f32 pulse;
    f32 flash;
    f32 lastHealth;
    f32 healthFlash;
    f32 wipeRate;
    f32 wipe;
    void *logo;
    void *logoWnd;
    u8 menuState;
    u8 pad259[0xB2B];
    CockpitFace faces[7];
    u8 hasCockpit;
    u8 secIcon;
    u8 secLevel;
    u8 wipeRand;
} Hud;
typedef struct {
    s8 lives;
    u8 pad1;
    u8 profileSecondary;
} GoalState;
typedef struct {
    u8 pad0[0xC];
    s32 playerCtrlFlags[1];
    s32 flags;
    u8 pad14[0x1C];
    s32 level;
} GameInfo;
typedef struct {
    u16 buttons;
    u8 f2;
    u8 f3;
    u16 f4;
} PadState;
typedef struct {
    u16 flags;
    s16 label;
    s16 param;
} MenuItem;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vtx3s;
typedef struct {
    u8 pad0[0x234];
    s32 player;
    u8 pad238[0x20];
    u8 state;
    u8 pad259[3];
    f32 fade;
    f32 spin;
    u8 pad264[0x7BC - 0x264];
    u16 saved_snd[4];
    u8 hint_idx;
    u8 active_hint;
    u8 pad7C6[0xC78 - 0x7C6];
    void *node_next;
    void *node_prev;
    void *node_parent;
    void *node_child;
    void *node_obj;
    s32 node_unk14;
    u8 padC90[4];
    f32 node_mtx[12];
    void *obj_next;
    void *obj_prev;
    void *obj_src;
    s32 obj_flags;
    s32 obj_fog;
    s32 obj_num_verts;
    s32 obj_num_norms;
    f32 obj_lights;
    void *obj_prims;
    void *obj_verts;
    void *obj_norms;
    u8 padCF0[0x30];
    void *mesh_next;
    void *mesh_prev;
    void *mesh_polys;
    s32 mesh_num_polys;
    s32 poly_flags;
    s32 poly_off;
    s32 poly_pad;
    s16 poly_v0;
    s16 poly_v1;
    s16 poly_v2;
    s16 poly_v3;
    u8 poly_rgba[4];
    Vtx3s verts[4];
    s16 sel;
    u8 menu_id;
    u8 btn_lock;
    u8 save_timer;
    u8 padD6D[3];
    f32 blink_t;
    f32 anim_t;
    f32 repeat_t;
    f32 repeat_t2;
    f32 hint_t;
} PauseMenu;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
} MissionProg;
typedef struct {
    u8 pad0[0xC];
    u32 ctrlFlags[1];
    u32 optFlags;
    u8 pad14[0xC];
    u8 vol[3];
} SaveOpts;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjFrame;
typedef struct {
    f32 m[12];
} Matrix3x4;
typedef struct {
    u16 flags;
    s16 text;
    s16 arg;
} HudMenuItem;
typedef struct HudMenuSprite {
    struct HudMenuSprite *next;
    struct HudMenuSprite *prev;
    u16 cols;
    s16 rows;
    u16 *tiles;
    s16 (*positions)[2];
    s32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} HudMenuSprite;
typedef struct {
    u32 root;
    void *lights;
    HudMenuSprite *bitmaps;
    u32 backBitmaps;
    u32 width;
    s32 height;
    u8 pad18[0xC];
    f32 zNear;
} HudMenuView;
typedef struct HudMenuNode {
    struct HudMenuNode *next;
    struct HudMenuNode *prev;
    u8 pad8[0x14];
    Matrix3x4 local;
} HudMenuNode;
typedef struct {
    u8 pad0[0xC];
    HudMenuNode node;
} LogoModelInst;
typedef struct {
    u8 pad0[0x10];
    void *lights;
} LogoWndFn;
typedef struct {
    LogoWndFn *fn;
} LogoWnd;
typedef struct {
    HudMenuView *view;
    void *drawListWorld;
    void *drawListFx;
    HudMenuNode **drawListCockpit;
    HudMenuNode **drawListScreen;
} HudMenuDrawArgs;
typedef struct {
    u8 pad0[0xC];
    s32 playerCtrlFlags[1];
    s32 flags;
    u8 pad14[0xC];
    u8 volume[3];
} HudMenuGameInfo;
typedef struct {
    u8 pad0[0x28];
    Matrix3x4 view;
} HudMenuCamera;
typedef struct {
    u32 active;
    HudMenuCamera *cam0;
} Viewport;
typedef struct {
    u8 pad0[0x70];
    Vec3f dir;
} LogoLights;
typedef struct {
    u8 pad0[0x38];
    u16 wipeTex[1];
    u8 pad3A[0x1FA];
    s32 player;
    u8 pad238[0x18];
    LogoModelInst *logo;
    LogoWnd *logoWnd;
    u8 menuState;
    u8 pad259[3];
    f32 menuFade;
    f32 logoSpin;
    HudMenuSprite menuSpr[16];
    u16 menuTex[304];
    u8 pad7C4;
    u8 speakingGoal;
    s16 menuPos[300][2];
    u8 padC76[2];
    HudMenuNode menuNode;
    u8 padCC4[0x83];
    u8 menuRgba3;
    u8 padD48[0x20];
    s16 cursor;
    u8 menuId;
    u8 padD6B[5];
    f32 blink;
    f32 time;
} HudMenuState;
typedef struct {
    u8 pad0[5];
    u8 goalsDone;
    u8 goalsHidden;
} HudMenuGoalState;
typedef struct { u8 c[4]; } Name4;
typedef struct {
    u8 pad0[0xC4];
    f32 cur;
    f32 max;
    u8 padCC[0x2A0 - 0xCC];
} CraftSlot;
typedef struct {
    u8 image[0x85C];
    s16 cell_x;
    s16 cell_z;
} Radar;
typedef struct {
    u16 *tile_map;
    u8 *tile_records;
    u8 pad8[0x38 - 8];
    u16 map_width;
    u16 map_height;
} WorldMap;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    void *next;
    void *prev;
    u32 *polys;
    u32 numPolys;
} HalMesh;
typedef struct {
    void *next;
    void *prev;
    void *src;
    s32 flags;
    s32 fog;
    s32 numVerts;
    s32 numNorms;
    s32 lights;
    HalMesh *prims;
    Vtx3s *verts;
    void *norms;
} HalObj;
typedef struct {
    HalObj *obj;
} NamedNode;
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
    u8 rgba[4];
} RadarTri;
typedef struct {
    u8 image[0x800];
    s16 mat_flags;
    s16 mat_pad2;
    f32 mat_scaleU;
    f32 mat_scaleV;
    s32 mat_unk0C;
    s8 mat_unk10;
    s8 mat_pad11[3];
    char mat_name[0x10];
    void *tex_mip0;
    u8 tex_pad[0x1C];
    void *tex_pal;
    char *tex_name;
    s16 tex_w;
    s16 tex_h;
    s8 tex_mipCount;
    s8 tex_pad51;
    s16 tex_flags;
    u8 tex_pad54[4];
    u16 material;
    u16 dirMaterial;
    s16 cellX;
    s16 cellZ;
    Mat3x4 screenMtx;
    void *node_next;
    void *node_prev;
    void *node_parent;
    void *node_children;
    HalObj *node_objects;
    s32 node_unk14;
    u8 node_pad[0x34];
    HalObj obj;
    u8 obj_pad[0x30];
    HalMesh mesh;
    Vtx3s verts[11];
    Vtx3s ckpVerts[11];
    RadarTri tris[16];
    u8 blips[0x180];
    s16 numBlips;
    u8 padDBA[0xE];
    s16 marker;
    u16 padDCA;
    f32 markerFade;
    s8 hasCockpitRim;
    u8 padDD1[3];
} RadarState;
typedef struct {
    u8 pad0[0x14];
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    u8 pad20[3];
    u8 alpha;
} RadarRimTri;
typedef struct {
    u8 pad0[0x85C];
    s16 tile_x;
    s16 tile_z;
    u8 pad860[0xB18 - 0x860];
    RadarRimTri tris[8];
} RadarObj;
typedef struct {
    u8 pad0[8];
    Vec3f *pos;
} RadarTargetObj;
typedef struct {
    u16 ofs;
    u8 saved[4];
} RadarBlip;
typedef struct {
    u8 image[0x800];
    u8 pad800[0x438];
    RadarBlip blips[0x40];
    u16 numBlips;
} RadarBlipState;
typedef struct {
    u8 pad0[6];
    u16 objId;
    u8 pad8[8];
    Vec3f pos;
} LevelActor;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    u8 pad1C[0x10];
    LevelActor *link;
    s32 flagOn;
    s32 cntOn;
    s32 cntOnVal;
    s32 flagOff;
    s32 cntOff;
    s32 cntOffVal;
} MarkerActor;
typedef struct {
    u8 pad0[0xDBC];
    f32 markerAngle;
    f32 markerSpread;
    f32 markerAlpha;
    s16 marker;
    u16 padDCA;
    f32 markerFade;
} RadarMarkerState;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    u8 pad0[0xE];
    s16 v0;
    s16 v1;
    u8 pad12[6];
    u16 u0;
    u16 pad1A;
    u16 u1;
    u16 pad1E;
    Color4 col;
} RadarArrowTri;
typedef struct {
    u8 pad0[0x900];
    Vtx3s *verts;
    u8 pad904[0x3C];
    RadarArrowTri *tri_ptr;
    s32 tri_cnt;
    u8 pad948[0xAF4 - 0x948];
    RadarArrowTri tri_base;
    u8 padB18[0xDBC - 0xB18];
    f32 angle_center;
    f32 angle_half;
    f32 alpha;
    u8 padDC8[4];
    f32 flash_t;
} HudData;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
} RadarPlayerFrame;
typedef struct {
    u8 image[0x800];
    u8 matTmpl[0x24];
    u8 tex[0x34];
    u16 material;
    u16 pad85A;
    s16 cellX;
    s16 cellZ;
    Mat3x4 screenMtx;
    u8 pad890[0x1C];
    Mat3x4 localMtx;
    u8 pad8DC[0x24];
    void *verts_ptr;
    u8 pad904[0x44];
    u8 verts[0x58];
    u8 ckpVerts[0x298];
    RadarBlip blips[0x40];
    u16 numBlips;
    u8 padDBA[0x16];
    u8 hasCockpitRim;
} RadarResetState;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
} CtrlInfo;

extern s32 g_HudHealthPal;
extern s32 g_hud_health_pal_steps;
extern s32 g_hud_health_pal_critical;
extern u8 g_ProfileSecondary;
extern s32 g_PlayerCtrlFlags;
extern f32 g_HudAlpha;
extern s16 g_HudVariant;
extern const char *g_hud_craft_icon_names[];
extern const char *g_hud_sec_icon_names[];
extern Rgba g_HudSecColour[];
extern Rgba g_HudSecLvColour[];
extern u16 g_ObjListHud[1];
extern Camera *g_ViewCamera;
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

extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern void heap_free(void *);
extern u16 Subtitles_LayoutWidth(void);
extern u16 Subtitles_LayoutHeight(void);
extern void tex_load_pack(const u8 *, s32, u16 *, s32, s32);
extern s32 Player_GetCraftType(s32);
extern void tex_load_strip_frames(const u8 *, const char *, s32, u16 *, s32, s32);
extern void hob_model_load(const char *, s32, s32, s32);
extern void *hob_inst_create(const char *);
extern void Model_SetDrawFlags(void *, s32, u32, u32);
extern void *hob_inst_find_tag_by_name(void *, const char *);
extern void actor_list_add(u16, GameObj *);
extern s16 Rand_Next(void);
extern void hob_inst_destroy(void *);
extern u8 Secondary_GetAmmo(void);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void speech_queue_front(s32, s32, f32, s32);
extern s32 speech_get_current_remaining(s32);
extern void save_options_commit(void);
extern void audio_options_apply(void);
extern void sndVolume(s32, s32, s32);
extern void sndFXStart(s32, s32, s32);
extern void sndFXAssignVolGroup2FXId(s32, s32);
extern void Font_Layout(u16, HudMenuSprite *, s32, const void *, s32, s32);
extern const char *string_table_get(s32);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Matrix3x4 *);
extern void pose_to_mtx34_scaled(Matrix3x4 *, ObjFrame *, f32);
extern void c_memcpy(void *, void *, s32);
extern void sincos_rotate_buffer_scaled(Matrix3x4 *, f32);
extern void rot_matrix_angle_neg_call(Matrix3x4 *, f32);
extern void Glow_MapCanopy(LogoWndFn *, Matrix3x4 *, Vec3f *);
extern u16 actor_create(void *, s32, s32, s32);
extern char *strcpy(char *, const char *);
extern f32 math_scalar_util_1(f32, f32);
extern u16 hal_MaterialCreateAuto(void *, void *, s32);
extern u16 actor_list_iter_begin(u16, void *);
extern u16 List_Next(void *);
extern RadarTargetObj *Obj_Get(u16);
extern Vec3f *Obj_GetFrame(u16);
extern f32 math_scalar_util(f32);
extern f32 float_fmod_wrap(f32, f32);
extern RadarPlayerFrame *Player_GetFrame2(s32);
extern f32 Cockpit_GetHideTimer(void);
extern void Cockpit_GetMatrix(Mat3x4 *);
extern u8 Secondary_IsType4Active(void);
extern s32 Actor_Find(u8 *);
extern s32 Player_GetFrame();
void hud_craft_pause_init(PauseMenu *arg0, f32 arg1);
void hud_craft_pause_render(HudMenuDrawArgs *args, HudMenuState *h);
f32 hud_craft_player_bit(s32 arg0);
RadarState *hud_craft_radar_assets_init(void **arg0, Mat3x4 **arg1);
void hud_craft_radar_reset(RadarResetState *r);
void hud_craft_radar_clear(void);
void hud_craft_radar_emit_update(void *arg0, f32 arg1);
u8 hud_craft_radar_flags_b(void *arg0);

void hud_craft_gauge_update(void *arg0, f32 arg1) {
    extern CraftB0 g_Players[];

    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f12;
    f32 temp_f2;
    f32 var_f20;
    s32 *var_a1;
    s32 temp_f8;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_4;
    s32 var_v1_5;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 temp_v1_6;
    u8 temp_v1_7;
    u8 temp_v1_8;
    u8 temp_v1_9;

    temp_f0 = hud_craft_player_bit((*(s32 *)((s8 *)(arg0) + (0x234))));
    if (temp_f0 < 0.25f) {
        var_f20 = (0.25f - temp_f0) * 4.0f;
        var_a1 = &g_hud_health_pal_critical;
    } else {
        temp_f2 = g_Players[*(s32 *)((s8 *)(arg0) + (0x234))].fCC;
        if (temp_f2 > 0.0f) {
            var_a1 = &g_HudHealthPal;
            (*(f32 *)((s8 *)(arg0) + (0x240))) = temp_f0;
            var_f20 = 1.0f - temp_f2;
        } else {
            var_f20 = (1.0f - temp_f0) * 4.0f;
            temp_f8 = (s32) var_f20;
            var_a1 = (s32 *)((unsigned char *)&g_hud_health_pal_steps + (temp_f8 * 8));
            var_f20 = var_f20 - (f32) temp_f8;
        }
    }
    if (temp_f0 < (*(f32 *)((s8 *)(arg0) + (0x240)))) {
        (*(f32 *)((s8 *)(arg0) + (0x23C))) = 1.0f;
    }
    (*(f32 *)((s8 *)(arg0) + (0x240))) = temp_f0;
    temp_v1 = (*(u8 *)(var_a1));
    temp_f0_2 = (f32) (s32) temp_v1 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (8))) - temp_v1) * var_f20);
    (*(u8 *)((s8 *)(arg0) + (0x20C))) = (u8) (u32) temp_f0_2;
    temp_v1_2 = (*(u8 *)((s8 *)(var_a1) + (1)));
    temp_f0_3 = (f32) (s32) temp_v1_2 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (9))) - temp_v1_2) * var_f20);
    (*(u8 *)((s8 *)(arg0) + (0x20D))) = (u8) (u32) temp_f0_3;
    temp_v1_3 = (*(u8 *)((s8 *)(var_a1) + (2)));
    temp_f0_4 = (f32) (s32) temp_v1_3 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (0xA))) - temp_v1_3) * var_f20);
    var_v1 = (u32) temp_f0_4;
    (*(u8 *)((s8 *)(arg0) + (0x20E))) = (u8) var_v1;
    (*(u8 *)((s8 *)(arg0) + (0x20F))) = 0xB9U;
    temp_v1_4 = (*(u8 *)((s8 *)(var_a1) + (4)));
    temp_f0_5 = (f32) (s32) temp_v1_4 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (0xC))) - temp_v1_4) * var_f20);
    (*(s8 *)((s8 *)(arg0) + (0x210))) = (s8) (u32) temp_f0_5;
    temp_v1_5 = (*(u8 *)((s8 *)(var_a1) + (5)));
    temp_f0_6 = (f32) (s32) temp_v1_5 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (0xD))) - temp_v1_5) * var_f20);
    (*(s8 *)((s8 *)(arg0) + (0x211))) = (s8) (u32) temp_f0_6;
    temp_v1_6 = (*(u8 *)((s8 *)(var_a1) + (6)));
    temp_f0_7 = (f32) (s32) temp_v1_6 + ((f32) ((*(u8 *)((s8 *)(var_a1) + (0xE))) - temp_v1_6) * var_f20);
    var_v1_2 = (u32) temp_f0_7;
    (*(s8 *)((s8 *)(arg0) + (0x212))) = (s8) var_v1_2;
    (*(s8 *)((s8 *)(arg0) + (0x213))) = 0x5C;
    if (temp_f0 < 0.25f) {
        temp_f0_8 = (f32) (s32) (*(u8 *)((s8 *)(arg0) + (0x20F))) * ((__cosf(2.0f * ((*(f32 *)((s8 *)(arg0) + (0x238))) * 3.1415927f)) + 1.0f) * 0.5f);
        (*(u8 *)((s8 *)(arg0) + (0x20F))) = (u8) (u32) temp_f0_8;
        var_f20 = (2.0f * var_f20) * arg1;
        (*(f32 *)((s8 *)(arg0) + (0x238))) += var_f20 + arg1;
    }
    temp_f12 = (*(f32 *)((s8 *)(arg0) + (0x23C)));
    if (temp_f12 > 0.0f) {
        var_f20 = (__sinf((2.0f * (2.0f * temp_f12 * 3.1415927f)) - 1.5707964f) + 1.0f) * 0.5f;
        temp_v1_7 = (*(u8 *)((s8 *)(arg0) + (0x20C)));
        temp_f0_9 = (f32) (s32) temp_v1_7 + ((f32) (0xFF - temp_v1_7) * var_f20);
        var_a0 = (u32) temp_f0_9;
        temp_v1_8 = (*(u8 *)((s8 *)(arg0) + (0x20D)));
        temp_f0_10 = (f32) (s32) temp_v1_8 + ((f32) (0xFF - temp_v1_8) * var_f20);
        (*(u8 *)((s8 *)(arg0) + (0x20C))) = (u8) var_a0;
        var_a0_2 = (u32) temp_f0_10;
        temp_v1_9 = (*(u8 *)((s8 *)(arg0) + (0x20E)));
        temp_f0_11 = (f32) (s32) temp_v1_9 + ((f32) (0xFF - temp_v1_9) * var_f20);
        (*(u8 *)((s8 *)(arg0) + (0x20D))) = (u8) var_a0_2;
        var_v1_4 = (u32) temp_f0_11;
        (*(u8 *)((s8 *)(arg0) + (0x20E))) = (u8) var_v1_4;
        temp_f0_12 = (f32) (s32) (*(u8 *)((s8 *)(arg0) + (0x20F))) * ((__cosf(2.0f * (2.0f * (*(f32 *)((s8 *)(arg0) + (0x23C))) * 3.1415927f)) + 1.0f) * 0.5f);
        var_v1_5 = (u32) temp_f0_12;
        temp_f0_13 = (*(f32 *)((s8 *)(arg0) + (0x23C))) - arg1;
        (*(u8 *)((s8 *)(arg0) + (0x20F))) = (u8) var_v1_5;
        (*(f32 *)((s8 *)(arg0) + (0x23C))) = temp_f0_13;
        if (temp_f0_13 < 0.0f) {
            (*(f32 *)((s8 *)(arg0) + (0x23C))) = 0.0f;
        }
    }
}

void hud_craft_sprite_init(void *arg0) {
    s8 var_v0;
    s8 var_v1;

    switch (g_ProfileSecondary) {
    case SECONDARY_MISSILE:
        var_v1 = 0;
        var_v0 = ((u32) g_PlayerCtrlFlags >> 0xA) & 1;
        break;
    case SECONDARY_HOMING_MISSILE:
        var_v1 = 0;
        var_v0 = 2;
        break;
    case SECONDARY_CLUSTER:
        var_v1 = 1;
        var_v0 = ((u32) g_PlayerCtrlFlags >> 0xE) & 1;
        break;
    case SECONDARY_HOMING_CLUSTER:
        var_v1 = 1;
        var_v0 = 2;
        break;
    case SECONDARY_TORPEDO:
        var_v1 = 2;
        if (!(g_PlayerCtrlFlags & 0x1000)) {
            var_v0 = ((g_PlayerCtrlFlags & 0x2000) != 0) * 2;
        } else {
            var_v0 = 1;
        }
        break;
    case SECONDARY_HOMING_TORPEDO:
        var_v1 = 2;
        var_v0 = 2;
        break;
    case SECONDARY_BOMB:
        var_v1 = 3;
        var_v0 = ((u32) g_PlayerCtrlFlags >> 0xF) & 1;
        break;
    default:
        var_v1 = 0;
        var_v0 = 0;
        break;
    }
    (*(s8 *)((s8 *)(arg0) + (0xF7D))) = var_v1;
    (*(s8 *)((s8 *)(arg0) + (0xF7E))) = var_v0;
}

void Hud_SetupFace(QuadInfo *arg0, Holder *arg1, u8 arg2) {
    Vert8 *verts;
    u32 best;
    u32 i;

    arg1->mesh->flags &= ~8U;
    arg1->mesh->flags |= 0x20000U;
    arg0->f20 = 0xC;
    arg0->f24 = 0x0A0C9005U;
    arg0->f28 = 0;

    verts = arg1->mesh->verts;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x <= verts[best].x && verts[i].y <= verts[best].y) {
            best = i;
        }
    }
    arg0->c0 = best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x >= verts[best].x && verts[i].y <= verts[best].y) {
            best = i;
        }
    }
    arg0->c1 = best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x >= verts[best].x && verts[i].y >= verts[best].y) {
            best = i;
        }
    }
    arg0->c2 = best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x <= verts[best].x && verts[i].y >= verts[best].y) {
            best = i;
        }
    }
    arg0->c3 = best;

    arg0->uv[0] = 0;
    arg0->uv[1] = 0;
    arg0->uv[2] = 0x1000;
    arg0->uv[3] = 0;
    arg0->uv[4] = 0x1000;
    arg0->uv[5] = 0x1000;
    arg0->uv[6] = 0;
    arg0->uv[7] = 0x1000;

    arg0->f20 |= 0x180;
    if (arg2 != 0) {
        arg0->f20 |= 2;
    }
    arg1->mesh->sub->f8 = &arg0->f20;
}

static __inline__ void Hud_Layout(Hud *h, s32 slot, u16 *tex, s16 (*pos)[2], s16 x, s16 y, f64 scale, u32 flags) {
    u32 sflags = 0;
    HudSprite *s = &h->spr[slot];
    f32 sx = (f32)Subtitles_LayoutWidth() / 320.0f;
    f32 sy = (f32)Subtitles_LayoutHeight() / 224.0f;

    s->prev = NULL;
    s->next = NULL;
    s->rows = 1;
    s->cols = 1;
    s->tiles = tex;
    s->positions = pos;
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
    extern void *g_data_drive;
    extern void name_table_entry_walk(u8 *, const char *);
    extern s32 drive_entry_kind_lookup(void *, const u8 *);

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
    if (drive_entry_kind_lookup(g_data_drive, name) != 1) {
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
    extern Rgba g_WipeColour;
    extern s32 g_GameInfoFlags;
    extern s32 g_CurrentLevelId;
    extern GoalState g_GameState;
    extern s32 g_LoopFlags;
    extern void *heap_alloc(s32, s32);
    extern void name_table_entry_walk(u8 *, const char *);
    extern u16 tex_load_single(const void *, s32, s32);
    extern void hal_MtxSetScale(void *, f32, f32, f32);
    extern void vec3_add_inplace(void *, f32, f32, f32);
    extern s32 sprintf(u8 *, const char *, ...);
    extern void *Cockpit_FindNamed(const char *);

    u8 name[20];
    void *mtx;
    s32 inCockpit;
    Hud *sv = obj->data;
    s32 i;

    switch (msg) {
        case MSG_CREATE: {
            void *o;

            sv = heap_alloc(0xF80, 0);
            obj->data = sv;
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

            sv->radar = hud_craft_radar_assets_init(&sv->radarNode, &mtx);
            hal_MtxSetScale(mtx, 0.13f, 0.13f, 0.2f);
            vec3_add_inplace(mtx, 0.55f, -0.372f, 0.9f);

            name_table_entry_walk(name, g_hud_craft_icon_names[Player_GetCraftType(0)]);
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
            sprintf(name, "ov/ov_2_%s", g_hud_sec_icon_names[sv->secIcon]);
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
                sv->logo = hob_inst_create("r_logo_ref");
                Model_SetDrawFlags(sv->logo, 0, 0x30440000, 0x100008);
                if (g_GameInfoFlags & 1) {
                    Model_SetDrawFlags(sv->logo, 0, 0x10420000, 0x31C00000);
                }
            } else {
                hob_model_load("gnrc_stuff/r_logo", 0, 1, 0x30440000);
                sv->logo = hob_inst_create("r_logo_ref");
            }
            sv->logoWnd = hob_inst_find_tag_by_name(sv->logo, "wnd_a");
            sv->menuState = 0;
            sv->wipeTex[0] = tex_load_single("ov/ov_wb", 0, 0);
            sv->wipeTex[1] = tex_load_single("ov/ov_wp", 0, 0);
            g_HudAlpha = 1.0f;
            actor_list_add(g_ObjListHud[0], obj);
            sv->player = 0;
            break;
        }
        case MSG_RESET:
            sv->spr[1].tiles = &sv->font[g_GameState.lives];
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
            hob_inst_destroy(sv->logo);
            heap_free(sv->radar);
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
            sv->spr[4].tiles = (i >= 10) ? &sv->ammoTex[0] : &sv->ammoTex[1];
            if ((sv->spr[4].cols = (i >= 10) ? 2 : 1) == 1) {
                sv->spr[4].x = (f32)Subtitles_LayoutWidth() * -127.0f / 320.0f;
            } else if (g_GameInfoFlags & 1) {
                sv->spr[4].x = (f32)Subtitles_LayoutWidth() * -129.0f / 320.0f;
            } else {
                sv->spr[4].x = (f32)Subtitles_LayoutWidth() * -131.0f / 320.0f;
            }
            hud_craft_radar_emit_update(sv->radar, *dtp);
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
                hud_craft_radar_reset(sv->radar);
                if (g_ViewCamera->mode == 3 && (g_PlayerCtrlFlags & 0x10) && hud_craft_radar_flags_b(sv->radar)) {
                    DrawNode *node = sv->radarNode;
                    if ((node->next = *args->drawListCockpit) != NULL) {
                        node->next->prev = node;
                    }
                    node->prev = NULL;
                    *args->drawListCockpit = node;
                    inCockpit = 1;
                }
                if (!(g_LoopFlags & 0x180) || !(g_HudAlpha <= 0.0f) || g_ViewCamera->mode == 3) {
                    if (!inCockpit) {
                        DrawNode *node = sv->radarNode;
                        if ((node->next = *args->drawListScreen) != NULL) {
                            node->next->prev = node;
                        }
                        node->prev = NULL;
                        *args->drawListScreen = node;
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
                            if ((sv->spr[slot].next = args->view->bitmaps) != NULL) {
                                sv->spr[slot].next->prev = &sv->spr[slot];
                            }
                            sv->spr[slot].prev = NULL;
                            args->view->bitmaps = &sv->spr[slot];
                        }
                        if (sv->hasCockpit && g_ViewCamera->mode == 3) {
                            switch (i) {
                                case HUDSPR_SECONDARY:
                                    if (Player_GetCraftType(0) != 4 && g_GameState.profileSecondary != 0xFF) {
                                        Hud_SetText(&sv->faces[0], sv->spr[i].tiles[0], &sv->colour[i]);
                                    } else {
                                        Hud_SetText(&sv->faces[0], 0xFFFF, &sv->colour[i]);
                                    }
                                    break;
                                case HUDSPR_AMMO:
                                    if (Player_GetCraftType(0) != 4 && g_GameState.profileSecondary != 0xFF) {
                                        if (sv->spr[i].cols > 1) {
                                            Hud_SetText(&sv->faces[1], sv->spr[i].tiles[0], &sv->colour[i]);
                                            Hud_SetText(&sv->faces[2], sv->spr[i].tiles[1], &sv->colour[i]);
                                            Hud_SetText(&sv->faces[3], 0xFFFF, &sv->colour[i]);
                                        } else {
                                            Hud_SetText(&sv->faces[1], 0xFFFF, &sv->colour[i]);
                                            Hud_SetText(&sv->faces[2], 0xFFFF, &sv->colour[i]);
                                            Hud_SetText(&sv->faces[3], sv->spr[i].tiles[0], &sv->colour[i]);
                                        }
                                    } else {
                                        Hud_SetText(&sv->faces[1], 0xFFFF, &sv->colour[i]);
                                        Hud_SetText(&sv->faces[2], 0xFFFF, &sv->colour[i]);
                                        Hud_SetText(&sv->faces[3], 0xFFFF, &sv->colour[i]);
                                    }
                                    break;
                                case HUDSPR_SEC_LEVEL:
                                    if (Player_GetCraftType(0) != 4 && g_GameState.profileSecondary != 0xFF) {
                                        Hud_SetText(&sv->faces[6], sv->spr[i].tiles[0], &sv->colour[i]);
                                    } else {
                                        Hud_SetText(&sv->faces[6], 0xFFFF, &sv->colour[i]);
                                    }
                                    break;
                                case HUDSPR_LIVES:
                                    Hud_SetText(&sv->faces[4], sv->spr[i].tiles[0], &sv->colour[i]);
                                    break;
                                case HUDSPR_CRAFT:
                                    Hud_SetText(&sv->faces[5], sv->spr[i].tiles[0], &sv->colour[i]);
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
                sv->spr[0].x = (f32)(-args->view->width / 2);
                sv->spr[0].y = (f32)(-args->view->height / 2);
                sv->spr[0].x = (f32)(args->view->width / 2) - (f32)args->view->width * ((g_WipeColour.c[3] == 0) ? sv->wipe : (1.0f - sv->wipe));
                if (sv->spr[0].x <= (f32)(-args->view->width / 2 + 1)) {
                    sv->spr[0].tiles = &sv->wipeTex[0];
                } else {
                    sv->spr[0].tiles = &sv->wipeTex[1];
                }
                sv->spr[0].scaleX = (f32)args->view->width / 14.0f;
                sv->spr[0].scaleY = (f32)args->view->height / 5.0f;
                if ((sv->spr[0].next = args->view->bitmaps) != NULL) {
                    sv->spr[0].next->prev = &sv->spr[0];
                }
                sv->spr[0].prev = NULL;
                args->view->bitmaps = &sv->spr[0];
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

void hud_craft_pause_init(PauseMenu *arg0, f32 arg1) {
    extern void node_pending_pair_clear(void *);
    extern MenuItem g_hud_menu_main[];
    extern MenuItem g_hud_menu_options[];
    extern MenuItem g_HudMenuAudio[];
    extern MenuItem g_hud_menu_confirm[];
    extern u32 g_LoopFlags;
    extern MissionProg g_GameState;
    extern SaveOpts g_GameInfo;
    extern u32 g_GameInfoFlags;
    extern s32 g_CurrentLevelId;

    s32 i;
    if (arg0->state == 0) {
        if (g_LoopMode != 5) {
            return;
        }
        arg0->state = 1;
        arg0->sel = 0;
        arg0->menu_id = 0;
        arg0->btn_lock = 1;
        arg0->save_timer = 0;
        arg0->node_child = NULL;
        arg0->node_parent = NULL;
        arg0->node_prev = NULL;
        arg0->node_next = NULL;
        arg0->node_obj = &arg0->obj_next;
        arg0->node_unk14 = 0;
        arg0->repeat_t2 = arg0->repeat_t = arg0->anim_t = arg0->blink_t = arg0->spin = arg0->fade = 0.0f;
        cast_walk_rec_init_triple(arg0->node_mtx, 0.0f, 0.0f, 1.0f);
        arg0->obj_flags = 0x02560000;
        arg0->obj_num_verts = 4;
        arg0->obj_prims = &arg0->mesh_next;
        arg0->obj_prev = NULL;
        arg0->obj_next = NULL;
        arg0->obj_src = NULL;
        arg0->obj_lights = 0.0f;
        arg0->obj_fog = 0;
        arg0->obj_num_norms = 0;
        arg0->obj_verts = arg0->verts;
        arg0->obj_norms = NULL;
        node_pending_pair_clear(&arg0->obj_next);
        arg0->mesh_polys = &arg0->poly_flags;
        arg0->mesh_num_polys = 1;
        arg0->poly_flags = 8;
        arg0->poly_v2 = 1;
        arg0->poly_v0 = 3;
        arg0->poly_v1 = 2;
        arg0->verts[3].x = -0x100;
        arg0->verts[1].y = -0x100;
        arg0->verts[0].y = -0x100;
        arg0->verts[0].x = -0x100;
        arg0->mesh_prev = NULL;
        arg0->mesh_next = NULL;
        arg0->poly_off = 0x060C5140;
        arg0->poly_pad = 0;
        arg0->poly_v3 = 0;
        arg0->poly_rgba[0] = 0;
        arg0->poly_rgba[1] = 0;
        arg0->poly_rgba[2] = 0;
        arg0->poly_rgba[3] = 0;
        arg0->verts[3].y = 0x100;
        arg0->verts[2].y = 0x100;
        arg0->verts[2].x = 0x100;
        arg0->verts[1].x = 0x100;
        arg0->verts[3].z = 0;
        arg0->verts[2].z = 0;
        arg0->verts[1].z = 0;
        arg0->verts[0].z = 0;
        arg0->poly_flags |= 2;
        sndFXAssignVolGroup2FXId(0x17, 0xA);
        sndFXAssignVolGroup2FXId(0x16, 0xA);
        sndVolume(0x7F, 0, 0xA);
        arg0->hint_idx = 0;
        arg0->hint_t = 8.0f;
        for (i = 0; i < 4; i++) {
            arg0->saved_snd[i] = g_CtrlKeyLatch_ovl0[i];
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

    arg0->spin += arg1 * 0.25f * 3.1415927f;
    if (arg0->state == 1) {
        arg0->fade += arg1;
        if (arg0->fade >= 1.0f) {
            arg0->state = 3;
            arg0->fade = 1.0f;
        }
    } else if (arg0->state == 2) {
        arg0->fade -= arg1;
        if (arg0->fade <= 0.0f) {
            arg0->state = 0;
            g_LoopEvents |= 0x20;
            sndFXAssignVolGroup2FXId(0x17, 0xFE);
            sndFXAssignVolGroup2FXId(0x16, 0xFE);
            for (i = 0; i < 4; i++) {
                g_CtrlKeyLatch_ovl0[i] = arg0->saved_snd[i];
            }
            if (!(g_GameInfoFlags & 1)) {
                g_HalRenderEnableMask &= ~0x15;
                g_HalRenderDisableMask |= 0x15;
            } else {
                g_HalRenderEnableMask &= ~0xC;
                g_HalRenderDisableMask |= 0xC;
            }
        }
        if (g_PauseKeepMenu != 0 && (g_LoopFlags & 0x100) && arg0->fade < 0.5f) {
            g_LoopFlags &= ~0x100;
        }
    } else if (arg0->state == 3) {
            MenuItem *menu;
            MenuItem *cur;
            MenuItem *p;
            s32 count;

            cur = (arg0->menu_id == 0) ? g_hud_menu_main
                : (arg0->menu_id == 1) ? g_hud_menu_options
                : (arg0->menu_id == 2) ? g_HudMenuAudio
                : g_hud_menu_confirm;
            menu = cur;

            if (arg0->menu_id == 0) {
                if (arg0->save_timer != 0) {
                    arg0->save_timer--;
                    if (arg0->save_timer == 0) {
                        save_options_commit();
                    }
                }
            }

            count = 0;
            {
                s32 i;
                for (i = 0; menu[i].flags != 0xFFFF; i++) {
                    if (menu[i].flags & 1) {
                        if (count++ == arg0->sel) {
                            cur = &menu[i];
                        }
                    }
                }
            }

            if (!(g_GameInfoFlags & 8) && arg0->menu_id == 0 && speech_get_current_remaining(0) < 0) {
                arg0->hint_t -= arg1;
                if (arg0->hint_t <= 0.0f) {
                    if (g_LevelGoalSpeech[g_CurrentLevelId][arg0->hint_idx] != 0xFF &&
                        !((g_GameState.f6 >> arg0->hint_idx) & 1) &&
                        !((g_GameState.f5 >> arg0->hint_idx) & 1)) {
                        speech_queue_front(g_LevelGoalSpeech[g_CurrentLevelId][arg0->hint_idx] + 0x2C0, 0x73, 0.0f, 0x80);
                        arg0->active_hint = arg0->hint_idx;
                        arg0->hint_idx = (arg0->hint_idx + 1) % 4;
                        arg0->hint_t = (arg0->hint_idx == 0) ? 1000.0f : 0.5f;
                    } else {
                        arg0->hint_idx = (arg0->hint_idx + 1) % 4;
                        arg0->hint_t = (arg0->hint_idx == 0) ? 1000.0f : 0.1f;
                        arg0->active_hint = 0xFF;
                    }
                } else {
                    arg0->active_hint = 0xFF;
                }
            }

            arg0->blink_t += arg1;
            arg0->repeat_t -= arg1;
            arg0->repeat_t2 -= arg1;
            arg0->anim_t += arg1 * 0.75f;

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

            if (hud_craft_menu_init(arg0->player, 4) && arg0->menu_id != 0 && arg0->btn_lock == 0) {
                arg0->btn_lock = 1;
                count = 1;
                arg0->menu_id = 0;
                arg0->sel = 0;
                arg0->hint_idx = 0;
                arg0->hint_t = 8.0f;
            } else if (hud_craft_menu_init(arg0->player, 6) || hud_craft_menu_init(arg0->player, 5)) {
                if (arg0->btn_lock == 0) {
                    arg0->btn_lock = 1;
                    if (cur->flags & 0x20) {
                        menu = (cur->param == 0) ? g_hud_menu_main
                             : (cur->param == 1) ? g_hud_menu_options
                             : (cur->param == 2) ? g_HudMenuAudio
                             : g_hud_menu_confirm;
                        count = 0;
                        for (i = 0; menu[i].flags != 0xFFFF; i++) {
                            if (menu[i].flags & 1) {
                                count++;
                                if ((menu[i].flags & 0x20) && menu[i].param == arg0->menu_id) {
                                    break;
                                }
                            }
                        }
                        arg0->menu_id = cur->param;
                        arg0->sel = count - 1;
                        arg0->hint_idx = 0;
                        arg0->hint_t = 8.0f;
                    } else if (cur->flags & 0x80) {
                        g_GameState.f4 = 0;
                        g_LoopEvents |= 1;
                    } else if (cur->flags & 4) {
                        g_GameInfo.ctrlFlags[arg0->player] ^= 1 << cur->param;
                        arg0->save_timer = 3;
                    } else if (cur->flags & 8) {
                        g_GameInfo.optFlags ^= 1 << cur->param;
                        arg0->save_timer = 3;
                        if (cur->param == 7) {
                            audio_options_apply();
                        }
                    } else if (cur->flags & 2) {
                        g_LoopFlags ^= 1 << cur->param;
                        arg0->save_timer = 3;
                    } else if (cur->flags & 0x40) {
                        arg0->state = 2;
                    }
                    sndFXStart(0x17, 0x5F, 0x40);
                }
            } else {
                arg0->btn_lock = 0;
            }

            if (cur->flags & 0x200) {
                s32 changed = 0;
                f32 val;
                if (cur->param == 0) {
                    val = (f32)g_GameInfo.vol[0];
                } else if (cur->param == 1) {
                    val = (f32)g_GameInfo.vol[1];
                } else {
                    val = (f32)g_GameInfo.vol[2];
                }
                if (hud_craft_menu_init(arg0->player, 2)) {
                    val -= arg1 * 32.0f;
                    if (val < 0.0f) {
                        val = 0.0f;
                    }
                    changed = 1;
                } else if (hud_craft_menu_init(arg0->player, 3)) {
                    val += arg1 * 32.0f;
                    if (val > 127.0f) {
                        val = 127.0f;
                    }
                    changed = 1;
                }
                if (changed) {
                    if (cur->param == 0) {
                        g_GameInfo.vol[0] = (u8)val;
                    } else if (cur->param == 1) {
                        g_GameInfo.vol[1] = (u8)val;
                    } else {
                        g_GameInfo.vol[2] = (u8)val;
                    }
                    arg0->save_timer = 3;
                    audio_options_apply();
                }
            }

            if (hud_craft_menu_init(arg0->player, 0) || (cur->label == 0x32 && hud_craft_menu_init(arg0->player, 2))) {
                if (arg0->repeat_t <= 0.0f) {
                    arg0->repeat_t = 0.5f;
                    arg0->blink_t = 0.25f;
                    if (--arg0->sel < 0) {
                        arg0->sel = count - 1;
                    }
                    sndFXStart(0x16, 0x5F, 0x40);
                }
            } else if (hud_craft_menu_init(arg0->player, 1) || (cur->label == 0x31 && hud_craft_menu_init(arg0->player, 3))) {
                if (arg0->repeat_t <= 0.0f) {
                    arg0->repeat_t = 0.5f;
                    arg0->blink_t = 0.25f;
                    if (++arg0->sel >= count) {
                        arg0->sel = 0;
                    }
                    sndFXStart(0x16, 0x5F, 0x40);
                }
            } else {
                arg0->repeat_t = 0.0f;
            }

            if (g_GameInfo.ctrlFlags[arg0->player] & 8) {
                g_LoopFlags &= ~0x80;
            } else {
                g_LoopFlags |= 0x80;
            }
            if (g_LoopMode != 5) {
                arg0->state = 2;
            }
    }
}

static __inline__ HudMenuItem *Hud_MenuItems(s32 id) {
    extern HudMenuItem g_hud_menu_main[];
    extern HudMenuItem g_hud_menu_options[];
    extern HudMenuItem g_HudMenuAudio[];
    extern HudMenuItem g_hud_menu_confirm[];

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

void hud_craft_pause_render(HudMenuDrawArgs *args, HudMenuState *h) {
    extern HudMenuGameInfo g_GameInfo;
    extern HudMenuItem g_HudMenuAudio[];
    extern u8 g_LevelGoalSlots[];
    extern const s32 g_CurrentLevelId;
    extern HudMenuGoalState g_GameState;
    extern s32 g_LoopFlags;
    extern s32 sprintf(void *, const char *, ...);
    extern void vec3_add_inplace(Matrix3x4 *, f32, f32, f32);
    extern void hal_VecNormalize(Vec3f *);
    extern void hal_MtxSetScale(Matrix3x4 *, f32, f32, f32);

    u8 buf[80];
    ObjFrame f;
    Vec3f v;
    s32 tmp = 0;
    s32 maxCol = 0x1B;
    s32 sel;
    s32 maxW;
    s32 lineH = 0;
    s32 barW = 0;
    s32 valW = 0;
    s32 goalEnd = 0;
    HudMenuItem *it;
    HudMenuSprite *s;
    s32 y;
    s32 n;
    s32 j;
    f32 scale;
    f32 angle;

    if (g_PlayerDying != 0) {
        return;
    }

    if (g_GameInfo.volume[2] == 0) {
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
        s->prev = (n == 0) ? NULL : &h->menuSpr[n - 1];
        s->next = &h->menuSpr[n + 1];
        s->rows = 1;
        s->cols = 1;
        s->tiles = (n == 0) ? h->menuTex : s->prev->tiles + s->prev->cols;
        s->positions = (n == 0) ? h->menuPos : s->prev->positions + s->prev->cols;
        s->flags = 0x32;
        s->fog = args->view->zNear;
        s->rgba[0] = 0xE1;
        s->scaleY = 1.0f;
        s->scaleX = 1.0f;
        s->rgba[1] = 0xAF;
        s->rgba[2] = 0;
        s->rgba[3] = 0xFF;

        if (lineH == 0) {
            Font_Layout(g_subtitleWindow, s, 0x50, "A\nA", 0, 0);
            lineH = s->positions[s->cols - 1][1];
        }
        if (valW == 0) {
            sprintf(buf, "%sA", string_table_get(0x2C));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            valW = s->positions[s->cols - 1][0];
            sprintf(buf, "%sA", string_table_get(0x2D));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            if (valW < s->positions[s->cols - 1][0]) {
                valW = s->positions[s->cols - 1][0];
            }
        }
        if (barW == 0) {
            barW = 100;
        }
        if (it->flags & 0x4000) {
            s->rgba[0] = 0xA0;
            s->rgba[1] = 0x7D;
            s->rgba[2] = 0;
        }
        if (it->flags & 0x8000) {
            s->rgba[0] = 0xFF;
            s->rgba[1] = 0xFF;
            s->rgba[2] = 0xFF;
        }
        if (it->flags & 1) {
            if (h->cursor == sel) {
                s->rgba[0] = (u8)((f32)s->rgba[0] + __sinf(h->blink * 3.1415927f * 2.0f) * 40.0f);
                s->rgba[1] = (u8)((f32)s->rgba[1] + __sinf(h->blink * 3.1415927f * 2.0f) * 40.0f);
            }
            sel++;
        }

        if (it->flags & 0x10) {
            u8 slot = g_LevelGoalSlots[it->text + g_CurrentLevelId * 4];
            if (slot == 0 || ((g_GameState.goalsHidden >> it->text) & 1)) {
                n--;
                continue;
            }
            if (h->speakingGoal == it->text) {
                s->rgba[0] = (u8)(__cosf(h->blink * 3.1415927f * 2.0f) * 30.0f + 160.0f);
                s->rgba[1] = (u8)(__cosf(h->blink * 3.1415927f * 2.0f) * 30.0f + 125.0f);
            }
            sprintf(buf, "# %s", string_table_get(g_LevelGoalSlots[it->text + g_CurrentLevelId * 4]));
            {
                s32 col;
                for (j = 2, col = 0; buf[j] != 0; j++, col++) {
                    if (col > maxCol) {
                        for (col = j; col > 0; col--) {
                            if (buf[col] == ' ') {
                                for (tmp = col; buf[tmp] != 0; tmp++) {
                                }
                                for (; tmp > col; tmp--) {
                                    buf[tmp + 3] = buf[tmp];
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
                if ((g_GameState.goalsDone >> it->text) & 1) {
                    buf[0] = '$';
                    s->rgba[0] = 0x46;
                    s->rgba[1] = 0xE1;
                    s->rgba[2] = 0x46;
                }
                Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
                s->y = (f32)y;
                s->cols -= 2;
                for (j = 0; j <= s->cols; j++) {
                    if (maxW < s->positions[j][0]) {
                        maxW = s->positions[j][0];
                    }
                }
                goalEnd = y + s->positions[s->cols + 1][1];
                y += lineH / 3;
            }
        } else if (it->flags & 0x1000) {
            y += (it->text * lineH) / 2;
            n--;
            continue;
        } else if (it->flags & 0xE) {
            if (it->flags & 4) {
                tmp = g_GameInfo.playerCtrlFlags[h->player] & (1 << it->arg);
            } else if (it->flags & 8) {
                tmp = g_GameInfo.flags & (1 << it->arg);
            } else if (it->flags & 2) {
                tmp = g_LoopFlags & (1 << it->arg);
            } else {
                tmp = 1;
            }
            if (it->flags & 0x100) {
                tmp = (tmp == 0);
            }
            if ((it->flags & 8) && it->arg == 4 && g_GameInfo.volume[2] == 0) {
                tmp = 0;
            }
            sprintf(buf, "%s  A", string_table_get(it->text));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            if (maxW < s->positions[s->cols - 1][0] + valW) {
                maxW = s->positions[s->cols - 1][0] + valW;
            }
            sprintf(buf, "%s\n%sAAA", string_table_get(it->text), string_table_get(tmp != 0 ? 0x2C : 0x2D));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            s->y = (f32)y;
            s->cols -= 2;
        } else if (it->flags & 0x400) {
            sprintf(buf, "%sAA\nA%sAA", string_table_get(0x36), string_table_get(0x37));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            s->y = (f32)y;
            s->cols -= 2;
            y -= s->positions[s->cols + 1][1];
        } else if (it->flags & 0x800) {
            sprintf(buf, "O\nAA");
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            s->y = (f32)y;
            s->tiles[0] = h->wipeTex[0];
            if (it->arg == 0) {
                if (it->text == 0) {
                    tmp = g_GameInfo.volume[0];
                } else if (it->text == 1) {
                    tmp = g_GameInfo.volume[1];
                } else {
                    tmp = g_GameInfo.volume[2];
                }
                s->rgba[3] = 0xFF;
                s->scaleX = ((f32)barW / 16.0f) / 127.0f * (f32)tmp;
                if (s->scaleX < 0.01f) {
                    s->scaleX = 1.0f;
                    s->rgba[3] = 0;
                }
                s->x = (f32)(-barW / 2);
                s->scaleY = 0.8f;
                s->flags |= 1;
                s->y += 1.0f;
                y -= s->positions[s->cols - 1][1];
            } else {
                s->scaleX = ((f32)barW + 2.0f) / 16.0f;
                s->scaleY = 1.0f;
                s->rgba[2] = 0;
                s->rgba[1] = 0;
                s->rgba[0] = 0;
                s->rgba[3] = 0x7F;
                s->flags |= 1;
                s->x = (f32)(-(barW + 2) / 2);
            }
            s->cols -= 2;
        } else {
            sprintf(buf, "%sA\nA", string_table_get(it->text));
            Font_Layout(g_subtitleWindow, s, 0x50, buf, 0, 0);
            s->cols -= 2;
            if (it->text == 49) {
                s->x = (f32)(-(Subtitles_LayoutWidth() * 50) / 320);
            } else if (it->text == 50) {
                s->x = (f32)((Subtitles_LayoutWidth() * 50) / 320 - s->positions[s->cols][0]);
            } else {
                s->x = (f32)(-s->positions[s->cols][0] / 2);
            }
            s->y = (f32)y;
        }
        y += s->positions[s->cols + 1][1];
    }

    if (h->menuId == 0 && goalEnd == 0) {
        goalEnd = (s32)h->menuSpr[1].y;
    }
    if (goalEnd > 0) {
        y -= goalEnd;
        tmp = (args->view->height / 2 - goalEnd) / 2 + args->view->height / 10;
        if (tmp < 0x10) {
            tmp = 0x10;
        }
        tmp -= args->view->height / 2;
    }

    it = Hud_MenuItems(h->menuId);

    for (n = 0; it->flags != 0xFFFF; n++, it++) {
        s = &h->menuSpr[n];
        if (it->flags & 0x1000) {
            n--;
            continue;
        }
        if (it->flags & 0x10) {
            if (g_LevelGoalSlots[it->text + g_CurrentLevelId * 4] == 0 || ((g_GameState.goalsHidden >> it->text) & 1)) {
                n--;
                continue;
            }
            s->x = (f32)(-maxW / 2);
        } else if (it->flags & 0xE) {
            s->cols -= 1;
            for (j = 0; j < s->cols && s->positions[0][1] >= s->positions[j][1]; j++) {
            }
            for (; j < s->cols; j++) {
                s->positions[j][0] = maxW - (s->positions[s->cols][0] - s->positions[j][0]);
                s->positions[j][1] = s->positions[0][1];
            }
            s->x = (f32)(-maxW / 2);
        } else if (it->flags & 0x400) {
            for (j = 0; j < s->cols && s->positions[0][1] >= s->positions[j][1]; j++) {
            }
            s->tiles[j - 2] = s->tiles[j - 1] = s->tiles[j] = 0xFFFF;
            s->x = (f32)(-barW / 2 - s->positions[j - 1][0]);
            tmp = s->positions[j - 1][0] + barW;
            for (; j < s->cols; j++) {
                s->positions[j][0] += tmp;
                s->positions[j][1] = s->positions[0][1];
            }
        }
        if (goalEnd > 0 && s->y < (f32)goalEnd) {
            s->y = (f32)tmp + s->y;
        } else if (goalEnd > 0) {
            s->y = (f32)((args->view->height / 2 - y) / 2 - goalEnd) + s->y;
        } else {
            s->y = s->y + (f32)(-y / 2);
        }
    }

    if (n > 0 && h->menuState == 3) {
        h->menuSpr[n - 1].next = args->view->bitmaps;
        if (h->menuSpr[n - 1].next != NULL) {
            h->menuSpr[n - 1].next->prev = &h->menuSpr[n - 1];
        }
        h->menuSpr[0].prev = NULL;
        args->view->bitmaps = &h->menuSpr[0];
    }

    matrix_scatter_copy_orthonormalize(&f, &g_Viewports.cam0->view);
    f.pos.x += f.fwd.x;
    f.pos.y += f.fwd.y;
    f.pos.z += f.fwd.z;
    pose_to_mtx34_scaled(&h->menuNode.local, &f, 1.0f);
    c_memcpy(&h->menuNode.local, &g_Viewports.cam0->view, 0x30);
    vec3_add_inplace(&h->menuNode.local, h->menuNode.local.m[2], h->menuNode.local.m[5], h->menuNode.local.m[8]);
    scale = h->menuFade / 0.5f;
    if (scale > 1.0f) {
        scale = 1.0f;
    }
    h->menuRgba3 = (u8)(scale * 128.0f);

    h->menuNode.next = *args->drawListCockpit;
    if (h->menuNode.next != NULL) {
        h->menuNode.next->prev = &h->menuNode;
    }
    h->menuNode.prev = NULL;
    *args->drawListCockpit = &h->menuNode;

    scale = (1.0f - (__cosf(h->menuFade * 3.1415927f) + 1.0f) * 0.5f) * 0.18f;
    angle = (1.0f - (__cosf(h->menuFade * 3.1415927f) + 1.0f) * 0.5f) * 360.0f;
    if (scale > 0.01f) {
        HudMenuNode *node;

        g_LogoLights.dir.x = __sinf(h->logoSpin);
        g_LogoLights.dir.y = __cosf(h->logoSpin);
        g_LogoLights.dir.z = 0.0f;
        hal_VecNormalize(&g_LogoLights.dir);
        n = 0;
        if (angle > 90.0f && angle < 270.0f) {
            n = 1;
        }
        v.x = (__sinf(h->time * 30.0f / 39.0f) * 2.5f + __sinf(h->time * 30.0f / 67.0f) * 1.2f) * 0.8f;
        v.y = angle + (__sinf(h->time * 30.0f / 47.0f) * 2.5f + __sinf(h->time * 30.0f / 53.0f) * 1.1f) * 0.8f;
        v.z = 0.0f;
        node = &h->logo->node;
        hal_MtxSetScale(&node->local, scale, scale, scale);
        sincos_rotate_buffer_scaled(&node->local, v.x);
        rot_matrix_angle_neg_call(&node->local, v.y + (n ? 0.0f : 180.0f));
        vec3_add_inplace(&node->local, 0.0f, 0.0f, 1.0f);
        if ((h->logo->node.next = *args->drawListScreen) != NULL) {
            h->logo->node.next->prev = &h->logo->node;
        }
        *args->drawListScreen = &h->logo->node;
        h->logo->node.prev = NULL;
        if (h->logoWnd != NULL) {
            h->logoWnd->fn->lights = &g_LogoLights;
            v.x = __cosf(h->time * 30.0f * 1.1f * 3.1415927f / 180.0f) * 0.1f;
            v.y = __sinf(h->time * 30.0f * 1.3f * 3.1415927f / 180.0f) * 0.1f;
            v.z = __sinf(h->time * 30.0f * 3.1415927f / 180.0f) * 0.1f - 0.0f;
            Glow_MapCanopy(h->logoWnd->fn, &h->logo->node.local, &v);
        }
        args->view->lights = NULL;
    }
}

void hud_craft_actor_create(void) {
    extern u8 g_LevelGoalSlots[][4];
    extern s32 g_CurrentLevelId;

    s32 i;
    s32 cnt = 0;
    for (i = 0; i < 4; i++) {
        if (g_LevelGoalSlots[g_CurrentLevelId][i] != 0) cnt++;
    }
    g_HudNumGoals = cnt;
    g_HudObj = actor_create(&hud_craft_actor_handler, 0, 4, 0x64);
}

void hud_craft_actor_message(void) {
    extern s32 actor_send_msg();

    actor_send_msg(g_HudObj, 0xC, 0);
    hud_craft_radar_clear();
}

void hud_craft_color_set(Name4 *arg0, s32 arg1) {
    extern s32 actor_send_msg(u16, s32, s32 *);
    extern Name4 g_WipeColour;

    g_WipeColour = *arg0;
    actor_send_msg(g_HudObj, 5, &arg1);
}

void hud_set_cockpit_face_tex(void *arg0, u16 arg1, Name4 *arg2) {
    s32 temp_a1 = arg1;
    if (temp_a1 != 0xFFFF) {
        *(s32 *)((s8 *)arg0 + 0x28) = temp_a1 << 0x10;
        *(s32 *)((s8 *)arg0 + 0x20) &= ~0x100;
        *(Name4 *)((s8 *)arg0 + 0x44) = *arg2;
        return;
    }
    *(s32 *)((s8 *)arg0 + 0x20) |= 0x100;
}

f32 hud_craft_player_bit(s32 arg0) {
    extern CraftSlot g_Players[];

    if (g_Players[arg0].cur <= 0.0f) {
        return 0.0f;
    }
    return g_Players[arg0].cur / g_Players[arg0].max;
}

s32 hud_craft_name_walk(u8 *arg0, u8 *arg1, s32 arg2) {
    extern void name_table_entry_walk(u8 *, u8 *);
    extern s32 drive_entry_kind_lookup(s32, u8 *);
    extern s32 g_data_drive;

    u8 *last;
    s32 i;
    u8 saved;

    if (arg1 != NULL) {
        name_table_entry_walk(arg0, arg1);
    }
    last = arg0;
    for (i = 0; arg0[i] != '\0'; i++) {
        if (arg0[i] == '/') {
            last = &arg0[i + 1];
        }
    }
    saved = *last;
    *last = (u8)(arg2 + '0');
    if (drive_entry_kind_lookup(g_data_drive, arg0) != 1) {
        *last = saved;
        return 0;
    }
    return 1;
}

void hud_craft_layer_update_a(void *arg0, f32 arg1) {
    (*(f32 *)((s8 *)(arg0) + (0x24))) = arg1;
    (*(f32 *)((s8 *)(arg0) + (0x28))) = arg1;
    (*(f32 *)((s8 *)(arg0) + (0x18))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x18))) * arg1);
    (*(f32 *)((s8 *)(arg0) + (0x1C))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x1C))) * arg1);
}

static __inline__ u8 radar_texels(const u8 *rec, s32 i) {
    return (u8)((((((s8)rec[i] + 0x80) << 4) / 0x16) & 0xF0) | (((u32)((s32)rec[i + 2] - 0x80) & 0xFFU) / 0x16U));
}

void Radar_FillColumn(Radar *r, s32 col) {
    s32 z = r->cell_z - 0x10;
    s32 end = r->cell_z + 0x10;
    s32 max_z = world_hmap.map_height - 1;
    u8 *dst = r->image + (col & 0x1F);
    u16 *cell;
    u8 *tiles;

    if (col < 0) {
        cell = world_hmap.tile_map;
    } else if (col >= world_hmap.map_width) {
        cell = world_hmap.tile_map + (world_hmap.map_width - 1);
    } else {
        cell = world_hmap.tile_map + col;
    }

    if (z > 0) {
        if (z <= max_z) {
            cell += z * world_hmap.map_width;
        } else {
            cell += max_z * world_hmap.map_width;
        }
    }

    tiles = world_hmap.tile_records;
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

void hud_craft_radar_init(Radar *r, s32 row) {
    s32 x = r->cell_x - 0x10;
    s32 end = r->cell_x + 0x10;
    s32 max_x = world_hmap.map_width - 1;
    u8 *dst = r->image + ((row & 0x1F) << 6);
    u16 *cell;
    u8 *tiles;

    if (row < 0) {
        cell = world_hmap.tile_map;
    } else if (row < world_hmap.map_height) {
        cell = world_hmap.tile_map + row * world_hmap.map_width;
    } else {
        cell = world_hmap.tile_map + (world_hmap.map_height - 1) * world_hmap.map_width;
    }

    if (x > 0) {
        if (x <= max_x) {
            cell += x;
        } else {
            cell += max_x;
        }
    }

    tiles = world_hmap.tile_records;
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

RadarState *hud_craft_radar_assets_init(void **arg0, Mat3x4 **arg1) {
    extern RadarState *heap_alloc(s32, s32);
    extern void node_pending_pair_clear(HalObj *);
    extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
    extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
    extern f32 hal_VecNormalize(Vec3f *);
    extern u16 tex_load_single(const char *, void *, s32);
    extern NamedNode *Cockpit_FindNamed(const char *);
    extern RadarState *g_Radar;
    extern u32 g_LoopFlags;
    extern s32 g_CurrentLevelId;

    RadarState *r;
    s32 i;
    RadarTri *t;
    NamedNode *ckp;

    g_Radar = r = heap_alloc(sizeof(RadarState), 0);
    r->cellZ = 0;
    r->cellX = 0;
    for (i = 0; i < 0x20; i++) {
        Radar_FillColumn(r, i);
    }

    r->mat_flags = 1;
    r->mat_unk10 = 1;
    r->mat_unk0C = 0;
    r->mat_scaleU = 0.2f;
    r->mat_scaleV = 1.0f;
    strcpy(r->mat_name, "radar_disp");
    r->tex_mip0 = r->image;
    if (g_LoopFlags & 0x200) {
        r->tex_pal = g_RadarPaletteAlt;
    } else {
        r->tex_pal = g_RadarPalette;
    }
    if (g_CurrentLevelId == 0x14) {
        r->tex_pal = g_radar_palette_bonus;
    }
    r->tex_mipCount = 1;
    r->tex_h = 0x40;
    r->tex_w = 0x40;
    r->tex_flags = 0x300;
    r->tex_name = r->mat_name;
    r->material = hal_MaterialCreateAuto(&r->mat_flags, &r->tex_mip0, 0);
    r->dirMaterial = tex_load_single("ov/ov_rdir", NULL, 0);

    r->node_children = NULL;
    r->node_parent = NULL;
    r->node_prev = NULL;
    r->node_next = NULL;
    r->node_objects = &r->obj;
    r->node_unk14 = 0;

    r->obj.flags = 0x02770000;
    r->obj.numVerts = 0xB;
    r->obj.prims = &r->mesh;
    r->obj.prev = NULL;
    r->obj.next = NULL;
    r->obj.src = NULL;
    r->obj.lights = 0;
    r->obj.fog = 0;
    r->obj.numNorms = 0;
    r->obj.verts = r->verts;
    r->obj.norms = NULL;
    node_pending_pair_clear(&r->obj);

    r->mesh.prev = NULL;
    r->mesh.next = NULL;
    r->mesh.polys = (u32 *)r->tris;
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
            t->rgba[0] = 0xFF;
            t->rgba[1] = 0xFF;
            t->rgba[2] = 0xFF;
            t->rgba[3] = 0xD2;
        } else {
            t->mat = (u32)r->dirMaterial << 16;
            t->rgba[0] = 0xFF;
            t->rgba[1] = 0x8F;
            t->rgba[2] = 0x20;
            t->rgba[3] = 0xFF;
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
            avg.x += (f32)ckp->obj->verts[u].x;
            avg.y += (f32)ckp->obj->verts[u].y;
            avg.z += (f32)ckp->obj->verts[u].z;
        }
        avg.x /= 9.0f;
        avg.y /= 9.0f;
        avg.z /= 9.0f;

        r->ckpVerts[10].x = ckp->obj->verts[0].x;
        r->ckpVerts[10].y = ckp->obj->verts[0].y;
        r->ckpVerts[10].z = ckp->obj->verts[0].z;
        diff.x = (f32)ckp->obj->verts[0].x - avg.x;
        diff.y = (f32)ckp->obj->verts[0].y - avg.y;
        diff.z = (f32)ckp->obj->verts[0].z - avg.z;
        bestD = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        centre = 0;
        for (u = 1; u < 9; u++) {
            f32 d;
            diff.x = (f32)ckp->obj->verts[u].x - avg.x;
            diff.y = (f32)ckp->obj->verts[u].y - avg.y;
            diff.z = (f32)ckp->obj->verts[u].z - avg.z;
            d = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (d < bestD) {
                bestD = d;
                r->ckpVerts[10].x = ckp->obj->verts[u].x;
                r->ckpVerts[10].y = ckp->obj->verts[u].y;
                r->ckpVerts[10].z = ckp->obj->verts[u].z;
                centre = u;
            }
        }

        count = 0;
        for (u = 0; u < 9; u++) {
            if (u != centre) {
                f32 a;
                u32 at;
                u32 k;
                dv.x = (f32)(ckp->obj->verts[u].x - ckp->obj->verts[centre].x);
                dv.y = (f32)(ckp->obj->verts[u].y - ckp->obj->verts[centre].y);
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
                r->ckpVerts[at] = ckp->obj->verts[u];
                angles[at] = a;
                count++;
            }
        }

        last = r->ckpVerts[count - 1];
        for (u = count - 1; u != 0; u--) {
            r->ckpVerts[u] = r->ckpVerts[u - 1];
        }
        r->ckpVerts[0] = last;

        mesh = ckp->obj->prims;
        p = mesh->polys;
        for (u = 0; u < mesh->numPolys; u++) {
            *p |= 0x100;
            p = (u32 *)((u8 *)p + ((p[1] & 0x3F000000) >> 0x16));
        }
    } else {
        r->hasCockpitRim = 0;
    }

    *arg0 = &r->node_next;
    *arg1 = &r->screenMtx;
    hal_MtxSetScale(&r->screenMtx, 0.2f, 0.2f, 0.2f);
    vec3_add_inplace(&r->screenMtx, 0.0f, -0.25f, 1.0f);
    r->numBlips = 0;
    r->marker = -1;
    r->markerFade = 2.0f;
    return r;
}

void hud_craft_radar_rotate(RadarObj *arg0, Vec3f *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 fx;
    s32 cx;
    s32 cz;
    f32 s;
    f32 c;
    s16 px;
    s16 pz;
    s32 i;
    RadarRimTri *tris = arg0->tris;

    fx = arg1->x * 0.5f;
    fx = 2.0f * (fx - (f32)(s32)fx);
    cx = (((u32)(fx * 4096.0f * 0.015625f) + ((s16)(arg0->tile_x % 32) << 7)) & 0xFFF) | 0x1000;

    fx = arg1->z * 0.5f;
    fx = 2.0f * (fx - (f32)(s32)fx);
    cz = (((u32)(fx * 4096.0f * 0.015625f) + ((s16)(arg0->tile_z % 32) << 7)) & 0xFFF) | 0x1000;

    s = __sinf(-0.3926991f);
    c = __cosf(-0.3926991f);
    px = (u32)((f32)cx + (s * arg3 + c * arg2) * 0.45f * 4096.0f);
    pz = (u32)((f32)cz - (-(c * arg3 - s * arg2) * 0.45f * 4096.0f));

    { u8 *tp = (u8 *)tris + 35;
    for (i = 0; i < 8; i++) {
        f32 ang;
        u32 nx;
        u32 nz;
        *(s16 *)(tp + i * 36 - 15) = cx;
        *(s16 *)(tp + i * 36 - 13) = cz;
        *(s16 *)(tp + i * 36 - 11) = px;
        *(s16 *)(tp + i * 36 - 9) = pz;
        ang = (2.0f * ((f32)(i + 1) * 3.1415927f) * 0.125f) - 0.3926991f;
        s = __sinf(ang);
        c = __cosf(ang);
        nx = (u32)((f32)cx + (s * arg3 + c * arg2) * 0.45f * 4096.0f);
        px = nx;
        *(s16 *)(tp + i * 36 - 7) = nx;
        nz = (u32)((f32)cz - (-(c * arg3 - s * arg2) * 0.45f * 4096.0f));
        pz = nz;
        *(s16 *)(tp + i * 36 - 5) = nz;
        { u8 a = (u8)(u32)(arg4 * 210.0f); *(u8 *)(tp + i * 36) = a; }
    } }
}

void hud_craft_radar_blips_update(RadarBlipState *r, Vec3f *player) {
    extern s16 g_RadarNearCounts[];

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
            RadarTargetObj *o = Obj_Get(id);
            Vec3f *pos;
            s32 x;
            s32 z;
            u16 ofs;

            if (o == NULL) {
                continue;
            }
            pos = o->pos;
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

void hud_craft_radar_object_update(RadarMarkerState *r, Vec3f *pos, Vec3f *fwd, f32 alpha) {
    extern MarkerActor *g_RadarMarkers[];

    s32 best = -1;
    f32 bestD;
    f32 d;
    s32 i;
    Vec3f diff;

    for (i = 0; i < g_RadarMarkerCount; i++) {
        MarkerActor *a = g_RadarMarkers[i];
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
            LevelActor *link = a->link;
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
        diff.x = g_RadarMarkers[r->marker]->pos.x - pos->x;
        diff.z = g_RadarMarkers[r->marker]->pos.z - pos->z;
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

    diff.x = g_RadarMarkers[r->marker]->pos.x - pos->x;
    diff.z = g_RadarMarkers[r->marker]->pos.z - pos->z;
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

void hud_craft_shield_update(HudData *arg0, s32 arg1, f32 arg2, f32 arg3) {
    Color4 col;
    RadarArrowTri *tri = &arg0->tri_base;
    Vtx3s *verts = arg0->verts;
    s32 count = 0;

    if (arg0->alpha > 0.0f) {
        f32 view_ang;
        f32 a0;
        f32 a1;
        f32 u_acc;
        f32 s0;
        f32 s1;
        f32 span;

        if (arg0->flash_t < 1.0f) {
            view_ang = (__sinf(2.0f * (arg0->flash_t * 3.0f) * 3.1415927f - 1.5707964f) + 1.0f) * 0.5f;
            col.r = (u8)(view_ang * 0.0f + 255.0f);
            col.g = (u8)(view_ang * 77.0f + 143.0f);
            col.b = (u8)(view_ang * 188.0f + 32.0f);
            view_ang = arg0->flash_t / (1.0f / 3.0f);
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
        col.a = (u8)((f32)col.a * arg0->alpha);

        if (arg3 > 0.0f) {
            view_ang = math_scalar_util(arg2);
        } else {
            view_ang = 3.1415927f - math_scalar_util(arg2);
        }
        a0 = float_fmod_wrap((arg0->angle_center - arg0->angle_half) * 0.017453292f + 12.566371f - view_ang, 6.2831855f);
        a1 = float_fmod_wrap((arg0->angle_center + arg0->angle_half) * 0.017453292f + 12.566371f - view_ang, 6.2831855f);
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

            tri->v0 = i0;
            tri->v1 = (i0 + 1) % 8;
            if (count == 0) {
                verts[8].x = (s16)((f32)verts[i0].x + (f32)(verts[(i0 + 1) % 8].x - verts[i0].x) * frac);
                verts[8].y = (s16)((f32)verts[i0].y + (f32)(verts[(i0 + 1) % 8].y - verts[i0].y) * frac);
                verts[8].z = (s16)((f32)verts[i0].z + (f32)(verts[(i0 + 1) % 8].z - verts[i0].z) * frac);
                tri->v0 = 8;
            }
                tri->u0 = (u16)((u_acc / span) * 4096.0f);
                u_acc += 1.0f - frac;
                if (u_acc > span) {
                    u_acc = span;
                }
                tri->u1 = (u16)((u_acc / span) * 4096.0f);
                a0 += 1.0f - frac;
                if (a0 > a1) {
                    frac = a1 + 0.5f;
                    frac = frac - (f32)(s32)frac;
                    verts[9].x = (s16)((f32)verts[i0].x + (f32)(verts[(i0 + 1) % 8].x - verts[i0].x) * frac);
                    verts[9].y = (s16)((f32)verts[i0].y + (f32)(verts[(i0 + 1) % 8].y - verts[i0].y) * frac);
                    verts[9].z = (s16)((f32)verts[i0].z + (f32)(verts[(i0 + 1) % 8].z - verts[i0].z) * frac);
                    a0 = a1;
                    tri->v1 = 9;
                }
            tri->col = col;
            tri--;
            count++;
            if (count >= 8) {
                break;
            }
        }
    }
    arg0->tri_ptr = tri + 1;
    arg0->tri_cnt = count + 8;
}

void hud_craft_radar_reset(RadarResetState *r) {
    extern void hal_MaterialReload(u16, void *, void *, s32);
    extern CtrlInfo g_GameInfo;

    RadarPlayerFrame *f = Player_GetFrame2(0);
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
    if (g_ViewCamera->mode != 3 || !(g_GameInfo.flags & 0x10) || !r->hasCockpitRim) {
        r->verts_ptr = r->verts;
        r->localMtx = r->screenMtx;
        alpha = g_HudAlpha;
    } else {
        Cockpit_GetMatrix(&r->localMtx);
        r->verts_ptr = r->ckpVerts;
        if ((g_GameInfo.flags & 0x10) && !(g_PlayerStatusFlags & 0x100) &&
            Cockpit_GetHideTimer() == 0.0f &&
            (!Secondary_IsType4Active() || !Secondary_GetAmmo())) {
            alpha = 1.0f;
        } else {
            alpha = 0.0f;
        }
    }

    hud_craft_radar_rotate(r, f, f->fwd.x / len, f->fwd.z / len, alpha);
    hud_craft_radar_object_update(r, &f->pos, &f->fwd, alpha);
    hud_craft_shield_update(r, f, f->fwd.x / len, f->fwd.z / len);
    hud_craft_radar_blips_update(r, f);
    hal_MaterialReload(r->material, r->matTmpl, r->tex, 0);
}

u16 hud_craft_radar_flags_a(s32 arg0) {
    extern u16 g_RadarNearCounts[];

    s32 i;

    for (i = 0; g_RadarLists[i] != 0xFF; i += 2) {
        if (g_RadarLists[i] == arg0) {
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

void hud_craft_script_b(s32 arg0) {
    extern s32 g_RadarMarkers[];

    s32 off;
    s32 res;
    u16 cnt;
    u8 *p;

    cnt = (u16)g_RadarMarkerCount;
    if (g_RadarMarkerCount < 0x20) {
        g_RadarMarkers[g_RadarMarkerCount] = arg0;
        off = *(s32 *)((s8 *)arg0 + 0x2C);
        g_RadarMarkerCount = cnt + 1;
        if (off != 0) {
            p = (u8 *)(off + arg0);
            if (*p == '-') {
                *(s32 *)((s8 *)arg0 + 0x2C) = 0;
            } else {
                res = Actor_Find(p);
                if (res != 0) {
                    *(s32 *)((s8 *)arg0 + 0x2C) = res;
                } else {
                    *(s32 *)((s8 *)arg0 + 0x2C) = 0;
                }
            }
        }
    }
}

void hud_craft_radar_clear(void) {
    extern u32 hal_MaterialReload();
    extern s32 g_Radar;

    s32 temp_s1;
    s32 var_s0;
    void *temp_v0;

    temp_s1 = g_Radar;
    temp_v0 = Player_GetFrame(0);
    (*(s16 *)((s8 *)(temp_s1) + (0x85C))) = (s16) (s32) ((*(f32 *)(temp_v0)) * 0.5f);
    var_s0 = -0x10;
    (*(s16 *)((s8 *)(temp_s1) + (0x85E))) = (s16) (s32) ((*(f32 *)((s8 *)(temp_v0) + (8))) * 0.5f);
    do {
        Radar_FillColumn(temp_s1, (*(s16 *)((s8 *)(temp_s1) + (0x85C))) + var_s0);
        var_s0 += 1;
    } while (var_s0 < 0x10);
    (*(s16 *)((s8 *)(temp_s1) + (0xDB8))) = 0;
    hal_MaterialReload((*(u16 *)((s8 *)(temp_s1) + (0x858))), temp_s1 + 0x800, temp_s1 + 0x824, 0);
    (*(s16 *)((s8 *)(temp_s1) + (0xDC8))) = -1;
    (*(s32 *)((s8 *)(temp_s1) + (0xDCC))) = 0;
}

void hud_craft_radar_emit_update(void *arg0, f32 arg1) {
    f32 temp_f2;

    temp_f2 = (*(f32 *)((s8 *)(arg0) + (0xDCC)));
    if (temp_f2 < 1.0f) {
        (*(f32 *)((s8 *)(arg0) + (0xDCC))) = (f32) (temp_f2 + arg1);
    }
}

u8 hud_craft_radar_flags_b(void *arg0) {
    return (*(u8 *)((s8 *)(arg0) + (0xDD0)));
}
