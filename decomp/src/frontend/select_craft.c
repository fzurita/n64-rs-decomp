/* @rodata_base_mod8 4 */
/* Merged Pure-C TU: ovl1/rs3d/camera_modes (18 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum HangarState {
    HANGAR_STATE_INIT     = 0,
    HANGAR_STATE_INTRO    = 1,
    HANGAR_STATE_PAN      = 2,
    HANGAR_STATE_IDLE     = 3,
    HANGAR_STATE_DETOUR   = 4,
    HANGAR_STATE_LAUNCH   = 5,
    HANGAR_STATE_TURN_OUT = 6,
    HANGAR_STATE_FLY_OUT  = 7,
    HANGAR_STATE_FADE_OUT = 8
} HangarState;

typedef struct 
{
  s32 nameAddr;
  F5_PTR_CELL(struct ModelInst) inst;
  u8 pad08[0x38];
  u16 flags;
  u8 pad42[0x22F];
  u8 visible;
  u8 pad272[6];
} HangarEntry;
typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct HalMatrix {
    f32 m[12];
} HalMatrix;
typedef struct ListNode {
    F5_PTR_CELL(struct ListNode) next;
    F5_PTR_CELL(struct ListNode) prev;
} ListNode;
typedef struct HalView {
    F5_PTR_CELL(ListNode) root;
    u32 lights;
    u32 bitmaps;
    u32 backBitmaps;
    s32 width;
    s32 height;
    s32 centerX;
    s32 centerY;
    f32 fovDeg;
    f32 zNear;
    f32 zFar;
    HalMatrix matrix;
} HalView;
typedef struct HalLight {
    F5_PTR_CELL(struct HalLight) next;
    F5_PTR_CELL(struct HalLight) prev;
    u8 type;
    u8 pad09[3];
    f32 worldPosDir[6];
    f32 color[3];
    u32 rangeCone[2];
    u8 pad38[0x20];
} HalLight;
typedef struct ModelDef {
    u8 pad00[0x5C];
    Vec3f minB;
    Vec3f maxB;
} ModelDef;
typedef struct ModelInst {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
    u8 pad08[4];
    ListNode node;
    u8 pad14[0x14];
    HalMatrix local;
} ModelInst;
typedef struct StaticActor {
    u8 pad00[0x10];
    Vec3f pos;
    Vec3f euler;
    f32 scale;
    u8 pad2C[0x14];
    f32 pathTime;
    f32 pathLean;
} StaticActor;
typedef struct Spline3 {
    u32 d[3];
} Spline3;
typedef struct HangarCraftEntry {
    F5_PTR_CELL(const char) name;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(StaticActor) actor;
    Vec3f pos;
    Vec3f rot;
    Vec3f vel;
    Vec3f prevPos;
    f32 scale;
    u16 flags;
    u8 pad42[6];
    u8 shadow[0x1C4];
    F5_PTR_CELL(void) glow;
    Spline3 route;
    f32 routePos;
    f32 routeTime;
    f32 routeLean;
    u32 sound[2];
    u32 soundFlags;
    u8 pad234[0x38];
    u16 pitch;
    u16 slideBack;
    u8 isCopy;
    u8 pad271[2];
    u8 volume;
    u8 firstCopy;
    u8 pad275[3];
} HangarCraftEntry;
typedef struct HangarRoute {
    Spline3 spline;
    F5_PTR_CELL(Vec3f) origin;
    Vec3f start;
    f32 time;
    f32 lean;
} HangarRoute;
typedef struct GameInfo {
    u32 flags;
    u8 pad04[4];
    u8 volume[3];
    u8 pad0B[5];
    u32 nabooKey;
} GameInfo;
typedef struct View {
    F5_PTR_CELL(ListNode) root;
    F5_PTR_CELL(void) light;
    F5_PTR_CELL(void) bitmaps;
} View;
typedef struct HangarObj {
    u8 pad00[0x40];
    u32 flags;
    u8 pad44[0x234];
} HangarObj;
typedef struct HangarShadowNode {
    ListNode node;
    u8 pad08[0x14];
    u8 mtx[0x8C];
} HangarShadowNode;
typedef struct HangarShadowEntry {
    u32 nameAddr;
    F5_PTR_CELL(ModelInst) inst;
    u32 actorAddr;
    Vec3f pos;
    Vec3f rot;
    u8 pad24[0x1C];
    u16 flags;
    u16 pad42;
    u32 pad44;
    HangarShadowNode shadowNode;
    u8 shadow[0x188];
} HangarShadowEntry;
typedef struct ModelObj {
    u8 pad00[0x8];
    F5_PTR_CELL(void) source;
} ModelObj;
typedef struct ModelNode {
    u8 pad00[0x10];
    F5_PTR_CELL(ModelObj) objects;
} ModelNode;
typedef struct SndCrossFade {
    u32 seqId1;
    u8 pad04[0xC];
    F5_PTR_CELL(void) songData2;
    u8 pad14[0x14];
} SndCrossFade;
typedef struct GameVolumeInfo {
    u8 pad00[8];
    u8 volume[3];
} GameVolumeInfo;
typedef struct {
    u8 pad0[0x10];
    s32 origin;
} SplineObj;
typedef struct {
    s32 nameAddr;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(SplineObj) spline;
    Vec3f pos;
    Vec3f rot;
    Vec3f vel;
    Vec3f prevPos;
    f32 scale;
    u16 flags;
    u8 pad42[0x1CA];
    F5_PTR_CELL(void) glow;
    u8 route[0xC];
    f32 splineT;
    f32 splineDur;
    f32 routeLean;
    u8 emitter[8];
    s32 emitterActive;
    u8 pad234[0x38];
    u16 pitch;
    u16 dir;
    u8 pad270[3];
    u8 vol;
    u8 pad274[4];
} HangarDrawEntry;
typedef struct QuadFace {
    u8 pad00[0x08];
    u32 mat;
    u8 pad0C[0x08];
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 u3;
    s16 v3;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} QuadFace;
typedef struct ShadowObj {
    u32 nodeNext;
    u32 nodePrev;
    u32 nodeParent;
    u32 nodeChildren;
    F5_PTR_CELL(void) nodeObjects;
    u32 nodeFlags;
    u8 pad18[0x34];
    u32 objPrev;
    u32 objNext;
    u32 objSource;
    u32 objFlags;
    u32 objFogDist;
    u32 objNumVerts;
    u32 objNumNormals;
    u32 objLights;
    F5_PTR_CELL(void) objPrims;
    F5_PTR_CELL(Vec3f) objVerts;
    u32 objNormals;
    u8 pad78[0x30];
    u32 primsPrev;
    u32 primsNext;
    F5_PTR_CELL(void) primsPolys;
    u32 primsCount;
    Vec3f verts[9];
    QuadFace faces[4];
} ShadowObj;
typedef struct MatTbl {
    u8 pad00[0x0A];
    u16 matFlags;
    u8 pad0C[0x0C];
    u16 texId;
} MatTbl;
typedef struct WepTab {
    u16 ids[10];
} WepTab;
typedef struct Trans {
    u8 pad00[0x4C];
    u32 flags;
    f32 px;
    f32 py;
    f32 pz;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 rot[4];
    f32 ox;
    f32 oy;
    f32 oz;
} Trans;
typedef struct {
    s32 size;
    u8 texHdr[0x2E];
    u16 texFlags;
} ShadowTexChunk;
typedef struct {
    s16 flags;
    u8 pad[0x22];
} HalMatDesc;
typedef struct {
    u8 pad[0x27];
    s8 alpha;
} ShadowPolyItem;
typedef struct {
    u8 pad[8];
    F5_PTR_CELL(ShadowPolyItem) items;
    u32 count;
} ShadowPolyList;

extern u32 g_RenderFrameCount;
extern s32 g_GameThreadId;
extern u8 g_HangarLodDist;
extern u8 g_HangarState;
extern u8 g_HangarEntryToCraft[];
extern u8 g_HangarCraftMap[];
extern u8 g_HangarShadowShape[];
extern F5_PTR_CELL(void) g_HangarLevelScene;
extern u8 g_HangarTitleColour[];
extern u8 g_HangarShadowColour[];
extern F5_PTR_CELL(const char) g_HangarPlanetNames[];
extern u8 g_HangarExitSide[];
extern f32 g_HangarPlanetScale[];
extern u8 g_HangarRestEntry;
extern f32 g_HangarClock;
extern HalLight g_HangarLights[];
extern F5_PTR_CELL(void) g_HangarLabelFade;
extern u8 g_HangarFalconOpen;
extern u8 g_HangarOptionA;
extern u8 g_HangarOptionB;
extern u8 g_HangarMenuPlayer;
extern u32 g_HangarCraftMask;
extern f32 g_HangarLabelAlpha;
extern u8 g_HangarPlayerEntry;
extern u8 g_HangarShownIndex;
extern u8 g_HangarSelected;
extern Vec3f g_HangarCamStart[];
extern Vec3f g_HangarCamWatch[];
extern u8 g_HangarListenerOn;
extern u8 g_HangarSpoken[];
extern u8 g_HangarSpeechCut;
extern u16 g_HangarObjCount;
extern u16 g_HangarEntryTotal;
extern u16 g_HangarPilotAnim;
extern u16 g_HangarOtherEntry;
extern u16 g_HangarRoofEntry;
extern u16 g_HangarTransport1Entry;
extern u16 g_HangarTransport2Entry;
extern u16 g_HangarStarsEntry;
extern u16 g_HangarRoomEntry;
extern u16 g_HangarTieEntry;
extern u16 g_HangarPlanetEntry;
extern u16 g_HangarKoelschEntry;
extern u16 g_HangarXwingEntry;
extern u8 g_HangarSlotToCraft[];
extern f32 g_HangarDt;
extern s32 g_HangarResult;
extern f32 g_HangarFadeScale;
extern u8 g_HangarSpeechCraft;
extern f32 g_HangarSpeechTimer;
extern u8 g_HangarLightEntry[8];
extern f32 g_HangarWobble;
extern f32 g_HangarCamSplinePosTab[];
extern f32 g_HangarCamSplineTgtTab[];
extern f32 g_HangarTurnRate[];
extern SndCrossFade g_HangarCrossFade;
extern Vec3f g_HangarListenerPos;
extern Vec3f g_HangarListenerUp;
extern Vec3f g_HangarListenerHeading;
extern u8 g_HangarPicked;
extern u8 g_HangarPosRoute;
extern u8 g_HangarTargetRoute;
extern u8 g_HangarDetourReturn;
extern f32 g_HangarCamPosVel;
extern f32 g_HangarCamTargetVel;
extern f32 g_HangarCamSplinePos;
extern f32 g_HangarCamSplineTgt;
extern f32 g_HangarDetourT;
extern f32 g_HangarDetourDir;
extern f32 g_HangarPlayerGlow;
extern f32 g_HangarCraftY;
extern f32 g_HangarFlyT;
extern Vec3f g_HangarFlyCamPos;
extern Vec3f g_HangarCamEuler;
extern Vec3f g_HangarTurnFromPos;
extern Vec3f g_HangarTurnFromRot;
extern Vec3f g_HangarDetourPos;
extern Vec3f g_HangarDetourTarget;
extern Vec3f g_HangarBackPos;
extern Vec3f g_HangarBackTarget;
extern u32 g_HangarTakeoffSong;
extern u8 g_HangarListener[];
extern QuadFace g_HangarShadowPolyTemplate[4];
extern F5_PTR_CELL(void) g_HangarSpeechIds[];
extern f32 g_HangarTargetBlend;
extern f32 g_HangarCamBlend;
extern char k_str_hangar_weapon_plain[];
extern u8 g_HangarWeaponLineSlot;
extern char g_HangarWeaponLines[4][0x30];
extern u32 g_PlayerCtrlFlags;
extern F5_PTR_CELL(void) g_HangarLabel;
extern u8 g_HangarLabelCraft;
extern GameInfo g_GameProgressFlags;
extern Vec3f g_HangarCamFromPos;
extern Vec3f g_HangarCamFromTarget;
extern Vec3f g_HangarCamPos;
extern Vec3f g_HangarCamTarget;
extern Vec3f g_HangarEye;
extern u32 g_HangarHumVoice;
extern u8 g_HangarLabelColour[];
extern f32 g_HangarLightSize[8][3];
extern f32 g_HangarLightY[];
extern F5_PTR_CELL(HangarCraftEntry) g_HangarObjs;
extern char g_HangarParseBuf[];
extern F5_PTR_CELL(void) g_HangarPool;
extern u32 g_HangarSong;
extern F5_PTR_CELL(void) g_HangarSpeech;
extern HalView g_HangarView;
extern u16 g_shadow_tex_ids[];
extern HangarRoute g_HangarRoutes[];

extern void Camera_SplineLookAt(void *, void *, Vec3f *, Vec3f *, f32);
extern void Camera_SplineLookAtEx(void *, void *, Vec3f *, Vec3f *, f32, f32, f32);
extern void Fade_Begin(void *, void *, f32);
extern void *FontFade_Create(s32, const char *, s32, s32, s32, s32);
extern u8 FontFade_SetText(void *, void *);
extern void FontFade_Update(void *, f32, f32);
extern void Font_SetLayerColour(s32, s32, u8 *);
extern u8 Frustum_TestBox(void *, void *, void *, void *, s32, s32);
extern void Scroller_RequestStop(void *);
extern void Vec3_Lerp(void *, void *, void *, f32);
extern void hal_MtxIdentity(void *);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern s32 sprintf(char *, const char *, ...);
extern char *string_table_get(s32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void *memset(void *, s32, u32);
extern void *heap_alloc(s32, s32);
extern s32 Model_InitSystem(u8);
extern s32 hal_SetDefaultRenderMode(s32);
extern s32 hal_IsRenderReady(s32);
extern s32 strlen(const char *);
extern void *level_objects_load(const char *);
extern StaticActor *Actor_FindIn(void *, const char *);
extern StaticActor *level_spline_find_by_name(void *, void *, const char *);
extern u16 Glow_LoadTexture(void *);
extern void *Glow_Create(ModelInst *);
extern u16 TexAnim_Load(const char *, const char *);
extern void TexAnim_Init(s32);
extern void TexAnim_Play(u16, f32, s32);
extern void hob_model_init(void);
extern void hob_model_load(const char *, void *, s32, s32);
extern ModelInst *hob_inst_create(const char *);
extern void Model_SetDrawFlags(ModelInst *, void *, s32, s32);
extern void *LayerPool_Create(s32);
extern void Spline_EvalOffset(void *, Vec3f *, Vec3f *);
extern s32 sound_load_song_data(s32, s32);
extern s32 Audio_PushGroup(u16);
extern void *sound_get_song_data(s32);
extern u8 Speech_Init(s32, s32);
extern void Font_Load(void *, s32, s32, s32);
extern void terrain_tex_cache_init(s32);
extern void Font_AddLayersToPool(s32, s32);
extern void * Font_SetText(u16, void *, u16, s16, s16);
extern void Font_SetLayoutMode(s32, s32, s32);
extern u32 sndSeqPlay(u16, u16, void *, void *);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void sndVolume(s32, s32, s32);
extern s32 sndFXStart(s32, s32, s32);
extern u32 Level_GetCraftMask(u8);
extern s32 pad_records_pump(void);
extern s32 ring_cursor_zeroer(void);
extern s32 dl_frame_seal(void);
extern s32 frame_post_seal_gc(void);
extern u8 dl_segment_begin(void *);
extern s32 dc0_retry_wait(void);
extern s32 frame_counter_reset(void);
extern void TexAnim_Tick(f32);
extern void *LayerPool_BuildDrawList(void *);
extern void pad_button_states_update(void);
extern u32 Input_GetMenuKeys(u8);
extern void Font_SetLayerAlpha(s32, s32, u8);
extern u8 Fade_Update(void *, View *, f32);
extern u8 Fade_IsActive(void);
extern u8 SpeechQueue_Update(void *, f32);
extern f32 frame_timer_step_dt(void);
extern float fabsf(float);
extern s32 frustum_sphere_test(View *, void *, Vec3f *, f32, f32 *);
extern double fabs(double);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void hal_SplineEval(Spline3 *, f32, Vec3f *);
extern void hal_MtxTransformPoint(HalMatrix *, Vec3f *, Vec3f *);
extern s32 attract_state_word_set_a(s32);
extern s32 attract_state_word_set_b(s32);
extern f32 math_scalar_util(f32);
extern void hal_MtxInverse(HalMatrix *, HalMatrix *);
extern void rot_matrix_angle_fill_b(HalMatrix *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 __sinf(f32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, const char *, void *);
extern void Particle_UncacheModel(ModelInst *);
extern f32 math_ease_in_out_quad(f32);
extern void sndSeqVolume(s32, s32, u32, s32);
extern void sndSeqCrossFade(SndCrossFade *, u32 *);
extern void sndAddListener(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, f32, f32, s32, s32);
extern void sndUpdateListener(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, s32);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndFXKeyOff(s32);
extern void Glow_Draw(void *, void *, f32);
extern s32 sndEmitterVoiceID(void *);
extern s32 sndUpdateEmitter(void *, Vec3f *, Vec3f *, u8);
extern s32 sndFXPitchbend(s32, u16);
extern s32 node_pending_pair_clear(void *);
extern void c_memcpy(void *, void *, s32);
extern void * SpeechQueue_Create(void *, f32, s8);
extern u8 Craft_GetSecondaryWeapon(u8, u8, u8);
extern void present_barrier_and_frame_record_drain(void);
extern s32 speech_shutdown(void);
extern void sndSilence(void);
extern u8 sndIsIdle(void);
extern void Fade_End(void *, void *);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void quat_to_matrix_convert_b(void *, void *);
extern void heap_free(void *);
extern u16 hal_MaterialCreateAuto(void *, void *, s32);
extern void tex_hdr_relocate(void *, void *);
extern void *asset_load_file(void *);
void Hangar_UpdateLights(void);
void Hangar_Draw(u8 level);
void Hangar_DrawObjects(void);
void Hangar_InitList(ShadowObj *obj, u16 matId, u8 *rgba);
void Hangar_HandleInput(void);
u8 Hangar_UpdateCamera(void *targetPos, void *targetLook, f32 dt);
void Hangar_LoadShadows(void);
void Hangar_SetEntryFlag(ShadowPolyList *list, u8 alpha);
void Hangar_SetCamera(Vec3f *pos, Vec3f *target);
void Hangar_CreateLabel(u8 level, u8 craft);
void Hangar_SetLabel(u8 level, u8 craft, f32 dt);

void Hangar_UpdateVisible(u16 entryIdx) {
    u16 idx = entryIdx;
    u16 flags = (&((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx])->flags;
    if ((flags & 8) || Frustum_TestBox(&g_HangarView, &F5_PTR_GET((&((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx])->inst, ModelInst)->local, &F5_PTR_GET(F5_PTR_GET((&((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx])->inst, ModelInst)->def, ModelDef)->minB, &F5_PTR_GET(F5_PTR_GET((&((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx])->inst, ModelInst)->def, ModelDef)->maxB, (flags >> 4) & 1, (&((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx])->nameAddr)) {
        ModelInst *inst = F5_PTR_GET(((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].inst, ModelInst);
        ListNode *prev = F5_PTR_GET(g_HangarView.root, ListNode);
        F5_PTR_SET(inst->node.next, struct ListNode, prev);
        if (prev != NULL) {
            ModelInst *curInst = F5_PTR_GET(((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].inst, ModelInst);
            F5_PTR_SET(F5_PTR_GET(curInst->node.next, ListNode)->prev, struct ListNode, &curInst->node);
        }
        F5_PTR_SET(F5_PTR_GET(((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].inst, ModelInst)->node.prev, struct ListNode, NULL);
        F5_PTR_SET(g_HangarView.root, ListNode, &F5_PTR_GET(((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].inst, ModelInst)->node);
        ((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].visible = 1;
        return;
    }
    ((HangarEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].visible = 0;
}

static __inline__ void Hangar_AddEntry(u16 *dst, const char *name, u16 flags) {
    *dst = g_HangarObjCount;
    F5_PTR_SET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarObjCount].name, const char, name);
    F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarObjCount].flags = flags;
    g_HangarObjCount++;
}

static __inline__ const char *Hangar_ParseLabel(const char *s) {
    s32 n = 0;
    s32 j;
    const u8 *p = (const u8 *)s;
    for (j = 1; p[j] != 0 && p[j] != '#' && p[j] != '*'; j++) {
        g_HangarParseBuf[n++] = p[j];
    }
    g_HangarParseBuf[n] = 0;
    return g_HangarParseBuf;
}

void Hangar_Init(u8 player, s8 level, u32 craftMask, u8 index) {
    char buf[0x80];
    u32 i;
    u32 lastOne;
    StaticActor *g;
    StaticActor *spl;

    if (g_GameProgressFlags.flags & 2) {
        g_HangarShadowShape[5] = 0xB;
        g_HangarLightSize[1][0] = g_HangarLightSize[1][0] / 2.0f;
    }
    g_HangarSpeechCut = 0;
    for (i = 0; i < 8; i++) {
        g_HangarSpoken[i] = 0;
    }
    Speech_Init(0, g_GameProgressFlags.volume[2]);
    F5_PTR_SET(g_HangarSpeech, void, NULL);
    g_HangarMenuPlayer = player;
    g_HangarCraftMask = craftMask;
    g_HangarPlayerEntry = 0;
    g_HangarRestEntry = 0;
    if ((u8)level == 6) {
        g_HangarPlayerEntry = 0;
    }
    for (i = 0; i < 8; i++) {
        if (g_HangarEntryToCraft[i + 1] == (u8)level) {
            g_HangarPlayerEntry = i + 1;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (g_HangarCraftMap[i] == g_HangarPlayerEntry) {
            g_HangarShownIndex = i;
            g_HangarSelected = i;
            break;
        }
    }
    g_HangarFalconOpen = (Level_GetCraftMask(index) & 0x20) != 0;
    g_HangarOptionA = (Level_GetCraftMask(index) & 0x40) != 0;

    g_RenderFrameCount = 0;
    g_HangarClock = 0.0f;
    g_HangarView.width = 0x200;
    g_HangarView.height = 0x154;
    g_HangarView.centerX = 0x100;
    g_HangarView.centerY = 0xAA;
    g_HangarView.lights = 0;
    g_HangarView.bitmaps = 0;
    g_HangarView.backBitmaps = 0;
    g_HangarOptionB = g_GameProgressFlags.nabooKey != 0;
    g_HangarLabelAlpha = 1.0f;
    g_HangarView.fovDeg = 45.0f;
    g_HangarView.zNear = 0.1171875f;
    g_HangarView.zFar = 93.75f;
    hal_MtxIdentity(&g_HangarView.matrix);
    Model_InitSystem(0);
    hal_SetDefaultRenderMode(1);
    hal_IsRenderReady(1);
    F5_PTR_SET(g_HangarPool, void, LayerPool_Create(8));
    for (i = 0; i < 1; i++) {
        F5_PTR_SET(g_HangarLights[i].prev, struct HalLight, (i > 0) ? &g_HangarLights[i - 1] : NULL);
        F5_PTR_SET(g_HangarLights[i].next, struct HalLight, (i < 0) ? &g_HangarLights[i + 1] : NULL);
        g_HangarLights[i].type = 0;
        g_HangarLights[i].worldPosDir[0] = 0.0f;
        g_HangarLights[i].worldPosDir[1] = 0.0f;
        g_HangarLights[i].worldPosDir[2] = 0.0f;
        g_HangarLights[i].worldPosDir[3] = 0.0f;
        g_HangarLights[i].worldPosDir[4] = 0.0f;
        g_HangarLights[i].worldPosDir[5] = 0.0f;
        g_HangarLights[i].color[0] = 0.0f;
        g_HangarLights[i].color[1] = 0.0f;
        g_HangarLights[i].color[2] = 0.0f;
        g_HangarLights[i].rangeCone[0] = 0;
        g_HangarLights[i].rangeCone[1] = 0;
    }
    g_HangarLights[0].type = 0;
    g_HangarLights[0].color[0] = 3.9f;
    g_HangarLights[0].color[1] = 3.5f;
    g_HangarLights[0].color[2] = 3.1f;

    F5_PTR_SET(g_HangarLevelScene, void, level_objects_load("frontend/hangar"));
    g_HangarObjCount = 0;
    F5_PTR_SET(g_HangarObjs, HangarCraftEntry, heap_alloc(56 * sizeof(HangarCraftEntry), 0));
    g_HangarEntryTotal = 48;

    Hangar_AddEntry(&g_HangarRoomEntry, "+hangar", 0x000E);
    Hangar_AddEntry(&g_HangarOtherEntry, "+snowspeeder", 0x0621);
    Hangar_AddEntry(&g_HangarXwingEntry, "+xwing", 0x0621);
    Hangar_AddEntry(&g_HangarOtherEntry, "+awing", 0x0621);
    Hangar_AddEntry(&g_HangarOtherEntry, "+ywing", 0x0621);
    Hangar_AddEntry(&g_HangarOtherEntry, "+vwing", 0x0621);
    Hangar_AddEntry(&g_HangarOtherEntry, "+falcon", 0x0221);
    Hangar_AddEntry(&g_HangarTieEntry, "+tie_inter", 0x0421);
    Hangar_AddEntry(&g_HangarKoelschEntry, "+koelsch", 0x0621);
    Hangar_AddEntry(&g_HangarOtherEntry, "-r2d2*1", 0x0180);
    Hangar_AddEntry(&g_HangarOtherEntry, "-r2d2*2", 0x0180);
    Hangar_AddEntry(&g_HangarOtherEntry, "-gt_rprun*1", 0x1080);
    Hangar_AddEntry(&g_HangarOtherEntry, "-gt_rprun*2", 0x1080);
    Hangar_AddEntry(&g_HangarOtherEntry, "-gt_rprun*3", 0x1080);
    Hangar_AddEntry(&g_HangarOtherEntry, "-gt_rprun*4", 0x1080);
    Hangar_AddEntry(&g_HangarOtherEntry, "-gt_rprun*5", 0x1080);
    Hangar_AddEntry(&g_HangarOtherEntry, "-gt_rprun*6", 0x1080);
    Hangar_AddEntry(&g_HangarOtherEntry, "-gt_rprun*7", 0x1080);
    Hangar_AddEntry(&g_HangarOtherEntry, "-platform#1", 0x0042);
    Hangar_AddEntry(&g_HangarOtherEntry, "-platform#2", 0x0042);
    Hangar_AddEntry(&g_HangarOtherEntry, "-platform#3", 0x0042);
    Hangar_AddEntry(&g_HangarOtherEntry, "-platform#4", 0x0042);
    Hangar_AddEntry(&g_HangarOtherEntry, "-platform#6", 0x0042);
    Hangar_AddEntry(&g_HangarOtherEntry, "-redbox#1", 0x0002);
    Hangar_AddEntry(&g_HangarOtherEntry, "-redbox#2", 0x0002);
    Hangar_AddEntry(&g_HangarOtherEntry, "-redbox#3", 0x0002);
    Hangar_AddEntry(&g_HangarOtherEntry, "-redbox#4", 0x0002);
    Hangar_AddEntry(&g_HangarOtherEntry, "-redbox#5", 0x0002);
    Hangar_AddEntry(&g_HangarOtherEntry, "-redbox#6", 0x0002);
    Hangar_AddEntry(&g_HangarOtherEntry, "-container#1", 0x0002);
    Hangar_AddEntry(&g_HangarOtherEntry, "-container#2", 0x0002);
    Hangar_AddEntry(&g_HangarOtherEntry, "-container#3", 0x0002);
    Hangar_AddEntry(&g_HangarOtherEntry, "-container#4", 0x0002);
    Hangar_AddEntry(&g_HangarRoofEntry, "-roof", 0);
    Hangar_AddEntry(&g_HangarOtherEntry, "-floor_fl", 0x0016);
    Hangar_AddEntry(&g_HangarOtherEntry, "-floor_fr", 0x0016);
    Hangar_AddEntry(&g_HangarOtherEntry, "-floor_bl", 0x0016);
    Hangar_AddEntry(&g_HangarOtherEntry, "-floor_br", 0x0016);
    Hangar_AddEntry(&g_HangarOtherEntry, "-ceiling", 0x0016);
    Hangar_AddEntry(&g_HangarOtherEntry, "-int_ceiling", 0x0012);
    Hangar_AddEntry(&g_HangarOtherEntry, "-int_front", 0x0012);
    Hangar_AddEntry(&g_HangarOtherEntry, "-int_west", 0x0012);
    Hangar_AddEntry(&g_HangarOtherEntry, "-int_east", 0x0012);
    Hangar_AddEntry(&g_HangarOtherEntry, "-int_south", 0x0012);
    Hangar_AddEntry(&g_HangarTransport1Entry, "-transport*1", 0x0820);
    Hangar_AddEntry(&g_HangarTransport2Entry, "-transport*2", 0x0820);
    Hangar_AddEntry(&g_HangarStarsEntry, "-stars", 0x0026);
    Hangar_AddEntry(&g_HangarPlanetEntry, F5_PTR_GET(g_HangarPlanetNames[index], const char), 0x0822);

    TexAnim_Init(0x10);
    Glow_LoadTexture("frontend/ref_TM");
    Hangar_LoadShadows();
    hob_model_init();
    hob_model_load("frontend/hangar/hangar", NULL, 0, 0);
    hob_model_load("pl_crafts/snowspeeder", NULL, 0, 0);
    hob_model_load("pl_crafts/falcon", NULL, 0, 0);
    hob_model_load((g_GameProgressFlags.flags & 2) ? "pl_crafts/rmobil" : "pl_crafts/vwing", NULL, 0, 0);
    hob_model_load("pl_crafts/xwing", NULL, 0, 0);
    hob_model_load("pl_crafts/ywing", NULL, 0, 0);
    hob_model_load("imp_stuff/tieinter", NULL, 0, 0);
    if (g_HangarOptionB != 0) {
        hob_model_load("pl_crafts/koelsch", NULL, 0, 0);
    }
    hob_model_load("pl_crafts/awing", NULL, 0, 0);
    if (strlen(F5_PTR_GET(g_HangarPlanetNames[index], const char)) != 0) {
        sprintf(buf, "frontend/%s/%s", F5_PTR_GET(g_HangarPlanetNames[index], const char) + 1, F5_PTR_GET(g_HangarPlanetNames[index], const char) + 1);
        hob_model_load(buf, NULL, 0, 0);
    } else {
        g_HangarEntryTotal--;
    }
    hob_model_load("reb_stuff/r_pilot", NULL, 0, 0);
    g_HangarPilotAnim = TexAnim_Load("rp_run", "reb_stuff/r_pilot_anm");
    TexAnim_Play(g_HangarPilotAnim, 12.0f, 0);

    lastOne = 0;
    for (i = 0; i < g_HangarEntryTotal; i++) {
        HangarCraftEntry *e = F5_PTR(HangarCraftEntry, (u32)(i * sizeof(HangarCraftEntry)) + F5_PTR_ADDR(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)));
        u8 last = F5_PTR_GET(e->name, const char)[strlen(F5_PTR_GET(e->name, const char)) - 1];
        const char *model;
        if (last >= '2' && last <= '9') {
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].isCopy = 1;
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].firstCopy = lastOne;
        } else if (last == '1') {
            lastOne = i;
        }
        if (i != g_HangarKoelschEntry || g_HangarOptionB != 0) {
            model = Hangar_ParseLabel(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].name, const char));
        } else {
            model = "xwing";
        }
        F5_PTR_SET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].inst, ModelInst, hob_inst_create(model));
        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].inst, ModelInst)->lodDist, void, &g_HangarLodDist);
        g = F5_PTR_SET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].actor, StaticActor, Actor_FindIn(F5_PTR_GET(g_HangarLevelScene, void), (i == g_HangarPlanetEntry) ? "planet" : F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].name, const char) + 1));
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos = g->pos;
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].rot = g->euler;
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].scale = g->scale;
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel.x = 0.0f;
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel.y = 0.0f;
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel.z = 0.0f;
        if (i == g_HangarPlanetEntry) {
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos.x = g_HangarExitSide[index] == 0 ? -18.0f : 18.0f;
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos.y = 22.0f;
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos.z = 55.0f;
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].scale = g_HangarPlanetScale[index];
        }
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].slideBack = 0;
        sprintf(buf, "%s_route", F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].name, const char) + 1);
        spl = level_spline_find_by_name(F5_PTR_GET(g_HangarLevelScene, void), &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].route, buf);
        if (spl != NULL) {
            if ((g_GameProgressFlags.flags & 2) && i == 5) {
                spl->pos.y += 0.9f;
            }
            g->pos = spl->pos;
            Camera_SplineLookAt(&F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].route, &g->pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].rot, 0.0f);
        }
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].routeTime = spl != NULL ? spl->pathTime : 0.0f;
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].routeLean = spl != NULL ? spl->pathLean : 1.0f;
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].routePos = 0.0f;
        if (F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].flags & 4) {
            Model_SetDrawFlags(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].inst, ModelInst), NULL, 0x40000, 0);
        }
        if (F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].flags & 2) {
            hal_MtxSetScale(&F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].inst, ModelInst)->local, F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].scale, F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].scale, F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].scale);
            sincos_rotate_buffer_scaled(&F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].inst, ModelInst)->local, F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].rot.x);
            rot_matrix_angle_neg_call(&F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].inst, ModelInst)->local, F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].rot.y);
            rot_matrix_angle_fill(&F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].inst, ModelInst)->local, F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].rot.z);
            vec3_add_inplace(&F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].inst, ModelInst)->local, F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos.x, F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos.y, F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos.z);
        }
        if (F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].flags & 0xC0) {
            Hangar_InitList(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].shadow, g_shadow_tex_ids[(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].flags & 0x80) ? 10 : 11], g_HangarShadowColour);
        }
    }

    Model_SetDrawFlags(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarTransport1Entry].inst, ModelInst), NULL, 0x60000, 0);
    Model_SetDrawFlags(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarTransport2Entry].inst, ModelInst), NULL, 0x60000, 0);
    if (g_HangarEntryTotal == 48) {
        Model_SetDrawFlags(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlanetEntry].inst, ModelInst), NULL, 0x60000, 0);
    }

    for (i = 0; i < 6; i++) {
        StaticActor *s;
        sprintf(buf, "camroute_%ld", i);
        s = level_spline_find_by_name(F5_PTR_GET(g_HangarLevelScene, void), &g_HangarRoutes[i].spline, buf);
        F5_PTR_SET(g_HangarRoutes[i].origin, Vec3f, &s->pos);
        Spline_EvalOffset(&g_HangarRoutes[i].spline, F5_PTR_GET(g_HangarRoutes[i].origin, Vec3f), &g_HangarRoutes[i].start);
        g_HangarRoutes[i].time = s->pathTime;
        g_HangarRoutes[i].lean = s->pathLean;
    }

    for (i = 0; i < 9; i++) {
        StaticActor *loc;
        if (i < 8) {
            sprintf(buf, "camstart_%ld", i);
            loc = Actor_FindIn(F5_PTR_GET(g_HangarLevelScene, void), buf);
            g_HangarCamStart[i] = loc->pos;
        }
        if (i < 9) {
            sprintf(buf, "camwatch_%ld", i);
            loc = Actor_FindIn(F5_PTR_GET(g_HangarLevelScene, void), buf);
            g_HangarCamWatch[i] = loc->pos;
        }
    }

    Audio_PushGroup(3);
    sound_load_song_data(g_GameThreadId, 3);
    sound_load_song_data(g_GameThreadId, 4);
    g_HangarSong = (u32)sndSeqPlay(3, 3, sound_get_song_data(3), NULL);
    sndVolume(0x7A, 0xFA, 0xFE);
    sndVolume(0x7A, 0x1964, 0xFD);
    g_HangarHumVoice = sndFXStart(0x14, 0x50, 0x40);

    for (i = 1; i <= 8; i++) {
        switch (g_HangarEntryToCraft[i]) {
        case CRAFT_AWING:
            sndAddEmitter(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].sound, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel, 10.0f, 0.7f, 0xF, 0xE, 0x5A, 0);
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].volume = 0x5A;
            break;
        case CRAFT_SPEEDER:
            sndAddEmitter(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].sound, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel, 10.0f, 0.7f, 0xF, 0x12, 0x5A, 0);
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].volume = 0x5A;
            break;
        case CRAFT_VWING:
            sndAddEmitter(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].sound, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel, 10.0f, 0.7f, 0xF, 0x11, 0x5A, 0);
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].volume = 0x5A;
            break;
        case CRAFT_XWING:
            sndAddEmitter(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].sound, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel, 10.0f, 0.7f, 0xF, 0xD, 0x5A, 0);
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].volume = 0x5A;
            break;
        case CRAFT_YWING:
            sndAddEmitter(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].sound, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel, 10.0f, 0.7f, 0xF, 0x10, 0x5A, 0);
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].volume = 0x5A;
            break;
        case CRAFT_FALCON:
            sndAddEmitter(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].sound, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel, 10.0f, 0.7f, 0xF, 0x2D, 0x5A, 0);
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].volume = 0x5A;
            break;
        case CRAFT_NABOO:
            sndAddEmitter(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].sound, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel, 10.0f, 0.7f, 0xF, 0x6E, 0x5A, 0);
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].volume = 0x5A;
            break;
        case CRAFT_TIE:
            sndAddEmitter(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].sound, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].vel, 10.0f, 0.7f, 0xF, 6, 0x5A, 0);
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].volume = 0x5A;
            break;
        default:
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].soundFlags = 0;
            break;
        }
        F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].pitch = 0x100;
    }

    g_HangarListenerOn = 0;
    g_HangarState = 0;
    Hangar_Draw(index);

    for (i = 1; i <= 8; i++) {
        if (F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].flags & 0x200) {
            F5_PTR_SET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].glow, void, Glow_Create(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].inst, ModelInst)));
        }
        Hangar_InitList((ShadowObj *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].shadow, g_shadow_tex_ids[g_HangarShadowShape[i]], g_HangarShadowColour);
        g_HangarLightY[i - 1] = 0.0f;
    }

    terrain_tex_cache_init(0);
    Font_Load(F5_PTR_GET(g_HangarPool, void), 0, 3, 0x80);
    Font_Load(F5_PTR_GET(g_HangarPool, void), 2, 3, 0x80);
    Font_AddLayersToPool(0, 0xA);
    Font_AddLayersToPool(2, 0xA);
    Font_SetLayoutMode(2, 0x200, 0);
    Font_SetLayerColour(0, 0, g_HangarTitleColour);
    Font_SetLayerColour(0, 1, g_HangarLabelColour);
    Font_SetLayerColour(0, 2, g_HangarLabelColour);
    Font_SetText(0, string_table_get(0x38), 0, -0x100, -0xA3);
    F5_PTR_SET(g_HangarLabelFade, void, FontFade_Create(0, string_table_get(g_HangarEntryToCraft[g_HangarPlayerEntry] + 0x18), 0x10, 1, -0x100, 0x75));
    Font_SetLayerColour(2, 0, g_HangarLabelColour);
    Font_SetText(2, string_table_get(0x34), 0, -0x100, -0x82);
    Hangar_CreateLabel(index, g_HangarEntryToCraft[g_HangarPlayerEntry]);
}

s32 Hangar_Run(u8 level) {
    s32 i;

    g_HangarDt = frame_timer_step_dt();
    pad_records_pump();
    pad_button_states_update();
    g_HangarClock += g_HangarDt * 30.0f;
    dc0_retry_wait();
    ring_cursor_zeroer();
    FontFade_Update(F5_PTR_GET(g_HangarLabelFade, void), g_HangarFadeScale, g_HangarDt);
    Font_SetLayerAlpha(0, 0, (u8)(g_HangarFadeScale * 255.0f));
    Font_SetLayerAlpha(2, 0, (u8)((g_HangarLabelAlpha * g_HangarFadeScale) * 255.0f));
    if (F5_PTR_GET(g_HangarSpeech, void) != NULL && SpeechQueue_Update(F5_PTR_GET(g_HangarSpeech, void), g_HangarDt) == 1) {
        F5_PTR_SET(g_HangarSpeech, void, NULL);
        if (g_HangarCraftMap[g_HangarSelected] != g_HangarSpeechCraft) {
            g_HangarSpeechTimer = (g_HangarSpeechCut != 0) ? 5.0f : 3.0f;
            g_HangarSpeechCut = 0;
        }
    }
    TexAnim_Tick(g_HangarDt);
    Hangar_SetLabel(level, g_HangarSlotToCraft[g_HangarSelected], g_HangarDt);
    Hangar_Draw(level);

    F5_PTR_SET(((View *)&g_HangarView)->root, ListNode, NULL);
    F5_PTR_SET(((View *)&g_HangarView)->bitmaps, void, NULL);
    Hangar_UpdateLights();
    Hangar_UpdateVisible(g_HangarTransport1Entry);
    Hangar_UpdateVisible(g_HangarTransport2Entry);
    if (g_HangarEntryTotal == 0x30) {
        Hangar_UpdateVisible(g_HangarPlanetEntry);
    }
    for (i = 0; i < (s32)g_HangarEntryTotal; i++) {
#ifdef PC_PORT
        /* On N64 big-endian, reading u32 at +0x40 puts u16 HangarCraftEntry.flags
         * in bits 31..16 (0x08040000 / 0x00040000); on little-endian PC hosts,
         * u16 flags sits in the low 16 bits. */
        if ((F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].flags & 0x0804) == 0x0004) {
#else
        if ((((HangarObj *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].flags & 0x08040000) == 0x40000) {
#endif
            Hangar_UpdateVisible((u16)i);
        }
    }
    dl_segment_begin((View *)&g_HangarView);
    frame_counter_reset();

    F5_PTR_SET(((View *)&g_HangarView)->root, ListNode, NULL);
    F5_PTR_SET(((View *)&g_HangarView)->bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_HangarPool, void)));
    Hangar_DrawObjects();
    for (i = 0; i < (s32)g_HangarEntryTotal; i++) {
#ifdef PC_PORT
        /* On N64 big-endian, reading u32 at +0x40 puts u16 HangarCraftEntry.flags
         * in bits 31..16 (0x08060000 / 0x00020000); on little-endian PC hosts,
         * u16 flags sits in the low 16 bits. */
        if ((F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].flags & 0x0806) == 0x0002) {
#else
        if ((((HangarObj *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].flags & 0x08060000) == 0x20000) {
#endif
            Hangar_UpdateVisible((u16)i);
        }
    }
    dl_segment_begin((View *)&g_HangarView);
    dl_frame_seal();
    frame_post_seal_gc();

    if ((Input_GetMenuKeys(g_HangarMenuPlayer) & 0x4000) && !Fade_IsActive()) {
        sndVolume(0, 0x190, 0xFD);
        sndVolume(0, 0x190, 0xFE);
        g_HangarResult = 0xFFFFFE;
        if (F5_PTR_GET(g_HangarSpeech, void) != NULL) {
            Scroller_RequestStop(F5_PTR_GET(g_HangarSpeech, void));
        }
        Fade_Begin(F5_PTR_GET(g_HangarPool, void), &g_HangarView, 24.0f);
    }
    if (Fade_Update(F5_PTR_GET(g_HangarPool, void), (View *)&g_HangarView, g_HangarDt)) {
        return g_HangarResult;
    }
    return 0xFFFFFF;
}

