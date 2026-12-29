/* Merged Pure-C TU: ovl2/cutscenes (58 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

enum CsMedalTier {
    CS_MEDAL_NONE   = 0,
    CS_MEDAL_BRONZE = 1,
    CS_MEDAL_SILVER = 2,
    CS_MEDAL_GOLD   = 3
};

enum CsEventKind {
    CSEV_SPEECH          = 0,
    CSEV_MUSIC_START     = 1,
    CSEV_MUSIC_STOP      = 2,
    CSEV_SFX_START       = 3,
    CSEV_SET_CAMERA      = 4,
    CSEV_EFFECT          = 5,
    CSEV_SHOW_OBJECT     = 6,
    CSEV_HIDE_OBJECT     = 7,
    CSEV_FIRE_WEAPON     = 8,
    CSEV_MUSIC_FADE      = 9,
    CSEV_END_CUTSCENE    = 10,
    CSEV_WING_ROT        = 11,
    CSEV_SFX_KEYOFF      = 12,
    CSEV_ANIM_SPEED      = 13,
    CSEV_MUSIC_VOLUME    = 14,
    CSEV_BUILD_SCENE     = 15,
    CSEV_SPAWN_EMITTER   = 16,
    CSEV_WORLD_DETAIL    = 17,
    CSEV_SET_CRAFT_MODEL = 18,
    CSEV_LINEAR_KEYS     = 19,
    CSEV_CLEAR_SHOTS     = 20,
    CSEV_TURRETS_BREAK   = 21,
    CSEV_SHOW_YWING      = 22
};

enum CsEffectKind {
    CSFX_EXPLOSION    = 0,
    CSFX_SPARK_ARC    = 1,
    CSFX_SHOCKWAVES   = 2,
    CSFX_DEBRIS       = 3,
    CSFX_WATER_SPLASH = 4
};

enum CsCraftEntry {
    CSCRAFT_ID_AWING         = 0,
    CSCRAFT_ID_VWING         = 1,
    CSCRAFT_ID_XWING         = 2,
    CSCRAFT_ID_YWING         = 3,
    CSCRAFT_ID_SNOWSPEEDER   = 4,
    CSCRAFT_ID_FALCON        = 5,
    CSCRAFT_ID_KOELSCH       = 6,
    CSCRAFT_ID_TIE_FIGHTER   = 7,
    CSCRAFT_ID_TIE_BOMBER    = 8,
    CSCRAFT_ID_TIE_INTER     = 9,
    CSCRAFT_ID_TIE_D         = 10,
    CSCRAFT_ID_WORLD_DEV     = 14,
    CSCRAFT_ID_IMP_SHUTTLE   = 15,
    CSCRAFT_ID_HEAVY_SHUTTLE = 16,
    CSCRAFT_ID_RAPTOR        = 17
};

enum CsKileBldVariant {
    CS_KILE_BLD_A    = 1,
    CS_KILE_BLD_B    = 2,
    CS_KILE_BLD_C    = 3,
    CS_KILE_FUELTANK = 4
};

enum CsScriptedScene {
    CSSCENE_FACTORY_SPARKS    = 0,
    CSSCENE_FACTORY_BLAST     = 1,
    CSSCENE_POWER_TRANS_BLAST = 3,
    CSSCENE_SENSOR_BLDG_BLAST = 4,
    CSSCENE_CANYON_DEBRIS     = 5,
    CSSCENE_DEVASTATOR_BLAST  = 6,
    CSSCENE_DEVASTATOR_FLASH  = 7,
    CSSCENE_MISSILE_BARRAGE_A = 8,
    CSSCENE_MISSILE_BARRAGE_B = 9
};

enum CsMissileState {
    CSMISSILE_FREE            = 0,
    CSMISSILE_RANDOM_SPARKS   = 1,
    CSMISSILE_DEBRIS_STREAM   = 2,
    CSMISSILE_SHOCKWAVE_BURST = 3,
    CSMISSILE_FALLING_MISSILE = 4,
    CSMISSILE_MISSILE_SPAWNER = 5
};

enum CsFallingMissileSub {
    CSMISSILE_SUB_INIT     = 0,
    CSMISSILE_SUB_FALLING  = 1,
    CSMISSILE_SUB_EXPLODED = 2
};

enum CsFirePalette {
    CSFIRE_PAL_WHITE  = 0,
    CSFIRE_PAL_GREEN  = 1,
    CSFIRE_PAL_ORANGE = 2
};

enum CsEmitterKind {
    CSEMIT_TRAIL_LIGHT  = 0,
    CSEMIT_TRAIL_HEAVY  = 1,
    CSEMIT_SMOKE_SMALL  = 2,
    CSEMIT_EXPLO_PUFF   = 3,
    CSEMIT_SMOKE_LARGE  = 4,
    CSEMIT_SMOKE_DEBRIS = 5,
    CSEMIT_FIREWORK     = 6
};

typedef struct {
    f32 val;
    f32 slope;
    f32 time;
} CsKey;
typedef struct {
    s32 pos[3];
    s32 axis[3];
    s32 angle;
    s32 fov;
} CsCameraTrack;
typedef union {
    s32 track;
    f32 value;
} CsValue;
typedef struct {
    union {
        char name[0x1F];
        u8 bytes[0x20];
        u32 words[8];
    } model;
    CsValue pos[3];
    CsValue scale;
    CsValue axis[3];
    CsValue angle;
    CsValue pivot[3];
} CsObjectTrack;
typedef struct {
    u32 kind;
    u32 frame;
    u32 arg[4];
} CsEvent;
typedef struct {
    u8 pad0[0x44];
    u32 numFrames;
    u16 pad48;
    u16 numObjects;
    u16 pad4C;
    u16 numEvents;
    f32 seconds;
    f32 fps;
    CsEvent events[200];
    CsCameraTrack cameras[6];
    CsObjectTrack objects[60];
    u32 pad25A8;
    CsKey keys[1];
} CsScript;
typedef struct {
    u8 pad0[0x10];
    f32 heightShift;
    f32 fadeHeight;
} Shadow;
typedef struct {
    u8 hidden;
    u8 nameEnd;
    u8 craft;
    u8 flags;
    ModelNode node;
    F5_PTR_CELL(ModelInst) instance;
    F5_PTR_CELL(ModelInst) simpleInstance;
    s32 anim;
    s32 animTrack;
    F5_PTR_CELL(void) craftFX;
    f32 scale;
    f32 animSpeed;
    F5_PTR_CELL(Shadow) shadow;
    Vec3f pos;
    Vec3f prevPos;
    Mat3x4 world;
    u16 emitters;
    u32 sound[0x11];
    u8 volume;
    u8 pad101[3];
    u8 glows[0x38];
} CsSlot;
typedef struct {
    s32 count;
    F5_PTR_CELL(void) rects;
} ClearRectList;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(u32) polys;
    s32 numPolys;
} HalMesh;
typedef struct {
    s16 x, y, z, w;
} CsVtx8;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) source;
    u32 flags;
    F5_PTR_CELL(void) lights;
    s32 numVerts;
    s32 numNormals;
    s32 fogDist;
    F5_PTR_CELL(HalMesh) prims;
    F5_PTR_CELL(CsVtx8) verts;
    F5_PTR_CELL(CsVtx8) normals;
} HalObject;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
} CsCamObj;
typedef struct {
    u8 package[0x20];
    u8 name[0x10];
    f32 lodDist[3];
    u8 animFile[0x18];
    f32 scale;
    u32 flags;
} CsCraftInfo;
typedef struct {
    u16 pad0;
    u16 material;
    f32 width;
    f32 length;
    f32 offsetX;
    f32 offsetZ;
} CsShadowInfo;
typedef struct {
    Color4 rgba;
    s32 word;
} CsFlashColor;
typedef struct {
    F5_PTR_CELL(const char) names[4];
} GunNames;
typedef struct {
    u16 key;
    u16 val;
} Pair16;
typedef struct {
    u8 pad0[0x10];
    u16 video_mode;
    u16 video_width;
    u16 video_height;
    u16 video_bpp;
    u8 video_buffers;
    s32 sound_freq;
    u8 sound_voices;
    u8 sound_sfxVoices;
    u8 sound_channels;
    u8 pad23[5];
    u32 hal_flags28;
    u32 hal_gfxFlags;
    u32 hal_mem30;
    u32 hal_mem34;
    u32 hal_mem38;
    u16 hal_maxNodes;
    u16 hal_maxDrawItems;
    u16 borderTop;
    u16 borderBottom;
    u32 hal_flags44;
    u8 pad48[8];
} AppDescriptor;
typedef struct {
    u16 maxDrawItems;
    u16 gfxMemKb;
    u16 dlMemKb;
    u16 poolMemKb;
} MemCfg;
typedef struct {
    f32 from;
    f32 to;
    f32 start;
    f32 end;
    u16 slot;
    u8 active;
} CsWingRot;
typedef struct {
    u8 pad0[0x28];
    f32 scale;
} ActorInfo;
typedef struct {
    Vec3 pos;
    u8 padC[0x24];
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(ActorInfo) actor;
} BuildingVars;
typedef struct {
    F5_PTR_CELL(const char) name;
} ObjMeta;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    s16 type;
    s16 damage;
    F5_PTR_CELL(Vec3) posPtr;
    u32 padC;
    Vec3 pos;
    Vec3 up;
    s32 blastFlags;
    f32 blastScale;
    f32 blastRadius;
    F5_PTR_CELL(const char) destroyedModel;
} ObjHitMsg;
typedef struct {
    u16 state;
    u16 sub;
    Vec3 pos;
    Vec3 spread;
    f32 scaleBase;
    f32 scaleSpread;
    f32 life;
    f32 t;
    F5_PTR_CELL(ModelInst) inst;
} CsMissileInst;
typedef struct {
    u8 pad0[0x10];
    f32 vel[3];
    u32 pad1C;
    f32 dir[3];
    f32 side[3];
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    u32 pad44;
    f32 rateDecay;
    f32 life;
    u32 pad50;
    f32 drag;
    f32 alphaScale;
    u8 pad5C[8];
    F5_PTR_CELL(void) frames;
    F5_PTR_CELL(void) colors;
    s8 numFrames;
    s8 numColors;
    s16 pad6e;
    s16 sizeStart;
    s16 sizeEnd;
    s16 maxParticles;
    u32 meshFlags;
    u16 flags;
} ParticleEmitterParams;
typedef struct {
    u8 pad0[0xC];
    f32 accel[3];
    u8 pad18[8];
    u8 isPoint;
} SparkForce;
typedef struct {
    u8 pad0[8];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    u32 pad10;
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    Color4 rgba;
} FontLayer;
typedef struct {
    u16 kind;
    u16 pad2;
    u16 width;
    u16 height;
    u32 pad8;
    u8 data[1];
} HalImage;
typedef struct {
    u16 tileW;
    u16 tileH;
    u16 mipCount;
    u32 numTiles;
    F5_PTR_CELL(FontLayer) layer;
    F5_PTR_CELL(HalImage) image;
    F5_PTR_CELL(u16) materialIDs;
    u8 index;
    u32 flags;
    u8 pad20[0x18];
} Backdrop;
typedef struct {
    F5_PTR_CELL(u8) mip[8];
    F5_PTR_CELL(void) palette;
    F5_PTR_CELL(char) name;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 pad2d;
    u16 flags;
    u16 pad30;
    u16 pad32;
} HalTexInfo;
typedef struct {
    u16 flags;
    u16 pad02;
    f32 scaleU;
    f32 scaleV;
    u32 blend;
    u32 pad10;
    char name[0x10];
} HalMaterial;
typedef struct {
    u8 pad[0x4C];
    u32 flags;
    Vec3 pivot;
    Vec3 scale;
    f32 rot[4];
    Vec3 offset;
} CsNodeInfo;
typedef struct {
    u8 pad[0x1C];
    f32 refreshPeriod;
    f32 flipTime;
    u8 pad2[0x4];
} HalFrameTiming;

extern u8 g_CsBlankFrames;
extern F5_PTR_CELL(void) g_CsFadePool;
extern u8 g_CsShowYWing;
extern u8 g_CsEndAsked;
extern u8 g_CsSkipListHead;
extern u8 g_CsMedalTier;
extern u8 g_CsBuildingHits;
extern u16 g_CsLinearKeys;
extern u16 g_CsTurretsBreak;
extern s32 g_CsFrame;
extern f32 g_CutsceneTime;
extern Mat3x4 g_CsCamMtxBuf;
extern u8 g_MedalCutscene;
extern u8 g_InFrontend;
extern u8 l3d_HideType32;
extern f32 g_MissionTime;
extern s32 g_Difficulty;
extern s32 g_RenderFrameCount;
extern u16 g_ObjListIds[];
extern F5_PTR_CELL(const char) k_CsScriptSuffixes[];
extern u16 g_CsEventIdx;
extern u16 k_CsMaxTiles[];
extern F5_PTR_CELL(Backdrop) g_CsFactorBackdrop;
extern F5_PTR_CELL(Backdrop) g_CsFactor5Backdrop;
extern F5_PTR_CELL(Backdrop) g_CsNintendoBackdrop;
extern F5_PTR_CELL(Backdrop) g_CsLogoBackdrop;
extern u8 g_SpeechVolume;
extern u16 world_node_id;
extern f32 g_WorldFogScale;
extern f32 g_WorldFogBase;
extern s32 g_CsClearRects[];
extern HalObject g_CsOverlayObj;
extern Vec3 g_CsCamPos;
extern u16 g_CsPicHeight;
extern u16 g_CsFullHeight;
extern CsCamObj g_CsCamObj;
extern F5_PTR_CELL(CsCamObj) g_ViewCamera;
extern Vec3 g_CsAttachPos;
extern f32 g_CsScaleExtra;
extern F5_PTR_CELL(void) g_CsAnimData[0x20];
extern u32 g_GameProgressFlags;
extern u8 g_CsDrawListSecond[];
extern u32 g_CsMusicFade;
extern u16 g_CsMusicFadeLo;
extern u16 k_CsFxIdTable[];
extern u8 g_CsMusicVolume;
extern u32 g_CsSongIds[];
extern u32 g_CsNumGroups;
extern u32 g_CsNumSongs;
extern s32 g_GameThreadId;
extern MemCfg k_CsMemCfgTable[][20];
extern u16 g_CsWidth;
extern u16 g_CsBarHeight;
extern s32 g_data_drive;
extern u16 g_ObjListSolid;
extern SparkForce g_CsSparkForce;
extern F5_PTR_CELL(u32) particle_colors;
extern F5_PTR_CELL(u16) g_ParticleSprites;
extern u16 g_explo_texmat_ids[];
extern u32 g_HalRenderEnableMask;
extern u32 g_HalRenderDisableMask;
extern f32 k_CsMedalTint[][3];
extern u8 g_CsMedalColour[4];
extern u16 g_CsProjCache[0x40];
extern Vec3 g_CsProjNorms[0x40];
extern u8 g_CutsceneFadeCount;
extern s32 g_render_opt_flags;
extern u8 g_CutsceneFadeFull;
extern f32 g_CutsceneFadeRate;
extern ClearRectList g_CsClear;
extern CsCraftInfo g_CsCraftTable[];
extern DrawMsgArgs g_CsDraw;
extern F5_PTR_CELL(ModelNode) g_CsDrawLists[4];
extern F5_PTR_CELL(u8) g_CsFireColors[4];
extern s32 g_CsFxIds[4];
extern F5_PTR_CELL(void) g_CsLastInst;
extern F5_PTR_CELL(void) g_CsLayerPool;
extern u8 g_CsListener[0x88];
extern Vec3 g_CsListenerPos;
extern CsMissileInst g_CsMissiles[0x40];
extern F5_PTR_CELL(CsSlot) g_CsObjects;
extern ModelNode g_CsOverlayNode;
extern AppDescriptor g_CsSavedApp;
extern F5_PTR_CELL(CsScript) g_CsScript;
extern s32 g_CsSeqIds[4];
extern CsShadowInfo g_CsShadowTable[];
extern CsWingRot g_CsWingRots[16];
extern F5_PTR_CELL(ModelInst) g_CsYWingInst[1];
extern u32 g_CurrentLevelId;
extern F5_PTR_CELL(Backdrop) g_CutsceneFade;
extern GameInfo g_GameInfo;
extern u32 g_GameInfoFlags;
extern u8 g_WorldFogColor[3];
extern AppDescriptor g_default_display_cfg;
extern Pair16 k_CsSongMapTable[];

extern void *Data_LoadResourceEx(const void *, u32);
extern void LayerPool_SetVisible(void *, void *, s32);
extern void List_Free(u16);
extern u16 Ref_GetId(u16);
extern void World_SetDetail(f32, f32);
extern u16 actor_list_iter_begin(u16, void *);
extern s32 actor_send_msg(u16, u32, void *);
extern void c_memcpy(void *, const void *, u32);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern u16 hal_MaterialCreateAuto(void *, HalTexInfo *, s32);
extern void hal_MtxIdentity(void *);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern f32 hal_VecNormalize(Vec3 *);
extern void *hob_inst_create(const void *);
extern void *hob_inst_find_node_by_name(void *, const void *, void **);
extern void hob_model_load(const void *, void *, s32, u32);
extern void matrix_scatter_copy_orthonormalize(void *, void *);
extern void mem_fill_byte_fast(void *, s32, u32);
extern void * name_table_entry_walk(void *, void *);
extern void quat_to_matrix_convert_b(void *, void *);
extern void rot_matrix_angle_fill(void *, f32);
extern void shockwave_spawn(s32, Vec3 *, Vec3 *, void *, f32, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern u32 sndAddEmitter(void *, void *, void *, f32, f32, u32, u16, u8, u8);
extern void sndVolume(s32, s32, s32);
extern s32 string_compare_strlen_bound(const void *, const void *);
extern void ui_layer_list_insert_sorted(void *, void *, s32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void vec3_scale_random_range(void *, f32, f32);
extern s32 pad_records_pump(void);
extern s32 ring_cursor_zeroer(void);
extern s32 dl_frame_seal(void);
extern void present_barrier_and_frame_record_drain(void);
extern s32 frame_post_seal_gc(void);
extern s32 dc0_retry_wait(void);
extern void ovl_heap_region_disable(void);
extern void Water_Update(f32);
extern void World_UpdateTexAnims(f32);
extern void L3d_UpdateTriggersAt(void *);
extern void TexAnim_Tick(f32);
extern void Subtitles_Update(f32);
extern void sound_bank_shutdown(void);
extern void speech_set_volume_scale(f32);
extern void speech_update(f32);
extern void save_unlock_flag_set(u8);
extern void audio_options_apply(void);
extern u8 save_unlock_flag_get(u8);
extern void pad_button_states_update(void);
extern u32 Input_GetMenuKeys(u8);
extern void *heap_alloc(u32, u32);
extern s32 sprintf(char *, const void *, ...);
extern s32 strlen(const void *);
extern void TileTexCache_Init(u32);
extern void fb_reinit_then_dc0_lock_sequence(void);
extern s32 tex_alt_state_flag_set(u8);
extern u16 actor_create(void *, void *, s32, s8);
extern void particles_init(void);
extern s32 World_Handler(void *, u16, void *);
extern void World_Init(s32);
extern void World_SetViewAspect(f32);
extern void TexAnim_Init(s32);
extern void hob_model_init(void);
extern void weapons_init(void);
extern u8 Speech_Init(s32, s32);
extern void shadow_tex_table_init(void);
extern s32 node_pending_pair_clear(HalObject *);
extern u8 dl_segment_begin(void *);
extern s32 frame_counter_reset(void);
extern s32 color_rgb_bytes_store(u8, u8, u8);
extern s32 Model_InitSystem(u8);
extern s32 dl_append_rect_arg_b_set(u8);
extern s32 dl_append_rect_arg_a_set(u8);
extern s32 dl_ushort_table_ptr_set(void *);
extern void Subtitles_Draw(void *);
extern void * LayerPool_BuildDrawList(void *);
extern void hal_MtxInverse(void *, void *);
extern void drive_trig_pair_step(void *, Vec3 *, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void *Glow_Create(ModelInst *);
extern ModelInst *hob_inst_create_cloned_mesh(const void *);
extern void Model_SetDrawFlags(ModelInst *, void *, u32, s32);
extern void Particle_UncacheModel(ModelInst *);
extern Shadow *shadow_mesh_alloc(f32, f32, u16);
extern s32 Sfx_AttachCraftGlows(void *, ModelInst *);
extern void Devastator_SplitDebris(void *, void *);
extern s32 asys_Create(void *, void *);
extern void asys_Relocate(void *);
extern s32 asys_EnableTrack(s32, s32);
extern void asys_SetLength(u32, f32);
extern u8 frustum_sphere_test(HalView *, void *, void *, f32, s32 *);
extern f32 float_fmod_wrap(f32, f32);
extern void Glow_Draw(void *, void *, f32);
extern void shadow_mesh_submit(void *, HalView *, f32 *, void *);
extern void model_flares_submit(void *, ModelInst *, void *);
extern void Sfx_AnimateGlows(void *, ModelInst *, f32);
extern void asys_SetTime(s32, f32);
extern void asys_Apply(s32);
extern s16 Rand_Next(void);
extern s32 hob_inst_get_hardpoint(void *, const char *, s32, f32 *, void *, s32);
extern u16 weapon_fire_projectile(s32, u16, void *, void *, s32, f32, f32);
extern void Shockwave_Spawn(Vec3 *);
extern void ion_spark_spawn(Vec3 *, f32);
extern void *sound_get_song_data(u16);
extern void Speech_Queue(s32, u8, f32, u16);
extern void spark_arc_actor_spawn(Vec3 *, u16, f32, u8);
extern void water_splash_spawn(Vec3 *, f32, f32, f32, f32, f32);
extern void sndSeqVolume(u8, u16, s32, u8);
extern s32 sndSeqPlay(u16, u16, void *, void *);
extern s32 sndFXStart(u16, u8, u8);
extern s32 sndFXKeyOff(s32);
extern s32 sound_load_song_data(s32, u32);
extern u8 Audio_PushGroup(s32);
extern void hal_MtxMul(void *, void *, void *);
extern s32 level_load_core_dispatch(void *, void *, void *);
extern s32 drive_mount_load(void *);
extern s32 hal_SetDefaultRenderMode(s32);
extern void ovl_heap_region_enable(u8);
extern void actor_list_init(void);
extern void actor_pool_init(void);
extern s32 TextRes_LoadGame(void *);
extern void Subtitles_Init(void);
extern void Subtitles_SetPosition(s16, s16);
extern void ObjLists_Create(void);
extern void * LayerPool_Create(s16);
extern void sound_bank_init(void);
extern u32 sndAddEmitterEx(void *em, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, u32 flags, u16 fxId, u32 groupId, u8 maxVol, u8 minVol);
extern u32 sndAddListener(void *li, Vec3f *pos, Vec3f *dir, Vec3f *heading, Vec3f *up, f32 frontSurDis, f32 backSurDis, f32 soundSpeed, u32 flags, u8 vol);
extern f32 vec3_length(Vec3 *);
extern void sndUpdateListener(void *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, s32);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern f32 math_ease_in_out_quad(f32);
extern f64 fabs(f64);
extern u16 List_Next(void *);
extern GameObj *Obj_Get(u16);
extern u16 glow_pulse_spawn(Vec3 *, u16, f32, f32, f32, f32, f32, f32, f32, f32);
extern f32 __sinf(f32);
extern void hob_inst_destroy(ModelInst *);
extern u16 Obj_MakeRef(u16, u16);
extern void particle_emitter_cfg_init(ParticleEmitterParams *, f32 *, s32);
extern u16 particle_emitter_create(ParticleEmitterParams *);
extern void particle_emitter_add_force_field(u16, SparkForce *);
extern f32 __cosf(f32);
extern void hob_inst_tint_vertex_colors(void *, u8 *);
extern void hal_MtxTransformPoint(void *, Vec3 *, Vec3 *);
extern void hal_MtxRotateVector(void *, Vec3 *, Vec3 *);
extern void heap_free(void *);
extern HalImage *asset_load_file(const char *);
extern s32 drive_mount_release(s32);
extern void string_table_free(void);
extern void particle_emitter_set_pos(u16, Vec3 *);
extern void particle_emitter_destroy(u16);
extern void actor_destroy(u16);
extern void World_Shutdown(void);
extern void Subtitles_Shutdown(void);
extern s32 speech_shutdown(void);
extern s32 sample_frame_time_ratios(HalFrameTiming *);
extern s32 attract_state_word_set_b(s32);
extern s32 attract_state_word_set_a(s32);
extern void ui_layer_list_remove(void *, void *);
CsScript *Cutscene_LoadScript(u8 level, u8 type);
void FloatBits(s32 level, s32 unused1);
void Cutscene_InitNodeMatrices(HalView *view, void *m);
void Cutscene_SendDrawMessages(HalView *view, u8 unused1);
void Cutscene_RenderView(HalView *v, u8 flag);
void *Cutscene_CreateInstance(HalView *view, CsScript *script, u8 camIdx, void *camMtx, f32 time);
void Cutscene_CreateCrafts(CsScript *script, u8 level, u8 pass);
void Cutscene_UpdateTracks(HalView *view, CsScript *script, f32 dt, f32 glowDt);
u8 Cutscene_ProcessEvent(CsScript *script, u32 id, u8 a, f32 b, u8 c);
void Cutscene_ResetState(CsScript *script);
void Cutscene_UpdateTimers(CsScript *script);
void Cutscene_InitDisplay(HalView *view, u8 level, u8 type);
void Cutscene_UpdateListener(CsScript *script, Mat3x4 *view);
void Cutscene_UpdateSound3D(CsScript *script, Mat3x4 *view, f32 dt);
void Cutscene_UpdateWingRot(f32 dt);
void Cutscene_BuildScene(CsEvent *ev);
void Cutscene_UpdateMissiles(HalView *view, f32 dt);
void Cutscene_InitFire(void);
void Cutscene_UpdateObject(u8 id, u8 kind, Vec3 *pos, Vec3 *out);
void Cutscene_LoadCraftModel(CsScript *script, u8 craft);
f32 Cutscene_SetFovA(u32 a);
void Cutscene_SetFovB(u32 a, f32 unused1);
void Cutscene_ProjectPoint(HalObject *a, void *m, f32 *p, f32 scale);
Backdrop *Cutscene_CreateBackdrop(const char *name, u16 w, u16 h, u8 mode);
u8 Cutscene_IsPlayable(u8 level, u8 type);
void Cutscene_UpdateExtraObjects(CsScript *script);
void Cutscene_NoOp2(void *unused0);
void Cutscene_ReleaseResources(void);
void Cutscene_ClearSlots(void);
void Cutscene_AllocSlot(u16 slot, f32 angle, f32 startFrame, f32 endFrame);
void hob_node_build_xform_mtx(ModelNode *nodeA, ModelNode *nodeB, CsNodeInfo *infoA, CsNodeInfo *infoB, f32 angle);
void Cutscene_ComputeBounds(CsScript *script, f32 unused1);
void Cutscene_SendListMessage(u8 slotIdx);
void Cutscene_ClearMissiles(void);
void Cutscene_FindFreeMissile(void *srcMissile);
s32 Cutscene_FindGroup(u32 songKey);
void Cutscene_FreeList(s32 listIdx);
void Cutscene_CreateObject(u8 level, u8 type);
void Cutscene_UpdateYWing(Vec3 *pos, void *rotMtx);
void Cutscene_ShutdownWorld(void);
u8 Cutscene_BytesDiffer(const u8 *a, const u8 *b, u32 len);
u8 Cutscene_FindNode(ModelInst *model, const u8 *name, s32 flag);
f32 Cutscene_GetFrameTime(void);
void Cutscene_FadeBegin(void *layerPool, HalView *view, f32 rate);
u8 Cutscene_FadeIsActive(void);
u8 Cutscene_FadeUpdate(void *layerPool, void *view, f32 dt);
void Cutscene_FadeEnd(void *layerPool, void *unused1);
FontLayer *Cutscene_GetBackdropLayer(Backdrop *backdrop);
f32 Cutscene_GetFadeProgress(void);

extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);

void FettMain_FruteLoop(u16 level, u8 type, u8 flag) {
    HalView view;
    f32 msgDt;
    u8 wasEnhanced;
    u8 savedMaster;
    u8 savedMusic;
    u8 savedSpeech;
    s8 cam;
    s32 k;
    f32 speed;
    f32 t;

    if (!Cutscene_IsPlayable((u8)level, type)) {
        return;
    }
    wasEnhanced = g_GameInfo.flags & 1;
    savedMaster = g_GameInfo.volume[0];
    savedMusic = g_GameInfo.volume[1];
    savedSpeech = g_GameInfo.volume[2];
    if (type == 2 || (g_GameInfo.flags & 0x20)) {
        g_GameInfo.volume[0] = 0x7F;
        g_GameInfo.volume[1] = 0x7F;
        g_GameInfo.volume[2] = 0x7F;
        if (g_GameInfo.expansionPak != 0) {
            g_GameInfo.flags |= 1;
        }
        audio_options_apply();
    }
    g_GameInfo.level = (u8)(g_CurrentLevelId = level);
    g_Difficulty = 0;
    g_CsLinearKeys = 0;
    g_CutsceneTime = 0.0f;
    g_CsBuildingHits = 0;
    g_RenderFrameCount = 0;
    g_CsBlankFrames = 3;
    g_InFrontend = 1;
    l3d_HideType32 = (type == 1);
    g_MedalCutscene = (type == 2 && level == 3);
    g_CsEndAsked = 0;
    g_CsTurretsBreak = 0;
    g_CsShowYWing = 0;
    g_CsSkipListHead = 0;
    g_MissionTime = 0.0f;
    Cutscene_InitDisplay(&view, (u8)level, type);
    FloatBits(level, type);
    Cutscene_CreateObject((u8)level, type);
    F5_PTR_SET(g_CsScript, CsScript, Cutscene_LoadScript((u8)level, type));
    Cutscene_ClearSlots();
    Cutscene_ClearMissiles();
    speed = 1.0f;
    t = 0.0f;
    g_CsFrame = 0;
    for (cam = 0; cam < 6; cam++) {
        if (F5_PTR_GET(g_CsScript, CsScript)->cameras[cam].pos[0] != 0) {
            break;
        }
    }
    F5_PTR_SET(view.root, void, NULL);
    for (k = 0; k < 4; k++) {
        F5_PTR_SET(g_CsDrawLists[k], ModelNode, NULL);
    }
    F5_PTR_SET(g_CsLastInst, void, Cutscene_CreateInstance(&view, F5_PTR_GET(g_CsScript, CsScript), (u8)cam, &g_CsCamMtxBuf, 0.0f));
    Cutscene_UpdateListener(F5_PTR_GET(g_CsScript, CsScript), &g_CsCamMtxBuf);

    for (;;) {
        f32 dt = Cutscene_GetFrameTime();
        f32 fade;
        u8 skip;

        pad_records_pump();
        pad_button_states_update();
        g_CutsceneTime += dt;
        g_MissionTime += dt;
        if (Cutscene_FadeUpdate(F5_PTR_GET(g_CsFadePool, void), &view, dt)) {
            break;
        }
        fade = Cutscene_GetFadeProgress();
        if (fade != 1.0f) {
            speech_set_volume_scale(fade);
        }
        t += (dt * speed) / F5_PTR_GET(g_CsScript, CsScript)->seconds;
        t = (t < 0.99995f) ? t : 0.99995f;
        g_CsFrame = (s32)(t * F5_PTR_GET(g_CsScript, CsScript)->fps * F5_PTR_GET(g_CsScript, CsScript)->seconds);

        if (type != 2) {
            if (g_GameInfo.flags & 0x20) {
                skip = 1;
            } else {
                skip = save_unlock_flag_get((u8)(level + (type == 0 ? 6 : 0x16)));
            }
        } else if (level == 0x13) {
            skip = (g_CsFrame < 0x5F) ? 0 : save_unlock_flag_get(0);
        } else {
            skip = 0;
        }
        if (g_MedalCutscene != 0) {
            switch (g_CsMedalTier) {
            case CS_MEDAL_NONE:
                if (g_CsFrame >= 0x222) {
                    g_CsEndAsked = 1;
                }
                break;
            case CS_MEDAL_BRONZE:
                if (g_CsFrame >= 0x222) {
                    g_CsEndAsked = 1;
                }
                break;
            case CS_MEDAL_SILVER:
                if (g_CsFrame >= 0x47F) {
                    g_CsEndAsked = 1;
                }
                break;
            }
        }
        if (g_GameInfo.flags & 0x400) {
            skip = 1;
        }
        if (g_GameInfo.flags & 0x20) {
            skip = 1;
        }
        {
            u8 pressed = 0;
            if (skip) {
                pressed = (Input_GetMenuKeys(flag) & 0x9000) != 0;
            }
            skip = pressed;
            if (((g_GameInfo.flags & 0x400) || (g_GameInfo.flags & 0x20)) && skip) {
                g_GameInfo.flags |= 0x800;
            }
            skip = (skip || g_CsEndAsked != 0);
        }
        if ((u32)g_CsFrame >= F5_PTR_GET(g_CsScript, CsScript)->numFrames - 0xA || skip) {
            if (!Cutscene_FadeIsActive()) {
                Cutscene_FadeBegin(F5_PTR_GET(g_CsFadePool, void), &view, g_MedalCutscene ? 6.0f : 16.0f);
                sndVolume(0, g_MedalCutscene ? 0x546 : 0x12C, 0xFD);
                sndVolume(0, 0x12C, 0xFE);
            }
        }
        dc0_retry_wait();
        cam = Cutscene_ProcessEvent(F5_PTR_GET(g_CsScript, CsScript), g_CsFrame, (u8)cam, t, 0);
        F5_PTR_SET(g_CsLastInst, void, Cutscene_CreateInstance(&view, F5_PTR_GET(g_CsScript, CsScript), (u8)cam, &g_CsCamMtxBuf, t));
        Cutscene_InitNodeMatrices(&view, &g_CsCamMtxBuf);
        Cutscene_UpdateTracks(&view, F5_PTR_GET(g_CsScript, CsScript), t, dt);
        Cutscene_UpdateWingRot(t);
        Cutscene_UpdateMissiles(&view, dt);
        Cutscene_ComputeBounds(F5_PTR_GET(g_CsScript, CsScript), dt);
        msgDt = dt;
        actor_send_msg(g_ObjListIds[6], 3, &msgDt);
        actor_send_msg(g_ObjListIds[8], 3, &msgDt);
        actor_send_msg(g_ObjListIds[10], 3, &msgDt);
        actor_send_msg(g_ObjListIds[3], 3, &msgDt);
        actor_send_msg(g_ObjListIds[4], 3, &msgDt);
        actor_send_msg(g_ObjListIds[7], 3, &msgDt);
        actor_send_msg(g_ObjListIds[27], 3, &msgDt);
        Water_Update(dt);
        TexAnim_Tick(dt);
        World_UpdateTexAnims(dt);
        if (type == 2) {
            if (level != 3) {
                if (level == 0x13) {
                    speed = Cutscene_SetFovA(g_CsFrame);
                }
            } else {
                Cutscene_SetFovB(g_CsFrame, dt);
            }
        }
        L3d_UpdateTriggersAt(F5_PTR_GET(g_CsLastInst, void));
        Cutscene_SendDrawMessages(&view, (u8)level);
        speech_update(dt);
        Subtitles_Update(dt);
        Cutscene_UpdateSound3D(F5_PTR_GET(g_CsScript, CsScript), &g_CsCamMtxBuf, dt);
        ring_cursor_zeroer();
        Cutscene_RenderView(&view, (u8)level);
        dl_frame_seal();
        frame_post_seal_gc();
    }

    present_barrier_and_frame_record_drain();
    Cutscene_FadeEnd(F5_PTR_GET(g_CsFadePool, void), &view);
    sound_bank_shutdown();
    Cutscene_NoOp2(F5_PTR_GET(g_CsScript, CsScript));
    Cutscene_ShutdownWorld();
    Cutscene_ReleaseResources();
    if (type == 2 || (g_GameInfo.flags & 0x20)) {
        g_GameInfo.volume[0] = savedMaster;
        g_GameInfo.volume[1] = savedMusic;
        g_GameInfo.volume[2] = savedSpeech;
        audio_options_apply();
        g_GameInfo.flags &= ~1;
        if (wasEnhanced != 0) {
            g_GameInfo.flags |= 1;
        }
    }
    g_InFrontend = 0;
    l3d_HideType32 = 0;
    g_MedalCutscene = 0;
    if (type == 2 && level == 0x13) {
        save_unlock_flag_set(0);
    }
    if (!(g_GameInfo.flags & 0x20) && type != 2) {
        save_unlock_flag_set((u8)(level + (type == 0 ? 6 : 0x16)));
    }
    ovl_heap_region_disable();
}

static const char s_str_cuts_fmt[] = "cuts/id%d_%s";
static const char s_str_craft_vwing[] = "pl_crafts/vwing";
static const char s_str_craft_t16[] = "pl_crafts/t16";

CsScript *Cutscene_LoadScript(u8 level, u8 type) {
    char name[0x20];
    CsScript *script;
    u32 i;

    sprintf(name, (char *)s_str_cuts_fmt, level, F5_PTR_GET(k_CsScriptSuffixes[type], const char));
    script = Data_LoadResourceEx(name, 0x10);
    Cutscene_LoadCraftModel(script, g_GameInfo.craft);
    g_CsEventIdx = 0;
    if (level == 0x13 && (g_GameInfo.progressFlags[0] & 2)) {
        __builtin_memcpy(script->objects[32].model.words, (char *)s_str_craft_vwing, 16);
        __builtin_memcpy(script->objects[35].model.words, (char *)s_str_craft_vwing, 16);
    }
    F5_PTR_SET(g_CsObjects, CsSlot, heap_alloc(script->numObjects * sizeof(CsSlot), 0x10));
    mem_fill_byte_fast(F5_PTR_GET(g_CsObjects, CsSlot), 0, script->numObjects * sizeof(CsSlot));
    for (i = 0; i < script->numObjects; i++) {
        s32 k;

        F5_PTR_GET(g_CsObjects, CsSlot)[i].hidden = 0;
        F5_PTR_GET(g_CsObjects, CsSlot)[i].animSpeed = 5.0f;
        F5_PTR_GET(g_CsObjects, CsSlot)[i].emitters = 0xFFFF;
        hal_MtxIdentity(&F5_PTR_GET(g_CsObjects, CsSlot)[i].world);
        k = strlen(script->objects[i].model.bytes) - 1;
        F5_PTR_GET(g_CsObjects, CsSlot)[i].nameEnd = k;
        if (string_compare_strlen_bound(script->objects[i].model.bytes, (char *)s_str_craft_t16) != 0 &&
            (u32)(script->objects[i].model.bytes[k] - '0') < 10) {
            do {
                k--;
            } while ((u32)(script->objects[i].model.bytes[k] - '0') < 10 ||
                     script->objects[i].model.bytes[k] == '_');
            F5_PTR_GET(g_CsObjects, CsSlot)[i].nameEnd = k;
        }
    }
    Cutscene_UpdateExtraObjects(script);
    Cutscene_CreateCrafts(script, level, 0);
    fb_reinit_then_dc0_lock_sequence();
    Cutscene_CreateCrafts(script, level, 1);
    if (level != 0xA) {
        TileTexCache_Init(0x5DC0);
    }
    Cutscene_ResetState(script);
    for (i = 0; i < 4; i++) {
        g_CsSeqIds[i] = -1;
        g_CsFxIds[i] = -1;
    }
    return script;
}

static inline u16 Cutscene_FindKeyframe(const CsKey *a, f32 *out, f32 t) {
    u16 i = 0;
    while (a[i].time <= t) {
        i++;
    }
    if (i != 0) {
        i--;
    }
    *out = (t - a[i].time) * a[i].slope + a[i].val;
    return i;
}

void Cutscene_PlaceObject(const CsKey *a, f32 *out, f32 t, f32 c, u8 d) {
    u16 idxs[4];
    f32 v[4];
    f32 u[4];
    f32 w[4];
    f32 k[4];
    s32 idx;
    u16 j;
    f32 dt;

    idx = (s32)(t * ((f32)F5_PTR_GET(g_CsScript, CsScript)->numFrames / c));
    k[0] = (f32)(idx - 1) / ((f32)F5_PTR_GET(g_CsScript, CsScript)->numFrames / c);
    k[1] = (f32)idx / ((f32)F5_PTR_GET(g_CsScript, CsScript)->numFrames / c);
    k[2] = (f32)(idx + 1) / ((f32)F5_PTR_GET(g_CsScript, CsScript)->numFrames / c);
    k[3] = (f32)(idx + 2) / ((f32)F5_PTR_GET(g_CsScript, CsScript)->numFrames / c);
    if (k[0] < 0.0f || k[2] > 1.0f || k[3] > 1.0f || (g_CsLinearKeys != 0 && d == 0)) {
        Cutscene_FindKeyframe(a, out, t);
        return;
    }
    for (j = 0; j < 4; j++) {
        idxs[j] = Cutscene_FindKeyframe(a, &v[j], k[j]);
    }
    dt = k[2] - k[1];
    if (dt < 5.0e-5f) {
        dt = 5.0e-5f;
    }
    u[1] = (t - k[1]) / dt;
    u[2] = u[1] * u[1];
    u[3] = u[2] * u[1];
    w[0] = (u[3] * -0.5f) + u[2] + (u[1] * -0.5f);
    w[1] = (u[3] * 1.5f) + (u[2] * -2.5f) + 1.0f;
    w[2] = (u[3] * -1.5f) + (u[2] + u[2]) + (u[1] * 0.5f);
    w[3] = (u[3] * 0.5f) + (u[2] * -0.5f);
    *out = (w[0] * v[0]) + (w[1] * v[1]) + (w[2] * v[2]) + (w[3] * v[3]);
}

static const char s_str_backdrop_big_cor[] = "big_cor";
static const char s_str_model_atst[] = "imp_stuff/atst";
static const char s_str_model_atat[] = "imp_stuff/atat";
static const char s_str_model_wrld_dvfx[] = "imp_stuff/wrld_dvfx";
static const char s_str_backdrop_nin[] = "nin";
static const char s_str_backdrop_f5[] = "f5";
static const char s_str_backdrop_factor[] = "factor";

void FloatBits(s32 level, s32 unused1) {
    hob_model_init();
    g_WorldFogBase = 0.9f;
    g_WorldFogScale = 5.0f;
    tex_alt_state_flag_set(1);
    World_Init(k_CsMaxTiles[level]);
    World_SetDetail(16.0f, 24.0f);
    World_SetViewAspect(1.4117647f);
    world_node_id = actor_create(&World_Handler, 0, 4, 0x64);
    switch (level) {
    case LEVEL_NONNAH:
        g_WorldFogBase = 0.3f;
        break;
    case LEVEL_CORELLIA:
        if (g_MedalCutscene != 0) {
            g_WorldFogColor[0] = 0;
            g_WorldFogColor[1] = 0;
            g_WorldFogColor[2] = 0;
            F5_PTR_SET(g_CsLogoBackdrop, Backdrop, Cutscene_CreateBackdrop((char *)s_str_backdrop_big_cor, 0x40, 0x20, 0));
            ui_layer_list_insert_sorted(F5_PTR_GET(g_CsLayerPool, void), Cutscene_GetBackdropLayer(F5_PTR_GET(g_CsLogoBackdrop, Backdrop)), 0x14);
            Cutscene_InitFire();
        }
        break;
    case LEVEL_CONSTRUCTION_YARDS:
        hob_model_load((char *)s_str_model_atst, 0, 1, 0);
        hob_model_load((char *)s_str_model_atat, 0, 1, 0);
        break;
    case LEVEL_CALAMARI:
        hob_model_load((char *)s_str_model_wrld_dvfx, 0, 0, 0);
        break;
    case LEVEL_TEST:
        World_SetViewAspect(1.0f);
        g_WorldFogColor[0] = 0xFF;
        g_WorldFogColor[1] = 0xFF;
        g_WorldFogColor[2] = 0xFF;
        F5_PTR_SET(g_CsFactorBackdrop, Backdrop, Cutscene_CreateBackdrop((char *)s_str_backdrop_nin, 0x40, 0x40, 0));
        F5_PTR_SET(g_CsFactor5Backdrop, Backdrop, Cutscene_CreateBackdrop((char *)s_str_backdrop_f5, 0x40, 0x20, 0));
        F5_PTR_SET(g_CsNintendoBackdrop, Backdrop, Cutscene_CreateBackdrop((char *)s_str_backdrop_factor, 0x80, 0x20, 1));
        ui_layer_list_insert_sorted(F5_PTR_GET(g_CsLayerPool, void), Cutscene_GetBackdropLayer(F5_PTR_GET(g_CsFactorBackdrop, Backdrop)), 0x14);
        ui_layer_list_insert_sorted(F5_PTR_GET(g_CsLayerPool, void), Cutscene_GetBackdropLayer(F5_PTR_GET(g_CsFactor5Backdrop, Backdrop)), 0x16);
        ui_layer_list_insert_sorted(F5_PTR_GET(g_CsLayerPool, void), Cutscene_GetBackdropLayer(F5_PTR_GET(g_CsNintendoBackdrop, Backdrop)), 0x14);
        g_WorldFogBase = 0.975f;
        g_WorldFogScale = 5.0f;
        break;
    }
    weapons_init();
    TexAnim_Init(0x10);
    shadow_tex_table_init();
    particles_init();
    Speech_Init(0, g_SpeechVolume);
}

void Cutscene_InitNodeMatrices(HalView *view, void *m) {
    u8 i;
    ModelNode *node;
    HalObject *obj;

    F5_PTR_SET(view->root, void, NULL);
    for (i = 0; i < 4; i++) {
        F5_PTR_SET(g_CsDrawLists[i], ModelNode, NULL);
    }
    F5_PTR_SET(g_CsDraw.view, HalView, view);
    F5_PTR_SET(g_CsDraw.drawList[0], void, &g_CsDrawLists[0]);
    F5_PTR_SET(g_CsDraw.drawList[1], void, &g_CsDrawLists[1]);
    F5_PTR_SET(g_CsDraw.drawList[2], void, &g_CsDrawLists[2]);
    F5_PTR_SET(g_CsDraw.drawList[3], void, &g_CsDrawLists[3]);
    F5_PTR_SET(g_CsDraw.clear, void, &g_CsClear);
    F5_PTR_SET(g_CsDraw.overlay, ModelInst, (ModelInst *)&g_CsOverlayObj);
    g_CsClear.count = 0;
    F5_PTR_SET(g_CsClear.rects, void, g_CsClearRects);
    matrix_scatter_copy_orthonormalize(&g_CsDraw.camPos, m);
    node = &g_CsOverlayNode;
    F5_PTR_SET(node->child, struct ModelNode, NULL);
    F5_PTR_SET(node->parent, struct ModelNode, NULL);
    F5_PTR_SET(node->prev, struct ModelNode, NULL);
    F5_PTR_SET(node->next, struct ModelNode, NULL);
    node->nodeFlags = 0;
    F5_PTR_SET(node->objects, void, &g_CsOverlayObj);
    cast_walk_rec_init_triple(node->local, g_CsDraw.camPos.x, g_CsDraw.camPos.y, g_CsDraw.camPos.z);
    obj = &g_CsOverlayObj;
    F5_PTR_SET(obj->source, void, NULL);
    F5_PTR_SET(obj->prev, void, NULL);
    F5_PTR_SET(obj->next, void, NULL);
    obj->flags = 0x49000000;
    F5_PTR_SET(obj->lights, void, NULL);
    obj->numNormals = 0;
    obj->numVerts = 0;
    F5_PTR_SET(obj->prims, HalMesh, NULL);
    node_pending_pair_clear(obj);
}

void Cutscene_SendDrawMessages(HalView *view, u8 unused1) {
    actor_send_msg(g_ObjListIds[3], 4, &g_CsDraw);
    actor_send_msg(g_ObjListIds[4], 4, &g_CsDraw);
    actor_send_msg(g_ObjListIds[6], 4, &g_CsDraw);
    actor_send_msg(g_ObjListIds[8], 4, &g_CsDraw);
    actor_send_msg(g_ObjListIds[10], 4, &g_CsDraw);
    actor_send_msg(g_ObjListIds[7], 4, &g_CsDraw);
    actor_send_msg(world_node_id, 4, &g_CsDraw);
    do {
        F5_PTR_SET(g_CsOverlayNode.next, struct ModelNode, F5_PTR_GET(view->root, ModelNode));
        if (F5_PTR_GET(g_CsOverlayNode.next, ModelNode) != NULL) {
            F5_PTR_SET(F5_PTR_GET(g_CsOverlayNode.next, ModelNode)->prev, struct ModelNode, &g_CsOverlayNode);
        }
        F5_PTR_SET(g_CsOverlayNode.prev, struct ModelNode, NULL);
        F5_PTR_SET(view->root, void, &g_CsOverlayNode);
    } while (0);
}

void Cutscene_RenderView(HalView *v, u8 flag) {
    ModelNode *savedList;

    if (g_CsBlankFrames > 0) {
        color_rgb_bytes_store(0, 0, 0);
        dl_ushort_table_ptr_set(NULL);
        Model_InitSystem(1);
        F5_PTR_SET(v->root, void, NULL);
        F5_PTR_SET(v->bitmaps, void, NULL);
        F5_PTR_SET(v->backBitmaps, void, NULL);
        Subtitles_Draw(v);
        dl_segment_begin(v);
        g_CsBlankFrames--;
        return;
    }
    if (flag != 0x13) {
        if (flag == 10) {
            Model_InitSystem(0);
        } else if (g_CsClear.count == 0) {
            Model_InitSystem(0);
        } else {
            dl_ushort_table_ptr_set(&g_CsClear);
            Model_InitSystem(1);
        }
    } else {
        Model_InitSystem(1);
    }
    savedList = F5_PTR_GET(v->root, ModelNode);
    F5_PTR_SET(v->root, void, F5_PTR_GET(g_CsDrawLists[0], ModelNode));
    F5_PTR_SET(v->bitmaps, void, NULL);
    F5_PTR_SET(v->backBitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_CsLayerPool, void)));
    color_rgb_bytes_store(g_WorldFogColor[0], g_WorldFogColor[1], g_WorldFogColor[2]);
    dl_segment_begin(v);
    frame_counter_reset();
    Model_InitSystem(0);
    F5_PTR_SET(v->backBitmaps, void, NULL);
    F5_PTR_SET(v->root, void, F5_PTR_GET(g_CsDrawLists[1], ModelNode));
    if (g_CsSkipListHead != 0) {
        F5_PTR_SET(v->root, void, F5_PTR_GET(F5_PTR_GET(v->root, ModelNode)->next, struct ModelNode));
    }
    dl_segment_begin(v);
    frame_counter_reset();
    F5_PTR_SET(v->root, void, savedList);
    F5_PTR_SET(v->bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_CsFadePool, void)));
    Subtitles_Draw(v);
    dl_segment_begin(v);
    if (F5_PTR_GET(g_CsYWingInst[0], ModelInst) != NULL && g_CsShowYWing != 0) {
        f32 saveA;
        f32 saveB;
        ModelInst *ywing;

        frame_counter_reset();
        dl_segment_begin(v);
        saveA = v->zNear;
        saveB = v->zFar;
        v->zNear = 0.1171875f;
        v->zFar = 27.34375f;
        Model_InitSystem(1);
        dl_append_rect_arg_a_set(0);
        dl_append_rect_arg_b_set(1);
        dl_ushort_table_ptr_set(NULL);
        F5_PTR_SET(v->root, void, NULL);
        ywing = F5_PTR_GET(g_CsYWingInst[0], ModelInst);
        do {
            F5_PTR_SET(ywing->drawNext, void, F5_PTR_GET(v->root, ModelNode));
            if (F5_PTR_GET(ywing->drawNext, ModelNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(ywing->drawNext, ModelNode)->prev, struct ModelNode, (ModelNode *)&ywing->drawNext);
            }
            F5_PTR_SET(ywing->drawPrev, void, NULL);
            F5_PTR_SET(v->root, void, &ywing->drawNext);
        } while (0);
        dl_segment_begin(v);
        dl_append_rect_arg_a_set(1);
        Model_InitSystem(0);
        v->zNear = saveA;
        v->zFar = saveB;
    }
}

void *Cutscene_CreateInstance(HalView *view, CsScript *script, u8 camIdx, void *camMtx, f32 time) {
    Vec3 target;
    f32 rotMtx[4];
    f32 bank;
    f32 aspect;

    Cutscene_PlaceObject(&script->keys[script->cameras[camIdx].fov], &view->fovDeg, time, 8.0f, 1);
    Cutscene_PlaceObject(&script->keys[script->cameras[camIdx].pos[0]], &g_CsCamPos.x, time, 8.0f, 0);
    Cutscene_PlaceObject(&script->keys[script->cameras[camIdx].pos[1]], &g_CsCamPos.y, time, 8.0f, 0);
    Cutscene_PlaceObject(&script->keys[script->cameras[camIdx].pos[2]], &g_CsCamPos.z, time, 8.0f, 0);
    Cutscene_PlaceObject(&script->keys[script->cameras[camIdx].angle], &bank, time, 2.5f, 1);
    Cutscene_PlaceObject(&script->keys[script->cameras[camIdx].axis[0]], &target.x, time, 2.5f, 1);
    Cutscene_PlaceObject(&script->keys[script->cameras[camIdx].axis[1]], &target.y, time, 2.5f, 1);
    Cutscene_PlaceObject(&script->keys[script->cameras[camIdx].axis[2]], &target.z, time, 2.5f, 1);
    aspect = (f32)g_CsPicHeight / (f32)g_CsFullHeight;
    g_CsCamPos.x *= 0.25f;
    g_CsCamPos.y *= 0.25f;
    g_CsCamPos.z *= 0.25f;
    hal_MtxSetScale(camMtx, aspect, aspect, 1.0f);
    drive_trig_pair_step(rotMtx, &target, bank);
    quat_to_matrix_convert_b(camMtx, rotMtx);
    vec3_add_inplace(camMtx, g_CsCamPos.x, g_CsCamPos.y, g_CsCamPos.z);
    F5_PTR_SET(g_ViewCamera, CsCamObj, &g_CsCamObj);
    g_CsCamObj.pos = g_CsCamPos;
    hal_MtxInverse(view->matrix, camMtx);
    Cutscene_UpdateYWing(&g_CsCamPos, rotMtx);
    return &g_CsCamPos;
}

static const char s_str_prefix_lod[] = "l_";

Vec3 *Cutscene_AttachObject(CsScript *script, u8 id, void *m, f32 t) {
    f32 axis[3];
    f32 pivot[3];
    f32 q[4];
    f32 scale;
    f32 angle;
    CsObjectTrack *rec = &script->objects[id];

    if (rec->model.bytes[0x1F] & 0x40) {
        Cutscene_PlaceObject(&script->keys[rec->pos[0].track], &g_CsAttachPos.x, t, 6.0f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pos[1].track], &g_CsAttachPos.y, t, 6.0f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pos[2].track], &g_CsAttachPos.z, t, 6.0f, 0);
        Cutscene_PlaceObject(&script->keys[rec->scale.track], &scale, t, 6.0f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pivot[0].track], &pivot[0], t, 3.5f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pivot[1].track], &pivot[1], t, 3.5f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pivot[2].track], &pivot[2], t, 3.5f, 0);
        Cutscene_PlaceObject(&script->keys[rec->axis[0].track], &axis[0], t, 3.5f, 1);
        Cutscene_PlaceObject(&script->keys[rec->axis[1].track], &axis[1], t, 3.5f, 1);
        Cutscene_PlaceObject(&script->keys[rec->axis[2].track], &axis[2], t, 3.5f, 1);
        Cutscene_PlaceObject(&script->keys[rec->angle.track], &angle, t, 3.5f, 1);
    } else {
        float _htf0;
        g_CsAttachPos.x = rec->pos[0].value;
        _htf0 = rec->pos[1].value;
        g_CsAttachPos.y = _htf0;
        g_CsAttachPos.z = rec->pos[2].value;
        do { scale = rec->scale.value; } while (0);
        pivot[0] = rec->pivot[0].value;
        do { pivot[1] = rec->pivot[1].value; pivot[2] = rec->pivot[2].value; } while (0);
        axis[0] = rec->axis[0].value;
        axis[1] = rec->axis[1].value;
        axis[2] = rec->axis[2].value;
        angle = rec->angle.value;
    }
    g_CsAttachPos.x *= 0.25f;
    g_CsAttachPos.y *= 0.25f;
    g_CsAttachPos.z *= 0.25f;
    pivot[0] *= 0.25f;
    pivot[1] *= 0.25f;
    pivot[2] *= 0.25f;
    if (rec->model.bytes[0x1F] & 0x80) {
        if (!Cutscene_BytesDiffer(rec->model.bytes, (const u8 *)s_str_prefix_lod, 2)) {
            scale = g_CsCraftTable[F5_PTR_GET(g_CsObjects, CsSlot)[id].craft].scale;
        } else {
            f32 craftScale = g_CsCraftTable[F5_PTR_GET(g_CsObjects, CsSlot)[id].craft].scale;
            scale *= 0.22222222f;
            if (craftScale != 0.0f) {
                scale *= craftScale;
            }
        }
    } else {
        scale = 1.0f;
    }
    F5_PTR_GET(g_CsObjects, CsSlot)[id].scale = scale;
    cast_walk_rec_init_triple(m, -pivot[0], -pivot[1], -pivot[2]);
    if (F5_PTR_GET(g_CsObjects, CsSlot)[id].craft == 0x1A) {
        rot_matrix_angle_neg_call(m, 180.0f);
    } else if (F5_PTR_GET(g_CsObjects, CsSlot)[id].craft == 0x1B) {
        rot_matrix_angle_neg_call(m, 180.0f);
    }
    drive_trig_pair_step(q, (Vec3 *)axis, angle);
    quat_to_matrix_convert_b(m, q);
    matrix_scale_mul(m, scale, scale, scale);
    if (F5_PTR_GET(g_CsObjects, CsSlot)[id].craft == 0x1B) {
        matrix_scale_mul(m, g_CsScaleExtra, g_CsScaleExtra, g_CsScaleExtra);
    }
    vec3_add_inplace(m, pivot[0] + g_CsAttachPos.x, pivot[1] + g_CsAttachPos.y, pivot[2] + g_CsAttachPos.z);
    return &g_CsAttachPos;
}

static __inline__ u8 bytes_differ(const u8 *a, const u8 *b, u32 len) {
    u16 i;

    for (i = 0; i < len; i++) {
        if (a[i] != b[i]) {
            return 1;
        }
    }
    return 0;
}

static const char s_str_table_sentinel[] = "***";
static const char s_str_craft_rmobil[] = "pl_crafts/rmobil";

void Cutscene_CreateCrafts(CsScript *script, u8 level, u8 pass) {
    u8 path[0x40];
    u8 name[0x40];
    u8 loaded[60][0x20];
    u8 nloaded = 0;
    s16 i;

    for (i = 0; i < 0x20; i++) {
        F5_PTR_SET(g_CsAnimData[i], void, NULL);
    }
    for (i = 0; i < script->numObjects; i++) {
        s16 k;
        s16 j;
        u8 lod_index;

        if (!(script->objects[i].model.bytes[0x1F] & 0x80)) {
            continue;
        }
        name_table_entry_walk(path, script->objects[i].model.name);
        path[F5_PTR_GET(g_CsObjects, CsSlot)[i].nameEnd + 1] = 0;
        k = strlen(path) - 1;
        for (; k >= 0; k--) {
            if (path[k] == '/') {
                k++;
                break;
            }
        }
        if (k < 0) {
            k = 0;
        }
        if (!bytes_differ((const u8 *)&path[k], (const u8 *)(char *)s_str_prefix_lod, 2)) {
            k += 2;
        }
        name_table_entry_walk(name, path);
        for (j = k; (u32)j < (u32)strlen(&name[k]); j++) {
            if ((u8)(name[j] - 'A') < 26) {
                name[j] |= 0x20;
            }
            j++;
        }
        lod_index = 0;
        while (string_compare_strlen_bound(g_CsCraftTable[lod_index].name, (char *)s_str_table_sentinel) != 0) {
            if (string_compare_strlen_bound(&name[k], g_CsCraftTable[lod_index].name) == 0) {
                break;
            }
            lod_index++;
        }
        if (bytes_differ((const u8 *)path, (const u8 *)(char *)s_str_prefix_lod, 2)) {
            u8 found = 0;
            const void *pkg = (strlen(g_CsCraftTable[lod_index].package) != 0) ? (const void *)g_CsCraftTable[lod_index].package : (const void *)path;
            u8 q;

            if (level == 0x13 && (g_GameProgressFlags & 2) && string_compare_strlen_bound(pkg, (char *)s_str_craft_vwing) == 0) {
                pkg = (char *)s_str_craft_rmobil;
            }
            for (q = 0; q < nloaded; q++) {
                if (string_compare_strlen_bound(loaded[q], pkg) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found && pass == 0) {
                hob_model_load(pkg, NULL, (g_CsCraftTable[lod_index].flags & 0x40) != 0,
                              (g_CsCraftTable[lod_index].flags & 0x20) ? 0x10000 : 0);
                name_table_entry_walk(loaded[nloaded], pkg);
                nloaded++;
            }
        }
        if (pass == 0) {
            continue;
        }
        F5_PTR_GET(g_CsObjects, CsSlot)[i].craft = lod_index;
        F5_PTR_GET(g_CsObjects, CsSlot)[i].flags = (u8)g_CsCraftTable[lod_index].flags;
        if (F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 0x10) {
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].simpleInstance, ModelInst, hob_inst_create_cloned_mesh(&name[k]));
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst, F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].simpleInstance, ModelInst));
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->def, ModelDef)->root, ModelNode)->objects, HalObject)->flags &= ~8;
            F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].simpleInstance, ModelInst)->nodeFlags &= ~8;
        } else {
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst, hob_inst_create(&name[k]));
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].simpleInstance, ModelInst, NULL);
            if (F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 0x20) {
                if (!(F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 0x40)) {
                    Model_SetDrawFlags(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst), NULL, 0x10000, 0);
                }
            }
            Sfx_AttachCraftGlows(F5_PTR_GET(g_CsObjects, CsSlot)[i].glows, F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst));
        }
        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->lodDist, void, g_CsCraftTable[lod_index].lodDist);
        F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].craftFX, void, NULL);
        if (F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 1) {
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].craftFX, void, Glow_Create(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)));
        }
        if (F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 4) {
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].shadow, Shadow, shadow_mesh_alloc(g_CsShadowTable[lod_index].width,
                                                      g_CsShadowTable[lod_index].length,
                                                      g_CsShadowTable[lod_index].material));
            F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].shadow, Shadow)->fadeHeight = 7.0f;
            F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].shadow, Shadow)->heightShift = 0.2f;
        }
        F5_PTR_GET(g_CsObjects, CsSlot)[i].anim = 0xFFFF;
        if (g_CsCraftTable[lod_index].animFile[0] != 0) {
            if (F5_PTR_GET(g_CsAnimData[lod_index], void) == NULL) {
                F5_PTR_SET(g_CsAnimData[lod_index], void, Data_LoadResourceEx(g_CsCraftTable[lod_index].animFile, 0x10));
                asys_Relocate(F5_PTR_GET(g_CsAnimData[lod_index], void));
            }
            F5_PTR_GET(g_CsObjects, CsSlot)[i].anim = asys_Create(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->rootNode, void), F5_PTR_GET(g_CsAnimData[lod_index], void));
            F5_PTR_GET(g_CsObjects, CsSlot)[i].animTrack = asys_EnableTrack(F5_PTR_GET(g_CsObjects, CsSlot)[i].anim, 0);
            asys_SetLength(F5_PTR_GET(g_CsObjects, CsSlot)[i].anim, 1.0f);
        }
        if ((F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 8) && !(g_GameInfoFlags & 1)) {
            Model_SetDrawFlags(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst), NULL, 0x20000000, 0);
            Particle_UncacheModel(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst));
        }
        if (F5_PTR_GET(g_CsObjects, CsSlot)[i].craft == 0xE) {
            Devastator_SplitDebris(NULL, F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst));
        }
    }
}

static inline void link_node(ModelNode *node, ModelNode *parent) {
    ModelNode *cur;
    F5_PTR_SET(node->parent, struct ModelNode, parent);
    cur = F5_PTR_GET(parent->child, ModelNode);
    if (cur == NULL) {
        F5_PTR_SET(parent->child, struct ModelNode, node);
        F5_PTR_SET(node->prev, struct ModelNode, NULL);
        F5_PTR_SET(node->next, struct ModelNode, NULL);
    } else {
        while (F5_PTR_GET(cur->next, struct ModelNode) != NULL) {
            cur = F5_PTR_GET(cur->next, struct ModelNode);
        }
        F5_PTR_SET(cur->next, struct ModelNode, node);
        F5_PTR_SET(node->prev, struct ModelNode, cur);
    }
}

static inline void unlink_node(F5_PTR_CELL(void) *root, ModelNode *node) {
    ModelNode *cur = F5_PTR_GET(*root, ModelNode);
    if (cur == node) {
        F5_PTR_SET(*root, void, F5_PTR_GET(node->next, struct ModelNode));
        return;
    }
    while (cur != NULL) {
        if (cur == node) {
            if (F5_PTR_GET(cur->prev, struct ModelNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(cur->prev, struct ModelNode)->next, struct ModelNode, F5_PTR_GET(cur->next, struct ModelNode));
            }
            if (F5_PTR_GET(cur->next, struct ModelNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(cur->next, struct ModelNode)->prev, struct ModelNode, F5_PTR_GET(cur->prev, struct ModelNode));
            }
            return;
        }
        cur = F5_PTR_GET(cur->next, struct ModelNode);
    }
    if (F5_PTR_GET(F5_PTR_GET(node->parent, struct ModelNode)->child, ModelNode) == node) {
        F5_PTR_SET(F5_PTR_GET(node->parent, struct ModelNode)->child, struct ModelNode, F5_PTR_GET(node->next, struct ModelNode));
        return;
    }
    cur = F5_PTR_GET(F5_PTR_GET(node->parent, struct ModelNode)->child, ModelNode);
    while (cur != NULL) {
        if (cur == node) {
            if (F5_PTR_GET(cur->prev, struct ModelNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(cur->prev, struct ModelNode)->next, struct ModelNode, F5_PTR_GET(cur->next, struct ModelNode));
            }
            if (F5_PTR_GET(cur->next, struct ModelNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(cur->next, struct ModelNode)->prev, struct ModelNode, F5_PTR_GET(cur->prev, struct ModelNode));
            }
            return;
        }
        cur = F5_PTR_GET(cur->next, struct ModelNode);
    }
}

void Cutscene_UpdateTracks(HalView *view, CsScript *script, f32 dt, f32 glowDt) {
    u32 i;
    f32 frame[12];
    s32 depth;

    for (i = 0; i < script->numObjects; i++) {
        u8 f = script->objects[i].model.bytes[0x1F] & 0x80;
        if (f == 0x80) {
            Cutscene_AttachObject(script, (u8)i, F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->local, dt);
        } else {
            Cutscene_AttachObject(script, (u8)i, F5_PTR_GET(g_CsObjects, CsSlot)[i].node.local, dt);
        }
    }
    Cutscene_UpdateTimers(script);
    if (((u32)view << 1) & 1U) { F5_PTR_SET(view->root, void, F5_PTR(void, F5_PTR_ADDR(F5_PTR_GET(view->root, void)) ^ F5_PTR_ADDR(view))); }
    for (i = 0; i < script->numObjects; i++) {
        ModelInst *inst = F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst);
        if (inst != NULL) {
            F5_PTR_SET(inst->drawPrev, void, NULL);
            F5_PTR_SET(inst->drawNext, void, NULL);
            F5_PTR_SET(inst->rootParent, ModelNode, NULL);
        } else {
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].node.child, struct ModelNode, NULL);
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].node.prev, struct ModelNode, NULL);
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].node.next, struct ModelNode, NULL);
            F5_PTR_SET(F5_PTR_GET(g_CsObjects, CsSlot)[i].node.parent, struct ModelNode, NULL);
        }
    }
    for (i = 0; i < script->numObjects; i++) {
        u8 rec = script->objects[i].model.bytes[0x1F];
        if (rec & 0x80) {
            if ((rec & 0x3F) == 0x3F) {
                ModelNode *n = (ModelNode *)&F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->drawNext;
                ModelNode *oldRoot = F5_PTR_GET(view->root, ModelNode);
                F5_PTR_SET(n->next, struct ModelNode, oldRoot);
                if (oldRoot != NULL) {
                    F5_PTR_SET(F5_PTR_GET(((ModelNode *)&F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->drawNext)->next, struct ModelNode)->prev, struct ModelNode, (ModelNode *)&F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->drawNext);
                }
                F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->drawPrev, void, NULL);
                F5_PTR_SET(view->root, void, &F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->drawNext);
            } else {
                link_node((ModelNode *)&F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->drawNext, &F5_PTR_GET(g_CsObjects, CsSlot)[rec & 0x3F].node);
            }
            if ((F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 4) && F5_PTR_GET(g_CsObjects, CsSlot)[i].hidden == 0) {
                matrix_scatter_copy_orthonormalize(frame, &F5_PTR_GET(g_CsObjects, CsSlot)[i].world);
                frame[0] += g_CsShadowTable[F5_PTR_GET(g_CsObjects, CsSlot)[i].craft].offsetX;
                frame[2] += g_CsShadowTable[F5_PTR_GET(g_CsObjects, CsSlot)[i].craft].offsetZ;
                shadow_mesh_submit(g_CsDrawListSecond, view, frame, F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].shadow, void));
            }
        } else {
            if ((rec & 0x3F) == 0x3F) {
                ModelNode *n = &F5_PTR(CsSlot, (u32)(i * sizeof(CsSlot)) + F5_PTR_ADDR(F5_PTR_GET(g_CsObjects, CsSlot)))->node;
                F5_PTR_SET(n->next, struct ModelNode, F5_PTR_GET(view->root, ModelNode));
                if (F5_PTR_GET(n->next, struct ModelNode) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(n->next, struct ModelNode)->prev, struct ModelNode, n);
                }
                {
                    ModelNode *n2 = &F5_PTR(CsSlot, (u32)(i * sizeof(CsSlot)) + F5_PTR_ADDR(F5_PTR_GET(g_CsObjects, CsSlot)))->node;
                    F5_PTR_SET(n2->prev, struct ModelNode, NULL);
                    F5_PTR_SET(view->root, void, n2);
                }
            } else {
                link_node(&F5_PTR_GET(g_CsObjects, CsSlot)[i].node, &F5_PTR_GET(g_CsObjects, CsSlot)[rec & 0x3F].node);
            }
        }
    }
    for (i = 0; i < script->numObjects; i++) {
        if (script->objects[i].model.bytes[0x1F] & 0x80) {
            CsSlot *sl = F5_PTR(CsSlot, (u32)(i * sizeof(CsSlot)) + F5_PTR_ADDR(F5_PTR_GET(g_CsObjects, CsSlot)));
            if (!frustum_sphere_test(view, view->matrix, &sl->pos,
                               F5_PTR_GET(F5_PTR_GET(sl->instance, ModelInst)->def, ModelDef)->boundRadius * sl->scale, &depth) ||
                F5_PTR_GET(g_CsObjects, CsSlot)[i].hidden != 0) {
                unlink_node(&view->root, (ModelNode *)&F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->drawNext);
            } else {
                if (F5_PTR_GET(g_CsObjects, CsSlot)[i].anim != 0xFFFF) {
                    asys_SetTime(F5_PTR_GET(g_CsObjects, CsSlot)[i].anim, float_fmod_wrap(dt * F5_PTR_GET(g_CsObjects, CsSlot)[i].animSpeed, 1.0f));
                    asys_Apply(F5_PTR_GET(g_CsObjects, CsSlot)[i].anim);
                }
                if (F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 1) {
                    Glow_Draw(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].craftFX, void), F5_PTR_GET(g_CsLastInst, void), 6.0f);
                }
                if (F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].simpleInstance, ModelInst) == NULL) {
                    u8 *glows = F5_PTR_GET(g_CsObjects, CsSlot)[i].glows;
                    if (*glows != 0xFF) {
                        Sfx_AnimateGlows(glows, F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst), glowDt);
                        model_flares_submit(F5_PTR_GET(g_CsObjects, CsSlot)[i].glows, F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst), &g_CsDraw);
                    }
                }
            }
        }
    }
}

static const Vec3 s_vec_unit_up = {0.0f, 1.0f, 0.0f};
static const Color4 s_color_white_half_alpha = {0xFF, 0xFF, 0xFF, 0x80};
static const char s_str_gun_a[] = "a";
static const char s_str_gun_b[] = "b";
static const char s_str_gun_ab[] = "a_b";
static const char s_str_gun_cd[] = "c_d";
#ifdef PC_PORT
static const GunNames s_gun_locator_names = {{0, 0, 0, 0}};
#else
static const GunNames s_gun_locator_names = {{s_str_gun_a, s_str_gun_b, s_str_gun_ab, s_str_gun_cd}};
#endif
static const Vec3 s_vec_unit_scale = {1.0f, 1.0f, 1.0f};

u8 Cutscene_ProcessEvent(CsScript *script, u32 id, u8 a, f32 b, u8 c) {
    Vec3 up;
    CsFlashColor color;
    Vec3 dir;
    Vec3 vel;
    GunNames names;
    Vec3 params;
    f32 frame[12];
    u8 result;
    u32 k;

    up = s_vec_unit_up;
    color.rgba = s_color_white_half_alpha;
    result = a;

    while (g_CsEventIdx < 200) {
        CsEvent *ev;
        if (id < script->events[g_CsEventIdx].frame) {
            break;
        }
        ev = &script->events[g_CsEventIdx];
        switch (ev->kind) {
        case CSEV_SPEECH:
            if (c == 0) {
                Speech_Queue(ev->arg[0], (ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1], 0.0f, 3);
            }
            break;
        case CSEV_SET_CAMERA:
            result = (u8)ev->arg[0];
            g_CsBlankFrames = 3;
            break;
        case CSEV_SFX_START:
            if (c == 0) {
                ev->arg[3] &= 3;
                g_CsFxIds[ev->arg[3]] = sndFXStart(
                    k_CsFxIdTable[ev->arg[0]],
                    (ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1],
                    (ev->arg[2] == 0) ? 0x40 : (u8)ev->arg[2]
                );
            }
            break;
        case CSEV_EFFECT: {
            f32 scale = (ev->arg[1] == 0) ? 1.0f : ((f32)ev->arg[1] / 500.0f);
            switch (ev->arg[2]) {
            case CSFX_EXPLOSION:
                ion_spark_spawn(&F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].pos, scale);
                Shockwave_Spawn(&F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].pos);
                break;
            case CSFX_SPARK_ARC:
                spark_arc_actor_spawn(&F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].pos, 0xFFFF, scale, 0);
                break;
            case CSFX_SHOCKWAVES:
                shockwave_spawn(0, &F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].pos, &up, &color, 0.5f, scale, 1.5f, 0.7f);
                scale *= 0.9f;
                shockwave_spawn(0, &F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].pos, &up, &color, 0.5f, scale, 1.5f, 1.4f);
                scale *= 0.9f;
                shockwave_spawn(0, &F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].pos, &up, &color, 0.5f, scale, 1.5f, 2.1f);
                break;
            case CSFX_DEBRIS: {
                for (k = 0; k < 8; k++) {
                    f32 spin, life;
                    random_cone_dir(&dir, &vel, 1.0f, 0xF, 0x4B, k * 0x2D);
                    vec3_scale_random_range(&vel, 0.3f, 0.8f);
                    spin = (((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f) + 14.0f;
                    life = (((f32)(Rand_Next() & 0x7F) - 64.0f) / 256.0f) + 0.7f;
                    Sfx_SpawnDebris(&F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].pos, &vel, spin, life, 0.8f);
                }
                break;
            }
            case CSFX_WATER_SPLASH:
                water_splash_spawn(&F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].pos, scale / 10.0f, scale, scale / 10.0f, scale, 1.0f);
                break;
            }
            break;
        }
        case CSEV_HIDE_OBJECT:
            F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].hidden = 1;
            if (ev->arg[0] < script->numObjects) {
                Cutscene_SendListMessage((u8)ev->arg[0]);
            }
            break;
        case CSEV_SHOW_OBJECT:
            F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].hidden = 0;
            break;
        case CSEV_MUSIC_START:
            ev->arg[2] &= 3;
            if (g_CsSeqIds[ev->arg[2]] == -1) {
                u16 song = k_CsSongMapTable[ev->arg[0]].key;
                s32 grp = Cutscene_FindGroup(song);
                s32 seq = sndSeqPlay((u16)grp, song, sound_get_song_data(song), NULL);
                if (seq != -1) {
                    g_CsSeqIds[ev->arg[2]] = seq;
                    sndSeqVolume((ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1], F5_BE_SUBWORD_U16(g_CsMusicFade, g_CsMusicFadeLo), g_CsSeqIds[ev->arg[2]], 0);
                    g_CsMusicVolume = (ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1];
                }
            }
            break;
        case CSEV_MUSIC_STOP:
            ev->arg[0] &= 3;
            if (g_CsSeqIds[ev->arg[0]] != -1) {
                sndSeqVolume(0, F5_BE_SUBWORD_U16(g_CsMusicFade, g_CsMusicFadeLo), g_CsSeqIds[ev->arg[0]], 1);
                g_CsSeqIds[ev->arg[0]] = -1;
            }
            break;
        case CSEV_FIRE_WEAPON:
            if (ev->arg[1] < 0xF) {
                f32 speed;

                names = s_gun_locator_names;
#ifdef PC_PORT
                F5_PTR_SET(names.names[0], const char, s_str_gun_a);
                F5_PTR_SET(names.names[1], const char, s_str_gun_b);
                F5_PTR_SET(names.names[2], const char, s_str_gun_ab);
                F5_PTR_SET(names.names[3], const char, s_str_gun_cd);
#endif
                params = s_vec_unit_scale;
                if (F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].instance, ModelInst) != NULL) {
                    speed = (ev->arg[2] == 0) ? 2.5f : ((f32)ev->arg[2] / 10.0f);
                    if (ev->arg[1] == 0xD) {
                        matrix_scatter_copy_orthonormalize(frame, &F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].world);
                        frame[9] = 0.0f;
                        frame[10] = 0.0f;
                        frame[11] = 0.0f;
                        frame[0] += 0.0f;
                        frame[1] += 0.1f;
                        frame[2] += 0.0f;
                        weapon_fire_projectile(ev->arg[1], 0xFFFF, frame, &params, 1, speed, 1.0f);
                    } else {
                        if (g_CurrentLevelId == 0x13) {
                            params.x *= 2.0f;
                            params.y *= 2.0f;
                            params.z *= 2.0f;
                        }
                        for (k = 0; k < 8; k++) {
                            if (Cutscene_FindNode(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].instance, ModelInst), (const u8 *)F5_PTR_GET(names.names[k >> 1], const char), k & 1) &&
                                hob_inst_get_hardpoint(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].instance, ModelInst), F5_PTR_GET(names.names[k >> 1], const char), k & 1, frame, NULL, 0) != 0) {
                                frame[9] = 0.0f;
                                frame[10] = 0.0f;
                                frame[11] = 0.0f;
                                if (F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].craft == 0xB) {
                                    frame[4] = 0.5f;
                                    hal_VecNormalize((Vec3 *)&frame[3]);
                                }
                                weapon_fire_projectile(ev->arg[1], 0xFFFF, frame, &params, 1, speed, 1.0f);
                            }
                        }
                    }
                    if (ev->arg[3] != 0) {
                        sndFXStart((u16)ev->arg[3], 0x7F, 0x40);
                    }
                }
            }
            break;
        case CSEV_MUSIC_FADE:
            g_CsMusicFade = ev->arg[0];
            break;
        case CSEV_END_CUTSCENE:
            g_CsEndAsked = 1;
            break;
        case CSEV_WING_ROT:
            if (ev->arg[2] != 0) {
                Cutscene_AllocSlot(
                    (u16)ev->arg[0],
                    (f32)ev->arg[1],
                    b,
                    (f32)(id + ev->arg[2]) / (script->fps * script->seconds)
                );
            }
            break;
        case CSEV_SFX_KEYOFF:
            if (g_CsFxIds[ev->arg[0]] != -1) {
                sndFXKeyOff(g_CsFxIds[ev->arg[0]]);
                g_CsFxIds[ev->arg[0]] = -1;
            }
            break;
        case CSEV_ANIM_SPEED:
            F5_PTR_GET(g_CsObjects, CsSlot)[ev->arg[0]].animSpeed = (f32)ev->arg[1] / 10.0f;
            break;
        case CSEV_MUSIC_VOLUME:
            sndVolume((u8)ev->arg[0], (u16)ev->arg[1], 0xFD);
            break;
        case CSEV_BUILD_SCENE:
            Cutscene_BuildScene(ev);
            break;
        case CSEV_SPAWN_EMITTER:
            Cutscene_UpdateObject((u8)ev->arg[0], (u8)ev->arg[1], NULL, NULL);
            break;
        case CSEV_WORLD_DETAIL:
            World_SetDetail((f32)ev->arg[0], (f32)ev->arg[1]);
            break;
        case CSEV_LINEAR_KEYS:
            g_CsLinearKeys = (u16)ev->arg[0];
            break;
        case CSEV_CLEAR_SHOTS:
            Cutscene_FreeList(3);
            break;
        case CSEV_TURRETS_BREAK:
            g_CsTurretsBreak = (u16)ev->arg[0];
            break;
        case CSEV_SHOW_YWING:
            g_CsShowYWing = (ev->arg[0] != 0);
            break;
        }
        g_CsEventIdx++;
        if (g_CsEventIdx == script->numEvents) {
            break;
        }
    }
    return result;
}

static __inline__ s32 find_group(u32 id) {
    u16 ret = 0xFFFF;
    u16 i;

    for (i = 0; i < 94; i++) {
        if (k_CsSongMapTable[i].key == id) {
            ret = k_CsSongMapTable[i].val;
            break;
        }
    }
    return ret;
}

void Cutscene_ResetState(CsScript *script) {
    u32 i, j;
    u32 snd;
    s32 group;

    g_CsNumSongs = 0;
    g_CsNumGroups = 0;
    for (i = 0; i < script->numEvents; i++) {
        if (script->events[i].kind == 1) {
            script->events[i].arg[0] &= 0xFFFF;
        }
    }
    for (i = 0; i < script->numEvents; i++) {
        CsEvent *r = &script->events[i];
        if (r->kind == 1) {
            if ((r->arg[0] & 0x10000) != 0x10000) {
                snd = k_CsSongMapTable[r->arg[0] & 0xFFFF].key;
                group = find_group(snd);
                Audio_PushGroup(group);
                g_CsNumGroups++;
                for (j = i + 1; j < script->numEvents; j++) {
                    if (script->events[j].kind == 1) {
                        if (find_group(k_CsSongMapTable[script->events[j].arg[0] & 0xFFFF].key) == group) {
                            script->events[j].arg[0] |= 0x10000;
                        }
                    }
                }
            }
            if ((r->arg[0] & 0x20000) != 0x20000) {
                snd = k_CsSongMapTable[r->arg[0] & 0xFFFF].key;
                sound_load_song_data(g_GameThreadId, snd);
                g_CsSongIds[g_CsNumSongs] = snd;
                g_CsNumSongs++;
                for (j = i + 1; j < script->numEvents; j++) {
                    if (script->events[j].kind == 1) {
                        if ((script->events[j].arg[0] & 0xFFFF) == (r->arg[0] & 0xFFFF)) {
                            script->events[j].arg[0] |= 0x20000;
                        }
                    }
                }
            }
        }
    }
    sndVolume(0x7B, 0xFA, 0xFE);
    sndVolume(0x7F, 0xFA, 0xFD);
    for (i = 0; i < script->numEvents; i++) {
        if (script->events[i].kind == 1) {
            script->events[i].arg[0] &= 0xFFFF;
        }
    }
}

void Cutscene_UpdateTimers(CsScript *script) {
    s16 i;

    for (i = 0; i < script->numObjects; i++) {
        f32 *mats[8];
        s16 n;
        ModelNode *node;
        s16 k;

        if (!(script->objects[i].model.bytes[0x1F] & 0x80)) {
            F5_PTR_GET(g_CsObjects, CsSlot)[i].pos.x = 0.0f;
            F5_PTR_GET(g_CsObjects, CsSlot)[i].pos.y = 0.0f;
            F5_PTR_GET(g_CsObjects, CsSlot)[i].pos.z = 0.0f;
            hal_MtxIdentity(&F5_PTR_GET(g_CsObjects, CsSlot)[i].world);
            continue;
        }
        node = (ModelNode *)&F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[i].instance, ModelInst)->drawNext;
        for (n = 0; ; n++) {
            mats[n] = node->local;
            if (F5_PTR_GET(node->parent, struct ModelNode) == NULL) break;
            node = F5_PTR_GET(node->parent, struct ModelNode);
        }
        hal_MtxIdentity(&F5_PTR_GET(g_CsObjects, CsSlot)[i].world);
        for (k = n; k >= 0; k--) {
            Mat3x4 prevWorld = F5_PTR_GET(g_CsObjects, CsSlot)[i].world;
            hal_MtxMul(&prevWorld, mats[k], &F5_PTR_GET(g_CsObjects, CsSlot)[i].world);
        }
        F5_PTR_GET(g_CsObjects, CsSlot)[i].pos.x = F5_PTR_GET(g_CsObjects, CsSlot)[i].world.m[9];
        F5_PTR_GET(g_CsObjects, CsSlot)[i].pos.y = F5_PTR_GET(g_CsObjects, CsSlot)[i].world.m[10];
        F5_PTR_GET(g_CsObjects, CsSlot)[i].pos.z = F5_PTR_GET(g_CsObjects, CsSlot)[i].world.m[11];
    }
}

static const char s_str_drive_data[] = "data";
static const char s_str_game_txt[] = "game_TXT";

void Cutscene_InitDisplay(HalView *view, u8 level, u8 type) {
    AppDescriptor *app = &g_default_display_cfg;

    c_memcpy(&g_CsSavedApp, app, sizeof(AppDescriptor));
    g_CsWidth = 0x280;
    g_CsPicHeight = 0xAA;
    g_CsWidth = 0x140;
    g_CsPicHeight = 0x154;
    g_CsBarHeight = 0x46;
    if (level == 0x13) {
        g_CsPicHeight = 0x1C0;
        g_CsBarHeight = 0x10;
    }
    if (g_GameInfo.flags & 1) {
        g_CsWidth = 0x190;
    }
    app->video_bpp = 0x10;
    app->sound_voices = 0x10;
    app->sound_sfxVoices = 0xE;
    app->sound_channels = 7;
    app->sound_freq = 0x5622;
    app->video_buffers = 2;
    g_CsFullHeight = g_CsPicHeight + g_CsBarHeight * 2;
    app->borderTop = g_CsBarHeight;
    app->borderBottom = g_CsBarHeight;
    app->video_height = g_CsPicHeight;
    app->video_width = g_CsWidth;
    app->hal_flags44 = (g_CsFullHeight >= 0xF1) ? 0x40 : 0;
    app->hal_mem34 = k_CsMemCfgTable[type][level].poolMemKb << 10;
    app->hal_mem38 = k_CsMemCfgTable[type][level].gfxMemKb << 10;
    app->hal_mem30 = k_CsMemCfgTable[type][level].dlMemKb << 10;
    app->hal_maxDrawItems = k_CsMemCfgTable[type][level].maxDrawItems;
    if (g_GameInfo.expansionPak != 0) {
        app->hal_mem34 += 0x20000;
        app->hal_mem38 += 0x80000;
        app->hal_mem30 += 0x20000;
        app->hal_maxDrawItems = 0x800;
        app->hal_maxNodes = 0x800;
        app->hal_flags28 |= 0x40000;
    }
    level_load_core_dispatch(&app->video_mode, &app->hal_gfxFlags, &app->sound_freq);
    g_data_drive = drive_mount_load((char *)s_str_drive_data);
    ovl_heap_region_enable(2);
    actor_list_init();
    actor_pool_init();
    ObjLists_Create();
    sound_bank_init();
    TextRes_LoadGame((char *)s_str_game_txt);
    Subtitles_Init();
    Subtitles_SetPosition(0, -4);
    F5_PTR_SET(view->lights, void, NULL);
    F5_PTR_SET(view->bitmaps, void, NULL);
    F5_PTR_SET(view->backBitmaps, void, NULL);
    view->width = g_CsWidth;
    view->height = g_CsPicHeight;
    view->centerX = g_CsWidth >> 1;
    view->centerY = g_CsPicHeight >> 1;
    view->fovDeg = 65.0f;
    view->zNear = 0.1171875f;
    view->zFar = 93.75f;
    hal_SetDefaultRenderMode(1);
    F5_PTR_SET(g_CsFadePool, void, LayerPool_Create(4));
    F5_PTR_SET(g_CsLayerPool, void, LayerPool_Create(4));
}

void Cutscene_UpdateListener(CsScript *script, Mat3x4 *view) {
    Vec3f eye;
    Vec3f dir;
    Vec3f up;
    Vec3f still;
    u32 i;

    mem_fill_byte_fast(&still, 0, sizeof(still));
    for (i = 0; i < script->numObjects; i++) {
        if (F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 2) {
            F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0;
            switch (F5_PTR_GET(g_CsObjects, CsSlot)[i].craft) {
                case CSCRAFT_ID_AWING:
                    sndAddEmitter(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 10.0f, 0.3f, 0xF, 0x0E, 0x78, 0);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x5A;
                    break;
                case CSCRAFT_ID_SNOWSPEEDER:
                    sndAddEmitter(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 10.0f, 0.0f, 0xF, 0x12, 0x78, 0);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x5A;
                    break;
                case CSCRAFT_ID_VWING:
                    sndAddEmitter(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 10.0f, 0.3f, 0xF, 0x11, 0x78, 0);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x64;
                    break;
                case CSCRAFT_ID_XWING:
                    sndAddEmitter(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 10.0f, 0.5f, 0xF, 0x0D, 0x78, 0);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x64;
                    break;
                case CSCRAFT_ID_YWING:
                    sndAddEmitter(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 10.0f, 0.3f, 0xF, 0x10, 0x78, 0);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x64;
                    break;
                case CSCRAFT_ID_FALCON:
                    sndAddEmitter(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 12.0f, 0.6f, 0xF, 0x2D, 0x78, 0);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x78;
                    break;
                case CSCRAFT_ID_KOELSCH:
                    sndAddEmitter(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 10.0f, 0.7f, 0xF, 0x6E, 0x5A, 0);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x6E;
                    break;
                case CSCRAFT_ID_TIE_FIGHTER:
                case CSCRAFT_ID_TIE_BOMBER:
                case CSCRAFT_ID_TIE_INTER:
                case CSCRAFT_ID_TIE_D:
                    sndAddEmitterEx(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 21.0f, 0.6f, 0xF, 6, 1, 0x7F, 0x28);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x7F;
                    break;
                case CSCRAFT_ID_IMP_SHUTTLE:
                case CSCRAFT_ID_HEAVY_SHUTTLE:
                case CSCRAFT_ID_RAPTOR:
                    sndAddEmitterEx(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 10.0f, 0.4f, 0xF, 0x38, 1, 0x5A, 0x28);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x78;
                    break;
                case CSCRAFT_ID_WORLD_DEV:
                    sndAddEmitterEx(&F5_PTR_GET(g_CsObjects, CsSlot)[i].sound, &F5_PTR_GET(g_CsObjects, CsSlot)[i].pos, &still, 34.0f, 0.8f, 0xF, 0x37, 1, 0x7F, 0x50);
                    F5_PTR_GET(g_CsObjects, CsSlot)[i].volume = 0x7F;
                    break;
            }
        }
    }
    eye.x = view->m[9];
    eye.y = view->m[10];
    eye.z = view->m[11];
    dir.x = view->m[2];
    dir.y = view->m[5];
    dir.z = view->m[8];
    up.x = -view->m[1];
    up.y = -view->m[4];
    up.z = -view->m[7];
    sndAddListener(g_CsListener, &eye, &dir, &dir, &up, 2.0f, 2.0f, 50.0f, 1, 0x7F);
    g_CsListenerPos = eye;
}

void Cutscene_UpdateSound3D(CsScript *script, Mat3x4 *view, f32 dt) {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
    Vec3 ev;
    f32 len;
    u16 i;

    pos.x = view->m[9];
    pos.y = view->m[10];
    pos.z = view->m[11];
    if (dt > 0.0f) {
        vel.x = (pos.x - g_CsListenerPos.x) / dt;
        vel.y = (pos.y - g_CsListenerPos.y) / dt;
        vel.z = (pos.z - g_CsListenerPos.z) / dt;
    } else {
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
    }
    g_CsListenerPos = pos;
    len = vec3_length(&vel);
    if (len > 50.0f) {
        f32 scale = 50.0f / (len * 1.5f);
        vel.x *= scale;
        vel.y *= scale;
        vel.z *= scale;
    }
    fwd.x = view->m[2];
    fwd.y = view->m[5];
    fwd.z = view->m[8];
    up.x = -view->m[1];
    up.y = -view->m[4];
    up.z = -view->m[7];
    sndUpdateListener(g_CsListener, &pos, &vel, &fwd, &up, 0x7F);

    for (i = 0; i < script->numObjects; i++) {
        if (F5_PTR_GET(g_CsObjects, CsSlot)[i].flags & 2) {
            f32 vol = (F5_PTR_GET(g_CsObjects, CsSlot)[i].hidden == 1) ? 0.0f : (f32)F5_PTR_GET(g_CsObjects, CsSlot)[i].volume;
            CsSlot *slot = F5_PTR(CsSlot, (u32)(i * sizeof(CsSlot)) + F5_PTR_ADDR(F5_PTR_GET(g_CsObjects, CsSlot)));
            Vec3 *sp = &slot->pos;
            Vec3 *sprev = &slot->prevPos;
            ev.x = sp->x - sprev->x;
            ev.y = sp->y - sprev->y;
            ev.z = sp->z - sprev->z;
            if (dt > 0.0f) {
                f32 invDt = 1.0f / dt;
                ev.x *= invDt;
                ev.y *= invDt;
                ev.z *= invDt;
            }
            sndUpdateEmitter(slot->sound, sp, &ev, (u8)(u32)vol);
            F5_PTR_GET(g_CsObjects, CsSlot)[i].prevPos = F5_PTR_GET(g_CsObjects, CsSlot)[i].pos;
        }
    }
}

static const char s_str_node_wngrot_a[] = "wngrot_a";
static const char s_str_node_wngrot_b[] = "wngrot_b";

void Cutscene_StartWingRot(void) {
    u16 i;

    for (i = 0; i < F5_PTR_GET(g_CsScript, CsScript)->numEvents; i++) {
        if (F5_PTR_GET(g_CsScript, CsScript)->events[i].kind == 0xB &&
            F5_PTR_GET(g_CsScript, CsScript)->events[i].frame == 0 &&
            F5_PTR_GET(g_CsScript, CsScript)->events[i].arg[2] == 0) {
            u16 craft = ((u16 *)&F5_PTR_GET(g_CsScript, CsScript)->events[i].arg[0])[1];
            switch (F5_PTR_GET(g_CsObjects, CsSlot)[craft].craft) {
            case CSCRAFT_ID_XWING:
            case CSCRAFT_ID_IMP_SHUTTLE:
            case CSCRAFT_ID_HEAVY_SHUTTLE: {
                f32 angle = (f32)F5_PTR_GET(g_CsScript, CsScript)->events[i].arg[1];
                void *infoA;
                void *infoB;
                void *nodeA = hob_inst_find_node_by_name(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[craft].instance, ModelInst), (char *)s_str_node_wngrot_a, &infoA);
                void *nodeB = hob_inst_find_node_by_name(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[craft].instance, ModelInst), (char *)s_str_node_wngrot_b, &infoB);
                hob_node_build_xform_mtx(nodeA, nodeB, infoA, infoB, angle);
                break;
            }
            }
        }
    }
}

void Cutscene_UpdateWingRot(f32 dt) {
    u16 i;
    for (i = 0; i < 0x10; i++) {
        if (g_CsWingRots[i].active != 0) {
            CsWingRot *s = &g_CsWingRots[i];
            u16 type = F5_PTR_GET(g_CsObjects, CsSlot)[s->slot].craft;
            f32 k = (dt - s->start) / (s->end - s->start);
            if (k > 1.0f) {
                k = 1.0f;
                s->active = 0;
                s->from = s->to;
            } else if (k < 0.0f) {
                k = 0.0f;
            }
            k = math_ease_in_out_quad(k);
            switch (type) {
            case CSCRAFT_ID_XWING:
            case CSCRAFT_ID_IMP_SHUTTLE:
            case CSCRAFT_ID_HEAVY_SHUTTLE: {
                f32 angle = (s->to - s->from) * k + s->from;
                void *infoA;
                void *infoB;
                void *nodeA = hob_inst_find_node_by_name(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[s->slot].instance, ModelInst), (char *)s_str_node_wngrot_a, &infoA);
                void *nodeB = hob_inst_find_node_by_name(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[s->slot].instance, ModelInst), (char *)s_str_node_wngrot_b, &infoB);
                hob_node_build_xform_mtx(nodeA, nodeB, infoA, infoB, angle);
                break;
            }
            default:
                s->active = 0;
                break;
            }
        }
    }
}

static const char s_str_model_i_gtu_hi[] = "i_gtu_hi";
static const char s_str_model_i_gtu_hi_dst[] = "i_gtu_hi_dst";
static const char s_str_model_i_mtu_hi[] = "i_mtu_hi";
static const char s_str_model_megaturret[] = "megaturret";
static const char s_str_model_megaturdst[] = "megaturdst";
static const char s_str_model_r_tur_hi[] = "r_tur_hi";
static const char s_str_model_r_tur_dst[] = "r_tur_dst";
static const char s_str_model_b_ttu_hi[] = "b_ttu_hi";
static const char s_str_model_b_ttu_dst[] = "b_ttu_dst";
static const char s_str_model_bld_a_dst[] = "bld_a_dst";
static const char s_str_model_bld_b_dst[] = "bld_b_dst";
static const char s_str_model_bld_c_dst[] = "bld_c_dst";
static const char s_str_model_fueltnk_dst[] = "fueltnk_dst";

u8 Cutscene_SpawnTurretActor(const char *name, char *dst, void *obj, u8 c) {
    u8 isTurret;
    u8 isBuilding;
    u8 play;

    isTurret = 0;
    isBuilding = 0;
    if (g_CsTurretsBreak != 0) {
        if (string_compare_strlen_bound((char *)s_str_model_i_gtu_hi, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_str_model_i_gtu_hi_dst, 13);
            }
            isTurret = 1;
        }
        if (string_compare_strlen_bound((char *)s_str_model_i_mtu_hi, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_str_model_i_gtu_hi_dst, 13);
            }
            isTurret = 1;
        }
        if (string_compare_strlen_bound((char *)s_str_model_megaturret, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_str_model_megaturdst, 11);
            }
            isTurret = 1;
        }
        if (string_compare_strlen_bound((char *)s_str_model_r_tur_hi, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_str_model_r_tur_dst, 10);
            }
            isTurret = 1;
        }
        if (string_compare_strlen_bound((char *)s_str_model_b_ttu_hi, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_str_model_b_ttu_dst, 10);
            }
            isTurret = 1;
        }
        if (g_GameInfo.level == 7 && !isTurret) {
            switch (c) {
                case CS_KILE_BLD_A:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, (char *)s_str_model_bld_a_dst, 10);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
                case CS_KILE_BLD_B:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, (char *)s_str_model_bld_b_dst, 10);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
                case CS_KILE_BLD_C:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, (char *)s_str_model_bld_c_dst, 10);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
                case CS_KILE_FUELTANK:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, (char *)s_str_model_fueltnk_dst, 12);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
            }
        }
    }
    play = 1;
    if (isBuilding) {
        g_CsBuildingHits++;
        if (g_CsBuildingHits & 1) {
            play = 0;
        }
    }
    if (isTurret && obj != NULL && play) {
        Vec3 v;
        v.x = 0.3f;
        v.y = 1.0f;
        v.z = 0.2f;
        vec3_scale_random_range(&v, 0.8f, 1.5f);
        Cutscene_UpdateObject(0, 5, obj, &v);
    }
    return isTurret;
}

static inline GameObj *find_building(const char *targetName, u16 list, u16 *outId) {
    u8 iter[8];
    u16 id;

    for (id = actor_list_iter_begin(list, iter); id != 0xFFFF; id = List_Next(iter)) {
        GameObj *obj = Obj_Get(id);
        if (obj != NULL && F5_PTR_GET(obj->inst, ObjMeta) != NULL && string_compare_strlen_bound(targetName, F5_PTR_GET(F5_PTR_GET(obj->inst, ObjMeta)->name, const char)) == 0) {
            if (outId != NULL) {
                *outId = id;
            }
            return obj;
        }
    }
    return NULL;
}

static const char s_str_path_cut_ywng[] = "frontend/cut_ywng/cut_ywng";
static const char s_str_model_cut_ywng[] = "cut_ywng";
static const char s_str_model_b_fac_hi[] = "b_fac_hi";
static const char s_str_model_b_pwrtran_hi[] = "b_pwrtran_hi";
static const char s_str_model_cb_trns8[] = "cb_trns8";
static const char s_str_model_b_20sb_hi[] = "b_20sb_hi";

void Cutscene_BuildScene(CsEvent *ev) {
    Color4 color = *(const Color4 *)&s_color_white_half_alpha;
    Vec3 at;
    Vec3 vel;
    ObjHitMsg msg;
    Vec3 pos2;
    CsMissileInst rec;
    u16 id;
    u16 q;
    GameObj *obj;

    msg.sourceId = 0xFFFF;
    msg.shooterId = 0xFFFF;
    msg.type = 7;
    msg.damage = 10000;
    F5_PTR_SET(msg.posPtr, Vec3, &msg.pos);
    msg.blastFlags = 0;
    F5_PTR_SET(msg.destroyedModel, const char, NULL);
    msg.up.x = 0.0f;
    msg.up.z = 0.0f;
    msg.blastScale = 2.0f;
    msg.blastRadius = 10.0f;
    msg.up.y = 1.0f;

    switch (ev->arg[0]) {
    case CSSCENE_FACTORY_SPARKS:
        obj = find_building((char *)s_str_model_b_fac_hi, g_ObjListSolid, NULL);
        if (obj != NULL) {
            CsMissileInst rec0;
            BuildingVars *inst = F5_PTR_GET(obj->data, BuildingVars);
            rec0.state = 1;
            rec0.scaleBase = sqrtf(F5_PTR_GET(F5_PTR_GET(inst->inst, ModelInst)->def, ModelDef)->radiusSq) * 0.25f;
            rec0.scaleSpread = 6.0f;
            rec0.pos.x = inst->pos.x;
            rec0.pos.y = inst->pos.y - (rec0.scaleBase * 0.5f * F5_PTR_GET(inst->actor, ActorInfo)->scale);
            rec0.pos.z = inst->pos.z;
            rec0.life = 6.0f;
            rec0.sub = 3;
            rec0.spread.y = 5.0f;
            rec0.spread.x = 4.0f;
            rec0.spread.z = 4.0f;
            Cutscene_FindFreeMissile(&rec0);
        }
        break;
    case CSSCENE_FACTORY_BLAST:
        obj = find_building((char *)s_str_model_b_fac_hi, g_ObjListSolid, &id);
        if (obj != NULL) {
            msg.pos = *F5_PTR_GET(obj->frame, Vec3);
            msg.pos.y -= 3.0f;
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 15.0f, 1.5f, 0.7f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 14.0f, 1.5f, 1.4f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 13.0f, 1.5f, 2.1f);
            shockwave_spawn(2, &msg.pos, &msg.up, &color, 0.5f, 12.0f, 0.75f, 0.25f);
            actor_send_msg(id, 5, &msg);
        }
        /* fall through */
    case CSSCENE_POWER_TRANS_BLAST:
        obj = find_building((char *)s_str_model_b_pwrtran_hi, g_ObjListSolid, &id);
        if (obj != NULL) {
            msg.pos = *F5_PTR_GET(obj->frame, Vec3);
            F5_PTR_SET(msg.destroyedModel, const char, (char *)s_str_model_cb_trns8);
            msg.pos.y -= 6.0f;
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 15.0f, 1.5f, 0.7f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 14.0f, 1.5f, 1.4f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 13.0f, 1.5f, 2.1f);
            for (q = 0; q < 12; q++) {
                f32 spin, life, scale;
                random_cone_dir(&at, &vel, 1.5f, 0x78, 0, 0);
                at.x = msg.pos.x + at.x;
                at.y = msg.pos.y + at.y;
                at.z = msg.pos.z + at.z;
                vec3_scale_random_range(&vel, 2.0f, 4.0f);
                spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                life = (f32)((fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.0078125f)) + 1.0) * 3.0 + 6.0);
                scale = (f32)((fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.6f) * 1.5);
                Sfx_SpawnDebris(&at, &vel, spin, life, scale);
            }
            actor_send_msg(id, 5, &msg);
        }
        /* fall through */
    case CSSCENE_SENSOR_BLDG_BLAST:
        obj = find_building((char *)s_str_model_b_20sb_hi, g_ObjListSolid, &id);
        if (obj != NULL) {
            msg.pos = *F5_PTR_GET(obj->frame, Vec3);
            msg.pos.y -= 7.0f;
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 15.0f, 1.5f, 0.7f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 14.0f, 1.5f, 1.4f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 13.0f, 1.5f, 2.1f);
            shockwave_spawn(2, &msg.pos, &msg.up, &color, 0.5f, 8.0f, 0.75f, 0.35f);
            actor_send_msg(id, 5, &msg);

            vel.x = 0.0f;
            vel.y = 1.0f;
            vel.z = 0.0f;

            at.x = -3.2f;
            at.y = 4.0f;
            at.z = -1.2f;
            at.x = msg.pos.x + at.x;
            at.y = msg.pos.y + at.y;
            at.z = msg.pos.z + at.z;
            Cutscene_UpdateObject(0, 4, &at, &vel);

            at.y = 4.0f;
            at.x = 2.5f;
            at.z = -0.8f;
            at.x = msg.pos.x + at.x;
            at.y = msg.pos.y + at.y;
            at.z = msg.pos.z + at.z;
            Cutscene_UpdateObject(0, 4, &at, &vel);

            at.y = 4.0f;
            at.x = -1.0f;
            at.z = 1.2f;
            at.x = msg.pos.x + at.x;
            at.y = msg.pos.y + at.y;
            at.z = msg.pos.z + at.z;
            Cutscene_UpdateObject(0, 4, &at, &vel);

            at.y = 4.0f;
            at.x = 2.8f;
            at.z = 1.7f;
            at.x = msg.pos.x + at.x;
            at.y = msg.pos.y + at.y;
            at.z = msg.pos.z + at.z;
            Cutscene_UpdateObject(0, 4, &at, &vel);
        }
        break;
    case CSSCENE_CANYON_DEBRIS: {
        Vec3 dummyAt;
        pos2.x = 191.93f;
        pos2.y = 4.04f;
        pos2.z = 152.96f;
        pos2.x *= 0.25f;
        pos2.y *= 0.25f;
        pos2.z *= 0.25f;
        for (q = 0; q < 12; q++) {
            f32 spin, life, scale;
            random_cone_dir(&dummyAt, &vel, 2.0f, 0x19, 0x60, -2);
            vec3_scale_random_range(&vel, 2.0f, 8.0f);
            spin = (((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.125f) + 11.0f;
            life = (((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.00390625f) + 1.25f;
            scale = (((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f) + 0.6f;
            Sfx_SpawnDebris(&pos2, &vel, spin, life, scale);
        }
        shockwave_spawn(2, &pos2, &vel, &color, 0.7f, 0.84000003f, 1.0f, 0.55f);
        shockwave_spawn(2, &pos2, &vel, &color, 0.5f, 1.26f, 1.0f, 0.5f);
        shockwave_spawn(2, &pos2, &vel, &color, 0.3f, 1.6800001f, 1.0f, 0.45f);
        rec.state = 2;
        rec.pos = pos2;
        rec.life = 3.0f;
        Cutscene_FindFreeMissile(&rec);
        rec.state = 1;
        rec.sub = 1;
        rec.scaleBase = 1.7f;
        rec.scaleSpread = 0.8f;
        rec.spread.x = 0.4f;
        rec.spread.y = 0.4f;
        rec.spread.z = 0.4f;
        rec.life = 1.5f;
        Cutscene_FindFreeMissile(&rec);
        break;
    }
    case CSSCENE_DEVASTATOR_BLAST:
        pos2.x = F5_PTR_GET(g_CsObjects, CsSlot)[36].pos.x - 1.25f;
        pos2.y = F5_PTR_GET(g_CsObjects, CsSlot)[36].pos.y;
        pos2.z = F5_PTR_GET(g_CsObjects, CsSlot)[36].pos.z + 0.5f;
        rec.pos = pos2;
        rec.life = 3.5f;
        rec.spread.x = 0.0f;
        rec.state = 3;
        Cutscene_FindFreeMissile(&rec);
        rec.state = 1;
        rec.sub = 2;
        rec.scaleSpread = 2.0f;
        rec.scaleBase = 5.0f;
        rec.spread.x = 9.0f;
        rec.spread.y = 0.01f;
        rec.spread.z = 4.5f;
        rec.life = 2.5f;
        Cutscene_FindFreeMissile(&rec);
        rec.life = 2.0f;
        rec.sub = 1;
        rec.spread.x *= 0.7077f;
        rec.spread.y *= 0.7077f;
        rec.spread.z *= 0.7077f;
        Cutscene_FindFreeMissile(&rec);
        vel.x = 1.0f;
        vel.y = 0.1f;
        vel.z = 0.1f;
        hal_VecNormalize(&vel);
        shockwave_spawn(0, &pos2, &vel, &color, 0.5f, 22.0f, 1.5f, 1.2f);
        shockwave_spawn(0, &pos2, &vel, &color, 0.5f, 21.0f, 1.5f, 2.4f);
        shockwave_spawn(0, &pos2, &vel, &color, 0.5f, 20.0f, 1.5f, 3.6f);
        shockwave_spawn(0, &pos2, &vel, &color, 0.5f, 19.0f, 1.5f, 4.8f);
        break;
    case CSSCENE_DEVASTATOR_FLASH:
        pos2.x = F5_PTR_GET(g_CsObjects, CsSlot)[36].pos.x - 1.25f;
        pos2.y = F5_PTR_GET(g_CsObjects, CsSlot)[36].pos.y;
        pos2.z = F5_PTR_GET(g_CsObjects, CsSlot)[36].pos.z + 0.5f;
        pos2.y += 2.9f;
        glow_pulse_spawn(&pos2, 0xFFFF, 10.0f, 20.0f, 1.0f, 3.0f, 2.0f, 0.45f, 0.5f, 0.2f);
        pos2.y -= 2.9f;
        color.r = 0x8C;
        color.g = 0x1E;
        color.b = 0x1E;
        color.a = 0x40;
        vel.x = 1.0f;
        vel.y = 0.1f;
        vel.z = 0.1f;
        shockwave_spawn(1, &pos2, &vel, &color, 0.5f, 6.0f, 6.5f, 1.5f);
        shockwave_spawn(1, &pos2, &vel, &color, 0.5f, 5.0f, 5.0f, 1.0f);
        break;
    case CSSCENE_MISSILE_BARRAGE_A:
        rec.t = 0.0f;
        rec.state = 5;
        rec.life = 6.0f;
        rec.pos.x = 82.5f;
        rec.pos.y = -1.6f;
        rec.pos.z = 77.5f;
        rec.spread.x = 1.6f;
        rec.spread.y = 0.3f;
        rec.spread.z = 1.6f;
        Cutscene_FindFreeMissile(&rec);
        break;
    case CSSCENE_MISSILE_BARRAGE_B:
        rec.t = 0.0f;
        rec.state = 5;
        rec.life = 20.0f;
        rec.pos.x = 144.3f;
        rec.pos.y = -12.5f;
        rec.pos.z = 73.0f;
        rec.spread.x = 1.6f;
        rec.spread.y = 0.8f;
        rec.spread.z = 1.6f;
        Cutscene_FindFreeMissile(&rec);
        break;
    default:
        break;
    }
}

static inline void find_free_missile(CsMissileInst *rec) {
    u32 k;
    for (k = 0; k < 0x40; k++) {
        if (g_CsMissiles[k].state == 0) {
            c_memcpy(&g_CsMissiles[k], rec, sizeof(CsMissileInst));
            return;
        }
    }
}

static const char s_str_model_i_missile[] = "i_missile";
static const Vec3 s_vec_unit_down = {0.0f, -1.0f, 0.0f};

void Cutscene_UpdateMissiles(HalView *view, f32 dt) {
    Vec3 p;
    Vec3 at;
    Vec3 vel;
    Vec3 still;
    CsMissileInst rec;
    CsFlashColor color;
    Vec3 down;
    u32 i;

    mem_fill_byte_fast(&still, 0, sizeof(Vec3));
    for (i = 0; i < 0x40; i++) {
        CsMissileInst *m = &g_CsMissiles[i];
        if (m->state != 0) {
            m->life -= dt;
            if (m->life < 0.0f) {
                m->life = 0.0f;
                m->state = 0;
            }
        }
        switch (m->state) {
        case CSMISSILE_FREE:
            break;
        case CSMISSILE_RANDOM_SPARKS:
            if ((Rand_Next() % (s32)m->sub) == 0) {
                p.x = m->pos.x + (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / m->spread.x));
                p.y = m->pos.y + (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / m->spread.y));
                p.z = m->pos.z + (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / m->spread.z));
                ion_spark_spawn(&p, m->scaleBase + (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / m->scaleSpread)));
            }
            break;
        case CSMISSILE_DEBRIS_STREAM: {
            u32 k;
            for (k = 0; k < 3; k++) {
                if (Rand_Next() & 1) {
                    f32 l = (m->life > 1.0f) ? 1.0f : m->life;
                    f32 spin, life, scale;
                    random_cone_dir(&at, &vel, 2.0f, 0x23, 0x60, -2);
                    vec3_scale_random_range(&vel, 2.0f, 8.0f);
                    spin = (((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f) + 14.0f;
                    life = ((((f32)(Rand_Next() & 0x7F) - 64.0f) / 256.0f) + 1.25f) * l;
                    scale = (((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f) + 0.6f;
                    Sfx_SpawnDebris(&m->pos, &vel, spin, life, scale);
                }
            }
            break;
        }
        case CSMISSILE_SHOCKWAVE_BURST:
            m->spread.x += dt;
            if (m->spread.x > 0.075f) {
                u32 k;
                color.rgba = s_color_white_half_alpha;
                at.x = m->pos.x;
                at.y = m->pos.y;
                at.z = m->pos.z + (((f32)(Rand_Next() & 0x7F) - 64.0f) / 128.0f * 30.0f);
                math_ease_in_out_quad(m->life / 3.5f);
                vel.x = 0.0f;
                vel.y = 1.0f;
                vel.z = 0.0f;
                shockwave_spawn(2, &at, &vel, &color, 0.5f, 3.0f, 1.0f, 0.35f);
                for (k = 0; k < 8; k++) {
                    p.x = at.x + (((f32)(Rand_Next() & 0x7F) - 64.0f) / 42.666668f);
                    p.y = at.y;
                    p.z = at.z + (((f32)(Rand_Next() & 0x7F) - 64.0f) / 25.6f);
                    ion_spark_spawn(&p, (((f32)(Rand_Next() & 0x7F) - 64.0f) / 28.444445f) + 4.0f);
                }
                m->spread.x = 0.0f;
            }
            break;
        case CSMISSILE_FALLING_MISSILE:
            switch (m->sub) {
            case CSMISSILE_SUB_INIT:
                F5_PTR_SET(m->inst, ModelInst, hob_inst_create((char *)s_str_model_i_missile));
                m->t = 0.0f;
                m->sub = 1;
                at.x = m->pos.x;
                at.y = m->pos.y + 1.5f;
                at.z = m->pos.z;
                if (!(Rand_Next() & 1)) {
                    sndAddEmitter(NULL, &at, &still, 24.0f, 0.2f, 0, !(Rand_Next() & 1) ? 0x34 : 0x2F, 0x55, 0);
                }
                /* fallthrough */
            case CSMISSILE_SUB_FALLING:
                m->t += dt * 1.1f;
                at.x = m->pos.x;
                at.y = m->pos.y + __sinf((1.0f - m->t) * 1.5707964f) * 1.5f;
                at.z = m->pos.z;
                if (m->t > 1.0f) {
                    down = s_vec_unit_down;
                    Cutscene_UpdateObject(0, 6, &m->pos, &down);
                    if (!(Rand_Next() & 1)) {
                        sndAddEmitter(NULL, &at, &still, 24.0f, 0.2f, 0, 0xB, 0x78, 0);
                    }
                    m->t = 0.0f;
                    m->sub = 2;
                } else {
                    hal_MtxSetScale(F5_PTR_GET(m->inst, ModelInst)->local, 0.1f, 0.1f, 0.1f);
                    sincos_rotate_buffer_scaled(F5_PTR_GET(m->inst, ModelInst)->local, 90.0f);
                    vec3_add_inplace(F5_PTR_GET(m->inst, ModelInst)->local, at.x, at.y, at.z);
                    {
                        ModelNode *n = (ModelNode *)&F5_PTR_GET(m->inst, ModelInst)->drawNext;
                        ModelNode *oldRoot = F5_PTR_GET(view->root, ModelNode);
                        F5_PTR_SET(n->next, struct ModelNode, oldRoot);
                        if (oldRoot != NULL) {
                            F5_PTR_SET(F5_PTR_GET(((ModelNode *)&F5_PTR_GET(m->inst, ModelInst)->drawNext)->next, struct ModelNode)->prev, struct ModelNode, (ModelNode *)&F5_PTR_GET(m->inst, ModelInst)->drawNext);
                        }
                        F5_PTR_SET(F5_PTR_GET(m->inst, ModelInst)->drawPrev, void, NULL);
                        F5_PTR_SET(view->root, void, &F5_PTR_GET(m->inst, ModelInst)->drawNext);
                    }
                }
                break;
            case CSMISSILE_SUB_EXPLODED:
                m->t += 1.0f;
                if (m->t > 3.0f) {
                    hob_inst_destroy(F5_PTR_GET(m->inst, ModelInst));
                    m->life = 0.0f;
                }
                break;
            }
            break;
        case CSMISSILE_MISSILE_SPAWNER:
            m->t += dt;
            if (m->t > 0.3f) {
                rec.pos.x = m->pos.x + (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / m->spread.x));
                rec.pos.y = m->pos.y + (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / m->spread.y));
                rec.pos.z = m->pos.z + (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / m->spread.z));
                rec.sub = 0;
                rec.life = 99.0f;
                rec.t = 0.0f;
                rec.state = 4;
                find_free_missile(&rec);
                m->t = 0.0f;
            }
            break;
        }
    }
}

void Cutscene_InitFire(void) {
    s8 i, j;
    u8 r, g, b, a;

    for (i = 0; i < 3; i++) {
        F5_PTR_SET(g_CsFireColors[i], u8, heap_alloc(0x80, 0x10));
        for (j = 0; j < 0x20; j++) {
            r = g = b = 0;
            a = 0xFF;
            if (j & 1) {
                switch (i) {
                case CSFIRE_PAL_WHITE:
                    r = g = b = a = (u8)(0xFF - j * 7);
                    break;
                case CSFIRE_PAL_GREEN:
                    g = (u8)(0xFF - j * 7);
                    break;
                case CSFIRE_PAL_ORANGE:
                    r = (u8)(0xFF - j * 7);
                    g = r / 3;
                    break;
                }
            } else {
                switch (i) {
                case CSFIRE_PAL_WHITE:
                    r = g = b = a = 0;
                    break;
                case CSFIRE_PAL_GREEN:
                    r = g = b = a = 0;
                    break;
                case CSFIRE_PAL_ORANGE:
                    b = a = 0xC8;
                    r = g = 0x50;
                    break;
                }
            }
            F5_PTR_GET(g_CsFireColors[i], u8)[j * 4 + 0] = r;
            F5_PTR_GET(g_CsFireColors[i], u8)[j * 4 + 1] = g;
            F5_PTR_GET(g_CsFireColors[i], u8)[j * 4 + 2] = b;
            F5_PTR_GET(g_CsFireColors[i], u8)[j * 4 + 3] = a;
        }
    }
}

void Cutscene_UpdateObject(u8 id, u8 kind, Vec3 *pos, Vec3 *out) {
    f32 frame[12];
    ParticleEmitterParams p;

    if (pos != NULL && out != NULL) {
        frame[0] = pos->x;
        frame[1] = pos->y;
        frame[2] = pos->z;
        frame[3] = out->x;
        frame[4] = out->y;
        frame[5] = out->z;
        frame[6] = 0.0f;
        frame[7] = 1.0f;
        frame[8] = 0.0f;
        frame[9] = 0.0f;
        frame[10] = 0.0f;
        frame[11] = 0.0f;
    } else {
        matrix_scatter_copy_orthonormalize(frame, &F5_PTR_GET(g_CsObjects, CsSlot)[id].world);
    }
    particle_emitter_cfg_init(&p, frame, 0);
    switch (kind) {
    case CSEMIT_TRAIL_LIGHT:
        F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u16) + 0xC);
        p.numFrames = 2;
        F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u32));
        p.numColors = 0x10;
        p.sizeStart = 0xC;
        p.sizeEnd = 0x55;
        p.alphaScale = 1.0f;
        p.flags |= 8;
        p.spreadDir = 0xF;
        p.spreadSide = 0xF;
        p.spawnRadius = 0.01f;
        p.drag = 0.95f;
        p.rate = 20.0f;
        p.rateDecay = 2.5f;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[1] -= 0.1f;
        break;
    case CSEMIT_TRAIL_HEAVY:
        F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u16) + 0xC);
        p.numFrames = 2;
        F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u32));
        p.numColors = 0x10;
        p.sizeStart = 0xC;
        p.sizeEnd = 0x55;
        p.alphaScale = 1.0f;
        p.flags |= 8;
        p.spreadDir = 0xF;
        p.spreadSide = 0xF;
        p.spawnRadius = 0.01f;
        p.drag = 0.95f;
        p.rate = 20.0f;
        p.rateDecay = 2.5f;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[1] -= 0.2;
        p.vel[0] *= 3.5f;
        p.vel[1] *= 3.5f;
        p.vel[2] *= 3.5f;
        break;
    case CSEMIT_SMOKE_SMALL:
        F5_PTR_SET(p.frames, void, g_explo_texmat_ids);
        p.numFrames = 0xB;
        p.pad6e = 0x1E00;
        F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u32) + 0x10);
        p.numColors = 0x10;
        p.flags |= 0x18;
        p.sizeStart = 0x40;
        p.sizeEnd = 0x55;
        p.alphaScale = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 8.0f;
        p.life = 1.0f;
        p.maxParticles = 0x64;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[0] *= 1.75f;
        p.vel[1] *= 1.75f;
        p.vel[2] *= 1.75f;
        break;
    case CSEMIT_SMOKE_LARGE:
        F5_PTR_SET(p.frames, void, g_explo_texmat_ids);
        p.numFrames = 0xB;
        p.pad6e = 0x1E00;
        F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u32) + 0x10);
        p.numColors = 0x10;
        p.flags |= 0x18;
        p.sizeStart = 0x2C0;
        p.sizeEnd = 0xB00;
        p.alphaScale = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 8.0f;
        p.life = 1.0f;
        p.maxParticles = 0x64;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[0] *= 1.75f;
        p.vel[1] *= 1.75f;
        p.vel[2] *= 1.75f;
        break;
    case CSEMIT_SMOKE_DEBRIS:
        F5_PTR_SET(p.frames, void, g_explo_texmat_ids);
        p.numFrames = 0xB;
        p.pad6e = 0x1E00;
        F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u32) + 0x10);
        p.numColors = 0x10;
        p.flags |= 0x18;
        p.sizeStart = 0x230;
        p.sizeEnd = 0x8C0;
        p.alphaScale = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 5.0f;
        p.life = 1.0f;
        p.maxParticles = 0x96;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[0] *= 2.25f;
        p.vel[1] *= 2.25f;
        p.vel[2] *= 2.25f;
        break;
    case CSEMIT_EXPLO_PUFF:
        F5_PTR_SET(p.frames, void, g_explo_texmat_ids);
        p.numFrames = 0x14;
        p.pad6e = 0;
        F5_PTR_SET(p.colors, void, NULL);
        p.numColors = 0;
        p.flags |= 8;
        p.sizeStart = 0x40;
        p.sizeEnd = 0x55;
        p.alphaScale = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 8.0f;
        p.life = 1.0f;
        p.maxParticles = 0x64;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[1] -= 0.2;
        p.vel[0] *= 1.5f;
        p.vel[1] *= 1.5f;
        p.vel[2] *= 1.5f;
        break;
    case CSEMIT_FIREWORK: {
        F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u16) + 0x10);
        p.numFrames = 1;
        p.pad6e = 0;
        F5_PTR_SET(p.colors, void, F5_PTR_GET(g_CsFireColors[(s16)(Rand_Next() % 3)], u8));
        p.numColors = 0x20;
        p.flags |= 8;
        p.sizeStart = 0x1E;
        p.sizeEnd = 1;
        p.alphaScale = 1.0f;
        p.drag = 0.0f;
        p.meshFlags |= 0x09000000;
        p.rate = 80.0f;
        p.life = 3.0f;
        p.maxParticles = 0x1E;
        p.vel[0] = 0.0f;
        p.vel[1] = -0.25f;
        p.vel[2] = 0.0f;
        p.dir[0] = 1.2f;
        p.dir[1] = 0.0f;
        p.dir[2] = 0.0f;
        p.side[0] = 0.0f;
        p.side[1] = 0.0f;
        p.side[2] = 1.2f;
        p.spreadDir = 0x1C;
        p.spreadSide = 0x1C;
        p.spawnRadius = 0.02f;
        g_CsSparkForce.accel[0] = 0.0f;
        g_CsSparkForce.accel[1] = 0.25f;
        g_CsSparkForce.accel[2] = 0.0f;
        g_CsSparkForce.isPoint = 0;
        particle_emitter_add_force_field(particle_emitter_create(&p), &g_CsSparkForce);
        return;
    }
    }

    if (pos == NULL) {
        if (F5_PTR_GET(g_CsObjects, CsSlot)[id].emitters != 0xFFFF) {
            Cutscene_SendListMessage(id);
        }
        F5_PTR_GET(g_CsObjects, CsSlot)[id].emitters = Obj_MakeRef(0xFFFF, particle_emitter_create(&p));
    } else {
        particle_emitter_create(&p);
    }
}

