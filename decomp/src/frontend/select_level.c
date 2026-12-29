/* Merged Pure-C TU: ovl1/frontend/select_level (17 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

enum BridgePopupState {
    BRIDGE_POPUP_IDLE    = 0,
    BRIDGE_POPUP_CLOSING = 1,
    BRIDGE_POPUP_LOADING = 2,
    BRIDGE_POPUP_OPENING = 3
};

enum BridgeScreenState {
    BRIDGE_STATE_START      = 0,
    BRIDGE_STATE_INTRO_WAIT = 1,
    BRIDGE_STATE_LEVEL_LIST = 2,
    BRIDGE_STATE_BRIEFING   = 3,
    BRIDGE_STATE_LEAVING    = 4
};

enum FontGlowEvent {
    FONTGLOW_EV_START     = 1,
    FONTGLOW_EV_STEP_DONE = 2,
    FONTGLOW_EV_END       = 3,
    FONTGLOW_EV_CLICK     = 4
};

typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    f32 m[12];
} HalMatrix;
typedef struct HalLight {
    F5_PTR_CELL(struct HalLight) next;
    F5_PTR_CELL(struct HalLight) prev;
    u8 type;
    u8 pad09[3];
    Vec3 pos;
    Vec3 dir;
    Vec3 color;
    f32 range;
    f32 intensity;
    u8 pad38[0x20];
} HalLight;
typedef struct {
    F5_PTR_CELL(struct ListNode) root;
    F5_PTR_CELL(HalLight) lights;
    F5_PTR_CELL(void) bitmaps;
    s32 backBitmaps;
    s32 width;
    s32 height;
    s32 centerX;
    s32 centerY;
    f32 fov;
    f32 nearClip;
    f32 farClip;
    HalMatrix mtx;
} HalView;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
    Vec3 rot;
    f32 scale;
} SceneObj;
typedef struct ListNode {
    F5_PTR_CELL(struct ListNode) next;
    F5_PTR_CELL(struct ListNode) prev;
} ListNode;
typedef struct {
    u8 pad0[0xC];
    ListNode node;
    u8 pad14[0x14];
    HalMatrix mtx;
} ModelInst;
typedef struct {
    F5_PTR_CELL(char) name;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(SceneObj) obj;
    Vec3 pos;
    F5_PTR_CELL(Vec3) rotPtr;
    f32 scale;
} BridgeModel;
typedef struct {
    u8 pad0[0x14];
    u32 flags;
    u8 pad18[0x18];
} Sprite;
typedef struct View {
    F5_PTR_CELL(ListNode) root;
    u32 pad04;
    s32 bitmaps;
} View;
typedef struct LevelObj {
    u32 name;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad08[0x18];
} LevelObj;
typedef struct BridgeObj {
    u8 pad00[0x4];
    s32 inst;
    u8 pad08[0x18];
} BridgeObj;
typedef struct Quat {
    f32 x, y, z, w;
} Quat;
typedef struct BridgeIcon {
    ListNode node;
    u8 pad08[0x14];
    u8 local[0x3C];
    u32 flags;
    u8 pad5C[0x7B];
    u8 alpha;
    u8 padD8[0x24];
} BridgeIcon;
typedef struct FontLayer {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(s16) positions;
    u32 flags;
    f32 x;
    f32 y;
    u8 pad20[4];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer;
typedef struct LightBlock {
    u8 pad00[0xD4];
    f32 color[3];
    u8 padE0[0x38];
    f32 lightY;
} LightBlock;
typedef struct ShipPos {
    s16 x;
    s16 y;
} ShipPos;
typedef struct TriObj {
    u32 nodeNext;
    u32 nodePrev;
    u32 parent;
    u32 child;
    F5_PTR_CELL(void) meshList;
    u32 nodeFlags;
    u8 pad18[0x34];
    u32 meshNext;
    u32 meshPrev;
    u32 meshParent;
    u32 meshFlags;
    u32 meshReserved;
    u32 numVerts;
    u32 numNormals;
    u32 numColors;
    F5_PTR_CELL(void) polyGroups;
    F5_PTR_CELL(Vec3) objVerts;
    u32 normals;
    u8 pad78[0x30];
    u32 groupNext;
    u32 groupPrev;
    F5_PTR_CELL(void) polys;
    u32 numPolys;
    u32 polyFlags;
    u32 polyRenderMode;
    u32 polyMaterial;
    u16 idx[4];
    u8 col[3][4];
    Vec3 verts[3];
} TriObj;
typedef struct HalMat {
    u16 flags;
    u8 pad02[0x12];
    char name[0x14];
} HalMat;
typedef struct TexInfo {
    u8 pad00[0x24];
    F5_PTR_CELL(char) name;
    u8 pad28[0x06];
    u16 flags;
} TexInfo;
typedef struct TexFile {
    u32 hdr;
    TexInfo tex;
} TexFile;
typedef struct Rgba {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Rgba;
typedef struct IconLayer {
    u8 pad00[0x08];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    u8 pad10[0x04];
    u32 flags;
    f32 x;
    f32 y;
    u8 pad20[0x04];
    f32 sx;
    f32 sy;
    Rgba rgba;
} IconLayer;
typedef struct Pos2 {
    s16 x;
    s16 y;
} Pos2;

extern s32 g_BridgeTitleColour;
extern s32 g_BridgeTextColour;
extern u8 g_BridgeTextOn;
extern u8 g_BridgeLeaveAsked;
extern s8 g_BridgeGlowDir;
extern u8 g_BridgeCurrLevel;
extern u8 g_BridgeShown;
extern u8 g_BridgePrevSel;
extern u8 g_BridgeStateA;
extern u8 g_BridgePopup;
extern u8 g_BridgeBriefing;
extern u8 g_BridgePlayer;
extern s32 g_BridgeResult;
extern f32 g_BridgeGlowAlpha;
extern f32 g_BridgeSpeechTimer;
extern f32 g_BridgeClock;
extern f32 g_BridgePulse;
extern s32 g_BridgeSong;
extern s32 g_BridgeHumVoice;
extern F5_PTR_CELL(void) g_BridgeLevelScene;
extern F5_PTR_CELL(void) g_BridgeLevelBackdrop;
extern FontLayer g_BridgeCardCopy;
extern F5_PTR_CELL(void) g_BridgeStatus;
extern F5_PTR_CELL(void) g_BridgeGlowText;
extern F5_PTR_CELL(void) g_BridgeSpeech;
extern f32 g_BridgeHlAlpha;
extern f32 g_BridgeHlRate;
extern u8 g_SpeechVolume;
extern s32 g_GameThreadId;
extern f32 g_BridgeFadeScale;
extern f32 g_BridgeDt;
extern s32 g_BridgeVoice;
extern char g_BridgePictureName[];
extern u8 g_BridgeOpening;
extern u8 g_BridgeChosen;
extern u8 g_BridgeKeepPicture;
extern u8 g_BridgeTextPending;
extern s8 g_BridgePopupClosedFlag;
extern f32 g_BridgeCamY;
extern f32 g_BridgeCamZ;
extern f32 g_BridgeCamPitch;
extern f32 g_BridgeYaw;
extern f32 g_BridgeLightY;
extern f32 g_BridgeIntroT;
extern f32 g_BridgeBob;
extern f32 g_BridgeIntro;
extern s32 g_BridgeOpeningReserved;
extern f32 g_BridgeFlicker;
extern f32 g_BridgeTransT;
extern f32 g_BridgeFadeT;
extern s32 g_BridgeLight2Next;
extern HalMatrix g_BridgeViewMatrix;
extern u16 g_BridgeShipImages[];
extern Rgba g_BridgeCraftLockedTint;
extern Pos2 g_BridgeShipSlotPos[9][8];
extern s32 g_PlayerCtrlFlags;
extern u8 g_GameState[];
extern F5_PTR_CELL(FontLayer) g_BridgeCardA;
extern F5_PTR_CELL(FontLayer) g_BridgeCardB;
extern Rgba g_BridgeCraftAvailTint;
extern u8 g_BridgeGlowPending;
extern BridgeIcon g_BridgeIcons[7];
extern BridgeModel g_BridgeLevelObjs[4];
extern HalLight g_BridgeLights[4];
extern F5_PTR_CELL(void) g_BridgePool;
extern IconLayer g_BridgeShipLayers[9];
extern Pos2 g_BridgeShipPos[9];
extern f32 g_BridgeShipScaleX[9];
extern f32 g_BridgeShipScaleY[9];
extern u8 g_BridgeSpeechDone;
extern F5_PTR_CELL(void) g_BridgeTitleFade;
extern u32 g_BridgeUnlockMask;
extern HalView g_BridgeView;
extern u32 g_RenderFrameCount;

extern s32 Model_InitSystem(u8);
extern s32 dl_append_rect_arg_b_set(s32);
extern s32 dl_append_rect_arg_a_set(s32);
extern void * level_objects_load(void *);
extern void * Actor_FindIn(void *, void *);
extern void hob_model_init(void);
extern void hob_model_load(void *, void *, u16, u32);
extern ModelInst *hob_inst_create(void *);
extern void * LayerPool_Create(s16);
extern s32 sound_load_song_data(s32, s32);
extern u8 Audio_PushGroup(s32);
extern void *sound_get_song_data(s32);
extern u8 Speech_Init(s32, u8);
extern void Font_Load(void *, u16, u16, u16);
extern void terrain_tex_cache_init(s32);
extern void * FontFade_Create(u16, void *, u16, u16, s16, s16);
extern void * FontGlow_Create(u16, u8, u16, s16, s16, u8, f32);
extern void Font_AddLayersToPool(s32, s32);
extern void Font_SetLayoutMode(s32, s32, s32);
extern void sndVolume(s32, s32, s32);
extern void *Hangar_ExtractModelName(char *);
extern void * backdrop_jpeg_create(void *, s32, s16, s16, s32, s32);
extern void * Backdrop_GetLayer(void *);
extern void jpeg_stream_start(u8);
extern u32 sndSeqPlay(u16, u16, void *, void *);
extern s32 pad_records_pump(void);
extern s32 ring_cursor_zeroer(void);
extern s32 dl_frame_seal(void);
extern s32 frame_post_seal_gc(void);
extern u8 dl_segment_begin(void *);
extern s32 dc0_retry_wait(void);
extern void * LayerPool_BuildDrawList(void *);
extern void pad_button_states_update(void);
extern void FontFade_Update(void *, f32, f32);
extern u8 Fade_Update(void *, void *, f32);
extern f32 frame_timer_step_dt(void);
extern s32 attract_state_word_set_a(s32);
extern void hal_MtxInverse(void *, HalMatrix *);
extern void sincos_rotate_buffer_scaled(HalMatrix *, f32);
extern f32 __sinf(f32);
extern void Particle_UncacheModel(void *);
extern f32 math_ease_in_out_quad(f32);
extern u32 Input_GetMenuKeys(u8);
extern void FontGlow_Start(void *, s32, u8);
extern u8 FontFade_IsBusy(void *);
extern u8 FontGlow_IsIdle(void *);
extern u8 jpeg_stream_request(void *, void *);
extern u8 jpeg_stream_is_done(u8 *);
extern u8 Fade_IsActive(void);
extern void Scroller_RequestStop(void *);
extern void sndFXPitchbend(s32, s32);
extern void sndSeqVolume(s32, s32, s32, s32);
extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern void rot_matrix_angle_fill(void *, f32);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern void drive_trig_pair_step(Quat *, Vec3 *, f32);
extern void quat_to_matrix_convert_b(void *, Quat *);
extern u32 Level_GetCraftMaskBasic(u8);
extern s32 node_pending_pair_clear(void *);
extern void heap_free(void *);
extern void * name_table_entry_walk(void *, void *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern u16 hal_MaterialCreateAuto(HalMat *, void *, s32);
extern void tex_hdr_relocate(void *, void *);
extern TexFile *asset_load_file(char *);
extern u32 Level_GetCraftMask(u8);
extern s32 strlen(const char *);
extern u8 FontGlow_Update(void *, f32);
extern void * SpeechQueue_Create(void *, f32, s8);
extern void LayerPool_SetPriority(void *, s32, u8);
extern f32 Font_CentreLayer(u16, u16, f32);
extern FontLayer *FontFade_GetFront(void *);
extern FontLayer *FontFade_GetBack(void *);
extern u16 Font_GetAlphaMaterial(s32, u8);
extern void present_barrier_and_frame_record_drain(void);
extern s32 speech_shutdown(void);
extern void sndSilence(void);
extern s32 sndIsIdle(void);
extern void jpeg_stream_stop(void);
extern void Fade_End(void *, void *);
extern s32 SpeechQueue_Update(void *, f32);
extern s32 attract_state_word_set_b(s32);
extern void Fade_Begin(void *, void *, f32);
void Bridge_Update(void);
void Bridge_UpdateCamera(void);
void Bridge_CheckExit(void);
void Bridge_UpdateGlow(void);
void Bridge_UpdateModels(f32 dt);
void Bridge_UpdateIcons(void);
void Bridge_LoadCraftIcons(void *pool);
void Bridge_ShowCraftInfo(void *pool, u8 level);
void Bridge_SetBriefingText(u8 level, s32 unused1);
void Bridge_UpdateBriefing(f32 dt);
void Bridge_InitFonts(s32 unused0);
void Bridge_SetHighlight(u8 index, u8 slot, f32 alpha);
void Bridge_UpdateSpeech(f32 dt);
void Bridge_FadeMusic(void);

extern void hal_MtxIdentity(HalMatrix *);
extern u8 FontFade_SetText(void *, void *);
extern void FontGlow_StartErase(void *);
extern FontLayer *Font_GetLayer(s32, u16);
extern void Font_SetLayerAlpha(s32, u16, u8);
extern void Font_SetLayerColour(s32, u16, void *);
extern void *Font_SetText(s32, const void *, s32, s16, s16);
extern void LayerPool_SetVisible(void *, void *, s8);
extern void Model_SetDrawFlags(void *, void *, s32, s32);
extern s16 Rand_Next(void);
extern void rot_matrix_angle_neg_call(void *, f32);
extern s32 sndFXKeyOff(s32);
extern s32 sndFXStart(s32, s32, s32);
extern s32 sprintf(char *, const char *, ...);
extern char *string_table_get(s32);
extern void ui_layer_list_insert_sorted(void *, void *, u8);
extern void vec3_add_inplace(void *, f32, f32, f32);

void Bridge_Init(u8 player, u32 level_mask, u32 unlock_mask) {
    char buf[40];
    u32 i;

    g_BridgeUnlockMask = unlock_mask;
    if (!(level_mask & unlock_mask)) {
        level_mask = 1;
    }
    g_BridgeCurrLevel = 0xFF;
    for (i = 0; i < 19; i++) {
        if (level_mask & (1 << i)) {
            g_BridgePrevSel = g_BridgeShown = g_BridgeCurrLevel = i;
            break;
        }
    }
    g_BridgeBriefing = 0;
    g_BridgeResult = 0xFFFFFF;
    g_BridgeTextOn = 0;
    g_BridgeGlowPending = 0;
    g_BridgeGlowDir = 0;
    g_BridgeLeaveAsked = 0;
    g_BridgeHlAlpha = 0.0f;
    g_BridgeHlRate = 0.0f;
    g_BridgeGlowAlpha = 1.0f;
    g_BridgeSpeechTimer = 2.0f;
    Speech_Init(0, g_SpeechVolume);
    F5_PTR_SET(g_BridgeSpeech, void, NULL);
    g_BridgeSpeechDone = 0;
    Audio_PushGroup(3);
    sound_load_song_data(g_GameThreadId, 5);
    sndVolume(0x74, 0, 0xFD);
    sndVolume(0x7F, 0, 0xFE);
    g_BridgeSong = sndSeqPlay(3, 5, sound_get_song_data(5), 0);
    g_BridgeHumVoice = sndFXStart(0x2A, 0x3C, 0x40);
    g_BridgePlayer = player;
    g_RenderFrameCount = 0;
    g_BridgeClock = g_BridgePulse = 0.0f;
    F5_PTR_SET(g_BridgeView.lights, HalLight, g_BridgeLights);
    F5_PTR_SET(g_BridgeView.bitmaps, void, NULL);
    g_BridgeView.backBitmaps = 0;
    g_BridgeView.width = 0x200;
    g_BridgeView.height = 0x154;
    g_BridgeView.centerX = 0x100;
    g_BridgeView.centerY = 0xAA;
    g_BridgeView.fov = 45.0f;
    g_BridgeView.nearClip = 0.1171875f;
    g_BridgeView.farClip = 97.65625f;
    hal_MtxIdentity(&g_BridgeView.mtx);
    Model_InitSystem(1);
    dl_append_rect_arg_b_set(1);
    dl_append_rect_arg_a_set(0);
    F5_PTR_SET(g_BridgePool, void, LayerPool_Create(0x40));
    for (i = 0; i < 4; i++) {
        F5_PTR_SET(g_BridgeLights[i].prev, struct HalLight, (i == 0) ? NULL : &g_BridgeLights[i - 1]);
        F5_PTR_SET(g_BridgeLights[i].next, struct HalLight, (i < 3) ? &g_BridgeLights[i + 1] : NULL);
        g_BridgeLights[i].type = 1;
        g_BridgeLights[i].pos.x = 0.0f;
        g_BridgeLights[i].pos.y = 0.0f;
        g_BridgeLights[i].pos.z = 0.0f;
        g_BridgeLights[i].dir.x = 0.0f;
        g_BridgeLights[i].dir.y = 1.0f;
        g_BridgeLights[i].dir.z = 0.0f;
        g_BridgeLights[i].color.x = 0.3f;
        g_BridgeLights[i].color.y = 0.3f;
        g_BridgeLights[i].color.z = 0.3f;
        g_BridgeLights[i].range = 0.0f;
        g_BridgeLights[i].intensity = 1.0f;
    }
    g_BridgeLights[1].type = 0;
    g_BridgeLights[1].color.x = 0.1f;
    g_BridgeLights[1].color.y = 0.1f;
    g_BridgeLights[1].color.z = 0.1f;
    g_BridgeLights[2].type = 2;
    g_BridgeLights[2].pos.x = 0.0f;
    g_BridgeLights[2].pos.z = 0.0f;
    g_BridgeLights[2].color.x = 1.0f;
    g_BridgeLights[2].color.y = 1.0f;
    g_BridgeLights[2].color.z = 1.8f;
    g_BridgeLights[2].pos.y = -8.0f;
    g_BridgeLights[2].range = 55.0f;
    g_BridgeLights[3].type = 2;
    g_BridgeLights[3].pos.x = 0.0f;
    g_BridgeLights[3].pos.y = 0.0f;
    g_BridgeLights[3].pos.z = 0.0f;
    g_BridgeLights[3].color.x = 0.8f;
    g_BridgeLights[3].color.y = 0.8f;
    g_BridgeLights[3].color.z = 0.8f;
    g_BridgeLights[3].range = 250.0f;
    F5_PTR_SET(g_BridgeLevelScene, void, level_objects_load("frontend/bridge"));
    F5_PTR_SET(g_BridgeLevelObjs[0].name, char, "+bridge");
    F5_PTR_SET(g_BridgeLevelObjs[1].name, char, "-console");
    F5_PTR_SET(g_BridgeLevelObjs[2].name, char, "-steps");
    F5_PTR_SET(g_BridgeLevelObjs[3].name, char, "-lights");
    hob_model_init();
    hob_model_load("frontend/bridge/bridge", 0, 0, 0);
    for (i = 0; i < 4; i++) {
        SceneObj *obj;
        F5_PTR_SET(g_BridgeLevelObjs[i].inst, ModelInst, hob_inst_create(Hangar_ExtractModelName(F5_PTR_GET(g_BridgeLevelObjs[i].name, char))));
        hal_MtxIdentity(&F5_PTR_GET(g_BridgeLevelObjs[i].inst, ModelInst)->mtx);
        Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[i].inst, ModelInst), 0, 0x14800000, 0);
        obj = Actor_FindIn(F5_PTR_GET(g_BridgeLevelScene, void), F5_PTR_GET(g_BridgeLevelObjs[i].name, char) + 1);
        F5_PTR_SET(g_BridgeLevelObjs[i].obj, SceneObj, obj);
        g_BridgeLevelObjs[i].pos = obj->pos;
        F5_PTR_SET(g_BridgeLevelObjs[i].rotPtr, Vec3, &obj->rot);
        g_BridgeLevelObjs[i].scale = obj->scale;
    }
    Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[0].inst, ModelInst), 0, 0x40000, 0);
    terrain_tex_cache_init(0);
    Font_Load(F5_PTR_GET(g_BridgePool, void), 0, 0xA, 0x80);
    Font_Load(F5_PTR_GET(g_BridgePool, void), 2, 2, 0x80);
    Font_Load(F5_PTR_GET(g_BridgePool, void), 6, 1, 0x200);
    Font_SetLayoutMode(2, 0x200, 0);
    Font_AddLayersToPool(0, 0xA);
    Font_AddLayersToPool(2, 0xA);
    Font_AddLayersToPool(6, 0x14);
    Font_SetLayerColour(0, 0, &g_BridgeTextColour);
    Font_SetLayerColour(0, 1, &g_BridgeTextColour);
    Font_SetLayerColour(0, 2, &g_BridgeTitleColour);
    Font_SetLayerColour(0, 3, &g_BridgeTitleColour);
    Bridge_SetBriefingText(0, 0);
    F5_PTR_SET(g_BridgeTitleFade, void, FontFade_Create(0, string_table_get(g_BridgeCurrLevel), 0x10, 0, -0x100, 0x75));
    F5_PTR_SET(g_BridgeStatus, void, FontFade_Create(0, string_table_get(0x39), 0x10, 2, -0x100, -0xA3));
    Font_SetLayerColour(2, 0, &g_BridgeTextColour);
    Font_SetText(2, string_table_get(0x36), 0, -0x100, 0x97);
    Font_SetLayerColour(6, 0, &g_BridgeCraftAvailTint);
    F5_PTR_SET(g_BridgeGlowText, void, FontGlow_Create(6, 0x3C, 0, -0x94, -0x5F, 0x96, 1.35f));
    sprintf(buf, "level%d", g_BridgeCurrLevel);
    F5_PTR_SET(g_BridgeLevelBackdrop, void, backdrop_jpeg_create(buf, 2, 0x40, 0x14, 4, g_GameThreadId));
    F5_PTR_SET(g_BridgeCardA, FontLayer, Backdrop_GetLayer(F5_PTR_GET(g_BridgeLevelBackdrop, void)));
    F5_PTR_SET(g_BridgeCardB, FontLayer, &g_BridgeCardCopy);
    F5_PTR_GET(g_BridgeCardA, FontLayer)->flags |= 0x09000003;
    *F5_PTR_GET(g_BridgeCardB, FontLayer) = *F5_PTR_GET(g_BridgeCardA, FontLayer);
    Bridge_UpdateIcons();
    Bridge_LoadCraftIcons(F5_PTR_GET(g_BridgePool, void));
    Bridge_InitFonts(g_BridgeCurrLevel);
    ui_layer_list_insert_sorted(F5_PTR_GET(g_BridgePool, void), F5_PTR_GET(g_BridgeCardA, FontLayer), 0xA);
    ui_layer_list_insert_sorted(F5_PTR_GET(g_BridgePool, void), F5_PTR_GET(g_BridgeCardB, FontLayer), 0xA);
    LayerPool_SetVisible(F5_PTR_GET(g_BridgePool, void), F5_PTR_GET(g_BridgeCardA, FontLayer), 1);
    LayerPool_SetVisible(F5_PTR_GET(g_BridgePool, void), F5_PTR_GET(g_BridgeCardB, FontLayer), 1);
    Bridge_ShowCraftInfo(F5_PTR_GET(g_BridgePool, void), g_BridgeCurrLevel);
    jpeg_stream_start(5);
    g_BridgePopup = 0;
    g_BridgeStateA = 0;
}

#define LINK_MODEL(m) \
    do { \
        if (F5_PTR_SET((m)->node.next, struct ListNode, F5_PTR_GET(g_BridgeView.root, struct ListNode)) != NULL) { \
            F5_PTR_SET(F5_PTR_GET((m)->node.next, struct ListNode)->prev, struct ListNode, &(m)->node); \
        } \
        F5_PTR_SET((m)->node.prev, struct ListNode, NULL); \
        F5_PTR_SET(g_BridgeView.root, struct ListNode, &(m)->node); \
    } while (0)
s32 Bridge_Run(void) {
    g_BridgeDt = frame_timer_step_dt();
    pad_records_pump();
    pad_button_states_update();
    g_BridgeClock += g_BridgeDt * 30.0f;
    dc0_retry_wait();
    Bridge_UpdateBriefing(g_BridgeDt);
    Bridge_Update();
    Bridge_UpdateGlow();
    Bridge_UpdateSpeech(g_BridgeDt);
    FontFade_Update(F5_PTR_GET(g_BridgeTitleFade, void), g_BridgeFadeScale, g_BridgeDt);
    FontFade_Update(F5_PTR_GET(g_BridgeStatus, void), g_BridgeFadeScale, g_BridgeDt);
    g_BridgeHlAlpha += g_BridgeHlRate * g_BridgeDt;
    if (g_BridgeHlAlpha > 1.0f) {
        g_BridgeHlAlpha = 1.0f;
    }
    if (g_BridgeHlAlpha < 0.0f) {
        g_BridgeHlAlpha = 0.0f;
    }
    Bridge_SetHighlight(g_BridgeCurrLevel, g_BridgePrevSel, g_BridgeHlAlpha);
    Font_SetLayerAlpha(2, 0, (u8)(g_BridgeFadeScale * 255.0f));
    Bridge_UpdateModels(g_BridgeDt);
    F5_PTR_SET(g_BridgeView.root, struct ListNode, NULL);
    Bridge_UpdateCamera();
    LINK_MODEL(F5_PTR_GET(g_BridgeLevelObjs[3].inst, ModelInst));
    LINK_MODEL(F5_PTR_GET(g_BridgeLevelObjs[1].inst, ModelInst));
    LINK_MODEL(F5_PTR_GET(g_BridgeLevelObjs[2].inst, ModelInst));
    LINK_MODEL(F5_PTR_GET(g_BridgeLevelObjs[0].inst, ModelInst));
    ring_cursor_zeroer();
    F5_PTR_SET(g_BridgeView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_BridgePool, void)));
    dl_segment_begin(&g_BridgeView);
    dl_frame_seal();
    frame_post_seal_gc();
    Bridge_CheckExit();
    if (Fade_Update(F5_PTR_GET(g_BridgePool, void), &g_BridgeView, g_BridgeDt)) {
        { s32 r = 0xFFFFFE; if (g_BridgeResult != 0xFFFFFE) r = g_BridgeResult; return r; }
    }
    return 0xFFFFFF;
}

static __inline__ void Bridge_StopGlowText(void) {
    FontGlow_StartErase(F5_PTR_GET(g_BridgeGlowText, void));
    if (g_BridgeVoice != -1) {
        sndFXKeyOff(g_BridgeVoice);
        g_BridgeVoice = -1;
    }
}

void Bridge_Update(void) {
    HalMatrix view;
    u8 scratch;

    g_BridgeYaw += g_BridgeDt * 5.0f;
    if (g_BridgeYaw >= 360.0f) {
        g_BridgeYaw -= 360.0f;
    }

    switch (g_BridgePopup) {
    case BRIDGE_POPUP_IDLE:
        if (g_BridgeShown != g_BridgeCurrLevel) {
            sndFXPitchbend(sndFXStart(0x2B, 0x51, 0x40), 0);
            g_BridgeTransT = 0.0f;
            g_BridgePopup = BRIDGE_POPUP_CLOSING;
        }
        break;
    case BRIDGE_POPUP_CLOSING:
        g_BridgeTransT += g_BridgeDt * 1.2717f;
        if (g_BridgeTransT > 1.0f) {
            g_BridgeTransT = 1.0f;
        }
        g_BridgeIntro = 1.0f - math_ease_in_out_quad(g_BridgeTransT);
        if (g_BridgeTransT >= 1.0f) {
            if (g_BridgeChosen == 1) {
                if (!Fade_IsActive()) {
                    Bridge_FadeMusic();
                }
                g_BridgeStateA = BRIDGE_STATE_LEAVING;
                g_BridgeResult = g_BridgeCurrLevel;
            } else {
                g_BridgePopupClosedFlag = 0;
                g_BridgePopup = BRIDGE_POPUP_LOADING;
                g_BridgeShown = g_BridgeCurrLevel;
                if (g_BridgeKeepPicture == 0) {
                    sprintf(g_BridgePictureName, "level%d", g_BridgeShown);
                    jpeg_stream_request(F5_PTR_GET(g_BridgeLevelBackdrop, void), g_BridgePictureName);
                    Bridge_ShowCraftInfo(F5_PTR_GET(g_BridgePool, void), g_BridgeShown);
                }
            }
        }
        break;
    case BRIDGE_POPUP_LOADING:
        if (jpeg_stream_is_done(&scratch) || g_BridgeKeepPicture != 0) {
            sndFXPitchbend(sndFXStart(0x2B, 0x51, 0x40), 0x3000);
            g_BridgeTransT = 0.0f;
            g_BridgeKeepPicture = 0;
            g_BridgePopup = BRIDGE_POPUP_OPENING;
        }
        break;
    case BRIDGE_POPUP_OPENING: {
        f32 s;
        g_BridgeTransT += g_BridgeDt * 1.2717f;
        if (g_BridgeTransT > 1.0f) {
            g_BridgeTransT = 1.0f;
        }
        g_BridgeIntro = s = math_ease_in_out_quad(g_BridgeTransT);
        if (g_BridgeOpening == 1) {
            g_BridgeLightY = math_ease_in_out_quad(g_BridgeTransT) * -300.0f;
            g_BridgeFadeScale = s;
            g_BridgeCamPitch = (1.0f - s) * -8.0f + s * -1.6f;
            g_BridgeCamY = (1.0f - s) * -6.1f + s * -3.6f;
            g_BridgeCamZ = (1.0f - s) * -43.0f + s * -36.5f;
        }
        if (g_BridgeTransT == 1.0f) {
            if (g_BridgeOpening == 1) {
                g_BridgeLight2Next = 0;
                Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[2].inst, ModelInst), NULL, 0x20000000, 0);
                Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[3].inst, ModelInst), NULL, 0x20000000, 0);
                Particle_UncacheModel(F5_PTR_GET(g_BridgeLevelObjs[2].inst, ModelInst));
                Particle_UncacheModel(F5_PTR_GET(g_BridgeLevelObjs[3].inst, ModelInst));
                attract_state_word_set_a(1);
                g_BridgeOpening = 0;
            }
            g_BridgeTransT = 0.0f;
            g_BridgeStateA = (g_BridgeBriefing == 1) ? 3 : 2;
            g_BridgeSpeechDone = 0;
            g_BridgePopup = 0;
        }
        break;
    }
    }

    if ((g_BridgeStateA == 2 || g_BridgeStateA == 3) && g_BridgePopup == 0 && g_BridgeGlowDir == 0 &&
        ((Input_GetMenuKeys(g_BridgePlayer) & 0xF) != 0 || g_BridgeTextPending != 0)) {
        g_BridgeTextPending = 0;
        if (g_BridgeTextOn == 0) {
            if (FontGlow_IsIdle(F5_PTR_GET(g_BridgeGlowText, void))) {
                g_BridgeTextOn = 1;
                Font_SetLayoutMode(5, 0, 0x128);
                FontGlow_Start(F5_PTR_GET(g_BridgeGlowText, void), (s32)F5_PTR_ADDR(string_table_get(g_BridgeCurrLevel + 0x21)), 8);
                Font_SetLayoutMode(2, 0x200, 0);
                g_BridgeGlowDir = -1;
            }
        } else {
            Bridge_StopGlowText();
            g_BridgeGlowPending = 1;
            g_BridgeSpeechDone = 1;
            g_BridgeSpeechTimer = -10.0f;
        }
    }

    switch (g_BridgeStateA) {
    case BRIDGE_STATE_START:
        g_BridgeIntroT = 0.0f;
        g_BridgeBob = 0.0f;
        g_BridgeLightY = 0.0f;
        g_BridgeOpening = 1;
        g_BridgeChosen = 0;
        g_BridgeIntro = 0.0f;
        g_BridgeOpeningReserved = 0;
        g_BridgeFadeScale = 0.0f;
        g_BridgeStateA = BRIDGE_STATE_INTRO_WAIT;
        g_BridgeKeepPicture = 0;
        g_BridgeTextPending = 0;
        g_BridgeFlicker = 5.0f;
        g_BridgeCamPitch = -8.0f;
        g_BridgeCamY = -6.1f;
        g_BridgeCamZ = -43.0f;
        g_BridgeFadeT = 0.8f;
    case BRIDGE_STATE_INTRO_WAIT:
        g_BridgeIntroT += g_BridgeDt;
        if (g_BridgeIntroT >= 0.5f) {
            g_BridgeIntroT = 0.0f;
            g_BridgeStateA = BRIDGE_STATE_LEVEL_LIST;
            g_BridgeTransT = 0.0f;
            g_BridgePopup = BRIDGE_POPUP_OPENING;
            sndFXPitchbend(sndFXStart(0x2B, 0x51, 0x40), 0x3000);
            g_BridgeHlRate = 1.0f;
        }
        break;
    case BRIDGE_STATE_LEVEL_LIST:
        g_BridgeIntroT += g_BridgeDt;
        g_BridgeBob = g_BridgeIntroT / 5.0f;
        if (g_BridgeBob >= 0.3f) {
            g_BridgeBob = 0.3f;
        }
        if (Input_GetMenuKeys(g_BridgePlayer) & 0x800200) {
            g_BridgePrevSel = g_BridgeCurrLevel;
            if (g_BridgeCurrLevel > 0) {
                g_BridgeCurrLevel--;
            }
        check_level:
            if (g_BridgePrevSel != g_BridgeCurrLevel) {
                sndFXStart(0x16, 0x64, 0x40);
                FontFade_SetText(F5_PTR_GET(g_BridgeTitleFade, void), string_table_get(g_BridgeCurrLevel));
                if (F5_PTR_GET(g_BridgeSpeech, void) != NULL) {
                    Scroller_RequestStop(F5_PTR_GET(g_BridgeSpeech, void));
                }
                g_BridgeSpeechTimer = 1.0f;
                if (g_BridgeTextOn != 0) {
                    Bridge_StopGlowText();
                    g_BridgeGlowPending = 1;
                    g_BridgeTextOn = 0;
                    g_BridgeTextPending = 1;
                }
            }
        } else if (Input_GetMenuKeys(g_BridgePlayer) & 0x400100) {
            g_BridgePrevSel = g_BridgeCurrLevel;
            if ((1 << (g_BridgeCurrLevel + 1)) & g_BridgeUnlockMask) {
                g_BridgeCurrLevel++;
            }
            goto check_level;
        } else if ((Input_GetMenuKeys(g_BridgePlayer) & 0x9000) && !FontFade_IsBusy(F5_PTR_GET(g_BridgeStatus, void)) && g_BridgePopup == 0) {
            if (g_BridgeTextOn != 0) {
                Bridge_StopGlowText();
                g_BridgeTextOn = 0;
                g_BridgeGlowPending = 1;
            }
            sndFXStart(0x17, 0x5F, 0x40);
            FontFade_SetText(F5_PTR_GET(g_BridgeStatus, void), string_table_get(0x3A));
            Bridge_SetBriefingText(g_BridgeCurrLevel, 0);
            Bridge_ShowCraftInfo(F5_PTR_GET(g_BridgePool, void), g_BridgeCurrLevel);
            g_BridgeStateA = BRIDGE_STATE_BRIEFING;
            g_BridgeBriefing = 1;
            g_BridgeHlRate = -1.0f;
        }
        break;
    case BRIDGE_STATE_BRIEFING:
        if ((Input_GetMenuKeys(g_BridgePlayer) & 0x9000) && !FontFade_IsBusy(F5_PTR_GET(g_BridgeStatus, void)) && g_BridgeChosen == 0) {
            if (g_BridgeTextOn != 0) {
                Bridge_StopGlowText();
                g_BridgeTextOn = 0;
                g_BridgeGlowPending = 1;
            }
            sndFXStart(0x17, 0x5F, 0x40);
            sndSeqVolume(0, 1000, g_BridgeSong, 1);
            sndVolume(0, 1000, 0xFE);
            g_BridgeChosen = 1;
            g_BridgeKeepPicture = 1;
            g_BridgeShown = 0xFF;
            g_BridgeStateA = BRIDGE_STATE_LEAVING;
        }
        break;
    case BRIDGE_STATE_LEAVING:
        break;
    }

    hal_MtxIdentity(&view);
    sincos_rotate_buffer_scaled(&view, g_BridgeCamPitch);
    vec3_add_inplace(&view, 0.0f, g_BridgeCamY, g_BridgeCamZ + __sinf(g_BridgeClock / 10.0f) * g_BridgeBob * 0.1f + 0.2f);
    rot_matrix_angle_neg_call(&view, g_BridgeYaw);
    hal_MtxInverse(&g_BridgeViewMatrix, &view);
}

#define Bridge_QueueIcon(idx) \
    g_BridgeIcons[idx].flags |= 0x20; \
    do { \
        ListNode *n = &g_BridgeIcons[idx].node; \
        F5_PTR_SET(n->next, struct ListNode, F5_PTR_GET(g_BridgeView.root, struct ListNode)); \
        if (F5_PTR_GET(n->next, struct ListNode) != NULL) { \
            F5_PTR_SET(F5_PTR_GET(n->next, struct ListNode)->prev, struct ListNode, n); \
        } \
        F5_PTR_SET(n->prev, struct ListNode, NULL); \
        F5_PTR_SET(g_BridgeView.root, struct ListNode, n); \
    } while (0)
void Bridge_UpdateCamera(void) {
    f32 angles[3] = {-67.0f, 9.37f, 82.82f};
    Vec3 spots[3] = {{-11.31f, 3.39f, 4.71f}, {-1.47f, 3.39f, -12.15f}, {12.27f, 3.39f, 1.59f}};
    Vec3 upv = {0.0f, 1.0f, 0.0f};
    Vec3 dir;
    Vec3 axis;
    Quat q;
    u8 i;

    hal_MtxSetScale(g_BridgeIcons[0].local, math_ease_in_out_quad(g_BridgeIntro) * 11.0f + 1.0f, 4.0f, 8.0f);
    rot_matrix_angle_neg_call(g_BridgeIcons[0].local, g_BridgeYaw);
    vec3_add_inplace(g_BridgeIcons[0].local, 0.0f, 5.8f, 0.0f);
    g_BridgeIcons[0].alpha = (u8)(u32)(__sinf(g_BridgePulse / 8.0f) * 100.0f + 155.0f);
    Bridge_QueueIcon(0);

    for (i = 1; i < 4; i++) {
        hal_MtxSetScale(g_BridgeIcons[i].local, 0.2f,
            ((1.0f - g_BridgeIntro) * 4.0f + 2.5f) + (f32)(Rand_Next() & 0x1F) / 64.0f, 8.0f);
        rot_matrix_angle_fill(g_BridgeIcons[i].local,
            ((g_BridgeIntro * 0.9f + 0.1f) * (f32)((Rand_Next() & 0x7F) - 0x40)) / 1.3f);
        rot_matrix_angle_neg_call(g_BridgeIcons[i].local, g_BridgeYaw);
        vec3_add_inplace(g_BridgeIcons[i].local, 0.0f, 5.8f, 0.0f);
        Bridge_QueueIcon(i);
    }

    for (i = 4; i < 7; i++) {
        f32 s = g_BridgeIntro * 8.0f + 0.1f;
        s32 idx;

        hal_MtxSetScale(g_BridgeIcons[i].local, s, s, s);
        idx = i - 4;
        rot_matrix_angle_neg_call(g_BridgeIcons[i].local, angles[idx]);
        dir.x = -(spots - 4)[i].x;
        dir.y = -(spots - 4)[i].y;
        dir.z = -(spots - 4)[i].z;
        hal_VecCross(&axis, &dir, &upv);
        drive_trig_pair_step(&q, &axis, 40.0f);
        quat_to_matrix_convert_b(g_BridgeIcons[i].local, &q);
        vec3_add_inplace(g_BridgeIcons[i].local, spots[idx].x, spots[idx].y, spots[idx].z);
        g_BridgeIcons[i].alpha = (u8)(u32)(__sinf(g_BridgePulse / 8.0f) * 40.0f + 95.0f);
        Bridge_QueueIcon(i);
    }
}

void Bridge_CheckExit(void) {
    u8 cond = 0;

    if (((g_BridgeStateA == 2) || (g_BridgeStateA == 3)) && (g_BridgePopup == 0) && (g_BridgeGlowDir == 0)) {
        if ((Input_GetMenuKeys(g_BridgePlayer) & 0x4000) && (g_BridgeLeaveAsked == 0)) {
            cond = 1;
        }
    }
    if ((cond || (g_BridgeLeaveAsked != 0)) && !FontFade_IsBusy(F5_PTR_GET(g_BridgeStatus, void))) {
        if (g_BridgeTextOn != 0) {
            FontGlow_StartErase(F5_PTR_GET(g_BridgeGlowText, void));
            if (g_BridgeVoice != -1) {
                sndFXKeyOff(g_BridgeVoice);
                g_BridgeVoice = -1;
            }
            g_BridgeTextOn = 0;
            g_BridgeGlowPending = 1;
        }
        if (g_BridgeBriefing == 1) {
            FontFade_SetText(F5_PTR_GET(g_BridgeStatus, void), string_table_get(0x39));
            sndFXStart(0x18, 0x5F, 0x40);
            g_BridgeStateA = 2;
            g_BridgeBriefing = 0;
            g_BridgeHlRate = 1.0f;
            return;
        }
        if (!Fade_IsActive()) {
            Bridge_FadeMusic();
            g_BridgeStateA = 4;
            g_BridgePopup = 0;
            g_BridgeResult = 0xFFFFFE;
        }
    }
}

void Bridge_UpdateGlow(void) {
    if ((g_BridgeGlowPending != 0) && FontGlow_IsIdle(F5_PTR_GET(g_BridgeGlowText, void))) {
        g_BridgeGlowDir = 1;
        g_BridgeGlowPending = 0;
    }
    if (g_BridgeGlowDir == -1) {
        if (g_BridgeGlowAlpha <= 0.3f) {
            g_BridgeGlowAlpha = 0.3f;
            g_BridgeGlowDir = 0;
        } else {
            g_BridgeGlowAlpha -= g_BridgeDt;
            if (g_BridgeGlowAlpha <= 0.0f) {
                g_BridgeGlowAlpha = 0.0f;
            }
        }
    } else if (g_BridgeGlowDir == 1) {
        if (g_BridgeGlowAlpha >= 1.0f) {
            g_BridgeGlowAlpha = 1.0f;
            g_BridgeGlowDir = 0;
            g_BridgeTextOn = 0;
        } else {
            g_BridgeGlowAlpha += g_BridgeDt;
            if (g_BridgeGlowAlpha >= 1.0f) {
                g_BridgeGlowAlpha = 1.0f;
            }
        }
    }
}

void Bridge_UpdateModels(f32 dt) {
    f32 pulse;
    f32 c;
    f32 base;
    f32 sx;
    f32 sy;
    f32 fadeT;
    f32 v;
    f32 w;
    u32 i;

    F5_PTR_GET(g_BridgeCardA, FontLayer)->rgba[3] = 0xD2;
    F5_PTR_GET(g_BridgeCardB, FontLayer)->rgba[3] = 0x8C;

    if (g_BridgeStateA == 2 || g_BridgeStateA == 3) {
        g_BridgeFlicker -= dt;
        if (g_BridgeFlicker < 0.0f) {
            if (g_BridgeFlicker + dt >= 0.0f) {
                sndFXStart(0x2C, 0x50, 0x40);
            }
            F5_PTR_GET(g_BridgeCardB, FontLayer)->rgba[3] = (u8)((Rand_Next() % 63) + 0x50);
            if (g_BridgeFlicker < -0.4f) {
                g_BridgeFlicker = (f32)(Rand_Next() & 7) + 2.0f;
            }
        }
    }

    pulse = __sinf(g_BridgePulse / 8.0f) * 0.3f + 0.6f;
    if ((g_BridgePopup == 1 || g_BridgePopup == 3) && g_BridgeStateA != 4) {
        pulse *= g_BridgeIntro;
    }
    g_BridgeLights[2].color.z = pulse;
    g_BridgeLights[3].pos.y = g_BridgeLightY;
    g_BridgeLights[2].color.x = pulse * 0.25f;
    g_BridgeLights[2].color.y = pulse * 0.4f;

    if (g_BridgePopup != 2 && g_BridgeStateA != 4) {
        if ((g_RenderFrameCount & 1) == 0 || g_RenderFrameCount < 2 || g_BridgeOpening == 0) {
            Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[0].inst, ModelInst), NULL, 0x20, 0x100000);
            Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[1].inst, ModelInst), NULL, 0x20, 0x100000);
        }
        if ((g_RenderFrameCount & 1) != 0 || g_RenderFrameCount < 2 || g_BridgeOpening == 0) {
            Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[2].inst, ModelInst), NULL, 0x20, 0x100000);
            Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[3].inst, ModelInst), NULL, 0x20, 0x100000);
        }
        g_BridgePulse += dt * 30.0f;
    } else {
        Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[0].inst, ModelInst), NULL, 0, 0x20);
        Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[1].inst, ModelInst), NULL, 0, 0x20);
        Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[2].inst, ModelInst), NULL, 0, 0x20);
        Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[3].inst, ModelInst), NULL, 0, 0x20);
    }

    c = __sinf(g_BridgeClock / 3.0f);
    base = (math_ease_in_out_quad(g_BridgeIntro) * 0.85f + 0.15f) * 0.9f;
    F5_PTR_GET(g_BridgeCardA, FontLayer)->rgba[0] = (u8)(u32)(c * 24.0f + 200.0f);
    F5_PTR_GET(g_BridgeCardA, FontLayer)->rgba[1] = (u8)(u32)(c * 24.0f + 200.0f);
    F5_PTR_GET(g_BridgeCardA, FontLayer)->rgba[2] = (u8)(u32)(c * 25.0f + 230.0f);

    sx = __sinf(g_BridgeClock / 13.0f) * 0.03f + base;
    sy = __sinf(g_BridgeClock / 19.0f) * 0.03f + base;
    F5_PTR_GET(g_BridgeCardA, FontLayer)->scaleX = sx;
    F5_PTR_GET(g_BridgeCardA, FontLayer)->x = sx * -160.0f;
    F5_PTR_GET(g_BridgeCardA, FontLayer)->scaleY = sy;
    F5_PTR_GET(g_BridgeCardA, FontLayer)->y = sy * -105.0f - 45.0f;

    if (g_BridgeFlicker < 0.0f) {
        sx += (f32)(Rand_Next() & 0xF) / 100.0f;
        sy += (f32)(Rand_Next() & 0xF) / 100.0f;
        c = (f32)(Rand_Next() & 0xF) / 15.0f;
    }

    F5_PTR_GET(g_BridgeCardB, FontLayer)->rgba[0] = (u8)(u32)(c * 25.0f + 230.0f);
    F5_PTR_GET(g_BridgeCardB, FontLayer)->rgba[2] = (u8)(u32)(c * 24.0f + 200.0f);
    F5_PTR_GET(g_BridgeCardB, FontLayer)->rgba[1] = (u8)(u32)(c * 24.0f + 200.0f);
    F5_PTR_GET(g_BridgeCardB, FontLayer)->x = sx * -160.0f + (f32)(Rand_Next() & 3);
    F5_PTR_GET(g_BridgeCardB, FontLayer)->y = sy * -105.0f - 45.0f + (f32)(Rand_Next() & 1);
    F5_PTR_GET(g_BridgeCardB, FontLayer)->scaleX = sx;
    F5_PTR_GET(g_BridgeCardB, FontLayer)->scaleY = sy;

    if (g_BridgeBriefing == 1) {
        if (g_BridgeFadeT > 0.09f) {
            g_BridgeFadeT -= dt;
            if (g_BridgeFadeT < 0.09f) {
                g_BridgeFadeT = 0.09f;
            }
        }
    } else if (g_BridgeFadeT < 0.8f) {
        g_BridgeFadeT += dt;
        if (g_BridgeFadeT > 0.8f) {
            g_BridgeFadeT = 0.8f;
        }
    }

    fadeT = g_BridgeFadeT;
    F5_PTR_GET(g_BridgeCardA, FontLayer)->rgba[3] = (u8)(u32)((f32)F5_PTR_GET(g_BridgeCardA, FontLayer)->rgba[3] * g_BridgeIntro * math_ease_in_out_quad(g_BridgeGlowAlpha) * fadeT);
    F5_PTR_GET(g_BridgeCardB, FontLayer)->rgba[3] = (u8)(u32)((f32)F5_PTR_GET(g_BridgeCardB, FontLayer)->rgba[3] * g_BridgeIntro * math_ease_in_out_quad(g_BridgeGlowAlpha) * fadeT);

    pulse = g_BridgeGlowAlpha;
    if (g_BridgeBriefing != 1) {
        c = 0.0f;
    } else {
        c = g_BridgeIntro * 245.0f * pulse;
        if (g_BridgeFlicker < 0.0f) {
            c = g_BridgeIntro * (f32)((s16)(Rand_Next() % 63) + 0x50);
        }
    }

    for (i = 0; i < 9; i++) {
        u32 mask = Level_GetCraftMaskBasic(g_BridgeCurrLevel);
        u32 bit = (1 << i) & ~0x100;
        if (mask & bit) {
            g_BridgeShipLayers[i].rgba.a = (u8)(u32)c;
            g_BridgeShipLayers[i].sx = sx * g_BridgeShipScaleX[i];
            g_BridgeShipLayers[i].sy = sy * g_BridgeShipScaleY[i];
            g_BridgeShipLayers[i].x = (f32)g_BridgeShipPos[i].x - ((g_BridgeShipLayers[i].sx * 64.0f - 64.0f) * 0.5f);
            g_BridgeShipLayers[i].y = (f32)g_BridgeShipPos[i].y - ((g_BridgeShipLayers[i].sy * 64.0f - 64.0f) * 0.5f);
            LayerPool_SetVisible(F5_PTR_GET(g_BridgePool, void), &g_BridgeShipLayers[i], c != 0.0f);
        }
    }

    v = 1.0f - (g_BridgeFadeT - 0.09f) * 1.4084506f;
    if (v < 0.0f) {
        v = 0.0f;
    }
    if (v > 1.0f) {
        v = 1.0f;
    }
    if (g_BridgeStateA == 4) {
        v *= g_BridgeIntro;
    }
    w = (g_BridgeGlowAlpha - 0.3f) * 1.4285715f;
    if (w < 0.0f) {
        w = 0.0f;
    }
    if (w > 1.0f) {
        w = 1.0f;
    }
    v *= w;
    Font_SetLayerAlpha(2, 1, (u8)(u32)(v * 255.0f));
}

void Bridge_UpdateIcons(void) {
    u32 i;
    u32 j;

    for (i = 0; i < 7; i++) {
        TriObj *obj = (TriObj *)&g_BridgeIcons[i];
        obj->child = 0;
        obj->parent = 0;
        obj->nodePrev = 0;
        obj->nodeNext = 0;
        F5_PTR_SET(obj->meshList, void, &obj->meshNext);
        obj->nodeFlags = 0;

        obj->meshPrev = 0;
        obj->meshNext = 0;
        obj->meshParent = 0;
        obj->meshFlags = 0x09000009;
        obj->numVerts = 3;
        obj->numColors = 0;
        obj->meshReserved = 0;
        obj->numNormals = 0;
        F5_PTR_SET(obj->polyGroups, void, &obj->groupNext);
        F5_PTR_SET(obj->objVerts, Vec3, obj->verts);
        obj->normals = 0;
        node_pending_pair_clear(&obj->meshNext);

        obj->groupPrev = 0;
        obj->groupNext = 0;
        F5_PTR_SET(obj->polys, void, &obj->polyFlags);
        obj->numPolys = 1;
        obj->polyFlags = 0x10;
        obj->polyRenderMode = 0x080C5000;
        obj->polyMaterial = 0;
        obj->polyFlags |= 0x82;
        obj->polyMaterial = 0;

        for (j = 0; j < 3; j++) {
            obj->idx[j] = j;
        }
        if (i == 0) {
            obj->col[0][0] = 0xB4;
            obj->col[0][1] = 0xB4;
            obj->col[0][2] = 0xF5;
            obj->col[0][3] = 0;
            obj->col[1][0] = 0xB4;
            obj->col[1][1] = 0xB4;
            obj->col[1][2] = 0xF5;
            obj->col[1][3] = 0;
            obj->col[2][0] = 0;
            obj->col[2][1] = 0;
            obj->col[2][2] = 0xA0;
            obj->col[2][3] = 0;
        } else if (i < 4) {
            obj->col[0][0] = 0xFF;
            obj->col[0][1] = 0xFF;
            obj->col[0][2] = 0xFF;
            obj->col[0][3] = 0;
            obj->col[1][0] = 0xFF;
            obj->col[1][1] = 0xFF;
            obj->col[1][2] = 0xFF;
            obj->col[1][3] = 0;
            obj->col[2][0] = 0x50;
            obj->col[2][1] = 0x50;
            obj->col[2][2] = 0xFF;
            obj->col[2][3] = 0xC8;
        } else {
            obj->col[0][0] = 0;
            obj->col[0][1] = 0;
            obj->col[0][2] = 0x37;
            obj->col[0][3] = 0;
            obj->col[1][0] = 0;
            obj->col[1][1] = 0;
            obj->col[1][2] = 0x37;
            obj->col[1][3] = 0;
            obj->col[2][0] = 0x1E;
            obj->col[2][1] = 0x1E;
            obj->col[2][2] = 0xE1;
            obj->col[2][3] = 0x9B;
        }

        {
            Vec3 *v = F5_PTR_GET(obj->objVerts, Vec3);
            v[0].x = 1.0f;
            v[0].y = -2.0f;
            v[0].z = 0.0f;
            v[1].x = -1.0f;
            v[1].y = -2.0f;
            v[1].z = 0.0f;
            v[2].x = 0.0f;
            v[2].y = 0.0f;
            v[2].z = 0.0f;
        }
    }
}

void Bridge_LoadCraftIcons(void *pool) {
    char path[0x20];
    char *names[9] = {"xwing", "ywing", "awing", "vwing", "speeder", "falcon", "interceptor", "t16", "xwing"};
    HalMat mat;
    u32 i;

    for (i = 0; i < 9; i++) {
        TexFile *tf;
        TexInfo *tex;

        sprintf(path, "blueprints/%s", names[i]);
        tf = asset_load_file(path);
        tex = &tf->tex;
        tex_hdr_relocate(tex, tex);
        mat.flags = 1;
        name_table_entry_walk(mat.name, F5_PTR_GET(tex->name, char));
        tex->flags = 0x2004;
        g_BridgeShipImages[i] = hal_MaterialCreateAuto(&mat, tex, 1);
        mem_fill_byte_fast(&g_BridgeShipLayers[i], 0, 0x30);
        F5_PTR_SET(g_BridgeShipLayers[i].tiles, u16, &g_BridgeShipImages[i]);
        g_BridgeShipLayers[i].rows = 1;
        g_BridgeShipLayers[i].cols = 1;
        g_BridgeShipLayers[i].sx = g_BridgeShipScaleX[i];
        g_BridgeShipLayers[i].sy = g_BridgeShipScaleY[i];
        g_BridgeShipLayers[i].flags = 3;
        g_BridgeShipLayers[i].rgba.r = 0;
        g_BridgeShipLayers[i].rgba.g = 0;
        g_BridgeShipLayers[i].rgba.b = 0;
        g_BridgeShipLayers[i].rgba.a = 0xFF;
        ui_layer_list_insert_sorted(pool, &g_BridgeShipLayers[i], 0xA);
        heap_free(tf);
    }
}

void Bridge_ShowCraftInfo(void *pool, u8 level) {
    u32 maskA;
    u32 maskB;
    s32 count;
    u32 i;
    s32 slot;

    maskA = Level_GetCraftMask(level) & ~0x100;
    maskB = Level_GetCraftMaskBasic(level) & ~0x100;
    count = 0;
    for (i = 0; i < 9; i++) {
        if (maskB & (1 << i)) {
            count++;
        }
    }
    slot = 0;
    for (i = 0; i < 9; i++) {
        if (maskB & (1 << i)) {
            f32 x = ((((f32)g_BridgeShipSlotPos[count - 1][slot].x / 1.5f) - 32.0f) * 512.0f) / 512.0f;
            f32 y;
            g_BridgeShipLayers[i].x = x;
            g_BridgeShipPos[i].x = (s16)x;
            y = ((((f32)g_BridgeShipSlotPos[count - 1][slot].y / 1.1f) - 75.0f) * 340.0f) / 340.0f;
            g_BridgeShipLayers[i].y = y;
            g_BridgeShipPos[i].y = (s16)y;
            slot++;
        }
        if (maskA & (1 << i)) {
            g_BridgeShipLayers[i].rgba = g_BridgeCraftAvailTint;
        } else {
            g_BridgeShipLayers[i].rgba = g_BridgeCraftLockedTint;
        }
        LayerPool_SetVisible(pool, &g_BridgeShipLayers[i], (maskB & (1 << i)) != 0);
    }
}

void Bridge_SetBriefingText(u8 level, s32 unused1) {
    char buf[256];
    u8 i;
    s32 cnt = 0;
    u32 mask = Level_GetCraftMaskBasic(level) & ~0x100;
    u16 y;

    for (i = 0; i < 9; i++) {
        if (mask & (1 << i)) {
            cnt++;
        }
    }
    sprintf(buf, "%s%s", string_table_get(0x5C), (g_PlayerCtrlFlags & 0x200) ? string_table_get(0x5F) : "");
    sprintf(buf + strlen(buf), "%s\n%s", string_table_get(0x61), string_table_get(0x5E));
    sprintf(buf + strlen(buf), "%s%s", (g_PlayerCtrlFlags & 0x10000) ? string_table_get(0x5F) : "", string_table_get(0x60));
    y = 0xFFD0;
    if (cnt == 1) {
        y = 0xFFFD;
    }
    Font_SetText(2, buf, 1, -0x100, (s16)y);
    Font_SetLayerColour(2, 1, &g_BridgeTextColour);
}

void Bridge_UpdateBriefing(f32 dt) {
    u16 speech_seq[2] = { 0, 0xFFFF };

    switch (FontGlow_Update(F5_PTR_GET(g_BridgeGlowText, void), dt)) {
    case FONTGLOW_EV_START:
        if (F5_PTR_GET(g_BridgeSpeech, void) == NULL) {
            speech_seq[0] = g_BridgeCurrLevel + 0x279;
            F5_PTR_SET(g_BridgeSpeech, void, SpeechQueue_Create(speech_seq, 0.7f, 0x6E));
            g_BridgeSpeechDone = 1;
            g_BridgeSpeechTimer = -10.0f;
        }
        g_BridgeVoice = sndFXStart(0x42, 0x32, 0x40);
        break;
    case FONTGLOW_EV_STEP_DONE:
        sndFXKeyOff(g_BridgeVoice);
        g_BridgeVoice = -1;
        break;
    case FONTGLOW_EV_END:
        if (F5_PTR_GET(g_BridgeSpeech, void) != NULL) {
            Scroller_RequestStop(F5_PTR_GET(g_BridgeSpeech, void));
        }
        sndFXKeyOff(g_BridgeVoice);
        sndFXStart(0x41, 0x55, 0x40);
        break;
    case FONTGLOW_EV_CLICK:
        sndFXStart(0x41, 0x55, 0x40);
        break;
    }
    if (g_BridgePopup == 0) {
        g_BridgeSpeechTimer -= dt;
        if ((g_BridgeSpeechTimer > -5.0f) && (g_BridgeSpeechTimer < 0.0f) && (g_BridgeSpeechDone == 0) && (F5_PTR_GET(g_BridgeSpeech, void) == NULL) && (g_BridgeStateA != 4)) {
            speech_seq[0] = g_BridgeCurrLevel + 0x279;
            F5_PTR_SET(g_BridgeSpeech, void, SpeechQueue_Create(speech_seq, 0.7f, 0x6E));
            g_BridgeSpeechDone = 1;
            g_BridgeSpeechTimer = -10.0f;
        }
    }
}

void Bridge_InitFonts(s32 unused0) {
    u8 i;

    Font_SetText(0, "XX", 6, -0x100, 0x72);
    Font_SetText(0, "XX", 9, -0x100, 0x72);
    Font_CentreLayer(0, 6, 1.0f);
    Font_CentreLayer(0, 9, 1.0f);
    LayerPool_SetPriority(F5_PTR_GET(g_BridgePool, void), (s32)F5_PTR_ADDR(Font_GetLayer(0, 6)), 0x19);
    LayerPool_SetPriority(F5_PTR_GET(g_BridgePool, void), (s32)F5_PTR_ADDR(Font_GetLayer(0, 9)), 0x19);
    Font_SetText(0, "{", 4, -0x100, 0x76);
    Font_SetText(0, "{", 7, -0x100, 0x76);
    Font_SetText(0, "}", 5, -0x100, 0x76);
    Font_SetText(0, "}", 8, -0x100, 0x76);
    for (i = 4; i < 10; i++) {
        Font_SetLayerAlpha(0, i, 0);
        Font_SetLayerColour(0, i, &g_BridgeTextColour);
        Font_CentreLayer(0, i, 1.0f);
    }
}

#define BRIDGE_PLACE_HIGHLIGHT(text_expr, base, markIndex, arrowL, arrowR, alpha) \
    { \
        text = (text_expr); \
        left = F5_PTR_GET(text->positions, s16)[0] - 0x22; \
        right = F5_PTR_GET(text->positions, s16)[text->cols * 2 - 2] + 0x1C; \
        F5_PTR_GET(Font_GetLayer(0, (base))->positions, s16)[0] = left + 2; \
        F5_PTR_GET(Font_GetLayer(0, (base) + 1)->positions, s16)[0] = right - 2; \
        mark = Font_GetLayer(0, (base) + 2); \
        { \
            u8 medal = g_GameState[(markIndex) + 0xC]; \
            u16 *t0 = F5_PTR_GET(mark->tiles, u16); u16 *t = F5_PTR(u16, F5_PTR_ADDR(t0) | (((u32)medal << 1) & 1U)); t0[0] = (medal != 0) ? (t[1] = Font_GetAlphaMaterial(0, medal + 1)) : (t[1] = 0xFFFF); \
        } \
        do { do { do { do { do { do { if (((u32)mark << 1) & 1U) mark = (FontLayer *)0; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); \
        F5_PTR_GET(mark->positions, s16)[0] = left - 2; \
        F5_PTR_GET(mark->positions, s16)[2] = right - 7; \
        if (text->rgba[3] < 0xFF) { \
            a = (u8)(u32)((f32)text->rgba[3] * (alpha)); \
        } else { \
            a = (u8)(u32)((alpha) * 254.0f); \
        } \
        Font_SetLayerAlpha(0, (base) + 2, a); \
        LayerPool_SetVisible(F5_PTR_GET(g_BridgePool, void), mark, F5_PTR_GET(mark->tiles, u16)[0] != 0xFFFF); \
        Font_SetLayerAlpha(0, (base), (arrowL) ? (u8)(u32)((f32)a * (__sinf(g_BridgeClock / 9.0f) * 0.5f + 0.5f)) : 0); \
        Font_SetLayerAlpha(0, (base) + 1, (arrowR) ? (u8)(u32)((f32)a * (__sinf(g_BridgeClock / 9.0f) * 0.5f + 0.5f)) : 0); \
    }
void Bridge_SetHighlight(u8 index, u8 slot, f32 alpha) {
    FontLayer *text;
    s16 left;
    s16 right;
    FontLayer *mark;
    u8 a;
    u8 arrowL = index != 0;
    u8 arrowR = (g_BridgeUnlockMask & (1 << (index + 1))) != 0;
    BRIDGE_PLACE_HIGHLIGHT(FontFade_GetFront(F5_PTR_GET(g_BridgeTitleFade, void)), 4, index, arrowL, arrowR, alpha)
    BRIDGE_PLACE_HIGHLIGHT(FontFade_GetBack(F5_PTR_GET(g_BridgeTitleFade, void)), 7, (u8)slot, arrowL, arrowR, alpha)
}

void Bridge_Shutdown(void) {
    sndSilence();
    do {

    } while (!(sndIsIdle() & 0xFF));
    present_barrier_and_frame_record_drain();
    Fade_End(F5_PTR_GET(g_BridgePool, void), &g_BridgeView);
    jpeg_stream_stop();
    speech_shutdown();
}

void Bridge_UpdateSpeech(f32 dt) {
    if ((F5_PTR_GET(g_BridgeSpeech, void) != NULL) && ((SpeechQueue_Update(F5_PTR_GET(g_BridgeSpeech, void), dt) & 0xFF) == 1)) {
        F5_PTR_SET(g_BridgeSpeech, void, NULL);
    }
}

void Bridge_FadeMusic(void) {
    sndSeqVolume(0, 0x190, g_BridgeSong, 1);
    sndVolume(0, 0x190, 0xFE);
    if (F5_PTR_GET(g_BridgeSpeech, void) != NULL) {
        Scroller_RequestStop(F5_PTR_GET(g_BridgeSpeech, void));
    }
    Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[2].inst, ModelInst), 0, 0x10000000, 0);
    Model_SetDrawFlags(F5_PTR_GET(g_BridgeLevelObjs[3].inst, ModelInst), 0, 0x10000000, 0);
    Particle_UncacheModel(F5_PTR_GET(g_BridgeLevelObjs[2].inst, ModelInst));
    Particle_UncacheModel(F5_PTR_GET(g_BridgeLevelObjs[3].inst, ModelInst));
    attract_state_word_set_b(1);
    Fade_Begin(F5_PTR_GET(g_BridgePool, void), &g_BridgeView, 24.0f);
}