void Hangar_UpdateLights(void) {
    Vec3f pos;
    f32 scratch[2];
    f32 sx;
    f32 sz;
    u8 i;

    for (i = 0; i < 8; i++) {
        u8 idx = g_HangarLightEntry[i];
        HangarShadowNode *sn = &((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].shadowNode;
        void *mtx;
        f32 rad;

        pos = ((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].pos;
        if (g_HangarLightY[i] != pos.y) {
            Hangar_SetEntryFlag((ShadowPolyList *)((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].shadow, (u8)((((pos.y - 26.0f) / 3.3500004f) * 128.0f) + 130.0f));
            g_HangarLightY[i] = pos.y;
        }
        sx = g_HangarLightSize[i][0];
        sz = g_HangarLightSize[i][2];
        pos.y = 29.35f;
        mtx = sn->mtx;
        hal_MtxSetScale(mtx, sx, 1.0f, sz);
        rot_matrix_angle_fill(mtx, -((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].rot.z);
        rot_matrix_angle_neg_call(mtx, ((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[idx].rot.y + 180.0f);
        vec3_add_inplace(mtx, pos.x, pos.y, pos.z);
        if ((u8)frustum_sphere_test((View *)&g_HangarView, NULL, &pos, (sx > sz) ? sx : sz, scratch)) {
            u8 kind = g_HangarEntryToCraft[idx];
            if ((kind != 6 || g_HangarOptionA != 0) && (kind != 8 || g_HangarOptionB != 0)) {
                ListNode *prev = F5_PTR_GET(((View *)&g_HangarView)->root, ListNode);
                F5_PTR_SET(sn->node.next, struct ListNode, prev);
                if (prev != NULL) {
                    F5_PTR_SET(prev->prev, struct ListNode, &sn->node);
                }
                F5_PTR_SET(sn->node.prev, struct ListNode, NULL);
                F5_PTR_SET(((View *)&g_HangarView)->root, ListNode, &sn->node);
            }
        }
    }

    for (i = 0; i < g_HangarEntryTotal; i++) {
        if (((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].flags & 0xC0) {
            HangarShadowEntry *obj;
            ModelDef *def;
            ListNode *n;
            void *mtx;

            pos = ((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos;
            def = F5_PTR_GET(F5_PTR_GET(((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->def, ModelDef);
            obj = &((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i];
            sx = fabsf(def->maxB.x - def->minB.x);
            sz = fabsf(def->maxB.z - def->minB.z);
            n = &obj->shadowNode.node;
            if (obj->flags & 0x100) {
                sx *= 2.5f;
                sz *= 2.5f;
            }
            if (obj->flags & 0x1000) {
                sx *= 0.35f;
                sz *= 0.35f;
            }
            mtx = obj->shadowNode.mtx;
            hal_MtxSetScale(mtx, sx, 1.0f, sz);
            sincos_rotate_buffer_scaled(mtx, ((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot.x);
            rot_matrix_angle_neg_call(mtx, ((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot.y);
            rot_matrix_angle_fill(mtx, ((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot.z);
            vec3_add_inplace(mtx, pos.x, 29.35f, pos.z);
            if (Frustum_TestBox(&g_HangarView, mtx, &F5_PTR_GET(F5_PTR_GET(((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->def, ModelDef)->minB, &F5_PTR_GET(F5_PTR_GET(((HangarShadowEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->def, ModelDef)->maxB, 0, 0)) {
                ListNode *prev = F5_PTR_GET(((View *)&g_HangarView)->root, ListNode);
                F5_PTR_SET(n->next, struct ListNode, prev);
                if (prev != NULL) {
                    F5_PTR_SET(prev->prev, struct ListNode, n);
                }
                F5_PTR_SET(n->prev, struct ListNode, NULL);
                F5_PTR_SET(((View *)&g_HangarView)->root, ListNode, n);
            }
        }
    }
}

#define ABS_DIFF(a, b) (((a) < (b)) ? ((b) - (a)) : ((a) - (b)))
void Hangar_Draw(u8 level) {
    Vec3f diff;
    Vec3f dir;
    Vec3f posOut;
    Vec3f anglesOut;
    HalMatrix mCam;
    HalMatrix mRotY;
    f32 yawOld;
    f32 yawDelta;
    u8 first;
    u16 i;
    u16 flagA;
    u16 flagB;

    mem_fill_byte_fast(&anglesOut, 0, sizeof(Vec3f));

    if (g_HangarState == 2) {
        if ((ABS_DIFF(g_HangarCamSplinePos, g_HangarCamSplinePosTab[g_HangarSelected]) < 0.0002f) &&
            (ABS_DIFF(g_HangarCamSplineTgt, g_HangarCamSplineTgtTab[g_HangarSelected]) < 0.0002f)) {
            g_HangarState = 3;
            g_HangarShownIndex = g_HangarSelected;
            g_HangarPlayerEntry = g_HangarCraftMap[g_HangarShownIndex];
            g_HangarCraftY = F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].actor, StaticActor)->pos.y;
        }
        {
            f32 tab = g_HangarCamSplinePosTab[g_HangarSelected];
            f32 cur = g_HangarCamSplinePos;
            f32 dirVal = tab - cur;
            f32 dist = (tab < cur) ? (cur - tab) : (tab - cur);
            f32 want;
            f32 step;
            if (dist > 0.5f) {
                dirVal = -dirVal;
                dist = 1.0f - dist;
            }
            want = dist + 0.005f;
            if (want > 0.13f) {
                want = 0.13f;
            }
            if (dirVal < 0.0f) {
                want = -want;
            }
            step = ABS_DIFF(g_HangarCamPosVel, want);
            if (step > 0.004f) {
                goto cap1;
            }
            step = ABS_DIFF(g_HangarCamPosVel, want) / 2.0f;
            if ((level ^ level) != 0) {
                goto cap1;
            }
            goto done1;
        cap1:
            step = 0.004f;
        done1:
            if (g_HangarCamPosVel < want) {
                g_HangarCamPosVel += step;
            }
            if (g_HangarCamPosVel > want) {
                g_HangarCamPosVel -= step;
            }
            if (ABS_DIFF(g_HangarCamSplinePos, g_HangarCamSplinePosTab[g_HangarSelected]) < 0.0002f) {
                g_HangarCamPosVel = 0.0f;
            }
        }
        {
            f32 tab = g_HangarCamSplineTgtTab[g_HangarSelected];
            f32 cur = g_HangarCamSplineTgt;
            f32 dirVal = tab - cur;
            f32 dist = (tab < cur) ? (cur - tab) : (tab - cur);
            f32 want;
            f32 step;
            if (dist > 0.5f) {
                dirVal = -dirVal;
                dist = 1.0f - dist;
            }
            want = dist + 0.005f;
            if (want > 0.17f) {
                want = 0.17f;
            }
            if (dirVal < 0.0f) {
                want = -want;
            }
            step = ABS_DIFF(g_HangarCamTargetVel, want);
            if (step > 0.007f) {
                goto cap2;
            }
            step = ABS_DIFF(g_HangarCamTargetVel, want) / 2.0f;
            if ((level ^ level) != 0) {
                goto cap2;
            }
            goto done2;
        cap2:
            step = 0.007f;
        done2:
            if (g_HangarCamTargetVel < want) {
                g_HangarCamTargetVel += step;
            }
            if (g_HangarCamTargetVel > want) {
                g_HangarCamTargetVel -= step;
            }
            if (ABS_DIFF(g_HangarCamSplineTgt, g_HangarCamSplineTgtTab[g_HangarSelected]) < 0.0002f) {
                g_HangarCamTargetVel = 0.0f;
            }
        }
    }

    Hangar_HandleInput();
    first = 0;

    switch (g_HangarState) {
    case HANGAR_STATE_INIT:
        g_HangarCamSplinePos = 0.0f;
        g_HangarState = 1;
        first = 1;
        g_HangarPicked = 0;
        g_HangarSpeechTimer = 0.0f;
        g_HangarSpeechCraft = 0;
        g_HangarFadeScale = 0.0f;
        g_HangarPosRoute = 0;
        g_HangarTargetRoute = 1;
        g_HangarPlayerGlow = 3.0f;
        g_HangarWobble = 0.5f;
        g_HangarCraftY = F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].actor, StaticActor)->pos.y;
        /* fall through */
    case HANGAR_STATE_INTRO:
        g_HangarCamSplinePos += g_HangarDt / 3.0f;
        for (i = 0; i < 8; i++) {
            if (g_HangarCraftMap[i] == g_HangarPlayerEntry) {
                break;
            }
        }
        if (g_HangarCamSplinePos >= 1.0f) {
            g_HangarSelected = i;
            g_HangarShownIndex = i;
            g_HangarFadeScale = 1.0f;
            g_HangarCamSplinePos = g_HangarCamSplinePosTab[i];
            g_HangarState = 3;
            g_HangarCamSplineTgt = g_HangarCamSplineTgtTab[i];
            break;
        }
        g_HangarFadeScale = math_ease_in_out_quad(g_HangarCamSplinePos);
        hal_SplineEval(&g_HangarRoutes[g_HangarTargetRoute].spline, g_HangarCamSplineTgtTab[i], &g_HangarCamTarget);
        g_HangarCamTarget.x += F5_PTR_GET(g_HangarRoutes[g_HangarTargetRoute].origin, Vec3f)->x;
        g_HangarCamTarget.y += F5_PTR_GET(g_HangarRoutes[g_HangarTargetRoute].origin, Vec3f)->y;
        g_HangarCamTarget.z += F5_PTR_GET(g_HangarRoutes[g_HangarTargetRoute].origin, Vec3f)->z;
        hal_SplineEval(&g_HangarRoutes[g_HangarPosRoute].spline, g_HangarCamSplinePosTab[i], &g_HangarCamPos);
        g_HangarCamPos.x += F5_PTR_GET(g_HangarRoutes[g_HangarPosRoute].origin, Vec3f)->x;
        g_HangarCamPos.y += F5_PTR_GET(g_HangarRoutes[g_HangarPosRoute].origin, Vec3f)->y;
        g_HangarCamPos.z += F5_PTR_GET(g_HangarRoutes[g_HangarPosRoute].origin, Vec3f)->z;
        if (g_HangarState != 3) {
            Vec3_Lerp(&g_HangarCamPos, &g_HangarCamStart[g_HangarPlayerEntry - 1], &g_HangarCamPos, math_ease_in_out_quad(g_HangarCamSplinePos));
        }
        break;
    case HANGAR_STATE_PAN:
        g_HangarCamSplinePos += g_HangarCamPosVel * g_HangarDt;
        g_HangarCamSplineTgt += g_HangarCamTargetVel * g_HangarDt;
        if (g_HangarCamSplinePos < 0.0f) {
            g_HangarCamSplinePos += 1.0f;
        }
        if (g_HangarCamSplinePos >= 1.0f) {
            g_HangarCamSplinePos -= 1.0f;
        }
        if (g_HangarCamSplineTgt < 0.0f) {
            g_HangarCamSplineTgt += 1.0f;
        }
        if (g_HangarCamSplineTgt >= 1.0f) {
            g_HangarCamSplineTgt -= 1.0f;
        }
        hal_SplineEval(&g_HangarRoutes[g_HangarTargetRoute].spline, g_HangarCamSplineTgt, &g_HangarCamTarget);
        g_HangarCamTarget.x += F5_PTR_GET(g_HangarRoutes[g_HangarTargetRoute].origin, Vec3f)->x;
        g_HangarCamTarget.y += F5_PTR_GET(g_HangarRoutes[g_HangarTargetRoute].origin, Vec3f)->y;
        g_HangarCamTarget.z += F5_PTR_GET(g_HangarRoutes[g_HangarTargetRoute].origin, Vec3f)->z;
        hal_SplineEval(&g_HangarRoutes[g_HangarPosRoute].spline, g_HangarCamSplinePos, &g_HangarCamPos);
        g_HangarCamPos.x += F5_PTR_GET(g_HangarRoutes[g_HangarPosRoute].origin, Vec3f)->x;
        g_HangarCamPos.y += F5_PTR_GET(g_HangarRoutes[g_HangarPosRoute].origin, Vec3f)->y;
        g_HangarCamPos.z += F5_PTR_GET(g_HangarRoutes[g_HangarPosRoute].origin, Vec3f)->z;
        /* fall through */
    case HANGAR_STATE_IDLE:
        g_HangarLabelAlpha += g_HangarDt * ((g_HangarEntryToCraft[g_HangarPlayerEntry] == 8) ? -1.0f : 1.0f);
        if (g_HangarLabelAlpha > 1.0f) {
            g_HangarLabelAlpha = 1.0f;
        }
        if (g_HangarLabelAlpha < 0.0f) {
            g_HangarLabelAlpha = 0.0f;
        }
        if ((g_HangarState == 3) && (g_HangarPicked != 0)) {
            goto enter5;
        }
        if ((g_HangarPicked == 0) && (Input_GetMenuKeys(g_HangarMenuPlayer) & 0x9000)) {
            if (!(g_HangarCraftMask & (1 << g_HangarSlotToCraft[g_HangarSelected]))) {
                sndFXStart(0x18, 0x5F, 0x40);
            } else if (g_HangarState == 3) {
            enter5_sfx:
                sndFXStart(0x17, 0x5F, 0x40);
            enter5:
                Hangar_SetCamera(&g_HangarCamPos, &g_HangarCamTarget);
                g_HangarFlyT = 0.0f;
                Model_SetDrawFlags(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarXwingEntry].inst, ModelInst), NULL, 0x10000000, 0x20000000);
                g_HangarState = 5;
                if (F5_PTR_GET(g_HangarSpeech, void) != NULL) {
                    Scroller_RequestStop(F5_PTR_GET(g_HangarSpeech, void));
                }
                g_HangarCrossFade.seqId1 = g_HangarSong;
                F5_PTR_SET(g_HangarCrossFade.songData2, void, sound_get_song_data(4));
                sndSeqCrossFade(&g_HangarCrossFade, &g_HangarTakeoffSong);
                if (g_GameProgressFlags.volume[0] > 0x6E) {
                    sndFXKeyOff(g_HangarHumVoice);
                }
                for (i = 1; i <= 8; i++) {
                    if ((F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].soundFlags != 0) && (i != g_HangarPlayerEntry)) {
                        _sndRemoveEmitter(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[i].sound);
                    }
                }
            } else {
                sndFXStart(0x17, 0x5F, 0x40);
                g_HangarPicked = 1;
            }
        }
        if (g_HangarPicked == 0) {
            if (Input_GetMenuKeys(g_HangarMenuPlayer) & 0x00800200) {
                do {
                    g_HangarSelected = (g_HangarSelected == 6) ? 0 : (g_HangarSelected + 1);
                } while (((g_HangarSlotToCraft[g_HangarSelected] == 5) && (g_HangarFalconOpen == 0)) ||
                         ((g_HangarSlotToCraft[g_HangarSelected] == 8) && (g_HangarOptionB == 0)));
                goto pick;
            }
            if (Input_GetMenuKeys(g_HangarMenuPlayer) & 0x00400100) {
                do {
                    g_HangarSelected = (g_HangarSelected == 0) ? 6 : (g_HangarSelected - 1);
                } while (((g_HangarSlotToCraft[g_HangarSelected] == 5) && (g_HangarFalconOpen == 0)) ||
                         ((g_HangarSlotToCraft[g_HangarSelected] == 8) && (g_HangarOptionB == 0)));
            pick:
                sndFXStart(0x16, 0x64, 0x40);
            newcraft:
                g_HangarState = 2;
                g_HangarSpeechTimer = 0.0f;
                FontFade_SetText(F5_PTR_GET(g_HangarLabelFade, void), string_table_get(g_HangarSlotToCraft[g_HangarSelected] + 0x18));
            } else if ((Input_GetMenuKeys(g_HangarMenuPlayer) & 0x00200800) &&
                       (g_HangarSlotToCraft[g_HangarShownIndex] == 5) && (g_HangarOptionA != 0)) {
                g_HangarBackPos = g_HangarCamPos;
                g_HangarBackTarget = g_HangarCamTarget;
                g_HangarDetourReturn = g_HangarShownIndex;
                hal_SplineEval(&g_HangarRoutes[4].spline, 0.0f, &g_HangarDetourPos);
                g_HangarDetourPos.x += F5_PTR_GET(g_HangarRoutes[4].origin, Vec3f)->x;
                g_HangarDetourPos.y += F5_PTR_GET(g_HangarRoutes[4].origin, Vec3f)->y;
                g_HangarDetourPos.z += F5_PTR_GET(g_HangarRoutes[4].origin, Vec3f)->z;
                hal_SplineEval(&g_HangarRoutes[5].spline, 0.0f, &g_HangarDetourTarget);
                g_HangarDetourTarget.x += F5_PTR_GET(g_HangarRoutes[5].origin, Vec3f)->x;
                g_HangarDetourTarget.y += F5_PTR_GET(g_HangarRoutes[5].origin, Vec3f)->y;
                g_HangarDetourTarget.z += F5_PTR_GET(g_HangarRoutes[5].origin, Vec3f)->z;
                sndFXStart(0x16, 0x64, 0x40);
                g_HangarSelected = 7;
                g_HangarShownIndex = 7;
                g_HangarDetourT = 0.0f;
                g_HangarDetourDir = 1.0f;
                Hangar_SetCamera(&g_HangarCamPos, &g_HangarCamTarget);
                if (F5_PTR_GET(g_HangarSpeech, void) != NULL) {
                    g_HangarSpeechCraft = g_HangarCraftMap[6];
                    Scroller_RequestStop(F5_PTR_GET(g_HangarSpeech, void));
                }
                g_HangarSpeechTimer = 9.0f;
                g_HangarState = 4;
            }
        }
        break;
    case HANGAR_STATE_DETOUR: {
        u8 back = (g_HangarDetourDir < 0.0f) && (g_HangarDetourT == 0.0f);
        if (Hangar_UpdateCamera(!back ? &g_HangarDetourPos : &g_HangarBackPos,
                               !back ? &g_HangarDetourTarget : &g_HangarBackTarget,
                               g_HangarDt * 3.5f)) {
            f32 s = math_ease_in_out_quad(g_HangarDetourT);
            hal_SplineEval(&g_HangarRoutes[4].spline, s, &g_HangarDetourPos);
            g_HangarDetourPos.x += F5_PTR_GET(g_HangarRoutes[4].origin, Vec3f)->x;
            g_HangarDetourPos.y += F5_PTR_GET(g_HangarRoutes[4].origin, Vec3f)->y;
            g_HangarDetourPos.z += F5_PTR_GET(g_HangarRoutes[4].origin, Vec3f)->z;
            hal_SplineEval(&g_HangarRoutes[5].spline, s, &g_HangarDetourTarget);
            g_HangarDetourTarget.x += F5_PTR_GET(g_HangarRoutes[5].origin, Vec3f)->x;
            g_HangarDetourTarget.y += F5_PTR_GET(g_HangarRoutes[5].origin, Vec3f)->y;
            g_HangarDetourTarget.z += F5_PTR_GET(g_HangarRoutes[5].origin, Vec3f)->z;
            if (g_HangarDetourDir > 0.0f) {
                if (g_HangarDetourT < 1.0f) {
                    g_HangarDetourT += g_HangarDt / 5.0f;
                    if (g_HangarDetourT > 1.0f) {
                        g_HangarDetourT = 1.0f;
                        FontFade_SetText(F5_PTR_GET(g_HangarLabelFade, void), string_table_get(0x1E));
                        g_HangarPlayerEntry = 7;
                        g_HangarCraftY = F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[7].actor, StaticActor)->pos.y;
                        g_HangarSpeechTimer = 4.0f;
                    }
                } else if (Input_GetMenuKeys(g_HangarMenuPlayer) & 0x9000) {
                    goto enter5_sfx;
                } else if (Input_GetMenuKeys(g_HangarMenuPlayer) & 0x00100400) {
                    sndFXStart(0x16, 0x64, 0x40);
                    g_HangarDetourDir = -1.0f;
                }
            } else {
                if (g_HangarDetourT == 0.0f) {
                    g_HangarSelected = g_HangarDetourReturn;
                    g_HangarShownIndex = g_HangarDetourReturn;
                    goto newcraft;
                } else {
                    g_HangarDetourT -= g_HangarDt / 5.0f;
                    if (g_HangarDetourT < 0.0f) {
                        g_HangarDetourT = 0.0f;
                        Hangar_SetCamera(&g_HangarCamPos, &g_HangarCamTarget);
                    }
                }
            }
        }
        break;
    }
    case HANGAR_STATE_LAUNCH:
        if (Input_GetMenuKeys(g_HangarMenuPlayer) & 0x9000) {
        leave:
            if (!Fade_IsActive()) {
                g_HangarResult = g_HangarEntryToCraft[g_HangarPlayerEntry];
                Fade_Begin(F5_PTR_GET(g_HangarPool, void), &g_HangarView, 24.0f);
                sndSeqVolume(0, 0x15E, g_HangarTakeoffSong, 1);
                sndVolume(0, 0x15E, 0xFE);
                g_HangarState = 8;
                break;
            }
        }
        if (g_HangarFadeScale > 0.0f) {
            g_HangarFadeScale -= (g_HangarDt * 200.0f) / 255.0f;
            if (g_HangarFadeScale <= 0.0f) {
                g_HangarFadeScale = 0.0f;
            }
        }
        if (g_HangarEntryToCraft[g_HangarPlayerEntry] == 6) {
            Vec3_Lerp(&g_HangarFlyCamPos, &g_HangarCamWatch[g_HangarPlayerEntry - 1], &g_HangarCamWatch[8],
                          math_ease_in_out_quad(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].routePos / F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].routeTime));
        } else {
            g_HangarFlyCamPos = g_HangarCamWatch[g_HangarPlayerEntry - 1];
        }
        Hangar_UpdateCamera(&g_HangarFlyCamPos, &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].pos, g_HangarDt);
        g_HangarFlyT += g_HangarDt / 3.4953814f;
        if (g_HangarFlyT > 1.0f) {
            g_HangarFlyT = 1.0f;
        }
        if (F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].actor, StaticActor)->pos.y != 26.0f) {
            F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].actor, StaticActor)->pos.y =
                math_ease_in_out_quad(1.0f - g_HangarFlyT) * (g_HangarCraftY - 26.0f) + 26.0f;
            F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].pitch = (u16)(u32)(g_HangarFlyT * 12032.0f + 256.0f);
        }
        if (F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].routePos < F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].routeTime) {
            f32 t;
            if (F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].actor, StaticActor)->pos.y < 26.5f) {
                F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].routePos += g_HangarDt * 4.5f;
            }
            t = F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].routePos / F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].routeTime;
            t = (t > 1.0f) ? 1.0f : math_ease_in_out_quad(t);
            Camera_SplineLookAtEx(&F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].route,
                          &F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].actor, StaticActor)->pos,
                          &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].pos,
                          &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].rot,
                          F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].routeLean,
                          F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].scale,
                          t);
            if (t == 1.0f) {
                u16 r;
                g_HangarFlyT = 0.0f;
                r = g_HangarExitSide[level] + 2;
                F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].route = g_HangarRoutes[r].spline;
                F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].actor, StaticActor)->pos = *F5_PTR_GET(g_HangarRoutes[r].origin, Vec3f);
                g_HangarTurnFromPos = F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].pos;
                g_HangarTurnFromRot = F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].rot;
                if (g_HangarTurnFromRot.y < -180.0f) {
                    g_HangarTurnFromRot.y += 360.0f;
                }
                if (g_HangarTurnFromRot.y > 180.0f) {
                    g_HangarTurnFromRot.y -= 360.0f;
                }
                g_HangarState = 6;
            }
        }
        break;
    case HANGAR_STATE_TURN_OUT:
        if (Input_GetMenuKeys(g_HangarMenuPlayer) & 0x9000) {
            goto leave;
        }
        g_HangarFlyT += g_HangarDt * g_HangarTurnRate[g_HangarPlayerEntry - 1];
        if (g_HangarFlyT > 1.0f) {
            g_HangarFlyT = 1.0f;
        }
        Camera_SplineLookAt(&F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].route,
                      &F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].actor, StaticActor)->pos,
                      &posOut, &anglesOut, 0.0f);
        Vec3_Lerp(&F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].pos, &g_HangarTurnFromPos, &posOut, math_ease_in_out_quad(g_HangarFlyT));
        Vec3_Lerp(&F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].rot, &g_HangarTurnFromRot, &anglesOut, math_ease_in_out_quad(g_HangarFlyT));
        if (g_HangarFlyT == 1.0f) {
            g_HangarFlyT = 0.0f;
            g_HangarState = 7;
        }
        g_HangarCamTarget = F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].pos;
        break;
    case HANGAR_STATE_FLY_OUT:
        if (Input_GetMenuKeys(g_HangarMenuPlayer) & 0x9000) {
            goto leave;
        }
        g_HangarFlyT += g_HangarDt / 4.2129f;
        if (g_HangarFlyT > 1.0f) {
            g_HangarFlyT = 1.0f;
        }
        if ((g_HangarFlyT > 0.95f) && !Fade_IsActive()) {
            g_HangarResult = g_HangarEntryToCraft[g_HangarPlayerEntry];
            Fade_Begin(F5_PTR_GET(g_HangarPool, void), &g_HangarView, 24.0f);
            sndSeqVolume(0, 0x190, g_HangarTakeoffSong, 1);
            sndVolume(0, 0x190, 0xFE);
        }
        if (g_HangarWobble < 3.0f) {
            g_HangarWobble += g_HangarDt / 3.0f;
        }
        g_HangarPlayerGlow = 8.0f;
        g_HangarCamPos.x = g_HangarFlyCamPos.x;
        g_HangarCamPos.y = g_HangarFlyCamPos.y + math_ease_in_out_quad(g_HangarFlyT);
        g_HangarCamPos.z = g_HangarFlyCamPos.z + math_ease_in_out_quad(g_HangarFlyT);
        g_HangarCamTarget = F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].pos;
        Camera_SplineLookAtEx(&F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].route,
                      &F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].actor, StaticActor)->pos,
                      &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].pos,
                      &F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].rot,
                      F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].routeLean,
                      F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].scale,
                      math_ease_in_out_quad(g_HangarFlyT / 2.0f) * 2.0f);
        break;
    case HANGAR_STATE_FADE_OUT:
        break;
    }

    diff.x = g_HangarCamTarget.x - g_HangarCamPos.x;
    diff.y = g_HangarCamTarget.y - g_HangarCamPos.y;
    diff.z = g_HangarCamTarget.z - g_HangarCamPos.z;
    dir = diff;
    dir.y = 0.0f;
    yawOld = g_HangarCamEuler.y;
    hal_VecNormalize(&dir);

    if ((dir.x < 0.0f) && (dir.z < 0.0f)) {
        g_HangarCamEuler.y = fabs(math_scalar_util(-dir.x) * 57.29578f) - 180.0;
    }
    if ((dir.x >= 0.0f) && (dir.z < 0.0f)) {
        g_HangarCamEuler.y = -fabs(math_scalar_util(dir.x) * 57.29578f) - 180.0;
    }
    if ((dir.x < 0.0f) && (dir.z >= 0.0f)) {
        g_HangarCamEuler.y = -fabs(math_scalar_util(-dir.x) * 57.29578f);
    }
    if ((dir.x >= 0.0f) && (dir.z >= 0.0f)) {
        g_HangarCamEuler.y = fabs(math_scalar_util(dir.x) * 57.29578f);
    }
    if (g_HangarCamEuler.y < 0.0f) {
        g_HangarCamEuler.y += 360.0f;
    }

    rot_matrix_angle_fill_b(&mRotY, -g_HangarCamEuler.y);
    hal_MtxTransformPoint(&mRotY, &diff, &dir);
    dir.x = 0.0f;
    hal_VecNormalize(&dir);

    if ((dir.y < 0.0f) && (dir.z < 0.0f)) {
        g_HangarCamEuler.x = fabs(math_scalar_util(-dir.z) * 57.29578f) - 270.0;
    }
    if ((dir.y >= 0.0f) && (dir.z < 0.0f)) {
        g_HangarCamEuler.x = -fabs(math_scalar_util(-dir.z) * 57.29578f) - 90.0;
    }
    if ((dir.y < 0.0f) && (dir.z >= 0.0f)) {
        g_HangarCamEuler.x = -fabs(math_scalar_util(dir.z) * 57.29578f) - 270.0;
    }
    if ((dir.y >= 0.0f) && (dir.z >= 0.0f)) {
        g_HangarCamEuler.x = fabs(math_scalar_util(dir.z) * 57.29578f) - 90.0;
    }

    yawDelta = g_HangarCamEuler.y - yawOld;
    if (yawDelta > 180.0f) {
        yawDelta -= 360.0f;
    }
    if (yawDelta < -180.0f) {
        yawDelta += 360.0f;
    }
    yawDelta = (g_HangarState == 1) ? 0.0f : (g_HangarCamEuler.z + (yawDelta * 0.5f));
    g_HangarCamEuler.z = (first != 0) ? 0.0f : ((yawDelta * 337.5f) / 360.0f);

    hal_MtxIdentity(&mCam);
    rot_matrix_angle_fill(&mCam, g_HangarCamEuler.z);
    sincos_rotate_buffer_scaled(&mCam, g_HangarCamEuler.x);
    rot_matrix_angle_neg_call(&mCam, g_HangarCamEuler.y);

    g_HangarEye.x = g_HangarCamPos.x + (__sinf(g_HangarClock / 21.0f) * 0.11f);
    g_HangarEye.y = g_HangarCamPos.y;
    g_HangarEye.z = g_HangarCamPos.z + (__sinf(g_HangarClock / 27.0f) * 0.09f);
    vec3_add_inplace(&mCam, g_HangarEye.x, g_HangarEye.y, g_HangarEye.z);

    g_HangarListenerPos.x = g_HangarEye.x;
    g_HangarListenerPos.y = g_HangarEye.y;
    g_HangarListenerPos.z = g_HangarEye.z;

    g_HangarListenerHeading.x = mCam.m[2];
    g_HangarListenerHeading.y = mCam.m[5];
    g_HangarListenerHeading.z = mCam.m[8];

    g_HangarListenerUp.x = -mCam.m[1];
    g_HangarListenerUp.y = -mCam.m[4];
    g_HangarListenerUp.z = -mCam.m[7];

    if (g_HangarListenerOn == 0) {
        sndAddListener(g_HangarListener, &g_HangarListenerPos, &g_HangarListenerHeading, &g_HangarListenerHeading, &g_HangarListenerUp,
                       2.0f, 2.0f, 200.0f, 0, 0x7F);
        g_HangarListenerOn = 1;
    }
    sndUpdateListener(g_HangarListener, &g_HangarListenerPos, &g_HangarListenerHeading, &g_HangarListenerHeading, &g_HangarListenerUp, 0x7F);
    hal_MtxInverse(&g_HangarView.matrix, &mCam);

    flagA = 0;
    flagB = 0;
    if ((g_HangarCamPosVel == 0.0f) && (g_HangarCamTargetVel == 0.0f) && (g_HangarState == 3)) {
        flagB = 1;
        if (g_HangarRestEntry != g_HangarPlayerEntry) {
            if (g_HangarEntryToCraft[g_HangarPlayerEntry] != 0) {
                Model_SetDrawFlags(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].inst, ModelInst), NULL, 0x20000000, 0x10000000);
                Particle_UncacheModel(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarPlayerEntry].inst, ModelInst));
                g_HangarRestEntry = g_HangarPlayerEntry;
            } else {
                ModelNode *n;
                n = hob_inst_find_node_by_name(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarXwingEntry].inst, ModelInst), "wngrot_a", NULL);
                Model_SetDrawFlags(NULL, F5_PTR_GET(F5_PTR_GET(n->objects, ModelObj)->source, void), 0x20000000, 0x10000000);
                n = hob_inst_find_node_by_name(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarXwingEntry].inst, ModelInst), "wngrot_b", NULL);
                Model_SetDrawFlags(NULL, F5_PTR_GET(F5_PTR_GET(n->objects, ModelObj)->source, void), 0x20000000, 0x10000000);
                Particle_UncacheModel(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarXwingEntry].inst, ModelInst));
            }
        }
    } else {
        flagA |= 1;
        if (g_HangarRestEntry != 0) {
            if (g_HangarEntryToCraft[g_HangarRestEntry] != 0) {
                Model_SetDrawFlags(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarRestEntry].inst, ModelInst), NULL, 0x10000000, 0x20000000);
                Particle_UncacheModel(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarRestEntry].inst, ModelInst));
                g_HangarRestEntry = 0;
            } else {
                ModelNode *n;
                n = hob_inst_find_node_by_name(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarXwingEntry].inst, ModelInst), "wngrot_a", NULL);
                Model_SetDrawFlags(NULL, F5_PTR_GET(F5_PTR_GET(n->objects, ModelObj)->source, void), 0x10000000, 0x20000000);
                n = hob_inst_find_node_by_name(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarXwingEntry].inst, ModelInst), "wngrot_b", NULL);
                Model_SetDrawFlags(NULL, F5_PTR_GET(F5_PTR_GET(n->objects, ModelObj)->source, void), 0x10000000, 0x20000000);
                Particle_UncacheModel(F5_PTR_GET(F5_PTR_GET(g_HangarObjs, HangarCraftEntry)[g_HangarXwingEntry].inst, ModelInst));
                g_HangarRestEntry = 0;
            }
        }
    }
    attract_state_word_set_b(flagA);
    attract_state_word_set_a(flagB);
}

