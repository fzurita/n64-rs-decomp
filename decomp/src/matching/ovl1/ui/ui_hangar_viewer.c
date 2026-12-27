/* Merged Pure-C TU: ovl1/ui/ui_hangar_viewer (15 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum ScrollerState {
    SCROLLER_INIT_LOGO   = 0,
    SCROLLER_LOGO_RECEDE = 1,
    SCROLLER_TEXT_CRAWL  = 2,
    SCROLLER_PAN_PLANET  = 3,
    SCROLLER_FLYBY       = 4
} ScrollerState;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    f32 m[12];
} HalMatrix;
typedef struct HalNode {
    F5_PTR_CELL(struct HalNode) next;
    F5_PTR_CELL(struct HalNode) prev;
    u8 pad08[0x14];
    HalMatrix local;
} HalNode;
typedef struct ModelDefRoot {
    u8 pad00[0x10];
    F5_PTR_CELL(void) objs;
} ModelDefRoot;
typedef struct {
    u8 pad00[0x10];
    F5_PTR_CELL(ModelDefRoot) root;
    u8 pad14[0x30];
    f32 sphereScale;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
    u8 pad08[0x04];
    HalNode node;
} ModelInst;
typedef struct {
    F5_PTR_CELL(HalNode) root;
    F5_PTR_CELL(void) lights;
    F5_PTR_CELL(void) bitmaps;
    F5_PTR_CELL(void) backBitmaps;
    s32 width;
    s32 height;
    s32 centerX;
    s32 centerY;
    f32 fovDeg;
    f32 zNear;
    f32 zFar;
    s32 viewMatrixWord0;
} HalView;
typedef struct Actor {
    u8 pad00[0x10];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
} Actor;
typedef struct {
    F5_PTR_CELL(char) name;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(Actor) actor;
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
} ScrollerModel;
typedef struct {
    F5_PTR_CELL(ModelInst) inst;
    f32 routePos;
    u8 sound[0x44];
    u8 vol;
    u8 pad4D[3];
    Vec3 pos;
    Vec3 rot;
    Vec3 prevPos;
    Vec3 route;
    Vec3 origin;
    F5_PTR_CELL(void) craftFX;
} ScrollerCraft;
typedef struct ScrollerPoly {
    u32 flags;
    u32 renderMode;
    u32 material;
    u16 v0, v1, v2, v3;
    u16 uv[4][2];
    u8 rgba[4];
} ScrollerPoly;
typedef struct ScrollerLetter {
    u32 next;
    u32 prev;
    F5_PTR_CELL(ScrollerPoly) polys;
    u32 numPolys;
    ScrollerPoly poly;
} ScrollerLetter;
typedef struct ScrollerLine {
    u8 pad00[0xC];
    u32 flags;
    u8 pad10[4];
    u32 numVerts;
    u8 pad18[0xC];
    F5_PTR_CELL(Vec3) objVerts;
    u8 pad28[0x34];
    F5_PTR_CELL(Vec3) verts;
} ScrollerLine;
typedef struct HalTextNode {
    u8 pad00[0x14];
    u32 flags;
    u32 reserved;
    u8 local[0x30];
} HalTextNode;
typedef struct Mtx {
    f32 m[12];
} Mtx;
typedef struct ReverbCfg {
    u16 durMs;
    u16 delayMs0;
    u8 pad04[0xE];
    u8 level0;
    u8 pad13[7];
    u8 tapCount;
    u8 mixLevel;
    u8 coeffsOn;
    u8 pad1D;
    u16 coeff0;
    u16 coeff1;
    u16 coeff2;
    u16 coeff3;
} ReverbCfg;
typedef struct ItemNode {
    F5_PTR_CELL(struct ItemNode) next;
    u8 pad04[0x58];
    F5_PTR_CELL(void) data;
} ItemNode;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(ItemNode) head;
} ItemList;
typedef struct ListNode {
    F5_PTR_CELL(struct ListNode) next;
    F5_PTR_CELL(struct ListNode) prev;
} ListNode;
typedef struct PolyGroupListHead {
    u8 pad00[0x20];
    F5_PTR_CELL(ListNode) head;
} PolyGroupListHead;
typedef struct MeshListHead {
    u8 pad00[0x10];
    F5_PTR_CELL(ListNode) head;
} MeshListHead;

extern u8 g_ScrollerFlyByCraftCount[];
extern s32 g_ScrollerSong;
extern s32 g_GameThreadId;
extern u8 g_ScrollerTextIds[];
extern ReverbCfg g_ScrollerReverb;
extern u8 g_ScrollerListener[];
extern f32 g_ScrollerFlySpeed;
extern Vec3 g_ScrollerPrevEar;
extern u8 g_ScrollerLodDist[];
extern s32 k_str_scroller_model_vwing;
extern s32 k_str_scroller_model_awing;
extern s32 k_str_scroller_model_xwing;
extern s32 k_str_scroller_pkg_vwing;
extern s32 k_str_scroller_pkg_awing;
extern s32 k_str_scroller_pkg_xwing;
extern u8 g_SelectedCraft;
extern F5_PTR_CELL(void) g_ScrollerBufB;
extern F5_PTR_CELL(void) g_ScrollerBufC;
extern F5_PTR_CELL(void) g_ScrollerLevel;
extern F5_PTR_CELL(char) g_ScrollerCraftModels[][4];
extern F5_PTR_CELL(char) g_ScrollerCraftPackages[][4];
extern ScrollerModel g_ScrollerObjs[2];
extern ScrollerCraft g_ScrollerFlyObjs[];
extern F5_PTR_CELL(ScrollerLetter) g_ScrollerLetters;
extern Mtx g_ScrollerMatrix;
extern u8 g_ScrollerViewMatrix[];
extern u8 g_ScrollerTextColour[4];

extern void hal_MtxInverse(void *, void *);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern void heap_free(void *);
extern void hob_inst_destroy(void *);
extern void rot_matrix_angle_fill(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);

extern s32 pad_records_pump(void);
extern s32 ring_cursor_zeroer(void);
extern s32 dl_frame_seal(void);
extern void present_barrier_and_frame_record_drain(void);
extern s32 frame_post_seal_gc(void);
extern u8 dl_segment_begin(void *);
extern s32 dc0_retry_wait(void);
extern s32 frame_counter_reset(void);
extern s32 dl_color_store_and_coldtbl_gradient_set(s8, s8, s8, f32, f32);
extern s32 Model_InitSystem(u8);
extern void cast_walk_rec_init_triple(HalMatrix *, f32, f32, f32);
extern s32 sprintf(char *, char *, ...);
extern void Glow_Draw(void *, Vec3 *, f32);
extern u16 Glow_LoadTexture(void *);
extern void TexAnim_Init(s32);
extern void hob_model_init(void);
extern void hob_model_load(char *, void *, s32, s32);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void ui_layer_list_insert_sorted(void *, void *, s32);
extern void *LayerPool_BuildDrawList(void *);
extern void LayerPool_SetVisible(void *, void *, s32);
extern void Camera_SplineLookAtEx(Vec3 *, Vec3 *, Vec3 *, Vec3 *, f32, f32, f32);
extern f32 math_ease_in_out_quad(f32);
extern void save_unlock_flag_set(u8);
extern u8 save_unlock_flag_get(u8);
extern void pad_button_states_update(void);
extern u32 Input_GetMenuKeys(u8);
extern void sndSeqVolume(s32, s32, s32, s32);
extern void sndVolume(s32, s32, s32);
extern void sndSilence(void);
extern u8 sndIsIdle(void);
extern s32 sndFXStart(s32, s32, s32);
extern void * backdrop_jpeg_create(void *, s32, s16, s16, s32, s32);
extern void Backdrop_Release(void *);
extern void Backdrop_SetPosition(void *, s16, s16);
extern void *Backdrop_GetLayer(void *);
extern void Fade_Begin(void *, HalView *, f32);
extern u8 Fade_Update(void *, HalView *, f32);
extern u8 Fade_IsActive(void);
extern void Fade_End(void *, HalView *);
extern f32 frame_timer_step_dt(void);
extern s32 dl_color_bytes_store(s32, s32, s32);
extern s32 tex_alt_state_flag_set(s32);
extern u32 hal_SetDefaultRenderMode(s32);
extern void *level_objects_load(void *);
extern void *LayerPool_Create(s32);
extern void Font_Load(void *, u16, u16, u16);
extern void *memcpy(void *, const void *, u32);
extern void c_memcpy(void *, void *, u32);
extern void *heap_alloc(u32, s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern s32 node_pending_pair_clear(void *);
extern void hal_MtxIdentity(void *);
extern u32 strlen(u8 *);
extern u8 *string_table_get(u8);
extern u16 Font_GetSolidMaterial(s32, u8);
extern u16 Font_GetAlphaMaterial(s32, u8);
extern s16 Font_GetCharWidth(s32, u8);
extern s32 sound_load_song_data(s32, s32);
extern s32 Audio_PushGroup(u16);
extern void * sound_get_song_data(s32);
extern u32 sndSeqPlay(u16, u16, void *, void *);
extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void sndAddEmitterEx(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern void sndAddStudioInput(ReverbCfg *);
extern void sndAddListener(void *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, f32, f32, f32, s32, s32);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern void sndUpdateListener(void *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, s32);
extern Actor *Actor_FindIn(void *, char *);
extern Actor *level_spline_find_by_name(void *, Vec3 *, char *);
extern void *Glow_Create(ModelInst *);
extern ModelInst *hob_inst_create(char *);
extern void hob_mesh_scale_vertex_colors(void *, f32 *);
extern void Model_SetDrawFlags(ModelInst *, void *, s32, s32);
extern void Camera_SplineLookAt(Vec3 *, Vec3 *, Vec3 *, Vec3 *, f32);
extern char *Hangar_ExtractModelName(char *);
extern s32 string_compare_strlen_bound(void *, void *);
extern void Font_Detach(u32);
extern s32 desc_chunk_list_append(void *);
extern void sndRemoveStudioInput(void);
void Scroller_InitView(void);
f32 ui_hangar_text_layout(u8 row, HalTextNode *node);
void ui_hangar_audio_init(u8 idx);
void ui_hangar_audio_update(f32 dt, f32 yOff, u32 group);
void ui_hangar_models_init(u8 idx);
void Scroller_LoadPlayerCraft(u8 chapter);
void Scroller_Free(void);
void ui_hangar_list_clear(void *node);
void Scroller_FreeObjects(ItemList *list);
void Scroller_FreeFlyBy(u8 chapter);
s32 *ui_hangar_camera_update(f32 yOff);
void Scroller_HwCallLocked(s32 unused0);
void ui_hangar_list_append(PolyGroupListHead *list, ListNode *node);
void ui_hangar_node_append(MeshListHead *list, ListNode *node);

#define LIST_PREPEND(head, nd) do { \
    if (F5_PTR_SET((nd)->next, HalNode, F5_PTR_GET((head), HalNode)) != NULL) { \
        F5_PTR_SET(F5_PTR_GET((nd)->next, HalNode)->prev, HalNode, (nd)); \
    } \
    F5_PTR_SET((nd)->prev, HalNode, NULL); \
    F5_PTR_SET((head), HalNode, (nd)); \
} while (0)
extern HalView g_ScrollerView;

void ui_hangar_viewer_run(u8 mode, u8 chapter) {
    char name[0x20];
    HalNode node;
    u8 planetOn;
    u8 finished;
    u8 sfxDone;
    u8 state;
    s32 frame;
    f32 camY;
    f32 planetZ;
    f32 fogStart;
    f32 fogEnd;
    f32 speed;
    f32 timer;
    f32 tail;
    void *planet;
    f32 flyT;
    f32 phase3;
    f32 dt;

    Scroller_InitView();
    sprintf(name, "planet_%d", chapter);
    planet = backdrop_jpeg_create(name, 2, 0x40, 0x20, 0, g_GameThreadId);
    camY = -5.0f;
    fogEnd = 1.1f;
    fogStart = 15.0f;
    planetZ = 10.6f;
    planetOn = 1;
    frame = 0;
    sfxDone = 0;
    state = 0;
    Backdrop_SetPosition(planet, -0x140, 0x96);
    ui_layer_list_insert_sorted(F5_PTR_GET(g_ScrollerBufC, void), Backdrop_GetLayer(planet), 0xA);
    flyT = 0.0f;
    phase3 = 0.0f;
    timer = 0.0f;
    tail = 0.0f;
    hob_model_init();
    hob_model_load("frontend/starwars/starwars", NULL, 0, 0);
    Scroller_LoadPlayerCraft(chapter);
    ui_hangar_models_init(chapter);
    ui_hangar_audio_init(chapter);
    TexAnim_Init(4);
    Glow_LoadTexture("frontend/ref_TM");
    speed = (ui_hangar_text_layout(chapter, &node) / 28.8f) * 1.05f;

    while (1) {
        u8 seen;
        dt = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        finished = 0;
        dc0_retry_wait();
        ring_cursor_zeroer();
        timer += dt;
        F5_PTR_SET(g_ScrollerView.root, HalNode, NULL);
        F5_PTR_SET(g_ScrollerView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_ScrollerBufC, void)));
        ui_hangar_camera_update(flyT);
        ui_hangar_audio_update(dt, flyT, chapter);
        LIST_PREPEND(g_ScrollerView.root, &F5_PTR_GET(g_ScrollerObjs[0].inst, ModelInst)->node);
        Model_InitSystem(1);
        dl_segment_begin(&g_ScrollerView);
        frame_counter_reset();
        F5_PTR_SET(g_ScrollerView.root, HalNode, NULL);
        F5_PTR_SET(g_ScrollerView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_ScrollerBufB, void)));
        switch (state) {
        case SCROLLER_INIT_LOGO:
            cast_walk_rec_init_triple(&node.local, 0.6f, camY, 4.2f);
            sincos_rotate_buffer_scaled(&node.local, -72.0f);
            vec3_add_inplace(&node.local, 0.0f, -0.12f, 0.0f);
            LIST_PREPEND(g_ScrollerView.root, &node);
            state = 1;
        case SCROLLER_LOGO_RECEDE:
            planetZ += dt * 10.0f;
            if (planetZ > 140.0f) {
                planetOn = 0;
                state = 2;
                fogStart = 15.0f;
                fogEnd = 1.5f;
            }
            if (planetZ > 90.0f) {
                camY -= (dt * speed) / 1.65f;
                goto draw_crawl;
            }
            break;
        case SCROLLER_TEXT_CRAWL:
            camY -= (dt * speed) / 1.65f;
            if (timer > 82.5f) {
                fogEnd += dt * 0.5f;
                if (fogEnd >= 2.5f) {
                    state = 3;
                    break;
                }
            }
        draw_crawl:
            cast_walk_rec_init_triple(&node.local, 0.2f, camY, 4.2f);
            sincos_rotate_buffer_scaled(&node.local, -72.0f);
            vec3_add_inplace(&node.local, 0.0f, -0.12f, 0.0f);
            LIST_PREPEND(g_ScrollerView.root, &node);
            break;
        case SCROLLER_PAN_PLANET: {
            f32 y;
            phase3 += dt * 0.25f;
            if (phase3 > 1.0f) {
                phase3 = 1.0f;
            }
            flyT = math_ease_in_out_quad(phase3) * 5.0f;
            y = 150.0f;
            if (flyT > 2.1f) {
                y = 150.0f - (((flyT - 2.1f) * 128.0f) / 2.9f);
            }
            Backdrop_SetPosition(planet, -0x140, (s16) (s32) y);
            if (phase3 == 1.0f) {
                ui_hangar_list_clear(&node);
                fogEnd = 1.5f;
                state = 4;
                fogStart = 20.0f;
            }
            break;
        }
        case SCROLLER_FLYBY: {
            u8 n;
            tail += dt;
            if ((tail > 0.3f) && !sfxDone) {
                sndFXStart(0x24, 0x73, 0x40);
                sfxDone = 1;
            }
            for (n = 0; n < g_ScrollerFlyByCraftCount[chapter]; n++) {
                HalMatrix *m;
                f32 t;
                Vec3 eye;
                g_ScrollerFlyObjs[n].routePos += dt / 7.0f;
                m = &F5_PTR_GET(g_ScrollerFlyObjs[n].inst, ModelInst)->node.local;
                if (g_ScrollerFlyObjs[n].routePos > 0.98f) {
                    finished = 1;
                }
                {
                    f32 r;
                    t = g_ScrollerFlyObjs[n].routePos;
                    if (t < 0.0f) {
                        r = 0.0f;
                    } else if (t > 1.0f) {
                        r = 1.0f;
                    } else {
                        if (((u32) m & ~(u32) m)) {
                            r = t;
                        }
                        r = t;
                    }
                    t = r;
                }
                hal_MtxSetScale(m, 0.0125f, 0.0125f, 0.0125f);
                Camera_SplineLookAtEx(&g_ScrollerFlyObjs[n].route, &g_ScrollerFlyObjs[n].origin, &g_ScrollerFlyObjs[n].pos, &g_ScrollerFlyObjs[n].rot, 4.0f, 0.0125f, t);
                rot_matrix_angle_fill(m, g_ScrollerFlyObjs[n].rot.z);
                sincos_rotate_buffer_scaled(m, g_ScrollerFlyObjs[n].rot.x);
                rot_matrix_angle_neg_call(m, g_ScrollerFlyObjs[n].rot.y);
                g_ScrollerFlyObjs[n].pos.x += 0.625f;
                g_ScrollerFlyObjs[n].pos.y += 1.375f;
                vec3_add_inplace(m, g_ScrollerFlyObjs[n].pos.x, g_ScrollerFlyObjs[n].pos.y, g_ScrollerFlyObjs[n].pos.z);
                Model_Draw(&g_ScrollerView, F5_PTR_GET(g_ScrollerFlyObjs[n].inst, ModelInst), &g_ScrollerFlyObjs[n].pos, F5_PTR_GET(F5_PTR_GET(g_ScrollerFlyObjs[n].inst, ModelInst)->def, ModelDef)->sphereScale * 0.0125f);
                eye.x = 0.0f;
                eye.y = flyT;
                eye.z = 0.0f;
                Glow_Draw(F5_PTR_GET(g_ScrollerFlyObjs[n].craftFX, void), &eye, 6.0f);
            }
            break;
        }
        }
        if (planetOn == 1) {
            ScrollerModel *obj = &g_ScrollerObjs[planetOn];
            HalMatrix *m = &F5_PTR_GET(g_ScrollerObjs[1].inst, ModelInst)->node.local;
            obj->pos.z = planetZ;
            hal_MtxSetScale(m, obj->scale.x * 0.2f, obj->scale.y * 0.2f, obj->scale.z * 0.2f);
            sincos_rotate_buffer_scaled(m, obj->rot.x);
            rot_matrix_angle_neg_call(m, obj->rot.y);
            rot_matrix_angle_fill(m, obj->rot.z);
            vec3_add_inplace(m, obj->pos.x, obj->pos.y, obj->pos.z * 0.2f);
            if (((u32) obj << 1) & 1U) { pad_records_pump(); }
            if (((u32) obj << 2) & 1U) { pad_records_pump(); }
            if (((u32) obj << 3) & 1U) { pad_records_pump(); }
            if (((u32) obj << 4) & 1U) { pad_records_pump(); }
            if (((u32) obj << 5) & 1U) { pad_records_pump(); }
            if (((u32) obj << 6) & 1U) { pad_records_pump(); }
            if (((u32) obj << 7) & 1U) { pad_records_pump(); }
            LIST_PREPEND(g_ScrollerView.root, &F5_PTR_GET(g_ScrollerObjs[1].inst, ModelInst)->node);
        } else {
            frame++;
            if (frame == 4) {
                hob_inst_destroy(F5_PTR_GET(g_ScrollerObjs[1].inst, ModelInst));
                F5_PTR_SET(g_ScrollerObjs[1].inst, ModelInst, NULL);
            }
            if (frame == 8) {
                LayerPool_SetVisible(F5_PTR_GET(g_ScrollerBufC, void), Backdrop_GetLayer(planet), 1);
            }
        }
        dl_color_store_and_coldtbl_gradient_set(0, 0, 0, fogStart, fogEnd);
        Model_InitSystem(0);
        dl_segment_begin(&g_ScrollerView);
        dl_frame_seal();
        frame_post_seal_gc();
        { u8 u = save_unlock_flag_get((u8) (chapter + 1)); u16 s = 0; if (u) s = (Input_GetMenuKeys(mode) & 0x9000) != 0; seen = s; }
        if (Fade_Update(F5_PTR_GET(g_ScrollerBufB, void), &g_ScrollerView, dt)) {
            break;
        }
        if ((seen || finished) && !Fade_IsActive()) {
            sndSeqVolume(0, 0x12C, g_ScrollerSong, 1);
            sndVolume(0, 0x12C, 0xFE);
            Fade_Begin(F5_PTR_GET(g_ScrollerBufB, void), &g_ScrollerView, 16.0f);
        }
    }
    sndSilence();
    while (!sndIsIdle()) {
    }
    present_barrier_and_frame_record_drain();
    Fade_End(F5_PTR_GET(g_ScrollerBufB, void), &g_ScrollerView);
    Backdrop_Release(planet);
    Scroller_HwCallLocked(chapter);
    Scroller_FreeFlyBy(chapter);
    Scroller_FreeObjects(&node);
    Scroller_Free();
    save_unlock_flag_set((u8) (chapter + 1));
}

void Scroller_InitView(void) {
    g_ScrollerView.width = 0x280;
    g_ScrollerView.height = 0x12C;
    g_ScrollerView.centerX = 0x140;
    F5_PTR_SET(g_ScrollerView.lights, void, 0);
    F5_PTR_SET(g_ScrollerView.bitmaps, void, 0);
    F5_PTR_SET(g_ScrollerView.backBitmaps, void, 0);
    g_ScrollerView.centerY = 0x96;
    g_ScrollerView.fovDeg = 45.0f;
    g_ScrollerView.zNear = 0.1171875f;
    g_ScrollerView.zFar = 78.125f;
    hal_SetDefaultRenderMode(0);
    dl_color_bytes_store(0, 0, 0);
    tex_alt_state_flag_set(1);
    F5_PTR_SET(g_ScrollerBufC, void, LayerPool_Create(8));
    F5_PTR_SET(g_ScrollerBufB, void, LayerPool_Create(8));
    Font_Load(F5_PTR_GET(g_ScrollerBufC, void), 3, 1, 0x10);
    F5_PTR_SET(g_ScrollerLevel, void, level_objects_load("frontend/starwars"));
}

static __inline__ void Scroller_InitRow(ScrollerLetter *l, u16 mat, f32 x, f32 y, f32 sx, f32 sy, Vec3 *verts, u16 vIdx, const u8 *rgba) {
    s32 jj, ii;
    s32 k;
    ScrollerPoly *p = &l->poly;

    l->prev = 0;
    l->next = 0;
    F5_PTR_SET(l->polys, ScrollerPoly, p);
    l->numPolys = 1;
    l->poly.flags = 0xC;
    p->renderMode = 0x0A0C9005;
    p->material = 0;
    l->poly.flags |= 0x82;
    p->material = (u32)mat << 16;
    p->v1 = vIdx + 1;
    p->v2 = vIdx + 3;
    p->v3 = vIdx + 2;
    p->v0 = vIdx;
    p->uv[3][0] = 0;
    p->uv[1][1] = 0;
    p->uv[0][1] = 0;
    p->uv[0][0] = 0;
    p->uv[3][1] = 0xFC0;
    p->uv[2][1] = 0xFC0;
    p->uv[2][0] = 0xFC0;
    p->uv[1][0] = 0xFC0;
    memcpy(l->poly.rgba, rgba, 4);

    k = 0;
    for (jj = 0; jj < 2; jj++) {
        for (ii = 0; ii < 2; ii++) {
            verts[k].y = sy * ((f32)jj + -0.5f) + y;
            verts[k].z = 0.0f;
            verts[k].x = sx * ((f32)ii + -0.5f) + x;
            k++;
        }
    }
}

f32 ui_hangar_text_layout(u8 row, HalTextNode *node) {
    u8 spaceIdx[16];
    Vec3 verts[512];
    u8 *text;
    u8 *p;
    u8 *lineBreak;
    u16 count;
    u16 i;
    s32 rowIdx;
    f32 y;
    u8 ch;

    text = string_table_get(g_ScrollerTextIds[row]);
    count = 0;
    for (i = 0; i < strlen(text); i++) {
        if (text[i] != '\n' && text[i] != '*') {
            count++;
        }
    }

    F5_PTR_SET(g_ScrollerLetters, ScrollerLetter, heap_alloc(count * sizeof(ScrollerLetter), 0));
    p = text;
    lineBreak = NULL;
    rowIdx = 0;
    mem_fill_byte_fast(node, 0, sizeof(HalTextNode));
    y = 0.0f;

    do {
        ScrollerLine *trow = heap_alloc(sizeof(ScrollerLine), 0);
        u32 vertIdx;
        u8 spaces;
        f32 x;
        f32 sx;
        f32 sy;
        u8 centre;
        u8 *lineStart;
        s32 savedRow;
        u8 lastCh;

    retry:
        F5_PTR_SET(trow->verts, Vec3, NULL);
        mem_fill_byte_fast(trow, 0, 0x5C);
        trow->flags = 0x60009;
        spaces = 0;
        vertIdx = 0;
        x = 0.0f;
        sx = 1.0f;
        sy = 1.0f;
        centre = 0;
        lineStart = p;
        savedRow = rowIdx;

        for (;;) {
            lastCh = 0;
            ch = *p++;
            if (ch == '\n' || ch == 0 || lineBreak == p || (x > 7.7f && ch == ' ')) {
                lineBreak = NULL;
                if (vertIdx != 0) {
                    F5_PTR_SET(trow->objVerts, Vec3, heap_alloc(vertIdx * 12, 0));
                    F5_PTR_SET(trow->verts, Vec3, F5_PTR_GET(trow->objVerts, Vec3));
                    c_memcpy(F5_PTR_GET(trow->verts, Vec3), verts, vertIdx * 12);
                }
                trow->numVerts = vertIdx;
                node_pending_pair_clear(trow);

                if (vertIdx != 0) {
                    f32 lastX = F5_PTR_GET(trow->verts, Vec3)[vertIdx - 4].x + (f32)Font_GetCharWidth(3, lastCh) * 0.015625f * sx;
                    if (centre) {
                        f32 off = (8.7f - lastX) * 0.5f;
                        for (i = 0; i < vertIdx; i++) {
                            F5_PTR_GET(trow->verts, Vec3)[i].x += off;
                        }
                    } else {
                        f32 off = (8.7f - lastX) / (f32)spaces;
                        if (off < -0.1f) {
                            heap_free(F5_PTR_GET(trow->verts, Vec3));
                            lineBreak = p - 2;
                            while (*lineBreak != ' ') {
                                lineBreak--;
                            }
                            lineBreak++;
                            p = lineStart;
                            rowIdx = savedRow;
                            goto retry;
                        }
                        if (ch != '\n' && ch != 0) {
                            for (i = 0; i < spaces; i++) {
                                u16 j;
                                for (j = spaceIdx[i]; j < vertIdx; j++) {
                                    F5_PTR_GET(trow->verts, Vec3)[j].x += off;
                                }
                            }
                        }
                    }
                    for (i = 0; i < vertIdx; i++) {
                        F5_PTR_GET(trow->verts, Vec3)[i].x -= 4.35f;
                    }
                }
                ui_hangar_node_append(node, trow);
                y += 1.2f;
                break;
            }
            switch (ch) {
            case ' ':
                spaceIdx[spaces++] = (u8)vertIdx;
                x += 0.28f;
                break;
            case '*':
                centre = 1;
                break;
            case '{':
                sx = 1.2f;
                sy = 1.8f;
                x = 0.100000024f;
                break;
            case '}':
                sx = 0.86956525f;
                sy = 0.7692308f;
                x = -0.065217376f;
                break;
            default: {
                u16 alpha = Font_GetAlphaMaterial(3, ch);
                u16 solid = Font_GetSolidMaterial(3, ch);
                u16 mat = (alpha != 0xFFFF) ? alpha : solid;
                lastCh = ch;
                Scroller_InitRow(&F5_PTR_GET(g_ScrollerLetters, ScrollerLetter)[rowIdx], mat, x, y, sx, sy, &verts[vertIdx], vertIdx, g_ScrollerTextColour);
                ui_hangar_list_append(trow, &F5_PTR_GET(g_ScrollerLetters, ScrollerLetter)[rowIdx]);
                vertIdx += 4;
                rowIdx++;
                x += (f32)Font_GetCharWidth(3, ch) * 0.015625f * sx;
                break;
            }
            }
        }
    } while (ch != 0);

    node->flags = 0;
    hal_MtxIdentity(node->local);
    return y;
}

static __inline__ Mtx *Scroller_SetMatrix(f32 y) {
    hal_MtxSetScale(&g_ScrollerMatrix, 0.625f, 0.625f, 1.0f);
    vec3_add_inplace(&g_ScrollerMatrix, 0.0f, y, 0.0f);
    hal_MtxInverse(g_ScrollerViewMatrix, &g_ScrollerMatrix);
    return &g_ScrollerMatrix;
}

void ui_hangar_audio_init(u8 idx) {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 zero;
    Mtx *m = NULL;
    u8 i;

    mem_fill_byte_fast(&zero, 0, sizeof(Vec3));
    Audio_PushGroup(2);
    sound_load_song_data(g_GameThreadId, 2);
    sndVolume(0x7F, 0x32, 0xFE);
    sndVolume(0x78, 0x32, 0xFD);

    g_ScrollerReverb.durMs = 0xA0;
    g_ScrollerReverb.tapCount = 1;
    g_ScrollerReverb.delayMs0 = 0xA0;
    g_ScrollerReverb.level0 = 0x78;
    g_ScrollerReverb.mixLevel = 0x32;
    g_ScrollerReverb.coeffsOn = 1;
    g_ScrollerReverb.coeff0 = 0x51E;
    g_ScrollerReverb.coeff1 = 0xF5C;
    g_ScrollerReverb.coeff2 = 0x1999;
    g_ScrollerReverb.coeff3 = 0x800;
    sndAddStudioInput(&g_ScrollerReverb);

    g_ScrollerSong = sndSeqPlay(2, 2, sound_get_song_data(2), 0);

    for (i = 0; i < g_ScrollerFlyByCraftCount[idx]; i++) {
        Vec3 *epos = &g_ScrollerFlyObjs[i].pos;
        u8 *name;
        m = Scroller_SetMatrix(0.0f);
        name = (u8 *)F5_PTR_GET(g_ScrollerCraftModels[idx][i], char);
        if (name == NULL) {
            break;
        }
        switch (*name) {
        case 'a':
            sndAddEmitter(g_ScrollerFlyObjs[i].sound, epos, &zero, 10.0f, 0.3f, 0xF, 0xE, 0, 0);
            g_ScrollerFlyObjs[i].vol = 0x78;
            break;
        case 'x':
            sndAddEmitter(g_ScrollerFlyObjs[i].sound, epos, &zero, 10.0f, 0.5f, 0xF, 0xD, 0, 0);
            g_ScrollerFlyObjs[i].vol = 0x78;
            break;
        case 's':
            sndAddEmitter(g_ScrollerFlyObjs[i].sound, epos, &zero, 10.0f, 0.0f, 0xF, 0x12, 0x78, 0);
            g_ScrollerFlyObjs[i].vol = 0x5A;
            break;
        case 'v':
            sndAddEmitter(g_ScrollerFlyObjs[i].sound, epos, &zero, 10.0f, 0.3f, 0xF, 0x11, 0x78, 0);
            g_ScrollerFlyObjs[i].vol = 0x64;
            break;
        case 'y':
            sndAddEmitter(g_ScrollerFlyObjs[i].sound, epos, &zero, 10.0f, 0.3f, 0xF, 0x10, 0x78, 0);
            g_ScrollerFlyObjs[i].vol = 0x64;
            break;
        case 't':
            sndAddEmitterEx(g_ScrollerFlyObjs[i].sound, epos, &zero, 21.0f, 0.6f, 0xF, 6, 1, 0x7F, 0x28);
            g_ScrollerFlyObjs[i].vol = 0x7F;
            break;
        case 'f':
            sndAddEmitter(g_ScrollerFlyObjs[i].sound, epos, &zero, 12.0f, 0.6f, 0xF, 0x2D, 0x78, 0);
            g_ScrollerFlyObjs[i].vol = 0x78;
            break;
        case 'k':
            sndAddEmitter(g_ScrollerFlyObjs[i].sound, epos, &zero, 10.0f, 0.7f, 0xF, 0x6E, 0x5A, 0);
            g_ScrollerFlyObjs[i].vol = 0x6E;
            break;
        }
    }

    pos.x = m->m[9];
    pos.y = m->m[10];
    pos.z = m->m[11];
    fwd.x = m->m[2];
    fwd.y = m->m[5];
    fwd.z = m->m[8];
    up.x = -m->m[1];
    up.y = -m->m[4];
    up.z = -m->m[7];
    sndAddListener(g_ScrollerListener, &pos, &fwd, &fwd, &up, 2.0f, 2.0f, 50.0f, 0, 0x7F);
}

static __inline__ void vec_sub(Vec3 *out, Vec3 *a, Vec3 *b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void ui_hangar_audio_update(f32 dt, f32 yOff, u32 group) {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
    Mtx *m;
    u16 i;

    g_ScrollerFlySpeed = (yOff != 0.0f) ? (g_ScrollerFlySpeed + (dt / 5.0f)) : 0.0f;
    if (g_ScrollerFlySpeed >= 1.0f) {
        g_ScrollerFlySpeed = 1.0f;
    }

    m = Scroller_SetMatrix(yOff);

    pos.x = m->m[9];
    pos.y = m->m[10];
    pos.z = m->m[11];

    if (dt > 0.0f) {
        vel.x = (pos.x - g_ScrollerPrevEar.x) / dt;
        vel.y = (pos.y - g_ScrollerPrevEar.y) / dt;
        vel.z = (pos.z - g_ScrollerPrevEar.z) / dt;
    } else {
        vel.z = 0.0f;
        vel.y = vel.z;
        vel.x = vel.y;
    }

    g_ScrollerPrevEar = pos;

    fwd.x = m->m[2];
    fwd.y = m->m[5];
    fwd.z = m->m[8];

    up.x = -m->m[1];
    up.y = -m->m[4];
    up.z = -m->m[7];

    sndUpdateListener(g_ScrollerListener, &pos, &vel, &fwd, &up, 0x7F);

    for (i = 0; i < g_ScrollerFlyByCraftCount[group & 0xFF]; i++) {
        Vec3 evel;
        vec_sub(&evel, &g_ScrollerFlyObjs[i].pos, &g_ScrollerFlyObjs[i].prevPos);
        g_ScrollerFlyObjs[i].prevPos = g_ScrollerFlyObjs[i].pos;
        sndUpdateEmitter((u8 *)&g_ScrollerFlyObjs[i] + 8, &g_ScrollerFlyObjs[i].pos, &evel, (u8)((f32)g_ScrollerFlyObjs[i].vol * g_ScrollerFlySpeed));
    }
}

void ui_hangar_models_init(u8 idx) {
    char name[0x40];
    f32 tint[3];
    u16 i = 0;

    F5_PTR_SET(g_ScrollerObjs[i].name, char, "+starwars");
    i++;
    F5_PTR_SET(g_ScrollerObjs[i].name, char, "-starwars_logo");
    i++;

    for (i = 0; i < 2; i++) {
        ScrollerModel *o = &g_ScrollerObjs[i];
        Actor *g;
        void *mtx;

        F5_PTR_SET(o->inst, ModelInst, hob_inst_create(Hangar_ExtractModelName(F5_PTR_GET(o->name, char))));
        if (i == 1) {
            tint[0] = (f32)g_ScrollerTextColour[0] / 256.0f;
            tint[1] = (f32)g_ScrollerTextColour[1] / 256.0f;
            tint[2] = (f32)g_ScrollerTextColour[2] / 256.0f;
            { ScrollerModel *o1 = &g_ScrollerObjs[1]; hob_mesh_scale_vertex_colors(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(o1->inst, ModelInst)->def, ModelDef)->root, ModelDefRoot)->objs, void), tint); }
        }
        g = Actor_FindIn(F5_PTR_GET(g_ScrollerLevel, void), F5_PTR_GET(o->name, char) + 1);
        F5_PTR_SET(o->actor, Actor, g);
        o->pos = g->pos;
        o->rot = g->rot;
        o->scale = g->scale;
        mtx = &F5_PTR_GET(o->inst, ModelInst)->node.local;
        hal_MtxSetScale(mtx, o->scale.x, o->scale.y, o->scale.z);
        sincos_rotate_buffer_scaled(mtx, o->rot.x);
        rot_matrix_angle_neg_call(mtx, o->rot.y);
        rot_matrix_angle_fill(mtx, o->rot.z);
        vec3_add_inplace(mtx, o->pos.x, o->pos.y, o->pos.z);
    }

    Model_SetDrawFlags(F5_PTR_GET(g_ScrollerObjs[0].inst, ModelInst), NULL, 0x60000, 0);
    Model_SetDrawFlags(F5_PTR_GET(g_ScrollerObjs[1].inst, ModelInst), NULL, 0x60000, 0);

    for (i = 0; i < 4; i++) {
        char *pkg = F5_PTR_GET(g_ScrollerCraftPackages[idx][i], char);
        if (pkg == NULL) {
            break;
        }
        hob_model_load(pkg, NULL, 1, 0x10000);
    }

    for (i = 0; i < g_ScrollerFlyByCraftCount[idx]; i++) {
        Actor *a;
        F5_PTR_SET(g_ScrollerFlyObjs[i].inst, ModelInst, hob_inst_create(F5_PTR_GET(g_ScrollerCraftModels[idx][i], char)));
        F5_PTR_SET(F5_PTR_GET(g_ScrollerFlyObjs[i].inst, ModelInst)->lodDist, void, g_ScrollerLodDist);
        g_ScrollerFlyObjs[i].routePos = (f32)i * -0.05f;
        F5_PTR_SET(g_ScrollerFlyObjs[i].craftFX, void, Glow_Create(F5_PTR_GET(g_ScrollerFlyObjs[i].inst, ModelInst)));
        sprintf(name, "route_%d", (u16)(i % 3));
        a = level_spline_find_by_name(F5_PTR_GET(g_ScrollerLevel, void), &g_ScrollerFlyObjs[i].route, name);
        g_ScrollerFlyObjs[i].origin = a->pos;
        Camera_SplineLookAt(&g_ScrollerFlyObjs[i].route, &g_ScrollerFlyObjs[i].origin, &g_ScrollerFlyObjs[i].pos, &g_ScrollerFlyObjs[i].rot, 0.0f);
        g_ScrollerFlyObjs[i].prevPos.x = 0.0f;
        g_ScrollerFlyObjs[i].prevPos.y = 0.0f;
        g_ScrollerFlyObjs[i].prevPos.z = 0.0f;
    }
}

void Scroller_LoadPlayerCraft(u8 chapter) {
    void *a = NULL;
    void *b = NULL;
    u8 i;

    switch (g_SelectedCraft) {
    case CRAFT_XWING:
        b = &k_str_scroller_pkg_xwing;
        a = &k_str_scroller_model_xwing;
        break;
    case CRAFT_YWING:
        b = "pl_crafts/ywing";
        a = "ywing";
        break;
    case CRAFT_AWING:
        b = &k_str_scroller_pkg_awing;
        a = &k_str_scroller_model_awing;
        break;
    case CRAFT_VWING:
        b = &k_str_scroller_pkg_vwing;
        a = &k_str_scroller_model_vwing;
        break;
    case CRAFT_SPEEDER:
        b = "pl_crafts/snowspeeder";
        a = "snowspeeder";
        break;
    case CRAFT_FALCON:
        b = "pl_crafts/falcon";
        a = "falcon";
        break;
    case CRAFT_TIE:
        b = "imp_stuff/tieinter";
        a = "tie_inter";
        break;
    case CRAFT_T16:
        b = "pl_crafts/t16";
        a = "t16";
        break;
    case CRAFT_NABOO:
        b = "pl_crafts/koelsch";
        a = "koelsch";
        break;
    default:
        return;
    }
    F5_PTR_SET(g_ScrollerCraftModels[chapter][0], char, (char *)a);
    for (i = 0; i < 4; i++) {
        if (F5_PTR_GET(g_ScrollerCraftPackages[chapter][i], char) == NULL) {
            F5_PTR_SET(g_ScrollerCraftPackages[chapter][i], char, (char *)b);
            return;
        }
        if (string_compare_strlen_bound(F5_PTR_GET(g_ScrollerCraftPackages[chapter][i], char), b) == 0) {
            break;
        }
    }
}

void Scroller_Free(void) {
    heap_free(F5_PTR_GET(g_ScrollerLevel, void));
    Font_Detach(3);
    heap_free(F5_PTR_GET(g_ScrollerBufB, void));
    heap_free(F5_PTR_GET(g_ScrollerBufC, void));
}

void ui_hangar_list_clear(void *node) {
    s32 *cur;

    cur = F5_PTR_LOAD((s8 *)(node) + 0x10, s32);
    if (cur != NULL) {
        do {
            desc_chunk_list_append(cur);
            cur = F5_PTR(s32, *cur);
        } while (cur != NULL);
    }
}

void Scroller_FreeObjects(ItemList *list) {
    ItemNode *cur = F5_PTR_GET(list->head, ItemNode);

    while (cur != NULL) {
        ItemNode *node = cur;
        cur = F5_PTR_GET(cur->next, ItemNode);
        if (F5_PTR_GET(node->data, void) != NULL) {
            heap_free(F5_PTR_GET(node->data, void));
        }
        heap_free(node);
    }
    heap_free(F5_PTR_GET(g_ScrollerLetters, ScrollerLetter));
}

void Scroller_FreeFlyBy(u8 chapter) {
    u8 i;

    for (i = 0; i < 2; i++) {
        if (F5_PTR_GET(g_ScrollerObjs[i].inst, ModelInst) != NULL) {
            hob_inst_destroy(F5_PTR_GET(g_ScrollerObjs[i].inst, ModelInst));
        }
    }
    for (i = 0; i < g_ScrollerFlyByCraftCount[chapter]; i++) {
        hob_inst_destroy(F5_PTR_GET(g_ScrollerFlyObjs[i].inst, ModelInst));
    }
}

s32 *ui_hangar_camera_update(f32 yOff) {
    hal_MtxSetScale(&g_ScrollerMatrix, 0.625f, 0.625f, 1.0f);
    vec3_add_inplace(&g_ScrollerMatrix, 0.0f, yOff, 0.0f);
    hal_MtxInverse(g_ScrollerViewMatrix, &g_ScrollerMatrix);
    return (s32 *)&g_ScrollerMatrix;
}

void Scroller_HwCallLocked(s32 unused0) {
    sndRemoveStudioInput();
}

void ui_hangar_list_append(PolyGroupListHead *list, ListNode *node) {
    ListNode *cur;
    if (F5_PTR_GET(list->head, ListNode) == NULL) {
        F5_PTR_SET(list->head, ListNode, node);
        return;
    }
    cur = F5_PTR_GET(list->head, ListNode);
    while (F5_PTR_GET(cur->next, ListNode) != NULL) {
        cur = F5_PTR_GET(cur->next, ListNode);
    }
    F5_PTR_SET(cur->next, ListNode, node);
    F5_PTR_SET(node->prev, ListNode, cur);
}

void ui_hangar_node_append(MeshListHead *list, ListNode *node) {
    ListNode *cur;
    if (F5_PTR_GET(list->head, ListNode) == NULL) {
        F5_PTR_SET(list->head, ListNode, node);
        return;
    }
    cur = F5_PTR_GET(list->head, ListNode);
    while (F5_PTR_GET(cur->next, ListNode) != NULL) {
        cur = F5_PTR_GET(cur->next, ListNode);
    }
    F5_PTR_SET(cur->next, ListNode, node);
    F5_PTR_SET(node->prev, ListNode, cur);
}