static const char s_str_craft_xwing[] = "pl_crafts/xwing";
static const char s_str_craft_ywing[] = "pl_crafts/ywing";
static const char s_str_craft_awing[] = "pl_crafts/awing";
static const char s_str_craft_snowspeeder[] = "pl_crafts/snowspeeder";
static const char s_str_craft_falcon[] = "pl_crafts/falcon";
static const char s_str_craft_tie_inter[] = "tie_inter";
static const char s_str_craft_koelsch[] = "pl_crafts/koelsch";

void Cutscene_LoadCraftModel(CsScript *script, u8 craft) {

    u32 i;

    for (i = 0; i < script->numEvents; i++) {
        if (script->events[i].kind == 0x15) {
            g_CsTurretsBreak = (u16)script->events[i].arg[0];
        }
        if (g_MedalCutscene != 0 && g_CsMedalTier == 0) {
            if (script->events[i].kind == 6 && script->events[i].arg[0] == 0x1B) {
                script->events[i].kind = 7;
            }
            if (script->events[i].kind == 0) {
                script->events[i].kind = 7;
                script->events[i].arg[0] = 0x1B;
            }
        }
        if (script->events[i].kind == 0x12) {
            u32 slot = script->events[i].arg[0];
            if (script->events[i].arg[1] != 0 && craft == 5) {
                slot = script->events[i].arg[1];
                if (slot == 0x63) {
                    return;
                }
            }
            switch (craft) {
            case CRAFT_XWING:
                __builtin_memcpy(script->objects[slot].model.words, (char *)s_str_craft_xwing, 16);
                break;
            case CRAFT_YWING:
                __builtin_memcpy(script->objects[slot].model.words, (char *)s_str_craft_ywing, 16);
                break;
            case CRAFT_AWING:
                __builtin_memcpy(script->objects[slot].model.words, (char *)s_str_craft_awing, 16);
                break;
            case CRAFT_VWING:
                __builtin_memcpy(script->objects[slot].model.words, (char *)s_str_craft_vwing, 16);
                break;
            case CRAFT_SPEEDER:
                __builtin_memcpy(script->objects[slot].model.words, (char *)s_str_craft_snowspeeder, 22);
                break;
            case CRAFT_FALCON:
                __builtin_memcpy(script->objects[slot].model.words, (char *)s_str_craft_falcon, 17);
                break;
            case CRAFT_TIE:
                __builtin_memcpy(script->objects[slot].model.words, (char *)s_str_craft_tie_inter, 10);
                break;
            case CRAFT_T16:
                __builtin_memcpy(script->objects[slot].model.words, (char *)s_str_craft_t16, 14);
                break;
            case CRAFT_NABOO:
                __builtin_memcpy(script->objects[slot].model.words, (char *)s_str_craft_koelsch, 18);
                break;
            }
        }
    }
}