void Hangar_DrawObjects(void) {
    u32 i;

    for (i = 0; i < g_HangarEntryTotal; i++) {
        if (!(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].flags & 2)) {
            ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].prevPos = ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos;
            hal_MtxSetScale(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].scale, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].scale, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].scale);
            if (((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].splineDur > 0.0f) {
                if (!(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].flags & 1)) {
                    f32 t = ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].splineT / ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].splineDur;
                    ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].splineT += g_HangarDt;
                    if (t >= 1.0f) {
                        ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].splineT -= ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].splineDur;
                        t = ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].splineT / ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].splineDur;
                        Camera_SplineLookAt(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].route, &F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].spline, SplineObj)->origin, &((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos, &((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot, t);
                    }
                    Camera_SplineLookAtEx(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].route, &F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].spline, SplineObj)->origin, &((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos, &((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].routeLean, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].scale, t);
                } else {
                    f32 amp = (i == g_HangarPlayerEntry) ? g_HangarWobble : 0.5f;
                    if (((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].flags & 0x400) {
                        rot_matrix_angle_fill(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, amp * __sinf(g_HangarClock / 9.0f));
                        sincos_rotate_buffer_scaled(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, amp * __sinf(g_HangarClock / 11.0f));
                    }
                }
                rot_matrix_angle_fill(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot.z);
                sincos_rotate_buffer_scaled(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot.x);
                rot_matrix_angle_neg_call(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot.y);
            } else {
                if (i == g_HangarRoofEntry) {
                    ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.x += 2.0f * (((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].dir ? -g_HangarDt : g_HangarDt);
                    if (((((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.x < -14.0f) && ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].dir) || ((((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.x > 14.0f) && !((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].dir)) {
                        ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].dir = ~((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].dir;
                    }
                } else if ((i == g_HangarTransport1Entry) || (i == g_HangarTransport2Entry)) {
                    ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.x -= g_HangarDt / 1.2717f;
                    if (((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.x < -50.0f) {
                        ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.x = 50.0f;
                    }
                }
                sincos_rotate_buffer_scaled(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot.x);
                rot_matrix_angle_neg_call(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot.y);
                rot_matrix_angle_fill(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].rot.z);
            }
            vec3_add_inplace(&F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].inst, ModelInst)->local, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.x, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.y, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.z);
            if (((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].flags & 1) {
                if (((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].flags & 0x200) {
                    Glow_Draw(F5_PTR_GET(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].glow, void), (s32 *)&g_HangarEye, (i == g_HangarPlayerEntry) ? g_HangarPlayerGlow : 3.0f);
                }
                if (((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].emitterActive != 0) {
                    Vec3f *pos;
                    Vec3f *vel;
                    Vec3f *prev;
                    sndFXPitchbend(sndEmitterVoiceID(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].emitter), ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pitch);
                    ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].vel.x = ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos.x - ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].prevPos.x;
                    pos = &((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].pos;
                    vel = &((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].vel;
                    prev = &((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].prevPos;
                    vel->y = pos->y - prev->y;
                    vel->z = pos->z - prev->z;
                    sndUpdateEmitter(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].emitter, pos, vel, ((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].vol);
                }
            }
            if ((i != g_HangarTieEntry) || (g_HangarOptionA != 0)) {
                if (((i != g_HangarKoelschEntry) || (g_HangarOptionB != 0)) && !(((HangarDrawEntry *)F5_PTR_GET(g_HangarObjs, HangarCraftEntry))[i].flags & 0x800)) {
                    Hangar_UpdateVisible(i);
                }
            }
        }
    }
}

static const char s_shadow_tex[] = "pl_crafts/shadows_TM";

void Hangar_InitList(ShadowObj *obj, u16 matId, u8 *rgba) {
    s32 i;
    s32 j;
    QuadFace *f;
    Vec3f *v;

    obj->nodeChildren = 0;
    obj->nodeParent = 0;
    obj->nodePrev = 0;
    obj->nodeNext = 0;
    F5_PTR_SET(obj->nodeObjects, void, &obj->objPrev);
    obj->nodeFlags = 0;

    obj->objNext = 0;
    obj->objPrev = 0;
    obj->objSource = 0;
    obj->objFlags = 0x02860021;
    obj->objNumVerts = 9;
    obj->objLights = 0;
    obj->objFogDist = 0;
    obj->objNumNormals = 0;
    F5_PTR_SET(obj->objPrims, void, &obj->primsPrev);
    F5_PTR_SET(obj->objVerts, Vec3f, obj->verts);
    obj->objNormals = 0;
    node_pending_pair_clear(&obj->objPrev);

    obj->primsNext = 0;
    obj->primsPrev = 0;
    F5_PTR_SET(obj->primsPolys, void, obj->faces);
    obj->primsCount = 4;
    c_memcpy(obj->faces, g_HangarShadowPolyTemplate, 0xA0);

    obj->faces[0].mat = obj->faces[1].mat = obj->faces[2].mat = obj->faces[3].mat = (u32)matId << 16;

    if (matId == g_shadow_tex_ids[5] || matId == g_shadow_tex_ids[12]) {
        obj->faces[0].u2 = obj->faces[0].u3 =
        obj->faces[1].u0 = obj->faces[1].u1 =
        obj->faces[2].u2 = obj->faces[2].u3 =
        obj->faces[3].u0 = obj->faces[3].u1 = 0x800;
        obj->faces[1].u2 = obj->faces[1].u3 =
        obj->faces[3].u2 = obj->faces[3].u3 = 0x1000;
    }

    f = obj->faces;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 2; i++) {
            f->r = 0;
            f->g = 0;
            f->b = 0;
            f->a = rgba[3];
            f++;
        }
    }

    v = F5_PTR_GET(obj->objVerts, Vec3f);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            v->x = (f32)(i - 1) * 0.5f;
            v->y = 0.0f;
            v->z = (f32)(j - 1) * 0.5f;
            v++;
        }
    }
}

