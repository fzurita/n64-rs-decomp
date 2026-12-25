/* @rodata_base_mod8 4 */
/* Merged Pure-C TU: ovl1/rs3d/camera_modes (18 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct 
{
  s32 f00;
  s32 *f04;
  u8 pad08[0x38];
  u16 f40;
  u8 pad42[0x22F];
  u8 f271;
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
typedef struct HalView {
    u32 unk00;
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
    struct HalLight *next;
    struct HalLight *prev;
    u8 type;
    u8 pad09[3];
    f32 unk0C[6];
    f32 color[3];
    u32 unk30[2];
    u8 pad38[0x20];
} HalLight;
typedef struct ModelInst {
    u32 unk00;
    void *lodDist;
    u8 pad08[0x20];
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
typedef struct HangarEntry_u1 {
    const char *name;
    ModelInst *inst;
    StaticActor *actor;
    Vec3f pos;
    Vec3f rot;
    Vec3f vel;
    u8 pad30[0xC];
    f32 scale;
    u16 flags;
    u8 pad42[6];
    u8 shadow[0x1C4];
    void *glow;
    u8 route[0xC];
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
} HangarEntry_u1;
typedef struct HangarRoute {
    u8 spline[0xC];
    Vec3f *origin;
    Vec3f start;
    f32 time;
    f32 lean;
} HangarRoute;
typedef struct GameInfo {
    u32 flags;
    u8 pad04[6];
    u8 vol;
    u8 pad0B[5];
    u32 nabooKey;
} GameInfo;
typedef struct View {
    void *root;
    void *light;
    void *bitmaps;
} View;
typedef struct HangarObj {
    u8 pad00[0x40];
    u32 flags;
    u8 pad44[0x234];
} HangarObj;
typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;
typedef struct ModelDef {
    u8 pad00[0x5C];
    Vec3 minB;
    Vec3 maxB;
} ModelDef;
typedef struct ModelInst_u3 {
    ModelDef *def;
} ModelInst_u3;
typedef struct HangarObj_u3 {
    u32 f00;
    ModelInst_u3 *inst;
    u32 f08;
    Vec3 pos;
    Vec3 rot;
    u8 pad24[0x1C];
    u16 flags;
    u16 pad42;
    u32 f44;
    ListNode node;
    u8 pad50[0x14];
    u8 mtx[0x8C];
    u8 shadow[0x188];
} HangarObj_u3;
typedef struct View_u3 {
    ListNode *root;
} View_u3;
typedef struct ModelObj {
    u8 pad00[0x8];
    void *source;
} ModelObj;
typedef struct ModelNode {
    u8 pad00[0x10];
    ModelObj *objects;
} ModelNode;
typedef struct Spline3 {
    u32 d[3];
} Spline3;
typedef struct HangarEntry_u4 {
    const char *name;
    ModelInst *inst;
    StaticActor *actor;
    Vec3f pos;
    Vec3f rot;
    Vec3f vel;
    Vec3f prevPos;
    f32 scale;
    u16 flags;
    u8 pad42[6];
    u8 shadow[0x1C4];
    void *glow;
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
} HangarEntry_u4;
typedef struct HangarRoute_u4 {
    Spline3 spline;
    Vec3f *origin;
    Vec3f start;
    f32 time;
    f32 lean;
} HangarRoute_u4;
typedef struct SndCrossFade {
    u32 seqId1;
    u8 pad04[0xC];
    void *songData2;
    u8 pad14[0x14];
} SndCrossFade;
typedef struct GameInfo_u4 {
    u8 pad00[8];
    u8 volume[3];
} GameInfo_u4;
typedef struct {
    f32 x, y, z;
} Vec3_u5;
typedef struct {
    u8 pad0[0x28];
    s32 mtx[16];
} ModelInst_u5;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
} SplineObj;
typedef struct {
    s32 f00;
    ModelInst_u5 *inst;
    SplineObj *spline;
    Vec3_u5 pos;
    Vec3_u5 rot;
    Vec3_u5 vel;
    Vec3_u5 prevPos;
    f32 scale;
    u16 flags;
    u8 pad42[0x1CA];
    s32 glow;
    u8 f210[0xC];
    f32 splineT;
    f32 splineDur;
    f32 f224;
    u8 emitter[8];
    s32 emitterActive;
    u8 pad234[0x38];
    u16 pitch;
    u16 dir;
    u8 pad270[3];
    u8 vol;
    u8 pad274[4];
} HangarEntry_u5;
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
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    void *f10;
    u32 f14;
    u8 pad18[0x34];
    u32 f4C;
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5C;
    u32 f60;
    u32 f64;
    u32 f68;
    void *f6C;
    Vec3 *f70;
    u32 f74;
    u8 pad78[0x30];
    u32 fA8;
    u32 fAC;
    void *fB0;
    u32 fB4;
    Vec3 verts[9];
    QuadFace faces[4];
} ShadowObj;
typedef struct MatTbl {
    u8 pad00[0x0A];
    u16 f0A;
    u8 pad0C[0x0C];
    u16 f18;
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
    s16 f00;
    u8 pad[0x22];
} UnkSp10;
typedef struct {
    u8 pad[0x27];
    s8 f27;
} Unk8009fb48Item;
typedef struct {
    u8 pad[8];
    Unk8009fb48Item *items;
    u32 count;
} Unk8009fb48;
typedef struct {
    f32 x, y, z;
} Vec3_u15;

extern u32 D_8012946c;
extern s32 D_801294f0;
extern u8 ovl1_D_800bd720;
extern u8 ovl1_D_800bd724;
extern u8 ovl1_D_800bd738[];
extern u8 ovl1_D_800bd744[];
extern u8 ovl1_D_800bd860[];
extern void *ovl1_D_800bd8cc;
extern u8 ovl1_D_800bd8d0[];
extern u8 ovl1_D_800bd8d8[];
extern const char *ovl1_D_800bd8dc[];
extern u8 ovl1_D_800bd928[];
extern f32 ovl1_D_800bd93c[];
extern u8 ovl1_D_800be960;
extern f32 ovl1_D_800be968;
extern HalLight ovl1_D_800be970[];
extern void *ovl1_D_800be9cc;
extern u8 ovl1_D_800bea2d;
extern u8 ovl1_D_800bea2e;
extern u8 ovl1_D_800bea2f;
extern u8 ovl1_D_800bea30;
extern u32 ovl1_D_800bea38;
extern f32 ovl1_D_800bea40;
extern u8 ovl1_D_800bea44;
extern u8 ovl1_D_800bea47;
extern u8 ovl1_D_800bea48;
extern Vec3f ovl1_D_800bea80[];
extern Vec3f ovl1_D_800beae0[];
extern u8 ovl1_D_800becc8;
extern u8 ovl1_D_800bed68[];
extern u8 ovl1_D_800bed70;
extern u16 ovl1_D_800beda0;
extern u16 ovl1_D_800beda2;
extern u16 ovl1_D_800beda4;
extern u16 ovl1_D_800beda6;
extern u16 ovl1_D_800beda8;
extern u16 ovl1_D_800bedaa;
extern u16 ovl1_D_800bedac;
extern u16 ovl1_D_800bedae;
extern u16 ovl1_D_800bedb0;
extern u16 ovl1_D_800bedb2;
extern u16 ovl1_D_800bedb4;
extern u16 ovl1_D_800bedb6;
extern u16 ovl1_D_800bedb8;
extern u8 ovl1_D_800bd74c[];
extern f32 ovl1_D_800be964;
extern s32 ovl1_D_800bea34;
extern f32 ovl1_D_800bea3c;
extern u8 ovl1_D_800bed71;
extern f32 ovl1_D_800bed74;
extern u8 ovl1_D_800bd858[8];
extern f32 ovl1_D_800bd728;
extern f32 ovl1_D_800bd754[];
extern f32 ovl1_D_800bd770[];
extern f32 ovl1_D_800bd78c[];
extern SndCrossFade ovl1_D_800bd7ac;
extern Vec3f ovl1_D_800bd7d4;
extern Vec3f ovl1_D_800bd7e0;
extern Vec3f ovl1_D_800bd7ec;
extern u8 ovl1_D_800bea2c;
extern u8 ovl1_D_800bea45;
extern u8 ovl1_D_800bea46;
extern u8 ovl1_D_800bea49;
extern f32 ovl1_D_800bea4c;
extern f32 ovl1_D_800bea50;
extern f32 ovl1_D_800bea54;
extern f32 ovl1_D_800bea58;
extern f32 ovl1_D_800bea5c;
extern f32 ovl1_D_800bea60;
extern f32 ovl1_D_800bea6c;
extern f32 ovl1_D_800bea70;
extern f32 ovl1_D_800bea74;
extern Vec3f ovl1_D_800beb50;
extern Vec3f ovl1_D_800beb80;
extern Vec3f ovl1_D_800beb90;
extern Vec3f ovl1_D_800beba0;
extern Vec3f ovl1_D_800bebb0;
extern Vec3f ovl1_D_800bebc0;
extern Vec3f ovl1_D_800bebd0;
extern Vec3f ovl1_D_800bebe0;
extern u32 ovl1_D_800becd0;
extern u8 ovl1_D_800bece0[];
extern QuadFace ovl1_D_800bd988[4];
extern s32 ovl1_D_800bd838[];
extern f32 ovl1_D_800bea64;
extern f32 ovl1_D_800bea68;
extern char ovl1_D_800960fc[];
extern u8 ovl1_D_800bda28;
extern char ovl1_D_800be8a0[4][0x30];
extern u32 D_8012171c;
extern s32 ovl1_D_800beddc;
extern u8 ovl1_D_800bede0;

extern void *memset(void *, s32, u32);
extern void *heap_alloc(s32, s32);
extern void Model_InitSystem(s32);
extern void hal_SetDefaultRenderMode(s32);
extern void hal_IsRenderReady(s32);
extern s32 strlen(const char *);
extern void *level_objects_load(const char *);
extern StaticActor *Actor_FindIn(void *, const char *);
extern StaticActor *level_spline_find_by_name(void *, void *, const char *);
extern void Glow_LoadTexture(const char *);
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
extern void sound_load_song_data(s32, s32);
extern void Audio_PushGroup(s32);
extern void *sound_get_song_data(s32);
extern void Speech_Init(s32, u8);
extern void Font_Load(void *, s32, s32, s32);
extern void terrain_tex_cache_init(s32);
extern void Font_AddLayersToPool(s32, s32);
extern void Font_SetText(s32, const char *, s32, s16, s16);
extern void Font_SetLayoutMode(s32, s32, s32);
extern void *sndSeqPlay(s32, s32, void *, void *);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void sndVolume(s32, s32, s32);
extern s32 sndFXStart(s32, s32, s32);
extern u32 Level_GetCraftMask(u8);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(void);
extern void dl_segment_begin(View *);
extern void dc0_retry_wait(void);
extern void frame_counter_reset(void);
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
extern u8 frustum_sphere_test(View_u3 *, s32, Vec3 *, f32, void *);
extern double fabs(double);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void hal_SplineEval(Spline3 *, f32, Vec3f *);
extern void hal_MtxTransformPoint(HalMatrix *, Vec3f *, Vec3f *);
extern void attract_state_word_set_a(s32);
extern void attract_state_word_set_b(u16);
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
extern void _sndRemoveEmitter(void *);
extern void sndFXKeyOff(u32);
extern s32 Glow_Draw(s32, s32 *, f32);
extern s32 sndEmitterVoiceID(void *);
extern s32 sndUpdateEmitter(void *, Vec3_u5 *, Vec3_u5 *, u8);
extern s32 sndFXPitchbend(s32, u16);
extern void node_pending_pair_clear(void *);
extern void c_memcpy(void *, void *, s32);
extern s32 SpeechQueue_Create(s32, f32, s32);
extern u8 Craft_GetSecondaryWeapon(u8, u8, u8);
extern void present_barrier_and_frame_record_drain(void);
extern s32 speech_shutdown(void);
extern void sndSilence(void);
extern u8 sndIsIdle(void);
extern void Fade_End(s32, s32 *);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void quat_to_matrix_convert_b(void *, void *);
extern void heap_free(void *);
extern u16 hal_MaterialCreateAuto(void *, void *, s32);
extern s32 tex_hdr_relocate(void *, void *);
extern void *asset_load_file(void *);
void Hangar_UpdateLights(void);
void Hangar_Draw(u8 arg0);
void Hangar_DrawObjects(void);
void Hangar_InitList(ShadowObj *obj, u16 matId, u8 *rgba);
void Hangar_HandleInput(void);
u8 Hangar_UpdateCamera(s32 arg0, s32 arg1, f32 arg2);
void Hangar_LoadShadows(void);
void Hangar_SetEntryFlag(Unk8009fb48 *arg0, u8 arg1);
void Hangar_SetCamera(Vec3_u15 *arg0, Vec3_u15 *arg1);
void Hangar_CreateLabel(u8 arg0, u8 arg1);
void Hangar_SetLabel(u8 arg0, u8 arg1, f32 arg2);

void Hangar_UpdateVisible(u16 arg0)
{
    extern u8 Frustum_TestBox(s32 *, void *, s32, s32, s32, s32);
    extern s32 ovl1_D_800be9d0;
    extern HangarEntry *ovl1_D_800bedbc;

  u16 idx = (u16) arg0;
  HangarEntry *e;
  u16 flags = (&ovl1_D_800bedbc[idx])->f40;
  if ((flags & 8) || Frustum_TestBox(&ovl1_D_800be9d0, (&ovl1_D_800bedbc[idx])->f04 + 0xA, (*(&ovl1_D_800bedbc[idx])->f04) + 0x5C, (*(&ovl1_D_800bedbc[idx])->f04) + 0x68, (flags >> 4) & 1, (&ovl1_D_800bedbc[idx])->f00))
  {
    *((s32 *) (((s8 *) ovl1_D_800bedbc[idx].f04) + 0xC)) = ovl1_D_800be9d0;
    if (ovl1_D_800be9d0 != 0)
    {
      void *temp_v0 = ovl1_D_800bedbc[idx].f04;
      *((s32 **) (((s8 *) (*((s32 *) (((s8 *) temp_v0) + 0xC)))) + 4)) = (s32 *) (((u8 *) temp_v0) + 0xC);
    }
    *((s32 *) (((s8 *) ovl1_D_800bedbc[idx].f04) + 0x10)) = 0;
    ovl1_D_800be9d0 = (s32) (((u8 *) ovl1_D_800bedbc[idx].f04) + 0xC);
    ovl1_D_800bedbc[idx].f271 = 1;
    return;
  }
  ovl1_D_800bedbc[idx].f271 = 0;
}

static __inline__ void Hangar_AddEntry(u16 *dst, const char *name, u16 flags) {
    extern HangarEntry_u1 *ovl1_D_800bedbc;

    *dst = ovl1_D_800beda0;
    ovl1_D_800bedbc[ovl1_D_800beda0].name = name;
    ovl1_D_800bedbc[ovl1_D_800beda0].flags = flags;
    ovl1_D_800beda0++;
}

static __inline__ const char *Hangar_ParseLabel(const char *s) {
    extern char ovl1_D_800be880[];

    s32 n = 0;
    s32 j;
    const u8 *p = (const u8 *)s;
    for (j = 1; p[j] != 0 && p[j] != '#' && p[j] != '*'; j++) {
        ovl1_D_800be880[n++] = p[j];
    }
    ovl1_D_800be880[n] = 0;
    return ovl1_D_800be880;
}

void Hangar_Init(u8 player, s8 level, u32 craftMask, u8 index) {
    extern void hal_MtxIdentity(HalMatrix *);
    extern void vec3_add_inplace(HalMatrix *, f32, f32, f32);
    extern void sincos_rotate_buffer_scaled(HalMatrix *, f32);
    extern void rot_matrix_angle_neg_call(HalMatrix *, f32);
    extern void rot_matrix_angle_fill(HalMatrix *, f32);
    extern void hal_MtxSetScale(HalMatrix *, f32, f32, f32);
    extern char *string_table_get(s32);
    extern void Camera_SplineLookAt(void *, Vec3f *, Vec3f *, Vec3f *, f32);
    extern void *FontFade_Create(s32, const char *, s32, s32, s32, s32);
    extern void Font_SetLayerColour(s32, s32, u8 *);
    extern s32 sprintf(char *, const char *, ...);
    extern GameInfo D_80121728;
    extern u16 D_8012b0c8[];
    extern f32 ovl1_D_800bd86c[];
    extern u8 ovl1_D_800bd8d4[];
    extern void *ovl1_D_800be9c8;
    extern HalView ovl1_D_800be9d0;
    extern HangarRoute ovl1_D_800bebf0[];
    extern void *ovl1_D_800beccc;
    extern s32 ovl1_D_800becd4;
    extern void *ovl1_D_800bed78;
    extern u32 ovl1_D_800bed80[];
    extern HangarEntry_u1 *ovl1_D_800bedbc;

    char buf[0x80];
    u32 i;
    u32 lastOne;
    StaticActor *g;
    StaticActor *spl;

    if (D_80121728.flags & 2) {
        ovl1_D_800bd860[5] = 0xB;
        ovl1_D_800bd86c[3] = ovl1_D_800bd86c[3] / 2.0f;
    }
    ovl1_D_800bed70 = 0;
    for (i = 0; i < 8; i++) {
        ovl1_D_800bed68[i] = 0;
    }
    Speech_Init(0, D_80121728.vol);
    ovl1_D_800bed78 = NULL;
    ovl1_D_800bea30 = player;
    ovl1_D_800bea38 = craftMask;
    ovl1_D_800bea44 = 0;
    ovl1_D_800be960 = 0;
    if ((u8)level == 6) {
        ovl1_D_800bea44 = 0;
    }
    for (i = 0; i < 8; i++) {
        if (ovl1_D_800bd738[i + 1] == (u8)level) {
            ovl1_D_800bea44 = i + 1;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (ovl1_D_800bd744[i] == ovl1_D_800bea44) {
            ovl1_D_800bea47 = i;
            ovl1_D_800bea48 = i;
            break;
        }
    }
    ovl1_D_800bea2d = (Level_GetCraftMask(index) & 0x20) != 0;
    ovl1_D_800bea2e = (Level_GetCraftMask(index) & 0x40) != 0;

    D_8012946c = 0;
    ovl1_D_800be968 = 0.0f;
    ovl1_D_800be9d0.width = 0x200;
    ovl1_D_800be9d0.height = 0x154;
    ovl1_D_800be9d0.centerX = 0x100;
    ovl1_D_800be9d0.centerY = 0xAA;
    ovl1_D_800be9d0.lights = 0;
    ovl1_D_800be9d0.bitmaps = 0;
    ovl1_D_800be9d0.backBitmaps = 0;
    ovl1_D_800bea2f = D_80121728.nabooKey != 0;
    ovl1_D_800bea40 = 1.0f;
    ovl1_D_800be9d0.fovDeg = 45.0f;
    ovl1_D_800be9d0.zNear = 0.1171875f;
    ovl1_D_800be9d0.zFar = 93.75f;
    hal_MtxIdentity(&ovl1_D_800be9d0.matrix);
    Model_InitSystem(0);
    hal_SetDefaultRenderMode(1);
    hal_IsRenderReady(1);
    ovl1_D_800be9c8 = LayerPool_Create(8);
    for (i = 0; i < 1; i++) {
        ovl1_D_800be970[i].prev = (i > 0) ? &ovl1_D_800be970[i - 1] : NULL;
        ovl1_D_800be970[i].next = (i < 0) ? &ovl1_D_800be970[i + 1] : NULL;
        ovl1_D_800be970[i].type = 0;
        ovl1_D_800be970[i].unk0C[0] = 0.0f;
        ovl1_D_800be970[i].unk0C[1] = 0.0f;
        ovl1_D_800be970[i].unk0C[2] = 0.0f;
        ovl1_D_800be970[i].unk0C[3] = 0.0f;
        ovl1_D_800be970[i].unk0C[4] = 0.0f;
        ovl1_D_800be970[i].unk0C[5] = 0.0f;
        ovl1_D_800be970[i].color[0] = 0.0f;
        ovl1_D_800be970[i].color[1] = 0.0f;
        ovl1_D_800be970[i].color[2] = 0.0f;
        ovl1_D_800be970[i].unk30[0] = 0;
        ovl1_D_800be970[i].unk30[1] = 0;
    }
    ovl1_D_800be970[0].type = 0;
    ovl1_D_800be970[0].color[0] = 3.9f;
    ovl1_D_800be970[0].color[1] = 3.5f;
    ovl1_D_800be970[0].color[2] = 3.1f;

    ovl1_D_800bd8cc = level_objects_load("frontend/hangar");
    ovl1_D_800beda0 = 0;
    ovl1_D_800bedbc = heap_alloc(56 * sizeof(HangarEntry_u1), 0);
    ovl1_D_800beda2 = 48;

    Hangar_AddEntry(&ovl1_D_800bedb0, "+hangar", 0x000E);
    Hangar_AddEntry(&ovl1_D_800beda6, "+snowspeeder", 0x0621);
    Hangar_AddEntry(&ovl1_D_800bedb8, "+xwing", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "+awing", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "+ywing", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "+vwing", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "+falcon", 0x0221);
    Hangar_AddEntry(&ovl1_D_800bedb2, "+tie_inter", 0x0421);
    Hangar_AddEntry(&ovl1_D_800bedb6, "+koelsch", 0x0621);
    Hangar_AddEntry(&ovl1_D_800beda6, "-r2d2*1", 0x0180);
    Hangar_AddEntry(&ovl1_D_800beda6, "-r2d2*2", 0x0180);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*1", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*2", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*3", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*4", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*5", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*6", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-gt_rprun*7", 0x1080);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#1", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#2", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#3", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#4", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-platform#6", 0x0042);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#1", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#2", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#3", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#4", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#5", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-redbox#6", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-container#1", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-container#2", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-container#3", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda6, "-container#4", 0x0002);
    Hangar_AddEntry(&ovl1_D_800beda8, "-roof", 0);
    Hangar_AddEntry(&ovl1_D_800beda6, "-floor_fl", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-floor_fr", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-floor_bl", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-floor_br", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-ceiling", 0x0016);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_ceiling", 0x0012);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_front", 0x0012);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_west", 0x0012);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_east", 0x0012);
    Hangar_AddEntry(&ovl1_D_800beda6, "-int_south", 0x0012);
    Hangar_AddEntry(&ovl1_D_800bedaa, "-transport*1", 0x0820);
    Hangar_AddEntry(&ovl1_D_800bedac, "-transport*2", 0x0820);
    Hangar_AddEntry(&ovl1_D_800bedae, "-stars", 0x0026);
    Hangar_AddEntry(&ovl1_D_800bedb4, ovl1_D_800bd8dc[index], 0x0822);

    TexAnim_Init(0x10);
    Glow_LoadTexture("frontend/ref_TM");
    Hangar_LoadShadows();
    hob_model_init();
    hob_model_load("frontend/hangar/hangar", NULL, 0, 0);
    hob_model_load("pl_crafts/snowspeeder", NULL, 0, 0);
    hob_model_load("pl_crafts/falcon", NULL, 0, 0);
    hob_model_load((D_80121728.flags & 2) ? "pl_crafts/rmobil" : "pl_crafts/vwing", NULL, 0, 0);
    hob_model_load("pl_crafts/xwing", NULL, 0, 0);
    hob_model_load("pl_crafts/ywing", NULL, 0, 0);
    hob_model_load("imp_stuff/tieinter", NULL, 0, 0);
    if (ovl1_D_800bea2f != 0) {
        hob_model_load("pl_crafts/koelsch", NULL, 0, 0);
    }
    hob_model_load("pl_crafts/awing", NULL, 0, 0);
    if (strlen(ovl1_D_800bd8dc[index]) != 0) {
        sprintf(buf, "frontend/%s/%s", ovl1_D_800bd8dc[index] + 1, ovl1_D_800bd8dc[index] + 1);
        hob_model_load(buf, NULL, 0, 0);
    } else {
        ovl1_D_800beda2--;
    }
    hob_model_load("reb_stuff/r_pilot", NULL, 0, 0);
    ovl1_D_800beda4 = TexAnim_Load("rp_run", "reb_stuff/r_pilot_anm");
    TexAnim_Play(ovl1_D_800beda4, 12.0f, 0);

    lastOne = 0;
    for (i = 0; i < ovl1_D_800beda2; i++) {
        HangarEntry_u1 *e = (HangarEntry_u1 *)((u32)(i * sizeof(HangarEntry_u1)) + (u32)ovl1_D_800bedbc);
        u8 last = e->name[strlen(e->name) - 1];
        const char *model;
        if (last >= '2' && last <= '9') {
            ovl1_D_800bedbc[i].isCopy = 1;
            ovl1_D_800bedbc[i].firstCopy = lastOne;
        } else if (last == '1') {
            lastOne = i;
        }
        if (i != ovl1_D_800bedb6 || ovl1_D_800bea2f != 0) {
            model = Hangar_ParseLabel(ovl1_D_800bedbc[i].name);
        } else {
            model = "xwing";
        }
        ovl1_D_800bedbc[i].inst = hob_inst_create(model);
        ovl1_D_800bedbc[i].inst->lodDist = &ovl1_D_800bd720;
        g = ovl1_D_800bedbc[i].actor = Actor_FindIn(ovl1_D_800bd8cc, (i == ovl1_D_800bedb4) ? "planet" : ovl1_D_800bedbc[i].name + 1);
        ovl1_D_800bedbc[i].pos = g->pos;
        ovl1_D_800bedbc[i].rot = g->euler;
        ovl1_D_800bedbc[i].scale = g->scale;
        ovl1_D_800bedbc[i].vel.x = 0.0f;
        ovl1_D_800bedbc[i].vel.y = 0.0f;
        ovl1_D_800bedbc[i].vel.z = 0.0f;
        if (i == ovl1_D_800bedb4) {
            ovl1_D_800bedbc[i].pos.x = ovl1_D_800bd928[index] == 0 ? -18.0f : 18.0f;
            ovl1_D_800bedbc[i].pos.y = 22.0f;
            ovl1_D_800bedbc[i].pos.z = 55.0f;
            ovl1_D_800bedbc[i].scale = ovl1_D_800bd93c[index];
        }
        ovl1_D_800bedbc[i].slideBack = 0;
        sprintf(buf, "%s_route", ovl1_D_800bedbc[i].name + 1);
        spl = level_spline_find_by_name(ovl1_D_800bd8cc, ovl1_D_800bedbc[i].route, buf);
        if (spl != NULL) {
            if ((D_80121728.flags & 2) && i == 5) {
                spl->pos.y += 0.9f;
            }
            g->pos = spl->pos;
            Camera_SplineLookAt(ovl1_D_800bedbc[i].route, &g->pos, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].rot, 0.0f);
        }
        ovl1_D_800bedbc[i].routeTime = spl != NULL ? spl->pathTime : 0.0f;
        ovl1_D_800bedbc[i].routeLean = spl != NULL ? spl->pathLean : 1.0f;
        ovl1_D_800bedbc[i].routePos = 0.0f;
        if (ovl1_D_800bedbc[i].flags & 4) {
            Model_SetDrawFlags(ovl1_D_800bedbc[i].inst, NULL, 0x40000, 0);
        }
        if (ovl1_D_800bedbc[i].flags & 2) {
            hal_MtxSetScale(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].scale, ovl1_D_800bedbc[i].scale, ovl1_D_800bedbc[i].scale);
            sincos_rotate_buffer_scaled(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].rot.x);
            rot_matrix_angle_neg_call(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].rot.y);
            rot_matrix_angle_fill(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].rot.z);
            vec3_add_inplace(&ovl1_D_800bedbc[i].inst->local, ovl1_D_800bedbc[i].pos.x, ovl1_D_800bedbc[i].pos.y, ovl1_D_800bedbc[i].pos.z);
        }
        if (ovl1_D_800bedbc[i].flags & 0xC0) {
            Hangar_InitList(ovl1_D_800bedbc[i].shadow, D_8012b0c8[(ovl1_D_800bedbc[i].flags & 0x80) ? 10 : 11], ovl1_D_800bd8d8);
        }
    }

    Model_SetDrawFlags(ovl1_D_800bedbc[ovl1_D_800bedaa].inst, NULL, 0x60000, 0);
    Model_SetDrawFlags(ovl1_D_800bedbc[ovl1_D_800bedac].inst, NULL, 0x60000, 0);
    if (ovl1_D_800beda2 == 48) {
        Model_SetDrawFlags(ovl1_D_800bedbc[ovl1_D_800bedb4].inst, NULL, 0x60000, 0);
    }

    for (i = 0; i < 6; i++) {
        StaticActor *s;
        sprintf(buf, "camroute_%ld", i);
        s = level_spline_find_by_name(ovl1_D_800bd8cc, ovl1_D_800bebf0[i].spline, buf);
        ovl1_D_800bebf0[i].origin = &s->pos;
        Spline_EvalOffset(ovl1_D_800bebf0[i].spline, ovl1_D_800bebf0[i].origin, &ovl1_D_800bebf0[i].start);
        ovl1_D_800bebf0[i].time = s->pathTime;
        ovl1_D_800bebf0[i].lean = s->pathLean;
    }

    for (i = 0; i < 9; i++) {
        StaticActor *loc;
        if (i < 8) {
            sprintf(buf, "camstart_%ld", i);
            loc = Actor_FindIn(ovl1_D_800bd8cc, buf);
            ovl1_D_800bea80[i] = loc->pos;
        }
        if (i < 9) {
            sprintf(buf, "camwatch_%ld", i);
            loc = Actor_FindIn(ovl1_D_800bd8cc, buf);
            ovl1_D_800beae0[i] = loc->pos;
        }
    }

    Audio_PushGroup(3);
    sound_load_song_data(D_801294f0, 3);
    sound_load_song_data(D_801294f0, 4);
    ovl1_D_800beccc = sndSeqPlay(3, 3, sound_get_song_data(3), NULL);
    sndVolume(0x7A, 0xFA, 0xFE);
    sndVolume(0x7A, 0x1964, 0xFD);
    ovl1_D_800becd4 = sndFXStart(0x14, 0x50, 0x40);

    for (i = 1; i <= 8; i++) {
        switch (ovl1_D_800bd738[i]) {
        case 2:
            sndAddEmitter(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0xE, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 4:
            sndAddEmitter(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x12, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 3:
            sndAddEmitter(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x11, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 0:
            sndAddEmitter(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0xD, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 1:
            sndAddEmitter(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x10, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 5:
            sndAddEmitter(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x2D, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 8:
            sndAddEmitter(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 0x6E, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        case 6:
            sndAddEmitter(ovl1_D_800bedbc[i].sound, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].vel, 10.0f, 0.7f, 0xF, 6, 0x5A, 0);
            ovl1_D_800bedbc[i].volume = 0x5A;
            break;
        default:
            ovl1_D_800bedbc[i].soundFlags = 0;
            break;
        }
        ovl1_D_800bedbc[i].pitch = 0x100;
    }

    ovl1_D_800becc8 = 0;
    ovl1_D_800bd724 = 0;
    Hangar_Draw(index);

    for (i = 1; i <= 8; i++) {
        if (ovl1_D_800bedbc[i].flags & 0x200) {
            ovl1_D_800bedbc[i].glow = Glow_Create(ovl1_D_800bedbc[i].inst);
        }
        Hangar_InitList(ovl1_D_800bedbc[i].shadow, D_8012b0c8[ovl1_D_800bd860[i]], ovl1_D_800bd8d8);
        ovl1_D_800bed80[i - 1] = 0;
    }

    terrain_tex_cache_init(0);
    Font_Load(ovl1_D_800be9c8, 0, 3, 0x80);
    Font_Load(ovl1_D_800be9c8, 2, 3, 0x80);
    Font_AddLayersToPool(0, 0xA);
    Font_AddLayersToPool(2, 0xA);
    Font_SetLayoutMode(2, 0x200, 0);
    Font_SetLayerColour(0, 0, ovl1_D_800bd8d0);
    Font_SetLayerColour(0, 1, ovl1_D_800bd8d4);
    Font_SetLayerColour(0, 2, ovl1_D_800bd8d4);
    Font_SetText(0, string_table_get(0x38), 0, -0x100, -0xA3);
    ovl1_D_800be9cc = FontFade_Create(0, string_table_get(ovl1_D_800bd738[ovl1_D_800bea44] + 0x18), 0x10, 1, -0x100, 0x75);
    Font_SetLayerColour(2, 0, ovl1_D_800bd8d4);
    Font_SetText(2, string_table_get(0x34), 0, -0x100, -0x82);
    Hangar_CreateLabel(index, ovl1_D_800bd738[ovl1_D_800bea44]);
}

s32 Hangar_Run(u8 arg0) {
    extern void FontFade_Update(void *, f32, f32);
    extern void Fade_Begin(void *, View *, f32);
    extern void Scroller_RequestStop(void *);
    extern void *ovl1_D_800be9c8;
    extern View ovl1_D_800be9d0;
    extern void *ovl1_D_800bed78;
    extern HangarObj *ovl1_D_800bedbc;

    s32 i;

    ovl1_D_800be964 = frame_timer_step_dt();
    pad_records_pump();
    pad_button_states_update();
    ovl1_D_800be968 += ovl1_D_800be964 * 30.0f;
    dc0_retry_wait();
    ring_cursor_zeroer();
    FontFade_Update(ovl1_D_800be9cc, ovl1_D_800bea3c, ovl1_D_800be964);
    Font_SetLayerAlpha(0, 0, (u8)(ovl1_D_800bea3c * 255.0f));
    Font_SetLayerAlpha(2, 0, (u8)((ovl1_D_800bea40 * ovl1_D_800bea3c) * 255.0f));
    if (ovl1_D_800bed78 != NULL && SpeechQueue_Update(ovl1_D_800bed78, ovl1_D_800be964) == 1) {
        ovl1_D_800bed78 = NULL;
        if (ovl1_D_800bd744[ovl1_D_800bea48] != ovl1_D_800bed71) {
            ovl1_D_800bed74 = (ovl1_D_800bed70 != 0) ? 5.0f : 3.0f;
            ovl1_D_800bed70 = 0;
        }
    }
    TexAnim_Tick(ovl1_D_800be964);
    Hangar_SetLabel(arg0, ovl1_D_800bd74c[ovl1_D_800bea48], ovl1_D_800be964);
    Hangar_Draw(arg0);

    ovl1_D_800be9d0.root = NULL;
    ovl1_D_800be9d0.bitmaps = NULL;
    Hangar_UpdateLights();
    Hangar_UpdateVisible(ovl1_D_800bedaa);
    Hangar_UpdateVisible(ovl1_D_800bedac);
    if (ovl1_D_800beda2 == 0x30) {
        Hangar_UpdateVisible(ovl1_D_800bedb4);
    }
    for (i = 0; i < (s32)ovl1_D_800beda2; i++) {
        if ((ovl1_D_800bedbc[i].flags & 0x08040000) == 0x40000) {
            Hangar_UpdateVisible((u16)i);
        }
    }
    dl_segment_begin(&ovl1_D_800be9d0);
    frame_counter_reset();

    ovl1_D_800be9d0.root = NULL;
    ovl1_D_800be9d0.bitmaps = LayerPool_BuildDrawList(ovl1_D_800be9c8);
    Hangar_DrawObjects();
    for (i = 0; i < (s32)ovl1_D_800beda2; i++) {
        if ((ovl1_D_800bedbc[i].flags & 0x08060000) == 0x20000) {
            Hangar_UpdateVisible((u16)i);
        }
    }
    dl_segment_begin(&ovl1_D_800be9d0);
    dl_frame_seal();
    frame_post_seal_gc();

    if ((Input_GetMenuKeys(ovl1_D_800bea30) & 0x4000) && !Fade_IsActive()) {
        sndVolume(0, 0x190, 0xFD);
        sndVolume(0, 0x190, 0xFE);
        ovl1_D_800bea34 = 0xFFFFFE;
        if (ovl1_D_800bed78 != NULL) {
            Scroller_RequestStop(ovl1_D_800bed78);
        }
        Fade_Begin(ovl1_D_800be9c8, &ovl1_D_800be9d0, 24.0f);
    }
    if (Fade_Update(ovl1_D_800be9c8, &ovl1_D_800be9d0, ovl1_D_800be964)) {
        return ovl1_D_800bea34;
    }
    return 0xFFFFFF;
}

void Hangar_UpdateLights(void) {
    extern void vec3_add_inplace(void *, f32, f32, f32);
    extern void sincos_rotate_buffer_scaled(void *, f32);
    extern void rot_matrix_angle_neg_call(void *, f32);
    extern void rot_matrix_angle_fill(void *, f32);
    extern void hal_MtxSetScale(void *, f32, f32, f32);
    extern u8 Frustum_TestBox(View_u3 *, void *, Vec3 *, Vec3 *, s32, s32);
    extern f32 ovl1_D_800bd86c[8][3];
    extern View_u3 ovl1_D_800be9d0[];
    extern f32 ovl1_D_800bed80[8];
    extern HangarObj_u3 *ovl1_D_800bedbc;

    Vec3 pos;
    u8 scratch[8];
    f32 sx;
    f32 sz;
    u8 i;

    for (i = 0; i < 8; i++) {
        u8 idx = ovl1_D_800bd858[i];
        ListNode *n = &ovl1_D_800bedbc[idx].node;
        void *mtx;
        f32 rad;

        pos = ovl1_D_800bedbc[idx].pos;
        if (ovl1_D_800bed80[i] != pos.y) {
            Hangar_SetEntryFlag(ovl1_D_800bedbc[idx].shadow, (u8)((((pos.y - 26.0f) / 3.3500004f) * 128.0f) + 130.0f));
            ovl1_D_800bed80[i] = pos.y;
        }
        sx = ovl1_D_800bd86c[i][0];
        sz = ovl1_D_800bd86c[i][2];
        pos.y = 29.35f;
        mtx = (u8 *)n + 0x1C;
        hal_MtxSetScale(mtx, sx, 1.0f, sz);
        rot_matrix_angle_fill(mtx, -ovl1_D_800bedbc[idx].rot.z);
        rot_matrix_angle_neg_call(mtx, ovl1_D_800bedbc[idx].rot.y + 180.0f);
        vec3_add_inplace(mtx, pos.x, pos.y, pos.z);
        if (frustum_sphere_test(ovl1_D_800be9d0, 0, &pos, (sx > sz) ? sx : sz, scratch)) {
            u8 kind = ovl1_D_800bd738[idx];
            if ((kind != 6 || ovl1_D_800bea2e != 0) && (kind != 8 || ovl1_D_800bea2f != 0)) {
                ListNode *prev = ovl1_D_800be9d0[0].root;
                n->next = prev;
                if (prev != NULL) {
                    prev->prev = n;
                }
                n->prev = NULL;
                ovl1_D_800be9d0[0].root = n;
            }
        }
    }

    for (i = 0; i < ovl1_D_800beda2; i++) {
        if (ovl1_D_800bedbc[i].flags & 0xC0) {
            HangarObj_u3 *obj;
            ModelDef *def;
            ListNode *n;
            void *mtx;

            pos = ovl1_D_800bedbc[i].pos;
            def = ovl1_D_800bedbc[i].inst->def;
            obj = &ovl1_D_800bedbc[i];
            sx = fabsf(def->maxB.x - def->minB.x);
            sz = fabsf(def->maxB.z - def->minB.z);
            n = &obj->node;
            if (obj->flags & 0x100) {
                sx *= 2.5f;
                sz *= 2.5f;
            }
            if (obj->flags & 0x1000) {
                sx *= 0.35f;
                sz *= 0.35f;
            }
            mtx = obj->mtx;
            hal_MtxSetScale(mtx, sx, 1.0f, sz);
            sincos_rotate_buffer_scaled(mtx, ovl1_D_800bedbc[i].rot.x);
            rot_matrix_angle_neg_call(mtx, ovl1_D_800bedbc[i].rot.y);
            rot_matrix_angle_fill(mtx, ovl1_D_800bedbc[i].rot.z);
            vec3_add_inplace(mtx, pos.x, 29.35f, pos.z);
            if (Frustum_TestBox(ovl1_D_800be9d0, mtx, &ovl1_D_800bedbc[i].inst->def->minB, &ovl1_D_800bedbc[i].inst->def->maxB, 0, 0)) {
                ListNode *prev = ovl1_D_800be9d0[0].root;
                n->next = prev;
                if (prev != NULL) {
                    prev->prev = n;
                }
                n->prev = NULL;
                ovl1_D_800be9d0[0].root = n;
            }
        }
    }
}

#define ABS_DIFF(a, b) (((a) < (b)) ? ((b) - (a)) : ((a) - (b)))
void Hangar_Draw(u8 arg0) {
    extern void hal_MtxIdentity(HalMatrix *);
    extern void vec3_add_inplace(HalMatrix *, f32, f32, f32);
    extern void sincos_rotate_buffer_scaled(HalMatrix *, f32);
    extern void rot_matrix_angle_neg_call(HalMatrix *, f32);
    extern void rot_matrix_angle_fill(HalMatrix *, f32);
    extern char *string_table_get(s32);
    extern void Camera_SplineLookAtEx(Spline3 *, Vec3f *, Vec3f *, Vec3f *, f32, f32, f32);
    extern void Camera_SplineLookAt(Spline3 *, Vec3f *, Vec3f *, Vec3f *, f32);
    extern void Vec3_Lerp(Vec3f *, Vec3f *, Vec3f *, f32);
    extern void FontFade_SetText(void *, char *);
    extern void Fade_Begin(void *, HalView *, f32);
    extern void Scroller_RequestStop(void *);
    extern GameInfo_u4 D_80121728;
    extern Vec3f ovl1_D_800bd72c;
    extern void *ovl1_D_800be9c8;
    extern HalView ovl1_D_800be9d0;
    extern Vec3f ovl1_D_800beb60;
    extern Vec3f ovl1_D_800beb70;
    extern HangarRoute_u4 ovl1_D_800bebf0[];
    extern u32 ovl1_D_800beccc;
    extern u32 ovl1_D_800becd4;
    extern void *ovl1_D_800bed78;
    extern HangarEntry_u4 *ovl1_D_800bedbc;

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

    if (ovl1_D_800bd724 == 2) {
        if ((ABS_DIFF(ovl1_D_800bea54, ovl1_D_800bd754[ovl1_D_800bea48]) < 0.0002f) &&
            (ABS_DIFF(ovl1_D_800bea58, ovl1_D_800bd770[ovl1_D_800bea48]) < 0.0002f)) {
            ovl1_D_800bd724 = 3;
            ovl1_D_800bea47 = ovl1_D_800bea48;
            ovl1_D_800bea44 = ovl1_D_800bd744[ovl1_D_800bea47];
            ovl1_D_800bea70 = ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y;
        }
        {
            f32 tab = ovl1_D_800bd754[ovl1_D_800bea48];
            f32 cur = ovl1_D_800bea54;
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
            step = ABS_DIFF(ovl1_D_800bea4c, want);
            if (step > 0.004f) {
                goto cap1;
            }
            step = ABS_DIFF(ovl1_D_800bea4c, want) / 2.0f;
            if ((arg0 ^ arg0) != 0) {
                goto cap1;
            }
            goto done1;
        cap1:
            step = 0.004f;
        done1:
            if (ovl1_D_800bea4c < want) {
                ovl1_D_800bea4c += step;
            }
            if (ovl1_D_800bea4c > want) {
                ovl1_D_800bea4c -= step;
            }
            if (ABS_DIFF(ovl1_D_800bea54, ovl1_D_800bd754[ovl1_D_800bea48]) < 0.0002f) {
                ovl1_D_800bea4c = 0.0f;
            }
        }
        {
            f32 tab = ovl1_D_800bd770[ovl1_D_800bea48];
            f32 cur = ovl1_D_800bea58;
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
            step = ABS_DIFF(ovl1_D_800bea50, want);
            if (step > 0.007f) {
                goto cap2;
            }
            step = ABS_DIFF(ovl1_D_800bea50, want) / 2.0f;
            if ((arg0 ^ arg0) != 0) {
                goto cap2;
            }
            goto done2;
        cap2:
            step = 0.007f;
        done2:
            if (ovl1_D_800bea50 < want) {
                ovl1_D_800bea50 += step;
            }
            if (ovl1_D_800bea50 > want) {
                ovl1_D_800bea50 -= step;
            }
            if (ABS_DIFF(ovl1_D_800bea58, ovl1_D_800bd770[ovl1_D_800bea48]) < 0.0002f) {
                ovl1_D_800bea50 = 0.0f;
            }
        }
    }

    Hangar_HandleInput();
    first = 0;

    switch (ovl1_D_800bd724) {
    case 0:
        ovl1_D_800bea54 = 0.0f;
        ovl1_D_800bd724 = 1;
        first = 1;
        ovl1_D_800bea2c = 0;
        ovl1_D_800bed74 = 0.0f;
        ovl1_D_800bed71 = 0;
        ovl1_D_800bea3c = 0.0f;
        ovl1_D_800bea45 = 0;
        ovl1_D_800bea46 = 1;
        ovl1_D_800bea6c = 3.0f;
        ovl1_D_800bd728 = 0.5f;
        ovl1_D_800bea70 = ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y;
        /* fall through */
    case 1:
        ovl1_D_800bea54 += ovl1_D_800be964 / 3.0f;
        for (i = 0; i < 8; i++) {
            if (ovl1_D_800bd744[i] == ovl1_D_800bea44) {
                break;
            }
        }
        if (ovl1_D_800bea54 >= 1.0f) {
            ovl1_D_800bea48 = i;
            ovl1_D_800bea47 = i;
            ovl1_D_800bea3c = 1.0f;
            ovl1_D_800bea54 = ovl1_D_800bd754[i];
            ovl1_D_800bd724 = 3;
            ovl1_D_800bea58 = ovl1_D_800bd770[i];
            break;
        }
        ovl1_D_800bea3c = math_ease_in_out_quad(ovl1_D_800bea54);
        hal_SplineEval(&ovl1_D_800bebf0[ovl1_D_800bea46].spline, ovl1_D_800bd770[i], &ovl1_D_800beb60);
        ovl1_D_800beb60.x += ovl1_D_800bebf0[ovl1_D_800bea46].origin->x;
        ovl1_D_800beb60.y += ovl1_D_800bebf0[ovl1_D_800bea46].origin->y;
        ovl1_D_800beb60.z += ovl1_D_800bebf0[ovl1_D_800bea46].origin->z;
        hal_SplineEval(&ovl1_D_800bebf0[ovl1_D_800bea45].spline, ovl1_D_800bd754[i], &ovl1_D_800beb70);
        ovl1_D_800beb70.x += ovl1_D_800bebf0[ovl1_D_800bea45].origin->x;
        ovl1_D_800beb70.y += ovl1_D_800bebf0[ovl1_D_800bea45].origin->y;
        ovl1_D_800beb70.z += ovl1_D_800bebf0[ovl1_D_800bea45].origin->z;
        if (ovl1_D_800bd724 != 3) {
            Vec3_Lerp(&ovl1_D_800beb70, &ovl1_D_800bea80[ovl1_D_800bea44 - 1], &ovl1_D_800beb70, math_ease_in_out_quad(ovl1_D_800bea54));
        }
        break;
    case 2:
        ovl1_D_800bea54 += ovl1_D_800bea4c * ovl1_D_800be964;
        ovl1_D_800bea58 += ovl1_D_800bea50 * ovl1_D_800be964;
        if (ovl1_D_800bea54 < 0.0f) {
            ovl1_D_800bea54 += 1.0f;
        }
        if (ovl1_D_800bea54 >= 1.0f) {
            ovl1_D_800bea54 -= 1.0f;
        }
        if (ovl1_D_800bea58 < 0.0f) {
            ovl1_D_800bea58 += 1.0f;
        }
        if (ovl1_D_800bea58 >= 1.0f) {
            ovl1_D_800bea58 -= 1.0f;
        }
        hal_SplineEval(&ovl1_D_800bebf0[ovl1_D_800bea46].spline, ovl1_D_800bea58, &ovl1_D_800beb60);
        ovl1_D_800beb60.x += ovl1_D_800bebf0[ovl1_D_800bea46].origin->x;
        ovl1_D_800beb60.y += ovl1_D_800bebf0[ovl1_D_800bea46].origin->y;
        ovl1_D_800beb60.z += ovl1_D_800bebf0[ovl1_D_800bea46].origin->z;
        hal_SplineEval(&ovl1_D_800bebf0[ovl1_D_800bea45].spline, ovl1_D_800bea54, &ovl1_D_800beb70);
        ovl1_D_800beb70.x += ovl1_D_800bebf0[ovl1_D_800bea45].origin->x;
        ovl1_D_800beb70.y += ovl1_D_800bebf0[ovl1_D_800bea45].origin->y;
        ovl1_D_800beb70.z += ovl1_D_800bebf0[ovl1_D_800bea45].origin->z;
        /* fall through */
    case 3:
        ovl1_D_800bea40 += ovl1_D_800be964 * ((ovl1_D_800bd738[ovl1_D_800bea44] == 8) ? -1.0f : 1.0f);
        if (ovl1_D_800bea40 > 1.0f) {
            ovl1_D_800bea40 = 1.0f;
        }
        if (ovl1_D_800bea40 < 0.0f) {
            ovl1_D_800bea40 = 0.0f;
        }
        if ((ovl1_D_800bd724 == 3) && (ovl1_D_800bea2c != 0)) {
            goto enter5;
        }
        if ((ovl1_D_800bea2c == 0) && (Input_GetMenuKeys(ovl1_D_800bea30) & 0x9000)) {
            if (!(ovl1_D_800bea38 & (1 << ovl1_D_800bd74c[ovl1_D_800bea48]))) {
                sndFXStart(0x18, 0x5F, 0x40);
            } else if (ovl1_D_800bd724 == 3) {
            enter5_sfx:
                sndFXStart(0x17, 0x5F, 0x40);
            enter5:
                Hangar_SetCamera(&ovl1_D_800beb70, &ovl1_D_800beb60);
                ovl1_D_800bea74 = 0.0f;
                Model_SetDrawFlags(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, NULL, 0x10000000, 0x20000000);
                ovl1_D_800bd724 = 5;
                if (ovl1_D_800bed78 != NULL) {
                    Scroller_RequestStop(ovl1_D_800bed78);
                }
                ovl1_D_800bd7ac.seqId1 = ovl1_D_800beccc;
                ovl1_D_800bd7ac.songData2 = sound_get_song_data(4);
                sndSeqCrossFade(&ovl1_D_800bd7ac, &ovl1_D_800becd0);
                if (D_80121728.volume[0] > 0x6E) {
                    sndFXKeyOff(ovl1_D_800becd4);
                }
                for (i = 1; i <= 8; i++) {
                    if ((ovl1_D_800bedbc[i].soundFlags != 0) && (i != ovl1_D_800bea44)) {
                        _sndRemoveEmitter(ovl1_D_800bedbc[i].sound);
                    }
                }
            } else {
                sndFXStart(0x17, 0x5F, 0x40);
                ovl1_D_800bea2c = 1;
            }
        }
        if (ovl1_D_800bea2c == 0) {
            if (Input_GetMenuKeys(ovl1_D_800bea30) & 0x00800200) {
                do {
                    ovl1_D_800bea48 = (ovl1_D_800bea48 == 6) ? 0 : (ovl1_D_800bea48 + 1);
                } while (((ovl1_D_800bd74c[ovl1_D_800bea48] == 5) && (ovl1_D_800bea2d == 0)) ||
                         ((ovl1_D_800bd74c[ovl1_D_800bea48] == 8) && (ovl1_D_800bea2f == 0)));
                goto pick;
            }
            if (Input_GetMenuKeys(ovl1_D_800bea30) & 0x00400100) {
                do {
                    ovl1_D_800bea48 = (ovl1_D_800bea48 == 0) ? 6 : (ovl1_D_800bea48 - 1);
                } while (((ovl1_D_800bd74c[ovl1_D_800bea48] == 5) && (ovl1_D_800bea2d == 0)) ||
                         ((ovl1_D_800bd74c[ovl1_D_800bea48] == 8) && (ovl1_D_800bea2f == 0)));
            pick:
                sndFXStart(0x16, 0x64, 0x40);
            newcraft:
                ovl1_D_800bd724 = 2;
                ovl1_D_800bed74 = 0.0f;
                FontFade_SetText(ovl1_D_800be9cc, string_table_get(ovl1_D_800bd74c[ovl1_D_800bea48] + 0x18));
            } else if ((Input_GetMenuKeys(ovl1_D_800bea30) & 0x00200800) &&
                       (ovl1_D_800bd74c[ovl1_D_800bea47] == 5) && (ovl1_D_800bea2e != 0)) {
                ovl1_D_800bebd0 = ovl1_D_800beb70;
                ovl1_D_800bebe0 = ovl1_D_800beb60;
                ovl1_D_800bea49 = ovl1_D_800bea47;
                hal_SplineEval(&ovl1_D_800bebf0[4].spline, 0.0f, &ovl1_D_800bebb0);
                ovl1_D_800bebb0.x += ovl1_D_800bebf0[4].origin->x;
                ovl1_D_800bebb0.y += ovl1_D_800bebf0[4].origin->y;
                ovl1_D_800bebb0.z += ovl1_D_800bebf0[4].origin->z;
                hal_SplineEval(&ovl1_D_800bebf0[5].spline, 0.0f, &ovl1_D_800bebc0);
                ovl1_D_800bebc0.x += ovl1_D_800bebf0[5].origin->x;
                ovl1_D_800bebc0.y += ovl1_D_800bebf0[5].origin->y;
                ovl1_D_800bebc0.z += ovl1_D_800bebf0[5].origin->z;
                sndFXStart(0x16, 0x64, 0x40);
                ovl1_D_800bea48 = 7;
                ovl1_D_800bea47 = 7;
                ovl1_D_800bea5c = 0.0f;
                ovl1_D_800bea60 = 1.0f;
                Hangar_SetCamera(&ovl1_D_800beb70, &ovl1_D_800beb60);
                if (ovl1_D_800bed78 != NULL) {
                    ovl1_D_800bed71 = ovl1_D_800bd744[6];
                    Scroller_RequestStop(ovl1_D_800bed78);
                }
                ovl1_D_800bed74 = 9.0f;
                ovl1_D_800bd724 = 4;
            }
        }
        break;
    case 4: {
        u8 back = (ovl1_D_800bea60 < 0.0f) && (ovl1_D_800bea5c == 0.0f);
        if (Hangar_UpdateCamera(!back ? &ovl1_D_800bebb0 : &ovl1_D_800bebd0,
                               !back ? &ovl1_D_800bebc0 : &ovl1_D_800bebe0,
                               ovl1_D_800be964 * 3.5f)) {
            f32 s = math_ease_in_out_quad(ovl1_D_800bea5c);
            hal_SplineEval(&ovl1_D_800bebf0[4].spline, s, &ovl1_D_800bebb0);
            ovl1_D_800bebb0.x += ovl1_D_800bebf0[4].origin->x;
            ovl1_D_800bebb0.y += ovl1_D_800bebf0[4].origin->y;
            ovl1_D_800bebb0.z += ovl1_D_800bebf0[4].origin->z;
            hal_SplineEval(&ovl1_D_800bebf0[5].spline, s, &ovl1_D_800bebc0);
            ovl1_D_800bebc0.x += ovl1_D_800bebf0[5].origin->x;
            ovl1_D_800bebc0.y += ovl1_D_800bebf0[5].origin->y;
            ovl1_D_800bebc0.z += ovl1_D_800bebf0[5].origin->z;
            if (ovl1_D_800bea60 > 0.0f) {
                if (ovl1_D_800bea5c < 1.0f) {
                    ovl1_D_800bea5c += ovl1_D_800be964 / 5.0f;
                    if (ovl1_D_800bea5c > 1.0f) {
                        ovl1_D_800bea5c = 1.0f;
                        FontFade_SetText(ovl1_D_800be9cc, string_table_get(0x1E));
                        ovl1_D_800bea44 = 7;
                        ovl1_D_800bea70 = ovl1_D_800bedbc[7].actor->pos.y;
                        ovl1_D_800bed74 = 4.0f;
                    }
                } else if (Input_GetMenuKeys(ovl1_D_800bea30) & 0x9000) {
                    goto enter5_sfx;
                } else if (Input_GetMenuKeys(ovl1_D_800bea30) & 0x00100400) {
                    sndFXStart(0x16, 0x64, 0x40);
                    ovl1_D_800bea60 = -1.0f;
                }
            } else {
                if (ovl1_D_800bea5c == 0.0f) {
                    ovl1_D_800bea48 = ovl1_D_800bea49;
                    ovl1_D_800bea47 = ovl1_D_800bea49;
                    goto newcraft;
                } else {
                    ovl1_D_800bea5c -= ovl1_D_800be964 / 5.0f;
                    if (ovl1_D_800bea5c < 0.0f) {
                        ovl1_D_800bea5c = 0.0f;
                        Hangar_SetCamera(&ovl1_D_800beb70, &ovl1_D_800beb60);
                    }
                }
            }
        }
        break;
    }
    case 5:
        if (Input_GetMenuKeys(ovl1_D_800bea30) & 0x9000) {
        leave:
            if (!Fade_IsActive()) {
                ovl1_D_800bea34 = ovl1_D_800bd738[ovl1_D_800bea44];
                Fade_Begin(ovl1_D_800be9c8, &ovl1_D_800be9d0, 24.0f);
                sndSeqVolume(0, 0x15E, ovl1_D_800becd0, 1);
                sndVolume(0, 0x15E, 0xFE);
                ovl1_D_800bd724 = 8;
                break;
            }
        }
        if (ovl1_D_800bea3c > 0.0f) {
            ovl1_D_800bea3c -= (ovl1_D_800be964 * 200.0f) / 255.0f;
            if (ovl1_D_800bea3c <= 0.0f) {
                ovl1_D_800bea3c = 0.0f;
            }
        }
        if (ovl1_D_800bd738[ovl1_D_800bea44] == 6) {
            Vec3_Lerp(&ovl1_D_800beb50, &ovl1_D_800beae0[ovl1_D_800bea44 - 1], &ovl1_D_800beae0[8],
                          math_ease_in_out_quad(ovl1_D_800bedbc[ovl1_D_800bea44].routePos / ovl1_D_800bedbc[ovl1_D_800bea44].routeTime));
        } else {
            ovl1_D_800beb50 = ovl1_D_800beae0[ovl1_D_800bea44 - 1];
        }
        Hangar_UpdateCamera(&ovl1_D_800beb50, &ovl1_D_800bedbc[ovl1_D_800bea44].pos, ovl1_D_800be964);
        ovl1_D_800bea74 += ovl1_D_800be964 / 3.4953814f;
        if (ovl1_D_800bea74 > 1.0f) {
            ovl1_D_800bea74 = 1.0f;
        }
        if (ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y != 26.0f) {
            ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y =
                math_ease_in_out_quad(1.0f - ovl1_D_800bea74) * (ovl1_D_800bea70 - 26.0f) + 26.0f;
            ovl1_D_800bedbc[ovl1_D_800bea44].pitch = (u16)(u32)(ovl1_D_800bea74 * 12032.0f + 256.0f);
        }
        if (ovl1_D_800bedbc[ovl1_D_800bea44].routePos < ovl1_D_800bedbc[ovl1_D_800bea44].routeTime) {
            f32 t;
            if (ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos.y < 26.5f) {
                ovl1_D_800bedbc[ovl1_D_800bea44].routePos += ovl1_D_800be964 * 4.5f;
            }
            t = ovl1_D_800bedbc[ovl1_D_800bea44].routePos / ovl1_D_800bedbc[ovl1_D_800bea44].routeTime;
            t = (t > 1.0f) ? 1.0f : math_ease_in_out_quad(t);
            Camera_SplineLookAtEx(&ovl1_D_800bedbc[ovl1_D_800bea44].route,
                          &ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos,
                          &ovl1_D_800bedbc[ovl1_D_800bea44].pos,
                          &ovl1_D_800bedbc[ovl1_D_800bea44].rot,
                          ovl1_D_800bedbc[ovl1_D_800bea44].routeLean,
                          ovl1_D_800bedbc[ovl1_D_800bea44].scale,
                          t);
            if (t == 1.0f) {
                u16 r;
                ovl1_D_800bea74 = 0.0f;
                r = ovl1_D_800bd928[arg0] + 2;
                ovl1_D_800bedbc[ovl1_D_800bea44].route = ovl1_D_800bebf0[r].spline;
                ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos = *ovl1_D_800bebf0[r].origin;
                ovl1_D_800beb90 = ovl1_D_800bedbc[ovl1_D_800bea44].pos;
                ovl1_D_800beba0 = ovl1_D_800bedbc[ovl1_D_800bea44].rot;
                if (ovl1_D_800beba0.y < -180.0f) {
                    ovl1_D_800beba0.y += 360.0f;
                }
                if (ovl1_D_800beba0.y > 180.0f) {
                    ovl1_D_800beba0.y -= 360.0f;
                }
                ovl1_D_800bd724 = 6;
            }
        }
        break;
    case 6:
        if (Input_GetMenuKeys(ovl1_D_800bea30) & 0x9000) {
            goto leave;
        }
        ovl1_D_800bea74 += ovl1_D_800be964 * ovl1_D_800bd78c[ovl1_D_800bea44 - 1];
        if (ovl1_D_800bea74 > 1.0f) {
            ovl1_D_800bea74 = 1.0f;
        }
        Camera_SplineLookAt(&ovl1_D_800bedbc[ovl1_D_800bea44].route,
                      &ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos,
                      &posOut, &anglesOut, 0.0f);
        Vec3_Lerp(&ovl1_D_800bedbc[ovl1_D_800bea44].pos, &ovl1_D_800beb90, &posOut, math_ease_in_out_quad(ovl1_D_800bea74));
        Vec3_Lerp(&ovl1_D_800bedbc[ovl1_D_800bea44].rot, &ovl1_D_800beba0, &anglesOut, math_ease_in_out_quad(ovl1_D_800bea74));
        if (ovl1_D_800bea74 == 1.0f) {
            ovl1_D_800bea74 = 0.0f;
            ovl1_D_800bd724 = 7;
        }
        ovl1_D_800beb60 = ovl1_D_800bedbc[ovl1_D_800bea44].pos;
        break;
    case 7:
        if (Input_GetMenuKeys(ovl1_D_800bea30) & 0x9000) {
            goto leave;
        }
        ovl1_D_800bea74 += ovl1_D_800be964 / 4.2129f;
        if (ovl1_D_800bea74 > 1.0f) {
            ovl1_D_800bea74 = 1.0f;
        }
        if ((ovl1_D_800bea74 > 0.95f) && !Fade_IsActive()) {
            ovl1_D_800bea34 = ovl1_D_800bd738[ovl1_D_800bea44];
            Fade_Begin(ovl1_D_800be9c8, &ovl1_D_800be9d0, 24.0f);
            sndSeqVolume(0, 0x190, ovl1_D_800becd0, 1);
            sndVolume(0, 0x190, 0xFE);
        }
        if (ovl1_D_800bd728 < 3.0f) {
            ovl1_D_800bd728 += ovl1_D_800be964 / 3.0f;
        }
        ovl1_D_800bea6c = 8.0f;
        ovl1_D_800beb70.x = ovl1_D_800beb50.x;
        ovl1_D_800beb70.y = ovl1_D_800beb50.y + math_ease_in_out_quad(ovl1_D_800bea74);
        ovl1_D_800beb70.z = ovl1_D_800beb50.z + math_ease_in_out_quad(ovl1_D_800bea74);
        ovl1_D_800beb60 = ovl1_D_800bedbc[ovl1_D_800bea44].pos;
        Camera_SplineLookAtEx(&ovl1_D_800bedbc[ovl1_D_800bea44].route,
                      &ovl1_D_800bedbc[ovl1_D_800bea44].actor->pos,
                      &ovl1_D_800bedbc[ovl1_D_800bea44].pos,
                      &ovl1_D_800bedbc[ovl1_D_800bea44].rot,
                      ovl1_D_800bedbc[ovl1_D_800bea44].routeLean,
                      ovl1_D_800bedbc[ovl1_D_800bea44].scale,
                      math_ease_in_out_quad(ovl1_D_800bea74 / 2.0f) * 2.0f);
        break;
    case 8:
        break;
    }

    diff.x = ovl1_D_800beb60.x - ovl1_D_800beb70.x;
    diff.y = ovl1_D_800beb60.y - ovl1_D_800beb70.y;
    diff.z = ovl1_D_800beb60.z - ovl1_D_800beb70.z;
    dir = diff;
    dir.y = 0.0f;
    yawOld = ovl1_D_800beb80.y;
    hal_VecNormalize(&dir);

    if ((dir.x < 0.0f) && (dir.z < 0.0f)) {
        ovl1_D_800beb80.y = fabs(math_scalar_util(-dir.x) * 57.29578f) - 180.0;
    }
    if ((dir.x >= 0.0f) && (dir.z < 0.0f)) {
        ovl1_D_800beb80.y = -fabs(math_scalar_util(dir.x) * 57.29578f) - 180.0;
    }
    if ((dir.x < 0.0f) && (dir.z >= 0.0f)) {
        ovl1_D_800beb80.y = -fabs(math_scalar_util(-dir.x) * 57.29578f);
    }
    if ((dir.x >= 0.0f) && (dir.z >= 0.0f)) {
        ovl1_D_800beb80.y = fabs(math_scalar_util(dir.x) * 57.29578f);
    }
    if (ovl1_D_800beb80.y < 0.0f) {
        ovl1_D_800beb80.y += 360.0f;
    }

    rot_matrix_angle_fill_b(&mRotY, -ovl1_D_800beb80.y);
    hal_MtxTransformPoint(&mRotY, &diff, &dir);
    dir.x = 0.0f;
    hal_VecNormalize(&dir);

    if ((dir.y < 0.0f) && (dir.z < 0.0f)) {
        ovl1_D_800beb80.x = fabs(math_scalar_util(-dir.z) * 57.29578f) - 270.0;
    }
    if ((dir.y >= 0.0f) && (dir.z < 0.0f)) {
        ovl1_D_800beb80.x = -fabs(math_scalar_util(-dir.z) * 57.29578f) - 90.0;
    }
    if ((dir.y < 0.0f) && (dir.z >= 0.0f)) {
        ovl1_D_800beb80.x = -fabs(math_scalar_util(dir.z) * 57.29578f) - 270.0;
    }
    if ((dir.y >= 0.0f) && (dir.z >= 0.0f)) {
        ovl1_D_800beb80.x = fabs(math_scalar_util(dir.z) * 57.29578f) - 90.0;
    }

    yawDelta = ovl1_D_800beb80.y - yawOld;
    if (yawDelta > 180.0f) {
        yawDelta -= 360.0f;
    }
    if (yawDelta < -180.0f) {
        yawDelta += 360.0f;
    }
    yawDelta = (ovl1_D_800bd724 == 1) ? 0.0f : (ovl1_D_800beb80.z + (yawDelta * 0.5f));
    ovl1_D_800beb80.z = (first != 0) ? 0.0f : ((yawDelta * 337.5f) / 360.0f);

    hal_MtxIdentity(&mCam);
    rot_matrix_angle_fill(&mCam, ovl1_D_800beb80.z);
    sincos_rotate_buffer_scaled(&mCam, ovl1_D_800beb80.x);
    rot_matrix_angle_neg_call(&mCam, ovl1_D_800beb80.y);

    ovl1_D_800bd72c.x = ovl1_D_800beb70.x + (__sinf(ovl1_D_800be968 / 21.0f) * 0.11f);
    ovl1_D_800bd72c.y = ovl1_D_800beb70.y;
    ovl1_D_800bd72c.z = ovl1_D_800beb70.z + (__sinf(ovl1_D_800be968 / 27.0f) * 0.09f);
    vec3_add_inplace(&mCam, ovl1_D_800bd72c.x, ovl1_D_800bd72c.y, ovl1_D_800bd72c.z);

    ovl1_D_800bd7d4.x = ovl1_D_800bd72c.x;
    ovl1_D_800bd7d4.y = ovl1_D_800bd72c.y;
    ovl1_D_800bd7d4.z = ovl1_D_800bd72c.z;

    ovl1_D_800bd7ec.x = mCam.m[2];
    ovl1_D_800bd7ec.y = mCam.m[5];
    ovl1_D_800bd7ec.z = mCam.m[8];

    ovl1_D_800bd7e0.x = -mCam.m[1];
    ovl1_D_800bd7e0.y = -mCam.m[4];
    ovl1_D_800bd7e0.z = -mCam.m[7];

    if (ovl1_D_800becc8 == 0) {
        sndAddListener(ovl1_D_800bece0, &ovl1_D_800bd7d4, &ovl1_D_800bd7ec, &ovl1_D_800bd7ec, &ovl1_D_800bd7e0,
                       2.0f, 2.0f, 200.0f, 0, 0x7F);
        ovl1_D_800becc8 = 1;
    }
    sndUpdateListener(ovl1_D_800bece0, &ovl1_D_800bd7d4, &ovl1_D_800bd7ec, &ovl1_D_800bd7ec, &ovl1_D_800bd7e0, 0x7F);
    hal_MtxInverse(&ovl1_D_800be9d0.matrix, &mCam);

    flagA = 0;
    flagB = 0;
    if ((ovl1_D_800bea4c == 0.0f) && (ovl1_D_800bea50 == 0.0f) && (ovl1_D_800bd724 == 3)) {
        flagB = 1;
        if (ovl1_D_800be960 != ovl1_D_800bea44) {
            if (ovl1_D_800bd738[ovl1_D_800bea44] != 0) {
                Model_SetDrawFlags(ovl1_D_800bedbc[ovl1_D_800bea44].inst, NULL, 0x20000000, 0x10000000);
                Particle_UncacheModel(ovl1_D_800bedbc[ovl1_D_800bea44].inst);
                ovl1_D_800be960 = ovl1_D_800bea44;
            } else {
                ModelNode *n;
                n = hob_inst_find_node_by_name(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, "wngrot_a", NULL);
                Model_SetDrawFlags(NULL, n->objects->source, 0x20000000, 0x10000000);
                n = hob_inst_find_node_by_name(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, "wngrot_b", NULL);
                Model_SetDrawFlags(NULL, n->objects->source, 0x20000000, 0x10000000);
                Particle_UncacheModel(ovl1_D_800bedbc[ovl1_D_800bedb8].inst);
            }
        }
    } else {
        flagA |= 1;
        if (ovl1_D_800be960 != 0) {
            if (ovl1_D_800bd738[ovl1_D_800be960] != 0) {
                Model_SetDrawFlags(ovl1_D_800bedbc[ovl1_D_800be960].inst, NULL, 0x10000000, 0x20000000);
                Particle_UncacheModel(ovl1_D_800bedbc[ovl1_D_800be960].inst);
                ovl1_D_800be960 = 0;
            } else {
                ModelNode *n;
                n = hob_inst_find_node_by_name(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, "wngrot_a", NULL);
                Model_SetDrawFlags(NULL, n->objects->source, 0x10000000, 0x20000000);
                n = hob_inst_find_node_by_name(ovl1_D_800bedbc[ovl1_D_800bedb8].inst, "wngrot_b", NULL);
                Model_SetDrawFlags(NULL, n->objects->source, 0x10000000, 0x20000000);
                Particle_UncacheModel(ovl1_D_800bedbc[ovl1_D_800bedb8].inst);
                ovl1_D_800be960 = 0;
            }
        }
    }
    attract_state_word_set_b(flagA);
    attract_state_word_set_a(flagB);
}