f32 Cutscene_SetFovA(u32 a) {
    FontLayer *l;
    f32 speed;

    l = Cutscene_GetBackdropLayer(F5_PTR_GET(g_CsNintendoBackdrop, Backdrop));
    l->scaleX = ((f32)g_CsWidth * 0.34f) / 240.0f;
    l->scaleY = ((f32)g_CsFullHeight * 0.48f) / 240.0f;
    l->x = l->scaleX * -256.0f;
    l->y = (l->scaleY * -48.0f) + 5.0f;
    l->flags |= 0x02400001;
    LayerPool_SetVisible(F5_PTR_GET(g_CsLayerPool, void), l, a > 0x3E3);

    {
        FontLayer *l2 = Cutscene_GetBackdropLayer(F5_PTR_GET(g_CsFactor5Backdrop, Backdrop));
        l2->scaleX = ((f32)g_CsWidth * 0.38f) / 240.0f;
        l2->scaleY = ((f32)g_CsFullHeight * 0.47f) / 240.0f;
        l2->x = l2->scaleX * -96.0f;
        l2->y = l2->scaleY * -128.0f;
        l2->flags |= 0x02400001;
        LayerPool_SetVisible(F5_PTR_GET(g_CsLayerPool, void), l2, a > 0x3E3);
    }

    l = Cutscene_GetBackdropLayer(F5_PTR_GET(g_CsFactorBackdrop, Backdrop));
    l->scaleX = ((f32)g_CsWidth * 0.28f) / 240.0f;
    l->scaleY = ((f32)g_CsFullHeight * 0.37f) / 240.0f;
    l->x = l->scaleX * -128.0f;
    l->y = l->scaleY * -128.0f;
    l->flags |= 0x02400000;
    LayerPool_SetVisible(F5_PTR_GET(g_CsLayerPool, void), l, a < 0x5F);

    if (a >= 0x2E9 && a <= 0x307) {
        f32 x;
        f32 v;
        v = ((f32)a - 745.0f) / 30.0f;
        x = 1.0f;
        x -= v;
        v = math_ease_in_out_quad(x) * 255.0f;
        g_WorldFogColor[0] = (u8)v;
        g_WorldFogColor[1] = (u8)v;
        g_WorldFogColor[2] = (u8)v;
    }
    if (a > 0x12C && a < 0x140) {
        World_SetDetail(19.75f, 19.75f);
    }
    g_CsBlankFrames = 0;
    speed = 1.0f;
    if (a < 0x50) {
        speed = 2.0f;
    }
    if (a >= 0x6E && a <= 0x78) {
        speed = (((f32)a - 110.0f) / 10.0f) + 1.0f;
    }
    if (a > 0x78 && a < 0x302) {
        speed = 2.0f;
    }
    if (!(g_GameInfoFlags & 1)) {
        if (a >= 0x30C && a <= 0x3E3) {
            g_HalRenderEnableMask |= 0x11;
            g_HalRenderDisableMask &= ~0x11;
        } else {
            g_HalRenderEnableMask &= ~0x11;
            g_HalRenderDisableMask |= 0x11;
        }
    }
    return speed;
}