void Hangar_HandleInput(void) {
    if (Input_GetMenuKeys(g_HangarMenuPlayer) & 0xF) {
        u8 idx = g_HangarCraftMap[g_HangarSelected];
        g_HangarSpoken[idx - 1] = 0;
        if (F5_PTR_GET(g_HangarSpeech, void) == NULL) {
            g_HangarSpeechTimer = 5.01f;
        } else if (idx != g_HangarSpeechCraft) {
            Scroller_RequestStop(F5_PTR_GET(g_HangarSpeech, void));
            g_HangarSpeechCut = 1;
        }
    }
    if (g_HangarState < 5) {
        g_HangarSpeechTimer += g_HangarDt;
        if ((g_HangarSpeechTimer > 5.0f) && (g_HangarSpeechTimer < 6.0f)) {
            u8 idx = g_HangarCraftMap[g_HangarSelected];
            if (F5_PTR_GET(g_HangarSpeech, void) == NULL) {
                u8 *base = g_HangarSpoken;
                s32 idx_m1 = idx - 1;
                u8 *flag = &base[idx_m1];
                if (*flag == 0) {
                    F5_PTR_SET(g_HangarSpeech, void, (void *)SpeechQueue_Create(F5_PTR_GET(g_HangarSpeechIds[idx_m1], void), 0.7f, 0x78));
                    *flag = 1;
                    g_HangarSpeechTimer = 6.0f;
                    g_HangarSpeechCraft = idx;
                }
            }
        }
    }
}

