/* Merged Pure-C TU: ovl1/fx/font_atlas (17 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    f32 m[12];
} HalMatrix;
typedef struct HalLight {
    struct HalLight *next;
    struct HalLight *prev;
    u8 type;
    u8 pad09[3];
    Vec3 pos;
    Vec3 dir;
    Vec3 color;
    f32 range;
    f32 f34;
    u8 pad38[0x20];
} HalLight;
typedef struct {
    void *root;
    HalLight *lights;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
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
typedef struct {
    u8 pad0[0x28];
    HalMatrix mtx;
} ModelInst;
typedef struct {
    char *name;
    ModelInst *inst;
    SceneObj *obj;
    Vec3 pos;
    Vec3 *rotPtr;
    f32 scale;
} BridgeModel;
typedef struct {
    u8 pad0[0x14];
    u32 flags;
    u8 pad18[0x18];
} Sprite;
typedef struct ListNode {
    struct ListNode *next;
    struct ListNode *prev;
} ListNode;
typedef struct ModelInst_u1 {
    u8 pad00[0xC];
    ListNode node;
} ModelInst_u1;
typedef struct View {
    ListNode *root;
    u32 pad04;
    s32 f08;
} View;
typedef struct LevelObj {
    u32 f00;
    ModelInst_u1 *inst;
    u8 pad08[0x18];
} LevelObj;
typedef struct HalMatrix_u2 {
    f32 m[12];
} HalMatrix_u2;
typedef struct BridgeObj {
    u8 pad00[0x4];
    s32 inst;
    u8 pad08[0x18];
} BridgeObj;
typedef struct Vec3_u3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_u3;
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
typedef struct Angles3 {
    f32 v[3];
} Angles3;
typedef struct Spots3 {
    Vec3_u3 v[3];
} Spots3;
typedef struct FontLayer {
    u8 pad00[0x18];
    f32 x;
    f32 y;
    u8 pad20[4];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer;
typedef struct LevelObj_u6 {
    u32 pad00;
    void *inst;
    u8 pad08[0x18];
} LevelObj_u6;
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
typedef struct Vec3_u7 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_u7;
typedef struct TriObj {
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
    Vec3_u7 *f70;
    u32 f74;
    u8 pad78[0x30];
    u32 fA8;
    u32 fAC;
    void *fB0;
    u32 fB4;
    u32 fB8;
    u32 fBC;
    u32 fC0;
    u16 idx[4];
    u8 col[3][4];
    Vec3_u7 verts[3];
} TriObj;
typedef struct NameList9 {
    char *s[9];
} NameList9;
typedef struct HalMat {
    u16 flags;
    u8 pad02[0x12];
    char name[0x14];
} HalMat;
typedef struct TexInfo {
    u8 pad00[0x24];
    char *name;
    u8 pad28[0x06];
    u16 flags;
} TexInfo;
typedef struct TexFile {
    u32 hdr;
    TexInfo tex;
} TexFile;
typedef struct IconLayer {
    u8 pad00[0x08];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x04];
    u32 flags;
    u8 pad18[0x0C];
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} IconLayer;
typedef struct Rgba {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Rgba;
typedef struct IconLayer_u9 {
    u8 pad00[0x18];
    f32 x;
    f32 y;
    u8 pad20[0x0C];
    Rgba rgba;
} IconLayer_u9;
typedef struct Pos2 {
    s16 x;
    s16 y;
} Pos2;
typedef struct FontLayer_u13 {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    s16 *positions;
    u8 pad14[0x1B];
    u8 alpha;
} FontLayer_u13;
typedef struct {
    u8 pad0[0x44];
    s32 f44;
    u8 pad48[0x1C];
    s32 f64;
} Unk800bf050;

extern s32 ovl1_D_800bda30;
extern s32 ovl1_D_800bda34;
extern u8 ovl1_D_800bee1b;
extern u8 ovl1_D_800bee1e;
extern s8 ovl1_D_800bee20;
extern u8 ovl1_D_800bee21;
extern u8 ovl1_D_800bee22;
extern u8 ovl1_D_800bee23;
extern u8 ovl1_D_800bee24;
extern u8 ovl1_D_800bee25;
extern u8 ovl1_D_800bee27;
extern u8 ovl1_D_800bee28;
extern s32 ovl1_D_800bee2c;
extern f32 ovl1_D_800bee64;
extern f32 ovl1_D_800bee6c;
extern f32 ovl1_D_800bee74;
extern f32 ovl1_D_800bee78;
extern s32 ovl1_D_800bf040;
extern s32 ovl1_D_800bf044;
extern s32 ovl1_D_800bf048;
extern s32 ovl1_D_800bf0d0;
extern Sprite ovl1_D_800bf0e0;
extern s32 ovl1_D_800bf308;
extern s32 ovl1_D_800bf30c;
extern s32 ovl1_D_800bf310;
extern f32 ovl1_D_800bfa04;
extern f32 ovl1_D_800bfa08;
extern u8 D_80121732;
extern s32 D_801294f0;
extern f32 ovl1_D_800bee5c;
extern f32 ovl1_D_800bee70;
extern s32 ovl1_D_800bda40;
extern char ovl1_D_800bedf0[];
extern u8 ovl1_D_800bee18;
extern u8 ovl1_D_800bee19;
extern u8 ovl1_D_800bee1a;
extern u8 ovl1_D_800bee1d;
extern s8 ovl1_D_800bee26;
extern f32 ovl1_D_800bee34;
extern f32 ovl1_D_800bee38;
extern f32 ovl1_D_800bee3c;
extern f32 ovl1_D_800bee40;
extern f32 ovl1_D_800bee44;
extern f32 ovl1_D_800bee48;
extern f32 ovl1_D_800bee4c;
extern f32 ovl1_D_800bee50;
extern s32 ovl1_D_800bee54;
extern f32 ovl1_D_800bee58;
extern f32 ovl1_D_800bee60;
extern f32 ovl1_D_800bee68;
extern s32 ovl1_D_800bef30;
extern HalMatrix_u2 ovl1_D_800bf00c;
extern const Angles3 ovl1_D_80096964;
extern const Spots3 ovl1_D_80096970;
extern const Vec3_u3 ovl1_D_80096994;
extern u16 ovl1_D_800bf2c0[];
extern Rgba ovl1_D_800bda3c;
extern Pos2 ovl1_D_800bda8c[9][8];
extern s32 D_8012171c;
extern u8 D_801216e0[];

extern void Model_InitSystem(s32);
extern s32 dl_append_rect_arg_b_set(s32);
extern s32 dl_append_rect_arg_a_set(s32);
extern s32 level_objects_load(void *);
extern SceneObj *Actor_FindIn(s32, char *);
extern s32 hob_model_init(void);
extern void hob_model_load(void *, s32, s32, s32);
extern ModelInst *hob_inst_create(void *);
extern s32 LayerPool_Create(s32);
extern s32 sound_load_song_data(s32, s32);
extern u8 Audio_PushGroup(s32);
extern void *sound_get_song_data(s32);
extern u8 Speech_Init(s32, u8);
extern void Font_Load(s32, s32, s32, s32);
extern void terrain_tex_cache_init(s32);
extern s32 FontFade_Create(s32, char *, s32, s32, s16, s16);
extern s32 FontGlow_Create(s32, s32, s32, s16, s16, s32, f32);
extern void Font_AddLayersToPool(s32, s32);
extern void Font_SetLayoutMode(s32, s32, s32);
extern void sndVolume(s32, s32, s32);
extern void *Hangar_ExtractModelName(char *);
extern s32 backdrop_jpeg_create(char *, s32, s32, s32, s32, s32);
extern Sprite *Backdrop_GetLayer(s32);
extern s32 jpeg_stream_start(s32);
extern s32 sndSeqPlay(s32, s32, void *, s32);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void frame_post_seal_gc(void);
extern void dl_segment_begin(View *);
extern void dc0_retry_wait(void);
extern s32 LayerPool_BuildDrawList(s32);
extern void pad_button_states_update(void);
extern void FontFade_Update(s32, f32, f32);
extern u8 Fade_Update(s32, View *, f32);
extern f32 frame_timer_step_dt(void);
extern void attract_state_word_set_a(s32);
extern void hal_MtxInverse(void *, HalMatrix_u2 *);
extern void sincos_rotate_buffer_scaled(HalMatrix_u2 *, f32);
extern f32 __sinf(f32);
extern void Particle_UncacheModel(s32);
extern f32 math_ease_in_out_quad(f32);
extern u32 Input_GetMenuKeys(u8);
extern void FontGlow_Start(s32, s32, s32);
extern u8 FontFade_IsBusy(s32);
extern u8 FontGlow_IsIdle(s32);
extern void jpeg_stream_request(s32, char *);
extern u8 jpeg_stream_is_done(u8 *);
extern u8 Fade_IsActive(void);
extern void Scroller_RequestStop(s32);
extern void sndFXPitchbend(s32, s32);
extern void sndSeqVolume(s32, s32, s32, s32);
extern void func_80013f98(Vec3_u3 *, Vec3_u3 *, Vec3_u3 *);
extern void rot_matrix_angle_fill(void *, f32);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern void drive_trig_pair_step(Quat *, Vec3_u3 *, f32);
extern void quat_to_matrix_convert_b(void *, Quat *);
extern u32 Level_GetCraftMaskBasic(u8);
extern void node_pending_pair_clear(void *);
extern void heap_free(void *);
extern void name_table_entry_walk(char *, char *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern u16 hal_MaterialCreateAuto(HalMat *, void *, s32);
extern void tex_hdr_relocate(void *, void *);
extern TexFile *asset_load_file(char *);
extern u32 Level_GetCraftMask(u8);
extern s32 strlen(const char *);
extern u8 FontGlow_Update(s32, f32);
extern s32 SpeechQueue_Create(u16 *, f32, s32);
extern void LayerPool_SetPriority(s32, void *, s32);
extern f32 Font_CentreLayer(u16, u16, f32);
extern FontLayer_u13 *FontFade_GetFront(void *);
extern FontLayer_u13 *FontFade_GetBack(void *);
extern u16 Font_GetAlphaMaterial(s32, u8);
extern s32 present_barrier_and_frame_record_drain();
extern s32 speech_shutdown();
extern s32 sndSilence();
extern s32 sndIsIdle();
extern s32 jpeg_stream_stop();
extern s32 Fade_End();
extern s32 SpeechQueue_Update(s32, f32);
extern s32 attract_state_word_set_b(s32);
extern void Fade_Begin(s32, void *, f32);
void Bridge_Update(void);
void Bridge_UpdateCamera(void);
void Bridge_CheckExit(void);
void Bridge_UpdateGlow(void);
void Bridge_UpdateModels(f32 dt);
void Bridge_UpdateIcons(void);
void Bridge_LoadCraftIcons(s32 pool);
void Bridge_ShowCraftInfo(s32 pool, u8 level);
void Bridge_SetBriefingText(u8 arg0, s32 unused1);
void Bridge_UpdateBriefing(f32 arg0);
void Bridge_InitFonts(s32 unused0);
void Bridge_SetHighlight(u8 index, u8 slot, f32 alpha);
void Bridge_UpdateSpeech(f32 arg0);
void Bridge_FadeMusic(void);

void Bridge_Init(u8 arg0, u32 arg1, u32 arg2) {
    extern void hal_MtxIdentity(HalMatrix *);
    extern s32 sprintf(char *, void *, ...);
    extern char *string_table_get(u16);
    extern void Model_SetDrawFlags(ModelInst *, s32, s32, s32);
    extern void ui_layer_list_insert_sorted(s32, Sprite *, s32);
    extern void LayerPool_SetVisible(s32, Sprite *, s32);
    extern void *Font_SetText(s32, char *, s32, s16, s16);
    extern void Font_SetLayerColour(s32, s32, void *);
    extern s32 sndFXStart(s32, s32, s32);
        extern s32 ovl1_D_800bda38;
    extern u8 ovl1_D_800bee1c;
    extern u8 ovl1_D_800bee1f;
    extern s32 ovl1_D_800bee30;
    extern HalLight ovl1_D_800bee80[4];
    extern HalView ovl1_D_800befe0;
    extern s32 ovl1_D_800bf03c;
    extern BridgeModel ovl1_D_800bf050[4];
    extern Sprite *ovl1_D_800bf0d4;
    extern Sprite *ovl1_D_800bf0d8;
    extern s32 ovl1_D_800bf304;
    extern s32 D_8012946c;

    char buf[40];
    u32 i;

    ovl1_D_800bee30 = arg2;
    if (!(arg1 & arg2)) {
        arg1 = 1;
    }
    ovl1_D_800bee21 = 0xFF;
    for (i = 0; i < 19; i++) {
        if (arg1 & (1 << i)) {
            ovl1_D_800bee23 = ovl1_D_800bee22 = ovl1_D_800bee21 = i;
            break;
        }
    }
    ovl1_D_800bee27 = 0;
    ovl1_D_800bee2c = 0xFFFFFF;
    ovl1_D_800bee1b = 0;
    ovl1_D_800bee1c = 0;
    ovl1_D_800bee20 = 0;
    ovl1_D_800bee1e = 0;
    ovl1_D_800bfa04 = 0.0f;
    ovl1_D_800bfa08 = 0.0f;
    ovl1_D_800bee64 = 1.0f;
    ovl1_D_800bee6c = 2.0f;
    Speech_Init(0, D_80121732);
    ovl1_D_800bf310 = 0;
    ovl1_D_800bee1f = 0;
    Audio_PushGroup(3);
    sound_load_song_data(D_801294f0, 5);
    sndVolume(0x74, 0, 0xFD);
    sndVolume(0x7F, 0, 0xFE);
    ovl1_D_800bf040 = sndSeqPlay(3, 5, sound_get_song_data(5), 0);
    ovl1_D_800bf044 = sndFXStart(0x2A, 0x3C, 0x40);
    ovl1_D_800bee28 = arg0;
    D_8012946c = 0;
    ovl1_D_800bee74 = ovl1_D_800bee78 = 0.0f;
    ovl1_D_800befe0.lights = ovl1_D_800bee80;
    ovl1_D_800befe0.f08 = 0;
    ovl1_D_800befe0.f0C = 0;
    ovl1_D_800befe0.f10 = 0x200;
    ovl1_D_800befe0.f14 = 0x154;
    ovl1_D_800befe0.f18 = 0x100;
    ovl1_D_800befe0.f1C = 0xAA;
    ovl1_D_800befe0.fov = 45.0f;
    ovl1_D_800befe0.nearClip = 0.1171875f;
    ovl1_D_800befe0.farClip = 97.65625f;
    hal_MtxIdentity(&ovl1_D_800befe0.mtx);
    Model_InitSystem(1);
    dl_append_rect_arg_b_set(1);
    dl_append_rect_arg_a_set(0);
    ovl1_D_800bf03c = LayerPool_Create(0x40);
    for (i = 0; i < 4; i++) {
        ovl1_D_800bee80[i].prev = (i == 0) ? NULL : &ovl1_D_800bee80[i - 1];
        ovl1_D_800bee80[i].next = (i < 3) ? &ovl1_D_800bee80[i + 1] : NULL;
        ovl1_D_800bee80[i].type = 1;
        ovl1_D_800bee80[i].pos.x = 0.0f;
        ovl1_D_800bee80[i].pos.y = 0.0f;
        ovl1_D_800bee80[i].pos.z = 0.0f;
        ovl1_D_800bee80[i].dir.x = 0.0f;
        ovl1_D_800bee80[i].dir.y = 1.0f;
        ovl1_D_800bee80[i].dir.z = 0.0f;
        ovl1_D_800bee80[i].color.x = 0.3f;
        ovl1_D_800bee80[i].color.y = 0.3f;
        ovl1_D_800bee80[i].color.z = 0.3f;
        ovl1_D_800bee80[i].range = 0.0f;
        ovl1_D_800bee80[i].f34 = 1.0f;
    }
    ovl1_D_800bee80[1].type = 0;
    ovl1_D_800bee80[1].color.x = 0.1f;
    ovl1_D_800bee80[1].color.y = 0.1f;
    ovl1_D_800bee80[1].color.z = 0.1f;
    ovl1_D_800bee80[2].type = 2;
    ovl1_D_800bee80[2].pos.x = 0.0f;
    ovl1_D_800bee80[2].pos.z = 0.0f;
    ovl1_D_800bee80[2].color.x = 1.0f;
    ovl1_D_800bee80[2].color.y = 1.0f;
    ovl1_D_800bee80[2].color.z = 1.8f;
    ovl1_D_800bee80[2].pos.y = -8.0f;
    ovl1_D_800bee80[2].range = 55.0f;
    ovl1_D_800bee80[3].type = 2;
    ovl1_D_800bee80[3].pos.x = 0.0f;
    ovl1_D_800bee80[3].pos.y = 0.0f;
    ovl1_D_800bee80[3].pos.z = 0.0f;
    ovl1_D_800bee80[3].color.x = 0.8f;
    ovl1_D_800bee80[3].color.y = 0.8f;
    ovl1_D_800bee80[3].color.z = 0.8f;
    ovl1_D_800bee80[3].range = 250.0f;
    ovl1_D_800bf048 = level_objects_load("frontend/bridge");
    ovl1_D_800bf050[0].name = "+bridge";
    ovl1_D_800bf050[1].name = "-console";
    ovl1_D_800bf050[2].name = "-steps";
    ovl1_D_800bf050[3].name = "-lights";
    hob_model_init();
    hob_model_load("frontend/bridge/bridge", 0, 0, 0);
    for (i = 0; i < 4; i++) {
        SceneObj *obj;
        ovl1_D_800bf050[i].inst = hob_inst_create(Hangar_ExtractModelName(ovl1_D_800bf050[i].name));
        hal_MtxIdentity(&ovl1_D_800bf050[i].inst->mtx);
        Model_SetDrawFlags(ovl1_D_800bf050[i].inst, 0, 0x14800000, 0);
        obj = Actor_FindIn(ovl1_D_800bf048, ovl1_D_800bf050[i].name + 1);
        ovl1_D_800bf050[i].obj = obj;
        ovl1_D_800bf050[i].pos = obj->pos;
        ovl1_D_800bf050[i].rotPtr = &obj->rot;
        ovl1_D_800bf050[i].scale = obj->scale;
    }
    Model_SetDrawFlags(ovl1_D_800bf050[0].inst, 0, 0x40000, 0);
    terrain_tex_cache_init(0);
    Font_Load(ovl1_D_800bf03c, 0, 0xA, 0x80);
    Font_Load(ovl1_D_800bf03c, 2, 2, 0x80);
    Font_Load(ovl1_D_800bf03c, 6, 1, 0x200);
    Font_SetLayoutMode(2, 0x200, 0);
    Font_AddLayersToPool(0, 0xA);
    Font_AddLayersToPool(2, 0xA);
    Font_AddLayersToPool(6, 0x14);
    Font_SetLayerColour(0, 0, &ovl1_D_800bda34);
    Font_SetLayerColour(0, 1, &ovl1_D_800bda34);
    Font_SetLayerColour(0, 2, &ovl1_D_800bda30);
    Font_SetLayerColour(0, 3, &ovl1_D_800bda30);
    Bridge_SetBriefingText(0, 0);
    ovl1_D_800bf304 = FontFade_Create(0, string_table_get(ovl1_D_800bee21), 0x10, 0, -0x100, 0x75);
    ovl1_D_800bf308 = FontFade_Create(0, string_table_get(0x39), 0x10, 2, -0x100, -0xA3);
    Font_SetLayerColour(2, 0, &ovl1_D_800bda34);
    Font_SetText(2, string_table_get(0x36), 0, -0x100, 0x97);
    Font_SetLayerColour(6, 0, &ovl1_D_800bda38);
    ovl1_D_800bf30c = FontGlow_Create(6, 0x3C, 0, -0x94, -0x5F, 0x96, 1.35f);
    sprintf(buf, "level%d", ovl1_D_800bee21);
    ovl1_D_800bf0d0 = backdrop_jpeg_create(buf, 2, 0x40, 0x14, 4, D_801294f0);
    ovl1_D_800bf0d4 = Backdrop_GetLayer(ovl1_D_800bf0d0);
    ovl1_D_800bf0d8 = &ovl1_D_800bf0e0;
    ovl1_D_800bf0d4->flags |= 0x09000003;
    *ovl1_D_800bf0d8 = *ovl1_D_800bf0d4;
    Bridge_UpdateIcons();
    Bridge_LoadCraftIcons(ovl1_D_800bf03c);
    Bridge_InitFonts(ovl1_D_800bee21);
    ui_layer_list_insert_sorted(ovl1_D_800bf03c, ovl1_D_800bf0d4, 0xA);
    ui_layer_list_insert_sorted(ovl1_D_800bf03c, ovl1_D_800bf0d8, 0xA);
    LayerPool_SetVisible(ovl1_D_800bf03c, ovl1_D_800bf0d4, 1);
    LayerPool_SetVisible(ovl1_D_800bf03c, ovl1_D_800bf0d8, 1);
    Bridge_ShowCraftInfo(ovl1_D_800bf03c, ovl1_D_800bee21);
    jpeg_stream_start(5);
    ovl1_D_800bee25 = 0;
    ovl1_D_800bee24 = 0;
}

#define LINK_MODEL(m) \
    do { \
        if (((m)->node.next = ovl1_D_800befe0.root) != NULL) { \
            (m)->node.next->prev = &(m)->node; \
        } \
        (m)->node.prev = NULL; \
        ovl1_D_800befe0.root = &(m)->node; \
    } while (0)
s32 Bridge_Run(void) {
    extern void Font_SetLayerAlpha(s32, s32, u8);
    extern View ovl1_D_800befe0;
    extern s32 ovl1_D_800bf03c;
    extern LevelObj ovl1_D_800bf050[4];
    extern s32 ovl1_D_800bf304;

    ovl1_D_800bee70 = frame_timer_step_dt();
    pad_records_pump();
    pad_button_states_update();
    ovl1_D_800bee74 += ovl1_D_800bee70 * 30.0f;
    dc0_retry_wait();
    Bridge_UpdateBriefing(ovl1_D_800bee70);
    Bridge_Update();
    Bridge_UpdateGlow();
    Bridge_UpdateSpeech(ovl1_D_800bee70);
    FontFade_Update(ovl1_D_800bf304, ovl1_D_800bee5c, ovl1_D_800bee70);
    FontFade_Update(ovl1_D_800bf308, ovl1_D_800bee5c, ovl1_D_800bee70);
    ovl1_D_800bfa04 += ovl1_D_800bfa08 * ovl1_D_800bee70;
    if (ovl1_D_800bfa04 > 1.0f) {
        ovl1_D_800bfa04 = 1.0f;
    }
    if (ovl1_D_800bfa04 < 0.0f) {
        ovl1_D_800bfa04 = 0.0f;
    }
    Bridge_SetHighlight(ovl1_D_800bee21, ovl1_D_800bee23, ovl1_D_800bfa04);
    Font_SetLayerAlpha(2, 0, (u8)(ovl1_D_800bee5c * 255.0f));
    Bridge_UpdateModels(ovl1_D_800bee70);
    ovl1_D_800befe0.root = NULL;
    Bridge_UpdateCamera();
    LINK_MODEL(ovl1_D_800bf050[3].inst);
    LINK_MODEL(ovl1_D_800bf050[1].inst);
    LINK_MODEL(ovl1_D_800bf050[2].inst);
    LINK_MODEL(ovl1_D_800bf050[0].inst);
    ring_cursor_zeroer();
    ovl1_D_800befe0.f08 = LayerPool_BuildDrawList(ovl1_D_800bf03c);
    dl_segment_begin(&ovl1_D_800befe0);
    dl_frame_seal();
    frame_post_seal_gc();
    Bridge_CheckExit();
    if (Fade_Update(ovl1_D_800bf03c, &ovl1_D_800befe0, ovl1_D_800bee70)) {
        { s32 r = 0xFFFFFE; if (ovl1_D_800bee2c != 0xFFFFFE) r = ovl1_D_800bee2c; return r; }
    }
    return 0xFFFFFF;
}

static __inline__ void Bridge_StopGlowText(void) {
    extern void FontGlow_StartErase(s32);
    extern void sndFXKeyOff(s32);

    FontGlow_StartErase(ovl1_D_800bf30c);
    if (ovl1_D_800bda40 != -1) {
        sndFXKeyOff(ovl1_D_800bda40);
        ovl1_D_800bda40 = -1;
    }
}

void Bridge_Update(void) {
    extern void hal_MtxIdentity(HalMatrix_u2 *);
    extern void vec3_add_inplace(HalMatrix_u2 *, f32, f32, f32);
    extern void rot_matrix_angle_neg_call(HalMatrix_u2 *, f32);
    extern s32 string_table_get(s32);
    extern void Model_SetDrawFlags(s32, void *, s32, s32);
    extern void FontFade_SetText(s32, s32);
    extern s32 sndFXStart(s32, s32, s32);
    extern s32 sprintf(char *, const char *, ...);
        extern s8 ovl1_D_800bee1c;
    extern s8 ovl1_D_800bee1f;
    extern s32 ovl1_D_800bee30;
    extern s32 ovl1_D_800bf03c;
    extern BridgeObj ovl1_D_800bf050[4];
    extern s32 ovl1_D_800bf304;

    HalMatrix_u2 view;
    u8 scratch;

    ovl1_D_800bee40 += ovl1_D_800bee70 * 5.0f;
    if (ovl1_D_800bee40 >= 360.0f) {
        ovl1_D_800bee40 -= 360.0f;
    }

    switch (ovl1_D_800bee25) {
    case 0:
        if (ovl1_D_800bee22 != ovl1_D_800bee21) {
            sndFXPitchbend(sndFXStart(0x2B, 0x51, 0x40), 0);
            ovl1_D_800bee60 = 0.0f;
            ovl1_D_800bee25 = 1;
        }
        break;
    case 1:
        ovl1_D_800bee60 += ovl1_D_800bee70 * 1.2717f;
        if (ovl1_D_800bee60 > 1.0f) {
            ovl1_D_800bee60 = 1.0f;
        }
        ovl1_D_800bee50 = 1.0f - math_ease_in_out_quad(ovl1_D_800bee60);
        if (ovl1_D_800bee60 >= 1.0f) {
            if (ovl1_D_800bee19 == 1) {
                if (!Fade_IsActive()) {
                    Bridge_FadeMusic();
                }
                ovl1_D_800bee24 = 4;
                ovl1_D_800bee2c = ovl1_D_800bee21;
            } else {
                ovl1_D_800bee26 = 0;
                ovl1_D_800bee25 = 2;
                ovl1_D_800bee22 = ovl1_D_800bee21;
                if (ovl1_D_800bee1a == 0) {
                    sprintf(ovl1_D_800bedf0, "level%d", ovl1_D_800bee22);
                    jpeg_stream_request(ovl1_D_800bf0d0, ovl1_D_800bedf0);
                    Bridge_ShowCraftInfo(ovl1_D_800bf03c, ovl1_D_800bee22);
                }
            }
        }
        break;
    case 2:
        if (jpeg_stream_is_done(&scratch) || ovl1_D_800bee1a != 0) {
            sndFXPitchbend(sndFXStart(0x2B, 0x51, 0x40), 0x3000);
            ovl1_D_800bee60 = 0.0f;
            ovl1_D_800bee1a = 0;
            ovl1_D_800bee25 = 3;
        }
        break;
    case 3: {
        f32 s;
        ovl1_D_800bee60 += ovl1_D_800bee70 * 1.2717f;
        if (ovl1_D_800bee60 > 1.0f) {
            ovl1_D_800bee60 = 1.0f;
        }
        ovl1_D_800bee50 = s = math_ease_in_out_quad(ovl1_D_800bee60);
        if (ovl1_D_800bee18 == 1) {
            ovl1_D_800bee44 = math_ease_in_out_quad(ovl1_D_800bee60) * -300.0f;
            ovl1_D_800bee5c = s;
            ovl1_D_800bee3c = (1.0f - s) * -8.0f + s * -1.6f;
            ovl1_D_800bee34 = (1.0f - s) * -6.1f + s * -3.6f;
            ovl1_D_800bee38 = (1.0f - s) * -43.0f + s * -36.5f;
        }
        if (ovl1_D_800bee60 == 1.0f) {
            if (ovl1_D_800bee18 == 1) {
                ovl1_D_800bef30 = 0;
                Model_SetDrawFlags(ovl1_D_800bf050[2].inst, NULL, 0x20000000, 0);
                Model_SetDrawFlags(ovl1_D_800bf050[3].inst, NULL, 0x20000000, 0);
                Particle_UncacheModel(ovl1_D_800bf050[2].inst);
                Particle_UncacheModel(ovl1_D_800bf050[3].inst);
                attract_state_word_set_a(1);
                ovl1_D_800bee18 = 0;
            }
            ovl1_D_800bee60 = 0.0f;
            ovl1_D_800bee24 = (ovl1_D_800bee27 == 1) ? 3 : 2;
            ovl1_D_800bee1f = 0;
            ovl1_D_800bee25 = 0;
        }
        break;
    }
    }

    if ((ovl1_D_800bee24 == 2 || ovl1_D_800bee24 == 3) && ovl1_D_800bee25 == 0 && ovl1_D_800bee20 == 0 &&
        ((Input_GetMenuKeys(ovl1_D_800bee28) & 0xF) != 0 || ovl1_D_800bee1d != 0)) {
        ovl1_D_800bee1d = 0;
        if (ovl1_D_800bee1b == 0) {
            if (FontGlow_IsIdle(ovl1_D_800bf30c)) {
                ovl1_D_800bee1b = 1;
                Font_SetLayoutMode(5, 0, 0x128);
                FontGlow_Start(ovl1_D_800bf30c, string_table_get(ovl1_D_800bee21 + 0x21), 8);
                Font_SetLayoutMode(2, 0x200, 0);
                ovl1_D_800bee20 = -1;
            }
        } else {
            Bridge_StopGlowText();
            ovl1_D_800bee1c = 1;
            ovl1_D_800bee1f = 1;
            ovl1_D_800bee6c = -10.0f;
        }
    }

    switch (ovl1_D_800bee24) {
    case 0:
        ovl1_D_800bee48 = 0.0f;
        ovl1_D_800bee4c = 0.0f;
        ovl1_D_800bee44 = 0.0f;
        ovl1_D_800bee18 = 1;
        ovl1_D_800bee19 = 0;
        ovl1_D_800bee50 = 0.0f;
        ovl1_D_800bee54 = 0;
        ovl1_D_800bee5c = 0.0f;
        ovl1_D_800bee24 = 1;
        ovl1_D_800bee1a = 0;
        ovl1_D_800bee1d = 0;
        ovl1_D_800bee58 = 5.0f;
        ovl1_D_800bee3c = -8.0f;
        ovl1_D_800bee34 = -6.1f;
        ovl1_D_800bee38 = -43.0f;
        ovl1_D_800bee68 = 0.8f;
    case 1:
        ovl1_D_800bee48 += ovl1_D_800bee70;
        if (ovl1_D_800bee48 >= 0.5f) {
            ovl1_D_800bee48 = 0.0f;
            ovl1_D_800bee24 = 2;
            ovl1_D_800bee60 = 0.0f;
            ovl1_D_800bee25 = 3;
            sndFXPitchbend(sndFXStart(0x2B, 0x51, 0x40), 0x3000);
            ovl1_D_800bfa08 = 1.0f;
        }
        break;
    case 2:
        ovl1_D_800bee48 += ovl1_D_800bee70;
        ovl1_D_800bee4c = ovl1_D_800bee48 / 5.0f;
        if (ovl1_D_800bee4c >= 0.3f) {
            ovl1_D_800bee4c = 0.3f;
        }
        if (Input_GetMenuKeys(ovl1_D_800bee28) & 0x800200) {
            ovl1_D_800bee23 = ovl1_D_800bee21;
            if (ovl1_D_800bee21 > 0) {
                ovl1_D_800bee21--;
            }
        check_level:
            if (ovl1_D_800bee23 != ovl1_D_800bee21) {
                sndFXStart(0x16, 0x64, 0x40);
                FontFade_SetText(ovl1_D_800bf304, string_table_get(ovl1_D_800bee21));
                if (ovl1_D_800bf310 != 0) {
                    Scroller_RequestStop(ovl1_D_800bf310);
                }
                ovl1_D_800bee6c = 1.0f;
                if (ovl1_D_800bee1b != 0) {
                    Bridge_StopGlowText();
                    ovl1_D_800bee1c = 1;
                    ovl1_D_800bee1b = 0;
                    ovl1_D_800bee1d = 1;
                }
            }
        } else if (Input_GetMenuKeys(ovl1_D_800bee28) & 0x400100) {
            ovl1_D_800bee23 = ovl1_D_800bee21;
            if ((1 << (ovl1_D_800bee21 + 1)) & ovl1_D_800bee30) {
                ovl1_D_800bee21++;
            }
            goto check_level;
        } else if ((Input_GetMenuKeys(ovl1_D_800bee28) & 0x9000) && !FontFade_IsBusy(ovl1_D_800bf308) && ovl1_D_800bee25 == 0) {
            if (ovl1_D_800bee1b != 0) {
                Bridge_StopGlowText();
                ovl1_D_800bee1b = 0;
                ovl1_D_800bee1c = 1;
            }
            sndFXStart(0x17, 0x5F, 0x40);
            FontFade_SetText(ovl1_D_800bf308, string_table_get(0x3A));
            Bridge_SetBriefingText(ovl1_D_800bee21, 0);
            Bridge_ShowCraftInfo(ovl1_D_800bf03c, ovl1_D_800bee21);
            ovl1_D_800bee24 = 3;
            ovl1_D_800bee27 = 1;
            ovl1_D_800bfa08 = -1.0f;
        }
        break;
    case 3:
        if ((Input_GetMenuKeys(ovl1_D_800bee28) & 0x9000) && !FontFade_IsBusy(ovl1_D_800bf308) && ovl1_D_800bee19 == 0) {
            if (ovl1_D_800bee1b != 0) {
                Bridge_StopGlowText();
                ovl1_D_800bee1b = 0;
                ovl1_D_800bee1c = 1;
            }
            sndFXStart(0x17, 0x5F, 0x40);
            sndSeqVolume(0, 1000, ovl1_D_800bf040, 1);
            sndVolume(0, 1000, 0xFE);
            ovl1_D_800bee19 = 1;
            ovl1_D_800bee1a = 1;
            ovl1_D_800bee22 = 0xFF;
            ovl1_D_800bee24 = 4;
        }
        break;
    case 4:
        break;
    }

    hal_MtxIdentity(&view);
    sincos_rotate_buffer_scaled(&view, ovl1_D_800bee3c);
    vec3_add_inplace(&view, 0.0f, ovl1_D_800bee34, ovl1_D_800bee38 + __sinf(ovl1_D_800bee74 / 10.0f) * ovl1_D_800bee4c * 0.1f + 0.2f);
    rot_matrix_angle_neg_call(&view, ovl1_D_800bee40);
    hal_MtxInverse(&ovl1_D_800bf00c, &view);
}

#define Bridge_QueueIcon(idx) \
    ovl1_D_800bf320[idx].flags |= 0x20; \
    do { \
        ListNode *n = &ovl1_D_800bf320[idx].node; \
        n->next = ovl1_D_800befe0; \
        if (n->next != NULL) { \
            n->next->prev = n; \
        } \
        n->prev = NULL; \
        ovl1_D_800befe0 = n; \
    } while (0)
void Bridge_UpdateCamera(void) {
    extern s32 func_80003b60(void);
    extern void vec3_add_inplace(void *, f32, f32, f32);
    extern void rot_matrix_angle_neg_call(void *, f32);
    extern ListNode *ovl1_D_800befe0;
    extern BridgeIcon ovl1_D_800bf320[7];

    f32 angles[3] = {-67.0f, 9.37f, 82.82f};
    Vec3_u3 spots[3] = {{-11.31f, 3.39f, 4.71f}, {-1.47f, 3.39f, -12.15f}, {12.27f, 3.39f, 1.59f}};
    Vec3_u3 upv = {0.0f, 1.0f, 0.0f};
    Vec3_u3 dir;
    Vec3_u3 axis;
    Quat q;
    u8 i;

    hal_MtxSetScale(ovl1_D_800bf320[0].local, math_ease_in_out_quad(ovl1_D_800bee50) * 11.0f + 1.0f, 4.0f, 8.0f);
    rot_matrix_angle_neg_call(ovl1_D_800bf320[0].local, ovl1_D_800bee40);
    vec3_add_inplace(ovl1_D_800bf320[0].local, 0.0f, 5.8f, 0.0f);
    ovl1_D_800bf320[0].alpha = (u8)(u32)(__sinf(ovl1_D_800bee78 / 8.0f) * 100.0f + 155.0f);
    Bridge_QueueIcon(0);

    for (i = 1; i < 4; i++) {
        hal_MtxSetScale(ovl1_D_800bf320[i].local, 0.2f,
            ((1.0f - ovl1_D_800bee50) * 4.0f + 2.5f) + (f32)(func_80003b60() & 0x1F) / 64.0f, 8.0f);
        rot_matrix_angle_fill(ovl1_D_800bf320[i].local,
            ((ovl1_D_800bee50 * 0.9f + 0.1f) * (f32)((func_80003b60() & 0x7F) - 0x40)) / 1.3f);
        rot_matrix_angle_neg_call(ovl1_D_800bf320[i].local, ovl1_D_800bee40);
        vec3_add_inplace(ovl1_D_800bf320[i].local, 0.0f, 5.8f, 0.0f);
        Bridge_QueueIcon(i);
    }

    for (i = 4; i < 7; i++) {
        f32 s = ovl1_D_800bee50 * 8.0f + 0.1f;
        s32 idx;

        hal_MtxSetScale(ovl1_D_800bf320[i].local, s, s, s);
        idx = i - 4;
        rot_matrix_angle_neg_call(ovl1_D_800bf320[i].local, angles[idx]);
        dir.x = -(spots - 4)[i].x;
        dir.y = -(spots - 4)[i].y;
        dir.z = -(spots - 4)[i].z;
        func_80013f98(&axis, &dir, &upv);
        drive_trig_pair_step(&q, &axis, 40.0f);
        quat_to_matrix_convert_b(ovl1_D_800bf320[i].local, &q);
        vec3_add_inplace(ovl1_D_800bf320[i].local, spots[idx].x, spots[idx].y, spots[idx].z);
        ovl1_D_800bf320[i].alpha = (u8)(u32)(__sinf(ovl1_D_800bee78 / 8.0f) * 40.0f + 95.0f);
        Bridge_QueueIcon(i);
    }
}

void Bridge_CheckExit(void) {
    extern void *string_table_get(s32);
    extern s32 FontFade_SetText(s32, void *);
    extern s32 FontGlow_StartErase(s32);
    extern s32 sndFXStart(s32, s32, s32);
    extern s32 sndFXKeyOff(s32);
    extern u8 ovl1_D_800bee1c;

    u8 cond = 0;

    if (((ovl1_D_800bee24 == 2) || (ovl1_D_800bee24 == 3)) && (ovl1_D_800bee25 == 0) && (ovl1_D_800bee20 == 0)) {
        if ((Input_GetMenuKeys(ovl1_D_800bee28) & 0x4000) && (ovl1_D_800bee1e == 0)) {
            cond = 1;
        }
    }
    if ((cond || (ovl1_D_800bee1e != 0)) && !FontFade_IsBusy(ovl1_D_800bf308)) {
        if (ovl1_D_800bee1b != 0) {
            FontGlow_StartErase(ovl1_D_800bf30c);
            if (ovl1_D_800bda40 != -1) {
                sndFXKeyOff(ovl1_D_800bda40);
                ovl1_D_800bda40 = -1;
            }
            ovl1_D_800bee1b = 0;
            ovl1_D_800bee1c = 1;
        }
        if (ovl1_D_800bee27 == 1) {
            FontFade_SetText(ovl1_D_800bf308, string_table_get(0x39));
            sndFXStart(0x18, 0x5F, 0x40);
            ovl1_D_800bee24 = 2;
            ovl1_D_800bee27 = 0;
            ovl1_D_800bfa08 = 1.0f;
            return;
        }
        if (!Fade_IsActive()) {
            Bridge_FadeMusic();
            ovl1_D_800bee24 = 4;
            ovl1_D_800bee25 = 0;
            ovl1_D_800bee2c = 0xFFFFFE;
        }
    }
}

void Bridge_UpdateGlow(void) {
    extern u8 ovl1_D_800bee1c;

    if ((ovl1_D_800bee1c != 0) && FontGlow_IsIdle(ovl1_D_800bf30c)) {
        ovl1_D_800bee20 = 1;
        ovl1_D_800bee1c = 0;
    }
    if (ovl1_D_800bee20 == -1) {
        if (ovl1_D_800bee64 <= 0.3f) {
            ovl1_D_800bee64 = 0.3f;
            ovl1_D_800bee20 = 0;
        } else {
            ovl1_D_800bee64 -= ovl1_D_800bee70;
            if (ovl1_D_800bee64 <= 0.0f) {
                ovl1_D_800bee64 = 0.0f;
            }
        }
    } else if (ovl1_D_800bee20 == 1) {
        if (ovl1_D_800bee64 >= 1.0f) {
            ovl1_D_800bee64 = 1.0f;
            ovl1_D_800bee20 = 0;
            ovl1_D_800bee1b = 0;
        } else {
            ovl1_D_800bee64 += ovl1_D_800bee70;
            if (ovl1_D_800bee64 >= 1.0f) {
                ovl1_D_800bee64 = 1.0f;
            }
        }
    }
}

void Bridge_UpdateModels(f32 dt) {
    extern s16 func_80003b60(void);
    extern void Model_SetDrawFlags(void *, void *, s32, s32);
    extern void LayerPool_SetVisible(void *, FontLayer *, s32);
    extern void Font_SetLayerAlpha(s32, s32, u8);
    extern void sndFXStart(s32, s32, s32);
    extern u32 D_8012946c;
    extern f32 ovl1_D_800bda44[9];
    extern f32 ovl1_D_800bda68[9];
    extern LightBlock ovl1_D_800bee80;
    extern void *ovl1_D_800bf03c;
    extern LevelObj_u6 ovl1_D_800bf050[4];
    extern FontLayer *ovl1_D_800bf0d4;
    extern FontLayer *ovl1_D_800bf0d8;
    extern FontLayer ovl1_D_800bf110[9];
    extern ShipPos ovl1_D_800bf2e0[9];

    f32 pulse;
    f32 c;
    f32 base;
    f32 sx;
    f32 sy;
    f32 fadeT;
    f32 v;
    f32 w;
    u32 i;

    ovl1_D_800bf0d4->rgba[3] = 0xD2;
    ovl1_D_800bf0d8->rgba[3] = 0x8C;

    if (ovl1_D_800bee24 == 2 || ovl1_D_800bee24 == 3) {
        ovl1_D_800bee58 -= dt;
        if (ovl1_D_800bee58 < 0.0f) {
            if (ovl1_D_800bee58 + dt >= 0.0f) {
                sndFXStart(0x2C, 0x50, 0x40);
            }
            ovl1_D_800bf0d8->rgba[3] = (u8)((func_80003b60() % 63) + 0x50);
            if (ovl1_D_800bee58 < -0.4f) {
                ovl1_D_800bee58 = (f32)(func_80003b60() & 7) + 2.0f;
            }
        }
    }

    pulse = __sinf(ovl1_D_800bee78 / 8.0f) * 0.3f + 0.6f;
    if ((ovl1_D_800bee25 == 1 || ovl1_D_800bee25 == 3) && ovl1_D_800bee24 != 4) {
        pulse *= ovl1_D_800bee50;
    }
    ovl1_D_800bee80.color[2] = pulse;
    ovl1_D_800bee80.lightY = ovl1_D_800bee44;
    ovl1_D_800bee80.color[0] = pulse * 0.25f;
    ovl1_D_800bee80.color[1] = pulse * 0.4f;

    if (ovl1_D_800bee25 != 2 && ovl1_D_800bee24 != 4) {
        if ((D_8012946c & 1) == 0 || D_8012946c < 2 || ovl1_D_800bee18 == 0) {
            Model_SetDrawFlags(ovl1_D_800bf050[0].inst, NULL, 0x20, 0x100000);
            Model_SetDrawFlags(ovl1_D_800bf050[1].inst, NULL, 0x20, 0x100000);
        }
        if ((D_8012946c & 1) != 0 || D_8012946c < 2 || ovl1_D_800bee18 == 0) {
            Model_SetDrawFlags(ovl1_D_800bf050[2].inst, NULL, 0x20, 0x100000);
            Model_SetDrawFlags(ovl1_D_800bf050[3].inst, NULL, 0x20, 0x100000);
        }
        ovl1_D_800bee78 += dt * 30.0f;
    } else {
        Model_SetDrawFlags(ovl1_D_800bf050[0].inst, NULL, 0, 0x20);
        Model_SetDrawFlags(ovl1_D_800bf050[1].inst, NULL, 0, 0x20);
        Model_SetDrawFlags(ovl1_D_800bf050[2].inst, NULL, 0, 0x20);
        Model_SetDrawFlags(ovl1_D_800bf050[3].inst, NULL, 0, 0x20);
    }

    c = __sinf(ovl1_D_800bee74 / 3.0f);
    base = (math_ease_in_out_quad(ovl1_D_800bee50) * 0.85f + 0.15f) * 0.9f;
    ovl1_D_800bf0d4->rgba[0] = (u8)(u32)(c * 24.0f + 200.0f);
    ovl1_D_800bf0d4->rgba[1] = (u8)(u32)(c * 24.0f + 200.0f);
    ovl1_D_800bf0d4->rgba[2] = (u8)(u32)(c * 25.0f + 230.0f);

    sx = __sinf(ovl1_D_800bee74 / 13.0f) * 0.03f + base;
    sy = __sinf(ovl1_D_800bee74 / 19.0f) * 0.03f + base;
    ovl1_D_800bf0d4->scaleX = sx;
    ovl1_D_800bf0d4->x = sx * -160.0f;
    ovl1_D_800bf0d4->scaleY = sy;
    ovl1_D_800bf0d4->y = sy * -105.0f - 45.0f;

    if (ovl1_D_800bee58 < 0.0f) {
        sx += (f32)(func_80003b60() & 0xF) / 100.0f;
        sy += (f32)(func_80003b60() & 0xF) / 100.0f;
        c = (f32)(func_80003b60() & 0xF) / 15.0f;
    }

    ovl1_D_800bf0d8->rgba[0] = (u8)(u32)(c * 25.0f + 230.0f);
    ovl1_D_800bf0d8->rgba[2] = (u8)(u32)(c * 24.0f + 200.0f);
    ovl1_D_800bf0d8->rgba[1] = (u8)(u32)(c * 24.0f + 200.0f);
    ovl1_D_800bf0d8->x = sx * -160.0f + (f32)(func_80003b60() & 3);
    ovl1_D_800bf0d8->y = sy * -105.0f - 45.0f + (f32)(func_80003b60() & 1);
    ovl1_D_800bf0d8->scaleX = sx;
    ovl1_D_800bf0d8->scaleY = sy;

    if (ovl1_D_800bee27 == 1) {
        if (ovl1_D_800bee68 > 0.09f) {
            ovl1_D_800bee68 -= dt;
            if (ovl1_D_800bee68 < 0.09f) {
                ovl1_D_800bee68 = 0.09f;
            }
        }
    } else if (ovl1_D_800bee68 < 0.8f) {
        ovl1_D_800bee68 += dt;
        if (ovl1_D_800bee68 > 0.8f) {
            ovl1_D_800bee68 = 0.8f;
        }
    }

    fadeT = ovl1_D_800bee68;
    ovl1_D_800bf0d4->rgba[3] = (u8)(u32)((f32)ovl1_D_800bf0d4->rgba[3] * ovl1_D_800bee50 * math_ease_in_out_quad(ovl1_D_800bee64) * fadeT);
    ovl1_D_800bf0d8->rgba[3] = (u8)(u32)((f32)ovl1_D_800bf0d8->rgba[3] * ovl1_D_800bee50 * math_ease_in_out_quad(ovl1_D_800bee64) * fadeT);

    pulse = ovl1_D_800bee64;
    if (ovl1_D_800bee27 != 1) {
        c = 0.0f;
    } else {
        c = ovl1_D_800bee50 * 245.0f * pulse;
        if (ovl1_D_800bee58 < 0.0f) {
            c = ovl1_D_800bee50 * (f32)((s16)(func_80003b60() % 63) + 0x50);
        }
    }

    for (i = 0; i < 9; i++) {
        u32 mask = Level_GetCraftMaskBasic(ovl1_D_800bee21);
        u32 bit = (1 << i) & ~0x100;
        if (mask & bit) {
            ovl1_D_800bf110[i].rgba[3] = (u8)(u32)c;
            ovl1_D_800bf110[i].scaleX = sx * ovl1_D_800bda44[i];
            ovl1_D_800bf110[i].scaleY = sy * ovl1_D_800bda68[i];
            ovl1_D_800bf110[i].x = (f32)ovl1_D_800bf2e0[i].x - ((ovl1_D_800bf110[i].scaleX * 64.0f - 64.0f) * 0.5f);
            ovl1_D_800bf110[i].y = (f32)ovl1_D_800bf2e0[i].y - ((ovl1_D_800bf110[i].scaleY * 64.0f - 64.0f) * 0.5f);
            LayerPool_SetVisible(ovl1_D_800bf03c, &ovl1_D_800bf110[i], c != 0.0f);
        }
    }

    v = 1.0f - (ovl1_D_800bee68 - 0.09f) * 1.4084506f;
    if (v < 0.0f) {
        v = 0.0f;
    }
    if (v > 1.0f) {
        v = 1.0f;
    }
    if (ovl1_D_800bee24 == 4) {
        v *= ovl1_D_800bee50;
    }
    w = (ovl1_D_800bee64 - 0.3f) * 1.4285715f;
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
    extern TriObj ovl1_D_800bf320[7];

    u32 i;
    u32 j;

    for (i = 0; i < 7; i++) {
        TriObj *obj = &ovl1_D_800bf320[i];
        obj->f0C = 0;
        obj->f08 = 0;
        obj->f04 = 0;
        obj->f00 = 0;
        obj->f10 = &obj->f4C;
        obj->f14 = 0;

        obj->f50 = 0;
        obj->f4C = 0;
        obj->f54 = 0;
        obj->f58 = 0x09000009;
        obj->f60 = 3;
        obj->f68 = 0;
        obj->f5C = 0;
        obj->f64 = 0;
        obj->f6C = &obj->fA8;
        obj->f70 = obj->verts;
        obj->f74 = 0;
        node_pending_pair_clear(&obj->f4C);

        obj->fAC = 0;
        obj->fA8 = 0;
        obj->fB0 = &obj->fB8;
        obj->fB4 = 1;
        obj->fB8 = 0x10;
        obj->fBC = 0x080C5000;
        obj->fC0 = 0;
        obj->fB8 |= 0x82;
        obj->fC0 = 0;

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
            Vec3_u7 *v = obj->f70;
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

void Bridge_LoadCraftIcons(s32 pool) {
    extern s32 sprintf(char *, char *, ...);
    extern void ui_layer_list_insert_sorted(s32, IconLayer *, s32);
    extern f32 ovl1_D_800bda44[];
    extern f32 ovl1_D_800bda68[];
    extern IconLayer ovl1_D_800bf110[];

    char path[0x20];
    NameList9 names = {{"xwing", "ywing", "awing", "vwing", "speeder", "falcon", "interceptor", "t16", "xwing"}};
    HalMat mat;
    u32 i;

    for (i = 0; i < 9; i++) {
        TexFile *tf;
        TexInfo *tex;

        sprintf(path, "blueprints/%s", names.s[i]);
        tf = asset_load_file(path);
        tex = &tf->tex;
        tex_hdr_relocate(tex, tex);
        mat.flags = 1;
        name_table_entry_walk(mat.name, tex->name);
        tex->flags = 0x2004;
        ovl1_D_800bf2c0[i] = hal_MaterialCreateAuto(&mat, tex, 1);
        mem_fill_byte_fast(&ovl1_D_800bf110[i], 0, 0x30);
        ovl1_D_800bf110[i].tiles = &ovl1_D_800bf2c0[i];
        ovl1_D_800bf110[i].rows = 1;
        ovl1_D_800bf110[i].cols = 1;
        ovl1_D_800bf110[i].sx = ovl1_D_800bda44[i];
        ovl1_D_800bf110[i].sy = ovl1_D_800bda68[i];
        ovl1_D_800bf110[i].flags = 3;
        ovl1_D_800bf110[i].r = 0;
        ovl1_D_800bf110[i].g = 0;
        ovl1_D_800bf110[i].b = 0;
        ovl1_D_800bf110[i].a = 0xFF;
        ui_layer_list_insert_sorted(pool, &ovl1_D_800bf110[i], 0xA);
        heap_free(tf);
    }
}

void Bridge_ShowCraftInfo(s32 pool, u8 level) {
    extern void LayerPool_SetVisible(s32, IconLayer_u9 *, s32);
    extern Rgba ovl1_D_800bda38;
    extern IconLayer_u9 ovl1_D_800bf110[];
    extern Pos2 ovl1_D_800bf2e0[];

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
            f32 x = ((((f32)ovl1_D_800bda8c[count - 1][slot].x / 1.5f) - 32.0f) * 512.0f) / 512.0f;
            f32 y;
            ovl1_D_800bf110[i].x = x;
            ovl1_D_800bf2e0[i].x = (s16)x;
            y = ((((f32)ovl1_D_800bda8c[count - 1][slot].y / 1.1f) - 75.0f) * 340.0f) / 340.0f;
            ovl1_D_800bf110[i].y = y;
            ovl1_D_800bf2e0[i].y = (s16)y;
            slot++;
        }
        if (maskA & (1 << i)) {
            ovl1_D_800bf110[i].rgba = ovl1_D_800bda38;
        } else {
            ovl1_D_800bf110[i].rgba = ovl1_D_800bda3c;
        }
        LayerPool_SetVisible(pool, &ovl1_D_800bf110[i], (maskB & (1 << i)) != 0);
    }
}

void Bridge_SetBriefingText(u8 arg0, s32 unused1) {
    extern s32 sprintf(char *, void *, ...);
    extern void *string_table_get(s32);
    extern void *Font_SetText(s32, void *, s32, s32, s32);
    extern void Font_SetLayerColour(s32, s32, void *);

    char buf[256];
    u8 i;
    s32 cnt = 0;
    u32 mask = Level_GetCraftMaskBasic(arg0) & ~0x100;
    u16 y;

    for (i = 0; i < 9; i++) {
        if (mask & (1 << i)) {
            cnt++;
        }
    }
    sprintf(buf, "%s%s", string_table_get(0x5C), (D_8012171c & 0x200) ? string_table_get(0x5F) : "");
    sprintf(buf + strlen(buf), "%s\n%s", string_table_get(0x61), string_table_get(0x5E));
    sprintf(buf + strlen(buf), "%s%s", (D_8012171c & 0x10000) ? string_table_get(0x5F) : "", string_table_get(0x60));
    y = 0xFFD0;
    if (cnt == 1) {
        y = 0xFFFD;
    }
    Font_SetText(2, buf, 1, -0x100, (s16)y);
    Font_SetLayerColour(2, 1, &ovl1_D_800bda34);
}

void Bridge_UpdateBriefing(f32 arg0) {
    extern s32 sndFXStart(s32, s32, s32);
    extern s32 sndFXKeyOff(s32);
    extern u8 ovl1_D_800bee1f;

    u16 sp10[2] = { 0, 0xFFFF };

    switch (FontGlow_Update(ovl1_D_800bf30c, arg0)) {
    case 1:
        if (ovl1_D_800bf310 == 0) {
            sp10[0] = ovl1_D_800bee21 + 0x279;
            ovl1_D_800bf310 = SpeechQueue_Create(sp10, 0.7f, 0x6E);
            ovl1_D_800bee1f = 1;
            ovl1_D_800bee6c = -10.0f;
        }
        ovl1_D_800bda40 = sndFXStart(0x42, 0x32, 0x40);
        break;
    case 2:
        sndFXKeyOff(ovl1_D_800bda40);
        ovl1_D_800bda40 = -1;
        break;
    case 3:
        if (ovl1_D_800bf310 != 0) {
            Scroller_RequestStop(ovl1_D_800bf310);
        }
        sndFXKeyOff(ovl1_D_800bda40);
        sndFXStart(0x41, 0x55, 0x40);
        break;
    case 4:
        sndFXStart(0x41, 0x55, 0x40);
        break;
    }
    if (ovl1_D_800bee25 == 0) {
        ovl1_D_800bee6c -= arg0;
        if ((ovl1_D_800bee6c > -5.0f) && (ovl1_D_800bee6c < 0.0f) && (ovl1_D_800bee1f == 0) && (ovl1_D_800bf310 == 0) && (ovl1_D_800bee24 != 4)) {
            sp10[0] = ovl1_D_800bee21 + 0x279;
            ovl1_D_800bf310 = SpeechQueue_Create(sp10, 0.7f, 0x6E);
            ovl1_D_800bee1f = 1;
            ovl1_D_800bee6c = -10.0f;
        }
    }
}

void Bridge_InitFonts(s32 unused0) {
    extern void Font_SetLayerAlpha(s32, u8, s32);
    extern void *Font_GetLayer(s32, s32);
    extern void *Font_SetText(s32, void *, s32, s32, s32);
    extern void Font_SetLayerColour(s32, u8, void *);
    extern s32 ovl1_D_800bf03c;

    u8 i;

    Font_SetText(0, "XX", 6, -0x100, 0x72);
    Font_SetText(0, "XX", 9, -0x100, 0x72);
    Font_CentreLayer(0, 6, 1.0f);
    Font_CentreLayer(0, 9, 1.0f);
    LayerPool_SetPriority(ovl1_D_800bf03c, Font_GetLayer(0, 6), 0x19);
    LayerPool_SetPriority(ovl1_D_800bf03c, Font_GetLayer(0, 9), 0x19);
    Font_SetText(0, "{", 4, -0x100, 0x76);
    Font_SetText(0, "{", 7, -0x100, 0x76);
    Font_SetText(0, "}", 5, -0x100, 0x76);
    Font_SetText(0, "}", 8, -0x100, 0x76);
    for (i = 4; i < 10; i++) {
        Font_SetLayerAlpha(0, i, 0);
        Font_SetLayerColour(0, i, &ovl1_D_800bda34);
        Font_CentreLayer(0, i, 1.0f);
    }
}

#define BRIDGE_PLACE_HIGHLIGHT(text_expr, base, markIndex, arrowL, arrowR, alpha) \
    { \
        text = (text_expr); \
        left = text->positions[0] - 0x22; \
        right = text->positions[text->cols * 2 - 2] + 0x1C; \
        Font_GetLayer(0, (base))->positions[0] = left + 2; \
        Font_GetLayer(0, (base) + 1)->positions[0] = right - 2; \
        mark = Font_GetLayer(0, (base) + 2); \
        { \
            u8 medal = D_801216e0[(markIndex) + 0xC]; \
            u16 *t0 = mark->tiles; u16 *t = (u16 *)((u32)t0 | (((u32)medal << 1) & 1U)); t0[0] = (medal != 0) ? (t[1] = Font_GetAlphaMaterial(0, medal + 1)) : (t[1] = 0xFFFF); \
        } \
        do { do { do { do { do { do { if (((u32)mark << 1) & 1U) mark = (FontLayer_u13 *)0; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); \
        mark->positions[0] = left - 2; \
        mark->positions[2] = right - 7; \
        if (text->alpha < 0xFF) { \
            a = (u8)(u32)((f32)text->alpha * (alpha)); \
        } else { \
            a = (u8)(u32)((alpha) * 254.0f); \
        } \
        Font_SetLayerAlpha(0, (base) + 2, a); \
        LayerPool_SetVisible(ovl1_D_800bf03c, mark, mark->tiles[0] != 0xFFFF); \
        Font_SetLayerAlpha(0, (base), (arrowL) ? (u8)(u32)((f32)a * (__sinf(ovl1_D_800bee74 / 9.0f) * 0.5f + 0.5f)) : 0); \
        Font_SetLayerAlpha(0, (base) + 1, (arrowR) ? (u8)(u32)((f32)a * (__sinf(ovl1_D_800bee74 / 9.0f) * 0.5f + 0.5f)) : 0); \
    }
void Bridge_SetHighlight(u8 index, u8 slot, f32 alpha) {
    extern void LayerPool_SetVisible(void *, FontLayer_u13 *, s32);
    extern void Font_SetLayerAlpha(s32, u16, u8);
    extern FontLayer_u13 *Font_GetLayer(s32, u16);
    extern u32 ovl1_D_800bee30;
    extern void *ovl1_D_800bf03c;
    extern void *ovl1_D_800bf304;

    FontLayer_u13 *text;
    s16 left;
    s16 right;
    FontLayer_u13 *mark;
    u8 a;
    u8 arrowL = index != 0;
    u8 arrowR = (ovl1_D_800bee30 & (1 << (index + 1))) != 0;
    BRIDGE_PLACE_HIGHLIGHT(FontFade_GetFront(ovl1_D_800bf304), 4, index, arrowL, arrowR, alpha)
    BRIDGE_PLACE_HIGHLIGHT(FontFade_GetBack(ovl1_D_800bf304), 7, (u8)slot, arrowL, arrowR, alpha)
}

void Bridge_Shutdown(void) {
    extern s32 ovl1_D_800befe0;
    extern s32 ovl1_D_800bf03c;

    sndSilence();
    do {

    } while (!(sndIsIdle() & 0xFF));
    present_barrier_and_frame_record_drain();
    Fade_End(ovl1_D_800bf03c, &ovl1_D_800befe0);
    jpeg_stream_stop();
    speech_shutdown();
}

void Bridge_UpdateSpeech(f32 arg0) {
    if ((ovl1_D_800bf310 != 0) && ((SpeechQueue_Update(ovl1_D_800bf310, arg0) & 0xFF) == 1)) {
        ovl1_D_800bf310 = 0;
    }
}

void Bridge_FadeMusic(void) {
    extern void Model_SetDrawFlags(s32, s32, s32, s32);
    extern s32 ovl1_D_800befe0;
    extern s32 ovl1_D_800bf03c;
    extern Unk800bf050 ovl1_D_800bf050;

    sndSeqVolume(0, 0x190, ovl1_D_800bf040, 1);
    sndVolume(0, 0x190, 0xFE);
    if (ovl1_D_800bf310 != 0) {
        Scroller_RequestStop(ovl1_D_800bf310);
    }
    Model_SetDrawFlags(ovl1_D_800bf050.f44, 0, 0x10000000, 0);
    Model_SetDrawFlags(ovl1_D_800bf050.f64, 0, 0x10000000, 0);
    Particle_UncacheModel(ovl1_D_800bf050.f44);
    Particle_UncacheModel(ovl1_D_800bf050.f64);
    attract_state_word_set_b(1);
    Fade_Begin(ovl1_D_800bf03c, &ovl1_D_800befe0, 24.0f);
}