void Cutscene_SetFovB(u32 a, f32 unused1) {
    FontLayer *l;
    f32 f;

    l = Cutscene_GetBackdropLayer(F5_PTR_GET(g_CsLogoBackdrop, Backdrop));
    l->scaleX = ((f32)g_CsWidth * 0.8f) / 240.0f;
    l->scaleY = ((f32)g_CsFullHeight * 1.0f) / 240.0f;
    l->x = l->scaleX * -64.0f + 4.0f;
    l->y = l->scaleY * -64.0f + 5.0f;
    l->flags |= 0x02400003;
    LayerPool_SetVisible(F5_PTR_GET(g_CsLayerPool, void), l, a < (g_CsMedalTier ? 0xC8U : 0x1A4U));

    l->rgba.r = 0xFF;
    l->rgba.g = 0xFF;
    l->rgba.b = 0xFF;
    g_CsMedalColour[0] = 0xFF;
    g_CsMedalColour[1] = 0xFF;
    g_CsMedalColour[2] = 0xFF;
    f = 1.0f;
    g_CsScaleExtra = 1.34f;
    if (a >= 0xAA && a <= 0xC8) {
        f = 1.0 - ((f64)(f32)a - 170.0) / 30.0;
    }
    if (a >= 0x186 && a <= 0x1A4) {
        f = ((f64)(f32)a - 390.0) / 30.0;
    }
    g_CsMedalColour[3] = (u8)((1.0f - f) * 255.0f);
    l->rgba.a = g_CsMedalTier ? (u8)(f * 255.0f) : 0xFF;
    if (g_CsMedalTier != 0) {
        if ((a >= 0xAA && a <= 0xC8) || (a >= 0x186 && a <= 0x1A4)) {
            g_CsMedalColour[0] = (u8)(k_CsMedalTint[g_CsMedalTier - 1][0] * 255.0f / 1.7f);
            g_CsMedalColour[1] = (u8)(k_CsMedalTint[g_CsMedalTier - 1][1] * 255.0f / 1.7f);
            g_CsMedalColour[2] = (u8)(k_CsMedalTint[g_CsMedalTier - 1][2] * 255.0f / 1.7f);
            hob_inst_tint_vertex_colors(F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[27].simpleInstance, ModelInst), g_CsMedalColour);
        }
        if (a >= 0xAB && a <= 0x1A3) {
            f32 pt[3];
            pt[0] = __cosf((g_CutsceneTime * 30.0f * 1.1f * 3.1415927f) / 180.0f) * 50.0f;
            pt[1] = __sinf((g_CutsceneTime * 30.0f * 1.2f * 3.1415927f) / 180.0f) * 50.0f;
            pt[2] = __sinf((g_CutsceneTime * 30.0f * 1.3f * 3.1415927f) / 180.0f) * 10.0f;
            Cutscene_ProjectPoint((HalObject *)F5_PTR_GET(F5_PTR_GET(g_CsObjects, CsSlot)[27].simpleInstance, ModelInst)->node1, &F5_PTR_GET(g_CsObjects, CsSlot)[27].world, pt, 0.9f);
        }
    }
    g_CsSkipListHead = a < 0x1A4U;
}