u8 Hangar_UpdateCamera(void *targetPos, void *targetLook, f32 dt) {
    f32 camBlend;
    f32 targetBlend;
    s32 done;

    if (g_HangarCamBlend < 1.0f) {
        camBlend = g_HangarCamBlend + (dt / 7.5f);
        g_HangarCamBlend = camBlend;
        if (camBlend > 1.0f) {
            g_HangarCamBlend = 1.0f;
        }
    }
    if (g_HangarTargetBlend < 1.0f) {
        targetBlend = g_HangarTargetBlend + (dt / 5.0f);
        g_HangarTargetBlend = targetBlend;
        if (targetBlend >= 1.0f) {
            g_HangarTargetBlend = 1.0f;
        }
    }
    Vec3_Lerp(&g_HangarCamPos, &g_HangarCamFromPos, targetPos, math_ease_in_out_quad(g_HangarCamBlend));
    Vec3_Lerp(&g_HangarCamTarget, &g_HangarCamFromTarget, targetLook, math_ease_in_out_quad(g_HangarTargetBlend));
    done = 0;
    if ((g_HangarTargetBlend >= 1.0f) && (g_HangarCamBlend >= 1.0f)) {
        done = 1;
    }
    return done;
}

char *Hangar_FormatSecondaryWeapon(u8 level, u8 craft) {
    WepTab tab = {{0, 0x62, 0x64, 0x65, 0x66, 0x67, 0x63, 0x68, 0x69, 0x6a}};
    u8 slot;
    u8 wep;
    u8 adv = 0;

    slot = g_HangarWeaponLineSlot;
    wep = Craft_GetSecondaryWeapon(level, craft, g_HangarMenuPlayer);
    if (wep != 0xFF) {
        char *s1;
        char *s2;
        char *s3;
        if (wep == 2 || wep == 3) {
            if (g_PlayerCtrlFlags & 0x400) {
                adv = 1;
            }
        }
        if (wep == 4 && (g_PlayerCtrlFlags & 0x8000)) {
            adv = 1;
        }
        if (wep == 5 && (g_PlayerCtrlFlags & 0x1000)) {
            adv = 1;
        }
        wep = (u8)tab.ids[wep];
        s1 = string_table_get(0x5D);
        s2 = adv ? string_table_get(0x5F) : k_str_hangar_weapon_plain;
        s3 = string_table_get(wep);
        sprintf(g_HangarWeaponLines[slot], "%s%s%s", s1, s2, s3);
    } else {
        char *s1 = string_table_get(0x5D);
        char *s2 = string_table_get(0x6B);
        sprintf(g_HangarWeaponLines[slot], "%s%s", s1, s2);
    }
    g_HangarWeaponLineSlot = (g_HangarWeaponLineSlot + 1) & 3;
    return g_HangarWeaponLines[slot];
}