void Hangar_DrawObjects(void) {
    extern s32 vec3_add_inplace(void *, f32, f32, f32);
    extern s32 sincos_rotate_buffer_scaled(void *, f32);
    extern s32 rot_matrix_angle_neg_call(void *, f32);
    extern s32 rot_matrix_angle_fill(void *, f32);
    extern s32 hal_MtxSetScale(void *, f32, f32, f32);
    extern s32 Camera_SplineLookAtEx(void *, void *, Vec3_u5 *, Vec3_u5 *, f32, f32, f32);
    extern s32 Camera_SplineLookAt(void *, void *, Vec3_u5 *, Vec3_u5 *, f32);
    extern s32 ovl1_D_800bd72c;
    extern HangarEntry_u5 *ovl1_D_800bedbc;

    u32 i;

    for (i = 0; i < ovl1_D_800beda2; i++) {
        if (!(ovl1_D_800bedbc[i].flags & 2)) {
            ovl1_D_800bedbc[i].prevPos = ovl1_D_800bedbc[i].pos;
            hal_MtxSetScale(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].scale, ovl1_D_800bedbc[i].scale, ovl1_D_800bedbc[i].scale);
            if (ovl1_D_800bedbc[i].splineDur > 0.0f) {
                if (!(ovl1_D_800bedbc[i].flags & 1)) {
                    f32 t = ovl1_D_800bedbc[i].splineT / ovl1_D_800bedbc[i].splineDur;
                    ovl1_D_800bedbc[i].splineT += ovl1_D_800be964;
                    if (t >= 1.0f) {
                        ovl1_D_800bedbc[i].splineT -= ovl1_D_800bedbc[i].splineDur;
                        t = ovl1_D_800bedbc[i].splineT / ovl1_D_800bedbc[i].splineDur;
                        Camera_SplineLookAt(ovl1_D_800bedbc[i].f210, &ovl1_D_800bedbc[i].spline->f10, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].rot, t);
                    }
                    Camera_SplineLookAtEx(ovl1_D_800bedbc[i].f210, &ovl1_D_800bedbc[i].spline->f10, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].rot, ovl1_D_800bedbc[i].f224, ovl1_D_800bedbc[i].scale, t);
                } else {
                    f32 amp = (i == ovl1_D_800bea44) ? ovl1_D_800bd728 : 0.5f;
                    if (ovl1_D_800bedbc[i].flags & 0x400) {
                        rot_matrix_angle_fill(ovl1_D_800bedbc[i].inst->mtx, amp * __sinf(ovl1_D_800be968 / 9.0f));
                        sincos_rotate_buffer_scaled(ovl1_D_800bedbc[i].inst->mtx, amp * __sinf(ovl1_D_800be968 / 11.0f));
                    }
                }
                rot_matrix_angle_fill(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.z);
                sincos_rotate_buffer_scaled(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.x);
                rot_matrix_angle_neg_call(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.y);
            } else {
                if (i == ovl1_D_800beda8) {
                    ovl1_D_800bedbc[i].pos.x += 2.0f * (ovl1_D_800bedbc[i].dir ? -ovl1_D_800be964 : ovl1_D_800be964);
                    if (((ovl1_D_800bedbc[i].pos.x < -14.0f) && ovl1_D_800bedbc[i].dir) || ((ovl1_D_800bedbc[i].pos.x > 14.0f) && !ovl1_D_800bedbc[i].dir)) {
                        ovl1_D_800bedbc[i].dir = ~ovl1_D_800bedbc[i].dir;
                    }
                } else if ((i == ovl1_D_800bedaa) || (i == ovl1_D_800bedac)) {
                    ovl1_D_800bedbc[i].pos.x -= ovl1_D_800be964 / 1.2717f;
                    if (ovl1_D_800bedbc[i].pos.x < -50.0f) {
                        ovl1_D_800bedbc[i].pos.x = 50.0f;
                    }
                }
                sincos_rotate_buffer_scaled(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.x);
                rot_matrix_angle_neg_call(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.y);
                rot_matrix_angle_fill(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.z);
            }
            vec3_add_inplace(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].pos.x, ovl1_D_800bedbc[i].pos.y, ovl1_D_800bedbc[i].pos.z);
            if (ovl1_D_800bedbc[i].flags & 1) {
                if (ovl1_D_800bedbc[i].flags & 0x200) {
                    Glow_Draw(ovl1_D_800bedbc[i].glow, &ovl1_D_800bd72c, (i == ovl1_D_800bea44) ? ovl1_D_800bea6c : 3.0f);
                }
                if (ovl1_D_800bedbc[i].emitterActive != 0) {
                    Vec3_u5 *pos;
                    Vec3_u5 *vel;
                    Vec3_u5 *prev;
                    sndFXPitchbend(sndEmitterVoiceID(ovl1_D_800bedbc[i].emitter), ovl1_D_800bedbc[i].pitch);
                    ovl1_D_800bedbc[i].vel.x = ovl1_D_800bedbc[i].pos.x - ovl1_D_800bedbc[i].prevPos.x;
                    pos = &ovl1_D_800bedbc[i].pos;
                    vel = &ovl1_D_800bedbc[i].vel;
                    prev = &ovl1_D_800bedbc[i].prevPos;
                    vel->y = pos->y - prev->y;
                    vel->z = pos->z - prev->z;
                    sndUpdateEmitter(ovl1_D_800bedbc[i].emitter, pos, vel, ovl1_D_800bedbc[i].vol);
                }
            }
            if ((i != ovl1_D_800bedb2) || (ovl1_D_800bea2e != 0)) {
                if (((i != ovl1_D_800bedb6) || (ovl1_D_800bea2f != 0)) && !(ovl1_D_800bedbc[i].flags & 0x800)) {
                    Hangar_UpdateVisible(i);
                }
            }
        }
    }
}