void Cutscene_ProjectPoint(HalObject *a, void *m, f32 *p, f32 scale) {
    s32 i;
    HalMesh *mesh;
    u32 *dl;
    s32 count;

    for (i = 0; i < 0x40; i++) {
        g_CsProjCache[i] = 0xFFFF;
    }
    mesh = F5_PTR_GET(a->prims, HalMesh);
    dl = F5_PTR_GET(mesh->polys, u32);
    count = mesh->numPolys;
    while (count > 0) {
        u32 info = dl[1];
        u16 *vidx = (u16 *)((u8 *)dl + ((info & 0xFC0) >> 4));
        u16 *nidx = (u16 *)((u8 *)dl + ((info & 0xFC0000) >> 16));
        s16 *uv = (s16 *)(dl + (info & 0x3F));
        if (dl[0] & 4) {
            s32 k = (dl[0] & 8) ? 3 : 2;
            while (k >= 0) {
                s32 slot;
                Vec3 *out;
                Vec3 in;
                Vec3 t;
                f32 d;
                i = *vidx++;
                slot = i & 0x3F;
                out = &g_CsProjNorms[slot];

                if (g_CsProjCache[slot] != i) {
                    CsVtx8 *vp;
                    g_CsProjCache[slot] = i;
                    vp = &F5_PTR_GET(a->normals, CsVtx8)[i];
                    in.x = (f32)vp->x;
                    in.y = (f32)vp->y;
                    in.z = (f32)vp->z;
                    hal_MtxRotateVector(m, &in, out);
                    hal_VecNormalize(out);
                }
                {
                    CsVtx8 *np = &F5_PTR_GET(a->verts, CsVtx8)[*nidx++];
                    in.x = (f32)np->x / 256.0f;
                    in.y = (f32)np->y / 256.0f;
                    in.z = (f32)np->z / 256.0f;
                }
                hal_MtxTransformPoint(m, &in, &t);
                t.x -= p[0];
                t.y -= p[1];
                t.z -= p[2];
                hal_VecNormalize(&t);
                d = 2.0f * (out->x * t.x + out->y * t.y + out->z * t.z);
                t.x -= d * out->x;
                t.y -= d * out->y;
                t.z -= d * out->z;
                uv[0] = (u32)(scale * (1.0f - t.x) * 4096.0f);
                uv[1] = (u32)(scale * (1.0f - t.z) * 4096.0f);
                uv += 2;
                k--;
            }
        }
        count--;
        dl = (u32 *)((u8 *)dl + ((dl[1] & 0x3F000000) >> 0x16));
    }
}