void Hangar_Shutdown(void) {
    s32 i;

    sndSilence();
    do {
    } while (!(sndIsIdle() & 0xFF));
    present_barrier_and_frame_record_drain();
    Fade_End(F5_PTR_GET(g_HangarPool, void), (s32 *)&g_HangarView);
    for (i = 7; i >= 0; i--) {
    }
    speech_shutdown();
}

u8 *Hangar_ExtractModelName(const u8 *s) {
    s32 n = 0;
    s32 i;
    for (i = 1; s[i] != 0 && s[i] != '#' && s[i] != '*'; i++) {
        g_HangarParseBuf[n++] = s[i];
    }
    g_HangarParseBuf[n] = 0;
    return (u8 *)g_HangarParseBuf;
}

void Bridge_ApplyTransform(u8 *a, u8 *b, Trans *ta, Trans *tb, f32 roll) {
    u16 i;

    if (a == NULL || b == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        void *mtx = (i != 0) ? (b + 0x1C) : (a + 0x1C);
        Trans *t = (i == 0) ? ta : tb;

        hal_MtxIdentity(mtx);
        if (t->flags & 1) {
            vec3_add_inplace(mtx, -t->px, -t->py, -t->pz);
        }
        if (t->flags & 2) {
            matrix_scale_mul(mtx, t->sx, t->sy, t->sz);
        }
        if (t->flags & 4) {
            quat_to_matrix_convert_b(mtx, t->rot);
        }
        rot_matrix_angle_fill(mtx, (i != 0) ? -roll : roll);
        if ((t->flags & 9) == 9) {
            vec3_add_inplace(mtx, t->ox + t->px, t->oy + t->py, t->oz + t->pz);
        } else if ((t->flags & 9) == 8) {
            vec3_add_inplace(mtx, t->ox, t->oy, t->oz);
        } else if (t->flags & 1) {
            vec3_add_inplace(mtx, t->px, t->py, t->pz);
        }
    }
}