static const char s_shadow_tex[] = "pl_crafts/shadows_TM";

void Hangar_InitList(ShadowObj *obj, u16 matId, u8 *rgba) {
    extern MatTbl D_8012b0c8;

    s32 i;
    s32 j;
    QuadFace *f;
    Vec3 *v;

    obj->f0C = 0;
    obj->f08 = 0;
    obj->f04 = 0;
    obj->f00 = 0;
    obj->f10 = &obj->f4C;
    obj->f14 = 0;

    obj->f50 = 0;
    obj->f4C = 0;
    obj->f54 = 0;
    obj->f58 = 0x02860021;
    obj->f60 = 9;
    obj->f68 = 0;
    obj->f5C = 0;
    obj->f64 = 0;
    obj->f6C = &obj->fA8;
    obj->f70 = obj->verts;
    obj->f74 = 0;
    node_pending_pair_clear(&obj->f4C);

    obj->fAC = 0;
    obj->fA8 = 0;
    obj->fB0 = obj->faces;
    obj->fB4 = 4;
    c_memcpy(obj->faces, ovl1_D_800bd988, 0xA0);

    obj->faces[0].mat = obj->faces[1].mat = obj->faces[2].mat = obj->faces[3].mat = (u32)matId << 16;

    if (matId == D_8012b0c8.f0A || matId == D_8012b0c8.f18) {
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

    v = obj->f70;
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
    extern void Scroller_RequestStop(s32);
    extern s32 ovl1_D_800bed78;

    if (Input_GetMenuKeys(ovl1_D_800bea30) & 0xF) {
        u8 idx = ovl1_D_800bd744[ovl1_D_800bea48];
        ovl1_D_800bed68[idx - 1] = 0;
        if (ovl1_D_800bed78 == 0) {
            ovl1_D_800bed74 = 5.01f;
        } else if (idx != ovl1_D_800bed71) {
            Scroller_RequestStop(ovl1_D_800bed78);
            ovl1_D_800bed70 = 1;
        }
    }
    if (ovl1_D_800bd724 < 5) {
        ovl1_D_800bed74 += ovl1_D_800be964;
        if ((ovl1_D_800bed74 > 5.0f) && (ovl1_D_800bed74 < 6.0f)) {
            u8 idx = ovl1_D_800bd744[ovl1_D_800bea48];
            if (ovl1_D_800bed78 == 0) {
                u8 *base = ovl1_D_800bed68;
                s32 idx_m1 = idx - 1;
                u8 *flag = &base[idx_m1];
                if (*flag == 0) {
                    ovl1_D_800bed78 = SpeechQueue_Create(ovl1_D_800bd838[idx_m1], 0.7f, 0x78);
                    *flag = 1;
                    ovl1_D_800bed74 = 6.0f;
                    ovl1_D_800bed71 = idx;
                }
            }
        }
    }
}

u8 Hangar_UpdateCamera(s32 arg0, s32 arg1, f32 arg2) {
    extern s32 Vec3_Lerp(f32 *, s32 *, s32, f32);
    extern f32 ovl1_D_800beb60;
    extern f32 ovl1_D_800beb70;
    extern s32 ovl1_D_800bedc0;
    extern s32 ovl1_D_800bedd0;

    f32 temp_f0;
    f32 temp_f0_2;
    s32 var_v0;

    if (ovl1_D_800bea68 < 1.0f) {
        temp_f0 = ovl1_D_800bea68 + (arg2 / 7.5f);
        ovl1_D_800bea68 = temp_f0;
        if (temp_f0 > 1.0f) {
            ovl1_D_800bea68 = 1.0f;
        }
    }
    if (ovl1_D_800bea64 < 1.0f) {
        temp_f0_2 = ovl1_D_800bea64 + (arg2 / 5.0f);
        ovl1_D_800bea64 = temp_f0_2;
        if (temp_f0_2 >= 1.0f) {
            ovl1_D_800bea64 = 1.0f;
        }
    }
    Vec3_Lerp(&ovl1_D_800beb70, &ovl1_D_800bedc0, arg0, math_ease_in_out_quad(ovl1_D_800bea68));
    Vec3_Lerp(&ovl1_D_800beb60, &ovl1_D_800bedd0, arg1, math_ease_in_out_quad(ovl1_D_800bea64));
    var_v0 = 0;
    if ((ovl1_D_800bea64 >= 1.0f) && (ovl1_D_800bea68 >= 1.0f)) {
        var_v0 = 1;
    }
    return var_v0;
}

char *Hangar_FormatSecondaryWeapon(u8 level, u8 craft) {
    extern s32 sprintf(char *, char *, ...);
    extern char *string_table_get(u16);

    WepTab tab = {{0, 0x62, 0x64, 0x65, 0x66, 0x67, 0x63, 0x68, 0x69, 0x6a}};
    u8 slot;
    u8 wep;
    u8 adv = 0;

    slot = ovl1_D_800bda28;
    wep = Craft_GetSecondaryWeapon(level, craft, ovl1_D_800bea30);
    if (wep != 0xFF) {
        char *s1;
        char *s2;
        char *s3;
        if (wep == 2 || wep == 3) {
            if (D_8012171c & 0x400) {
                adv = 1;
            }
        }
        if (wep == 4 && (D_8012171c & 0x8000)) {
            adv = 1;
        }
        if (wep == 5 && (D_8012171c & 0x1000)) {
            adv = 1;
        }
        wep = (u8)tab.ids[wep];
        s1 = string_table_get(0x5D);
        s2 = adv ? string_table_get(0x5F) : ovl1_D_800960fc;
        s3 = string_table_get(wep);
        sprintf(ovl1_D_800be8a0[slot], "%s%s%s", s1, s2, s3);
    } else {
        char *s1 = string_table_get(0x5D);
        char *s2 = string_table_get(0x6B);
        sprintf(ovl1_D_800be8a0[slot], "%s%s", s1, s2);
    }
    ovl1_D_800bda28 = (ovl1_D_800bda28 + 1) & 3;
    return ovl1_D_800be8a0[slot];
}

void Hangar_Shutdown(void) {
    extern s32 ovl1_D_800be9c8;
    extern s32 ovl1_D_800be9d0;

    s32 i;

    sndSilence();
    do {
    } while (!(sndIsIdle() & 0xFF));
    present_barrier_and_frame_record_drain();
    Fade_End(ovl1_D_800be9c8, &ovl1_D_800be9d0);
    for (i = 7; i >= 0; i--) {
    }
    speech_shutdown();
}

u8 *Hangar_ExtractModelName(const u8 *s) {
    extern u8 ovl1_D_800be880[];

    s32 n = 0;
    s32 i;
    for (i = 1; s[i] != 0 && s[i] != '#' && s[i] != '*'; i++) {
        ovl1_D_800be880[n++] = s[i];
    }
    ovl1_D_800be880[n] = 0;
    return ovl1_D_800be880;
}

void Bridge_ApplyTransform(u8 *a, u8 *b, Trans *ta, Trans *tb, f32 roll) {
    extern void hal_MtxIdentity(void *);
    extern void vec3_add_inplace(void *, f32, f32, f32);
    extern void rot_matrix_angle_fill(void *, f32);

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
    extern u16 D_8012b0c8[];

    UnkSp10 sp10;
    s32 *temp_s0;
    s32 *temp_s4;
    s32 *var_s1;
    s32 i;
    s32 j;

    temp_s4 = (s32 *)asset_load_file((void *)s_shadow_tex);
    for (i = 0; i < 14; i++) {
        var_s1 = temp_s4;
        for (j = 0; j < i; j++) {
            var_s1 = (s32 *)(((s32)((u8 *)var_s1 + *var_s1) + 7) & ~3);
        }
        temp_s0 = var_s1 + 1;
        tex_hdr_relocate(temp_s0, temp_s0);
        (*(u16 *)((s8 *)var_s1 + 0x32)) |= 0x2000;
        sp10.f00 = 1;
        D_8012b0c8[i] = hal_MaterialCreateAuto(&sp10, temp_s0, 1);
    }
    heap_free(temp_s4);
}

void Hangar_SetEntryFlag(Unk8009fb48 *arg0, u8 arg1) {
    Unk8009fb48Item *p = arg0->items;
    u32 i = 0;

    while (i < arg0->count) {
        p->f27 = arg1;
        p++;
        i++;
    }
}

void Hangar_SetCamera(Vec3_u15 *arg0, Vec3_u15 *arg1) {
    extern Vec3_u15 ovl1_D_800bedc0;
    extern Vec3_u15 ovl1_D_800bedd0;

    ovl1_D_800bea64 = 0.0f;
    ovl1_D_800bea68 = 0.0f;
    ovl1_D_800bedc0 = *arg0;
    ovl1_D_800bedd0 = *arg1;
}

void Hangar_CreateLabel(u8 arg0, u8 arg1) {
    extern s32 FontFade_Create();
    extern s32 Font_SetLayerColour();
    extern s32 ovl1_D_800bd8d4;

    ovl1_D_800beddc = FontFade_Create(2, Hangar_FormatSecondaryWeapon(arg0, arg1), 0x10, 1, -0x100, 0x97);
    Font_SetLayerColour(2, 1, &ovl1_D_800bd8d4);
    Font_SetLayerColour(2, 2, &ovl1_D_800bd8d4);
    ovl1_D_800bede0 = arg1;
}

void Hangar_SetLabel(u8 arg0, u8 arg1, f32 arg2) {
    extern s32 FontFade_SetText();
    extern s32 FontFade_Update(s32, f32, f32);

    s32 temp_a1;

    temp_a1 = arg1;
    if (temp_a1 != ovl1_D_800bede0) {
        FontFade_SetText(ovl1_D_800beddc, Hangar_FormatSecondaryWeapon(arg0, temp_a1));
        ovl1_D_800bede0 = arg1;
    }
    FontFade_Update(ovl1_D_800beddc, ovl1_D_800bea3c, arg2);
}