static const char s_str_backdrop_fmt[] = "backdrop/%s";
static const char s_str_mat_name_tpl[] = "P____";
static const char s_str_tex_name_tpl[] = "Q_____";
static const char s_str_idx_fmt[] = "%03ld";

Backdrop *Cutscene_CreateBackdrop(const char *name, u16 w, u16 h, u8 mode) {
    Backdrop *b;
    FontLayer *l;
    s32 palEntries;
    u32 i, y;
    u8 *pixels;
    union { char s[8]; u32 w[2]; } matName;
    union { char s[8]; u32 w[2]; } texName;
    char path[0x40];
    HalTexInfo tex_info;
    HalMaterial mat;

    b = heap_alloc(sizeof(Backdrop), 0x10);
    mem_fill_byte_fast(b, 0, sizeof(Backdrop));
    sprintf(path, (char *)s_str_backdrop_fmt, name);
    F5_PTR_SET(b->image, HalImage, asset_load_file(path));
    b->flags = 0;
    b->tileW = w;
    b->tileH = h;
    b->index = g_CutsceneFadeCount++;
    palEntries = 0x100;
    b->mipCount = 2;
    if ((F5_PTR_GET(b->image, HalImage)->kind & 0xF) == 0) {
        b->mipCount = 1;
        palEntries = 0x10;
    }
    if ((F5_PTR_GET(b->image, HalImage)->kind & 0xF) == 2) {
        b->mipCount = 4;
    }
    if ((F5_PTR_GET(b->image, HalImage)->kind & 0xF) == 3) {
        b->mipCount = 8;
    }
    b->numTiles = ((s32)F5_PTR_GET(b->image, HalImage)->width + b->tileW - 1) / (s32)b->tileW;
    b->numTiles *= ((s32)F5_PTR_GET(b->image, HalImage)->height + b->tileH - 1) / (s32)b->tileH;
    F5_PTR_SET(b->materialIDs, u16, heap_alloc(b->numTiles * 2, 0x10));
    for (i = 0; i < b->numTiles; i++) {
        F5_PTR_GET(b->materialIDs, u16)[i] = 0xFFFF;
    }
    l = heap_alloc(sizeof(FontLayer), 0x10);
    F5_PTR_SET(b->layer, FontLayer, l);
    mem_fill_byte_fast(F5_PTR_GET(b->layer, FontLayer), 0, sizeof(FontLayer));
    F5_PTR_SET(F5_PTR_GET(b->layer, FontLayer)->tiles, u16, heap_alloc(b->numTiles * 2, 0x10));
    __builtin_memcpy(matName.w, (char *)s_str_mat_name_tpl, 6);
    __builtin_memcpy(texName.w, (char *)s_str_tex_name_tpl, 7);
    matName.s[1] = 0x41 + b->index;
    texName.s[1] = 0x41 + b->index;
    mem_fill_byte_fast(&mat, 0, sizeof(HalMaterial));
    mem_fill_byte_fast(&tex_info, 0, sizeof(HalTexInfo));
    name_table_entry_walk(mat.name, matName.s);
    F5_PTR_SET(tex_info.name, char, texName.s);
    tex_info.width = b->tileW;
    tex_info.height = b->tileH;
    tex_info.mipCount = 1;
    tex_info.flags = F5_PTR_GET(b->image, HalImage)->kind | (mode ? 0x2000 : 0);
    F5_PTR_SET(tex_info.palette, void, F5_PTR_GET(b->image, HalImage)->data);
    F5_PTR_SET(tex_info.mip[0], u8, heap_alloc(((s32)b->tileW * (s32)b->tileH * (s32)b->mipCount) / 2, 0x10));
    pixels = F5_PTR_GET(b->image, HalImage)->data + (((F5_PTR_GET(b->image, HalImage)->kind & 0x8000) ? 4 : 3) * palEntries);
    if ((u16)(F5_PTR_GET(b->image, HalImage)->kind & 0xF) == 4 || (u16)(F5_PTR_GET(b->image, HalImage)->kind & 0xF) == 5 ||
        (u16)(F5_PTR_GET(b->image, HalImage)->kind & 0xF) == 2 || (u16)(F5_PTR_GET(b->image, HalImage)->kind & 0xF) == 3) {
        pixels = F5_PTR_GET(b->image, HalImage)->data;
    }
    for (i = 0; i < b->numTiles; i++) {
        u32 tilesX;
        u32 col, row, off;

        sprintf(mat.name + 2, (char *)s_str_idx_fmt, i);
        sprintf(F5_PTR_GET(tex_info.name, char) + 2, (char *)s_str_idx_fmt, i);
        tilesX = (u32)F5_PTR_GET(b->image, HalImage)->width / b->tileW;
        col = i % tilesX;
        row = i / tilesX;
        off = col * b->tileW;
        off += row * b->tileH * F5_PTR_GET(b->image, HalImage)->width;
        off *= b->mipCount;
        off >>= 1;
        for (y = 0; y < b->tileH; y++) {
            u8 *dst = F5_PTR_GET(tex_info.mip[0], u8) + ((y * b->tileW * b->mipCount) >> 1);
            u8 *src = pixels + (off + ((y * F5_PTR_GET(b->image, HalImage)->width * b->mipCount) >> 1));
            c_memcpy(dst, src, ((s32)b->tileW * (s32)b->mipCount) / 2);
        }
        F5_PTR_GET(b->materialIDs, u16)[i] = F5_PTR_GET(l->tiles, u16)[i] = hal_MaterialCreateAuto(&mat, &tex_info, 1);
    }
    heap_free(F5_PTR_GET(tex_info.mip[0], u8));
    l->cols = F5_PTR_GET(b->image, HalImage)->width / b->tileW;
    l->rows = F5_PTR_GET(b->image, HalImage)->height / b->tileH;
    l->scaleX = 1.0f;
    l->scaleY = 1.0f;
    l->rgba.r = 0xFF;
    l->rgba.g = 0xFF;
    l->rgba.b = 0xFF;
    l->rgba.a = 0xFF;
    heap_free(F5_PTR_GET(b->image, HalImage));
    F5_PTR_SET(b->image, HalImage, NULL);
    return b;
}