void Hangar_LoadShadows(void) {
    HalMatDesc matDesc;
    void *texHdr;
    ShadowTexChunk *texBuf;
    ShadowTexChunk *chunk;
    s32 i;
    s32 j;

    texBuf = (ShadowTexChunk *)asset_load_file((void *)s_shadow_tex);
    for (i = 0; i < 14; i++) {
        chunk = texBuf;
        for (j = 0; j < i; j++) {
            chunk = F5_PTR(ShadowTexChunk, ((s32)(F5_PTR_ADDR(chunk) + chunk->size) + 7) & ~3);
        }
        texHdr = chunk->texHdr;
        tex_hdr_relocate(texHdr, texHdr);
        chunk->texFlags |= 0x2000;
        matDesc.flags = 1;
        g_shadow_tex_ids[i] = hal_MaterialCreateAuto(&matDesc, texHdr, 1);
    }
    heap_free(texBuf);
}

void Hangar_SetEntryFlag(ShadowPolyList *list, u8 alpha) {
    ShadowPolyItem *p = F5_PTR_GET(list->items, ShadowPolyItem);
    u32 i = 0;

    while (i < list->count) {
        p->alpha = alpha;
        p++;
        i++;
    }
}

void Hangar_SetCamera(Vec3f *pos, Vec3f *target) {
    g_HangarTargetBlend = 0.0f;
    g_HangarCamBlend = 0.0f;
    g_HangarCamFromPos = *pos;
    g_HangarCamFromTarget = *target;
}

void Hangar_CreateLabel(u8 level, u8 craft) {
    F5_PTR_SET(g_HangarLabel, void, FontFade_Create(2, Hangar_FormatSecondaryWeapon(level, craft), 0x10, 1, -0x100, 0x97));
    Font_SetLayerColour(2, 1, g_HangarLabelColour);
    Font_SetLayerColour(2, 2, g_HangarLabelColour);
    g_HangarLabelCraft = craft;
}

void Hangar_SetLabel(u8 level, u8 craft, f32 dt) {
    s32 craftId;

    craftId = craft;
    if (craftId != g_HangarLabelCraft) {
        FontFade_SetText(F5_PTR_GET(g_HangarLabel, void), Hangar_FormatSecondaryWeapon(level, craftId));
        g_HangarLabelCraft = craft;
    }
    FontFade_Update(F5_PTR_GET(g_HangarLabel, void), g_HangarFadeScale, dt);
}