static const HalMaterial s_backdrop_mat_tpl = {1, 0, 1.0f, 1.0f, 0, 0, "P____"};
#ifdef PC_PORT
static const HalTexInfo s_backdrop_tex_tpl = {{0}, 0, 0, 0, 0, 1, 0, 2, 0, 0};
#else
static const HalTexInfo s_backdrop_tex_tpl = {{NULL}, NULL, (char *)s_str_mat_name_tpl, 0, 0, 1, 0, 2, 0, 0};
#endif

Backdrop *Cutscene_CreateFadeLayer(s16 xsize, s16 ysize) {
    HalMaterial mat;
    HalTexInfo tex_info;
    Backdrop *b;
    FontLayer *l;
    s32 blockSize;
    u32 i;

    mat = s_backdrop_mat_tpl;
    tex_info = s_backdrop_tex_tpl;
#ifdef PC_PORT
    F5_PTR_SET(tex_info.name, char, (char *)s_str_mat_name_tpl);
#endif

    b = heap_alloc(sizeof(Backdrop), 0x10);
    mem_fill_byte_fast(b, 0, sizeof(Backdrop));
    b->tileW = 0x40;
    b->tileH = 0x10;
    b->mipCount = 4;
    b->numTiles = ((s32)xsize + b->tileW - 1) / (s32)b->tileW;
    b->numTiles *= ((s32)ysize + b->tileH - 1) / (s32)b->tileH;
    F5_PTR_SET(b->materialIDs, u16, heap_alloc(b->numTiles * 2, 0x10));
    l = heap_alloc(sizeof(FontLayer), 0x10);
    F5_PTR_SET(b->layer, FontLayer, l);
    mem_fill_byte_fast(l, 0, sizeof(FontLayer));
    F5_PTR_SET(l->tiles, u16, heap_alloc(b->numTiles * 2, 0x10));

    blockSize = ((s32)b->tileW * (s32)b->tileH * (s32)b->mipCount) / 2;
    tex_info.width = b->tileW;
    tex_info.height = b->tileH;
    F5_PTR_SET(tex_info.mip[0], u8, heap_alloc(blockSize, 0x10));
    mem_fill_byte_fast(F5_PTR_GET(tex_info.mip[0], u8), 0xFF, blockSize);

    F5_PTR_GET(tex_info.name, char)[1] = g_CutsceneFadeCount + 0x41;
    mat.name[1] = g_CutsceneFadeCount + 0x41;
    F5_PTR_GET(l->tiles, u16)[0] = F5_PTR_GET(b->materialIDs, u16)[0] = hal_MaterialCreateAuto(&mat, &tex_info, 1);
    heap_free(F5_PTR_GET(tex_info.mip[0], u8));

    l->cols = xsize / b->tileW;
    l->rows = ysize / b->tileH;
    l->scaleY = 1.0f;
    l->scaleX = 1.0f;
    for (i = 1; i < b->numTiles; i++) {
        F5_PTR_GET(l->tiles, u16)[i] = F5_PTR_GET(l->tiles, u16)[0];
        F5_PTR_GET(b->materialIDs, u16)[i] = 0xFFFF;
    }
    b->index = g_CutsceneFadeCount++;
    return b;
}

void Cheat_StartMedalCutscene(u8 *medals, u8 flag) {
    u8 i;
    u8 bronze = 1;
    u8 silver = 1;
    u8 gold = 1;

    for (i = 0; i < 16; i++) {
        u8 v = medals[i];
        if (v < 3) {
            gold = 0;
        }
        if (v < 2) {
            silver = 0;
        }
        if (v == 0) {
            bronze = 0;
        }
    }
    g_CsMedalTier = 0;
    if (bronze) {
        g_CsMedalTier = 1;
    }
    if (silver) {
        g_CsMedalTier = 2;
    }
    if (gold) {
        g_CsMedalTier = 3;
    }
    FettMain_FruteLoop(3, 2, flag);
}

u8 Cutscene_IsPlayable(u8 level, u8 type) {
    u8 ret = 0;

    if (type == 0) {
        ret = 1;
    }
    if (type == 1) {
        ret = 1;
    }
    if (level >= 16) {
        ret = 0;
    }
    if (level == 3 && type == 2) {
        ret = 1;
    }
    if (level == 19 && type == 2) {
        ret = 1;
    }
    return ret;
}

static const char s_str_model_b_lrsp[] = "b_lrsp";
static const char s_str_model_reb_transport[] = "reb_transport";
static const char s_str_model_r_combat[] = "r_combat";

char *Frontend_GetTurretModelName(u8 actorType) {

    u32 kind;

    kind = actorType;
    switch (kind) {
    case ACTORTYPE_NONE:
    case ACTORTYPE_DESTROYABLE:
    case ACTORTYPE_YACHT:
    case ACTORTYPE_TRAIN_PILLAR:
    case ACTORTYPE_LANDING_PLATFORM:
    case ACTORTYPE_POWER_GENERATOR:
    case ACTORTYPE_NON_DESTRUCTIBLE:
        return NULL;
    case ACTORTYPE_TWIN_TURRET:
        return (char *)s_str_model_b_ttu_hi;
    case ACTORTYPE_RADAR_DISH:
        return (char *)s_str_model_b_lrsp;
    case ACTORTYPE_REBEL_TRANSPORT:
        return (char *)s_str_model_reb_transport;
    case ACTORTYPE_REBEL_COMBAT:
        return (char *)s_str_model_r_combat;
    case ACTORTYPE_MEGA_TURRET:
        return (char *)s_str_model_megaturret;
    case ACTORTYPE_REBEL_TURRET:
        return (char *)s_str_model_r_tur_hi;
    case ACTORTYPE_GUN_TURRET:
        return (char *)s_str_model_i_gtu_hi;
    default:
        return NULL;
    }
}

void *Cutscene_NoOp(void) {
    return F5_PTR_GET(g_CsLastInst, void);
}

void Cutscene_UpdateExtraObjects(CsScript *script) {
    u16 i, j;
    CsEvent swapBuf;

    if (script->numEvents <= 1) {
        return;
    }
    for (i = 0; i < script->numEvents; i++) {
        for (j = i + 1; j < script->numEvents; j++) {
            CsEvent *a = &script->events[i];
            CsEvent *b = &script->events[j];
            if (a->frame > b->frame) {
                c_memcpy(&swapBuf, a, sizeof(CsEvent));
                c_memcpy(a, b, sizeof(CsEvent));
                c_memcpy(b, &swapBuf, sizeof(CsEvent));
            }
        }
    }
}

void Cutscene_NoOp2(void *unused0) {

}

void Cutscene_ReleaseResources(void) {
    string_table_free();
    drive_mount_release(g_data_drive);
    c_memcpy(&g_default_display_cfg, &g_CsSavedApp, 0x50);
}

void Cutscene_ClearSlots(void) {
    s32 idx;
    s32 i;
    CsWingRot *entry;

    i = 0;
    do {
        idx = i & 0xFFFF;
        i += 1;
        entry = &g_CsWingRots[idx];
        entry->active = 0;
        entry->from = 0.0f;
    } while ((u32)(i & 0xFFFF) < 0x10U);
    Cutscene_StartWingRot();
}

void Cutscene_AllocSlot(u16 slot, f32 angle, f32 startFrame, f32 endFrame) {
    u16 i;

    for (i = 0; i < 16; i++) {
        if (g_CsWingRots[i].active == 0) {
            g_CsWingRots[i].slot = slot;
            g_CsWingRots[i].active = 1;
            g_CsWingRots[i].start = startFrame;
            g_CsWingRots[i].end = endFrame;
            g_CsWingRots[i].to = angle - 180.0f;
            return;
        }
    }
}

void hob_node_build_xform_mtx(ModelNode *nodeA, ModelNode *nodeB, CsNodeInfo *infoA, CsNodeInfo *infoB, f32 angle) {
    u16 i;

    if (!nodeA || !nodeB) {
        return;
    }
    for (i = 0; i < 2; i++) {
        void *m = (i == 0 ? nodeA : nodeB)->local;
        CsNodeInfo *info = (i == 0 ? infoA : infoB);
        f32 a;

        hal_MtxIdentity(m);
        if (info->flags & 1) {
            vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
        }
        if (info->flags & 2) {
            matrix_scale_mul(m, info->scale.x, info->scale.y, info->scale.z);
        }
        if (info->flags & 4) {
            quat_to_matrix_convert_b(m, info->rot);
        }
        a = (i == 0 ? angle : -angle);
        rot_matrix_angle_fill(m, a);
        if ((info->flags & 9) == 9) {
            vec3_add_inplace(m, info->offset.x + info->pivot.x, info->offset.y + info->pivot.y, info->offset.z + info->pivot.z);
        } else if ((info->flags & 9) == 8) {
            vec3_add_inplace(m, info->offset.x, info->offset.y, info->offset.z);
        } else if (info->flags & 1) {
            vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
        }
    }
}

void Cutscene_ComputeBounds(CsScript *script, f32 unused1) {
    u32 i;

    for (i = 0; i < script->numObjects; i++) {
        u16 list = F5_PTR_GET(g_CsObjects, CsSlot)[i].emitters;
        if (list != 0xFFFF) {
            u16 emitter = Ref_GetId(list);
            if (emitter != 0xFFFF) {
                Vec3 local;
                Vec3 world;
                local.x = 0.0f;
                local.y = -0.1f;
                local.z = -0.4f;
                hal_MtxTransformPoint(&F5_PTR_GET(g_CsObjects, CsSlot)[i].world, &local, &world);
                particle_emitter_set_pos(emitter, &world);
            } else {
                List_Free(list);
                F5_PTR_GET(g_CsObjects, CsSlot)[i].emitters = 0xFFFF;
            }
        }
    }
}

void Cutscene_SendListMessage(u8 slotIdx) {
    u16 list = F5_PTR_GET(g_CsObjects, CsSlot)[slotIdx].emitters;
    if (list != 0xFFFF) {
        u16 id = Ref_GetId(F5_PTR_GET(g_CsObjects, CsSlot)[slotIdx].emitters);
        if (id != 0xFFFF) {
            particle_emitter_destroy(id);
        }
        List_Free(list);
        F5_PTR_GET(g_CsObjects, CsSlot)[slotIdx].emitters = 0xFFFF;
    }
}

void Cutscene_ClearMissiles(void) {
    CsMissileInst *missile;
    u32 i;

    i = 0;
    missile = g_CsMissiles;
    do {
        missile->state = 0;
        i += 1;
        missile += 1;
    } while (i < 0x40U);
}

void Cutscene_FindFreeMissile(void *srcMissile) {
    CsMissileInst *missile;
    u32 i;

    i = 0;
    missile = g_CsMissiles;
    do {
        i += 1;
        if (missile->state == 0) {
            c_memcpy(missile, srcMissile, 0x30);
            return;
        }
        missile += 1;
    } while (i < 0x40U);
}

s32 Cutscene_FindGroup(u32 songKey) {
    u16 ret = 0xFFFF;
    u16 i;

    for (i = 0; i < 94; i++) {
        if (k_CsSongMapTable[i].key == songKey) {
            ret = k_CsSongMapTable[i].val;
            break;
        }
    }
    return ret;
}

void Cutscene_FreeList(s32 listIdx) {
    s32 iter;
    s32 objId;

    do {
        objId = actor_list_iter_begin(g_ObjListIds[listIdx], &iter) & 0xFFFF;
        if (objId == 0xFFFF) {
            break;
        }
        actor_destroy(objId);
    } while (1);
}

void Cutscene_CreateObject(u8 level, u8 type) {
    s32 levelId;

    levelId = level;
    F5_PTR_SET(g_CsYWingInst[0], ModelInst, NULL);
    if (((levelId == 4) && (type == 1)) || ((levelId == 7) && !type)) {
        hob_model_load((char *)s_str_path_cut_ywng, 0, 1, 0x10000);
        F5_PTR_SET(g_CsYWingInst[0], ModelInst, hob_inst_create((char *)s_str_model_cut_ywng));
    }
}

void Cutscene_UpdateYWing(Vec3 *pos, void *rotMtx) {
    ModelInst *inst = F5_PTR_GET(g_CsYWingInst[0], ModelInst);
    if (inst != 0) {
        f32 *m = inst->local;
        hal_MtxSetScale(m, 0.1f, 0.1f, 0.1f);
        rot_matrix_angle_fill(m, __sinf(g_CutsceneTime * 1.2f) * 4.0f);
        sincos_rotate_buffer_scaled(m, __sinf(g_CutsceneTime * 2.0f) * 1.5f);
        vec3_add_inplace(m, 0.0f, 0.089999996f, 0.49f);
        quat_to_matrix_convert_b(m, rotMtx);
        vec3_add_inplace(m, pos->x, pos->y, pos->z);
    }
}

void Cutscene_ShutdownWorld(void) {
    speech_shutdown();
    Subtitles_Shutdown();
    World_Shutdown();
}

u8 Cutscene_BytesDiffer(const u8 *a, const u8 *b, u32 len) {
    u16 i;

    for (i = 0; i < len; i++) {
        if (a[i] != b[i]) {
            return 1;
        }
    }
    return 0;
}

u8 Cutscene_FindNode(ModelInst *model, const u8 *name, s32 flag) {
    const u8 *rec = F5_PTR_GET(F5_PTR_GET(model->def, ModelDef)->locators, u8);

    while (*rec != 0) {
        s32 i = 0;
        while (i < 6) {
            if (rec[i] != name[i]) {
                goto next;
            }
            if (rec[i] == 0) {
                break;
            }
            i++;
        }
        if (rec[i] == name[i] && rec[i] == 0) {
            return flag < (s32)rec[7];
        }
next:
        rec = rec + (u32)rec[7] * 0x24 + 8;
    }
    return 0;
}

f32 Cutscene_GetFrameTime(void) {
    HalFrameTiming timing;
    f32 t;
    f32 rem;

    sample_frame_time_ratios(&timing);
    t = timing.flipTime;
    g_RenderFrameCount++;
    rem = float_fmod_wrap(t, timing.refreshPeriod);
    if (rem > 0.0f) {
        if ((rem / timing.refreshPeriod) < 0.5f) {
            t -= rem;
        } else {
            t = (t + timing.refreshPeriod) - rem;
        }
    }
    if (t <= 0.0f) {
        t = 0.016666668f;
    }
    return t;
}

void Cutscene_FadeBegin(void *layerPool, HalView *view, f32 rate) {
    FontLayer *l;
    if (F5_PTR_GET(g_CutsceneFade, Backdrop) == NULL) {
        g_CutsceneFadeFull = 0;
        g_CutsceneFadeRate = rate * 30.0f;
        F5_PTR_SET(g_CutsceneFade, Backdrop, Cutscene_CreateFadeLayer(0x40, 0x10));
        l = F5_PTR_GET(F5_PTR_GET(g_CutsceneFade, Backdrop)->layer, FontLayer);
        l->scaleX = (f32)view->width / 64.0f;
        l->scaleY = (f32)view->height / 16.0f;
        l->x = -((f32)view->width * 0.5f);
        l->y = -((f32)view->height * 0.5f);
        l->z = -100.0f;
        l->flags |= 0x02400003;
        ui_layer_list_insert_sorted(layerPool, l, 0);
        LayerPool_SetVisible(layerPool, l, 1);
    }
    if (!(g_render_opt_flags & 0x80)) {
        attract_state_word_set_b(8);
    }
}

u8 Cutscene_FadeIsActive(void) {
    return F5_PTR_GET(g_CutsceneFade, Backdrop) != NULL;
}

u8 Cutscene_FadeUpdate(void *layerPool, void *view, f32 dt) {
    if (F5_PTR_GET(g_CutsceneFade, Backdrop) != NULL) {
        Backdrop *fade = F5_PTR_GET(g_CutsceneFade, Backdrop);
        f32 a = g_CutsceneFadeRate * dt + (f32)F5_PTR_GET(fade->layer, FontLayer)->rgba.a;
        if (a > 255.0f) {
            F5_PTR_GET(fade->layer, FontLayer)->rgba.a = 0xFF;
            if (++g_CutsceneFadeFull > 6) {
                return 1;
            }
        } else {
            F5_PTR_GET(fade->layer, FontLayer)->rgba.a = (u8)a;
        }
    }
    return 0;
}

void Cutscene_FadeEnd(void *layerPool, void *unused1) {
    if (F5_PTR_GET(g_CutsceneFade, Backdrop) != NULL) {
        ui_layer_list_remove(layerPool, F5_PTR_GET(F5_PTR_GET(g_CutsceneFade, Backdrop)->layer, FontLayer));
        F5_PTR_SET(g_CutsceneFade, Backdrop, NULL);
        if (!(g_render_opt_flags & 0x80)) {
            attract_state_word_set_a(8);
        }
    }
}

FontLayer *Cutscene_GetBackdropLayer(Backdrop *backdrop) {
    return F5_PTR_GET(backdrop->layer, FontLayer);
}

f32 Cutscene_GetFadeProgress(void) {
    f32 progress;

    progress = 1.0f;
    if (F5_PTR_GET(g_CutsceneFade, Backdrop) != NULL) {
        Backdrop *fade = F5_PTR_GET(g_CutsceneFade, Backdrop);
        progress = 1.0f - ((f32)(s32)F5_PTR_GET(fade->layer, FontLayer)->rgba.a / 255.0f);
    }
    return progress;
}
