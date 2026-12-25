/* Merged Pure-C TU: ovl0/sys/level_load (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[9];
    s32 fC;
    s32 f10;
    u8 pad14[0xE];
    s16 f22;
    u8 pad24[0x14];
    s32 f38;
    s32 f3C;
    s32 f40;
    s16 f44;
    s8 f46;
    s8 f47;
} S_121710;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 pad6[0x18];
    u16 f1E;
    u16 f20;
    u16 f22;
} Bind24;
typedef struct { u8 pad[0x2A0]; } Craft2A0;
typedef struct { u16 f0; s16 f2; u8 pad4[0x70]; void *f74; u8 pad78[0x558]; } Cam5D0;
typedef struct { u8 active; u8 pad[0x143]; } Vp144;
typedef struct { s32 f0; s32 f4; s32 f8; s16 fC; s8 fE; s8 fF; } Stats10;
typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 f14;
} S_121710_u1;
typedef struct {
    u8 id;
    u8 pad[3];
    s32 (*fn)(u8, f32);
} LoopEvent;
typedef struct {
    u8 pad0[0x28];
    u8 f28;
} CamObj;
typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    HalNode *parent;
    HalNode *children;
    void *objects;
    s32 unk14;
    s32 unk18;
    f32 local[12];
};
typedef struct {
    void *source;
    void *prev;
    void *next;
    u32 flags;
    void *lights;
    s32 numNormals;
    s32 numVerts;
    s32 unk1C;
    void *prims;
} HalObject;
typedef struct {
    HalNode *root;
    void *unk4;
    void *bitmaps;
    void *backBitmaps;
    u8 pad10[0x4C];
} HalView;
typedef struct {
    u8 active;
    u8 pad1[3];
    CamObj *camera;
    HalView view;
    void *drawList[4];
    s32 clearCount;
    void *clearRectsPtr;
    s32 clearRects[8];
    HalNode overlayNode;
    HalObject overlayObj;
    u8 pad114[0x38];
} Viewport;
typedef struct {
    u16 f0, f2, f4, f6, f8, fA, fC, fE, f10, f12, f14, f16;
    u8 pad18[0x1C];
    u16 f34, f36, f38, f3A, f3C, f3E;
} ObjLists;
typedef struct {
    f32 pad[7];
    f32 frameStep;
    f32 sinceLastCall;
} HalFrameTiming;
typedef struct {
    HalView *view;
    void **drawList[4];
    s32 *clear;
    Vec3 camPos;
    u8 pad24[0x24];
    HalObject *overlay;
} DrawMsgArgs;
typedef struct {
    u8 unk0;
    u8 pad1[0x277];
    f32 unk278;
    f32 unk27C;
    f32 unk280;
    u8 pad284[0x14];
    s32 unk298;
    s32 unk29C;
} Player_800ec9ac;
typedef struct {
    u16 unk0;
    u8 pad2[0x18];
    u16 unk1A;
    u8 pad1C[8];
} Cfg_800ec9ac;
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Pad_800ec9ac;
typedef struct {
    u8 unk0;
    u8 pad1[0x297];
    s32 unk298;
    s32 unk29C;
} Player_800ecacc;
typedef struct {
    u16 unk0;
    u8 pad2[0x18];
    u16 unk1A;
    u8 pad1C[8];
} Cfg_800ecacc;
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Pad_800ecacc;
typedef struct { u8 pad0[0x1A]; u16 f1A; u8 pad1[8]; } BindEC;
typedef struct { u8 f0; u8 pad[0x29F]; } CraftEC;
typedef struct { s8 f0[4]; u8 f4; } S_1216e0;
typedef struct { u8 pad[0x10]; s32 f10; s32 f14; s32 f18; } S_121710_u5;
typedef struct { u8 pad[0x10]; Vec3 pos; } Actor_eceb8;
typedef struct { u8 pad[0x14]; s32 f14; u8 pad2[8]; f32 f20; } Cam_801298f0;
typedef struct { s8 f0[4]; s8 f4; } S_1216e0_u7;
typedef struct { u8 pad[0x180]; s32 f180; } Craft_180;

extern s16 D_8002e4e6;
extern s32 D_80092d14;
extern u16 ovl0_D_800fdb98[];
extern f32 ovl0_D_800fe5d4;
extern s32 ovl0_D_800fe5d8;
extern s32 ovl0_D_800fe610;
extern u8 D_80121732;
extern s32 D_80121740;
extern Stats10 D_80121748;
extern f32 D_80121774;
extern s32 D_801288b4;
extern Craft2A0 D_80128bdc[];
extern s32 D_80128c30;
extern Cam5D0 D_80128e38[];
extern s8 D_80129409;
extern s8 D_80129460;
extern s32 D_8012946c;
extern s32 D_80129470;
extern s8 D_801294f4;
extern s8 D_801294f7;
extern s32 D_801298e0;
extern LoopEvent ovl0_D_800fcf40[];
extern s32 D_80121720;
extern u8 D_801279e8[3];
extern s32 D_80128e30;
extern ObjLists D_8012a130;
extern u32 D_8012171c;
extern char D_80129410[];
extern u8 ovl0_D_800fe5e1;
extern u8 D_8012a82f;
extern f32 ovl0_D_800fe5dc;
extern u8 ovl0_D_800fe5e0;
extern u8 ovl0_D_800fe608;
extern u8 D_801216e4;
extern const char *D_80092c90;
extern const char *D_80092ce0;
extern f32 ovl0_D_800fdbcc;
extern Vec3 D_801281c8;
extern Cam_801298f0 D_801298f0;
extern u8 D_80121711;
extern Craft_180 D_8012898c;

extern void func_80003b90(s32);
extern void func_80007ff0(void *, s32, s32);
extern void func_80012988(s32);
extern void hal_SetDefaultRenderMode(s32);
extern void hal_IsRenderReady(s32);
extern void func_80035930(void);
extern void actor_pool_init(void);
extern s16 actor_create(void *, void *, s32, s32);
extern void particles_init(void);
extern void func_8003bab4(void);
extern void World_Init(s32);
extern void func_8003f4d4(s32);
extern void Camera_Init(void);
extern void func_8004a778(void *, void *, void *);
extern void func_8004aafc(void);
extern void func_8004c218(s32);
extern void func_8004c454(void);
extern void func_8004cdf0(void);
extern void func_8004d080(const char *);
extern void Subtitles_Init(void);
extern void func_8004da40(s32, s32);
extern void func_8004dbe0(void);
extern void func_80053e30(void);
extern void weapons_init(void);
extern void func_8005ae00(void);
extern void sound_listener_init(void);
extern void Speech_Init(s32, u8);
extern s32 func_800600b0(void);
extern void func_800610f8(void);
extern void func_80063470(void);
extern void func_80063884(void);
extern void fb_reinit_then_dc0_lock_sequence(void);
extern void func_8008d91c(s32, s32, s32);
extern void shadow_system_init(void);
extern void ovl0_func_800b57fc(void);
extern void ovl0_func_800b5878(void);
extern void ovl0_func_800b8b80(void);
extern void ovl0_func_800ddf98(void);
extern void ovl0_func_800e0b08(void);
extern void ovl0_func_800e1654(void);
extern void ovl0_func_800ebaec(void);
extern void ovl0_func_800ebcf4(void);
extern void GameLoop_CreatePlayerCraft(s32 *);
extern void pad_records_pump(void);
extern void func_800097c4(void);
extern void dl_frame_seal(void);
extern void func_80009f70(HalFrameTiming *);
extern void present_barrier_and_frame_record_drain(void);
extern void func_8000a3a8(void);
extern void dl_segment_begin(HalView *);
extern void func_8001277c(void);
extern void func_80012900(HalObject *);
extern void func_80012998(u8, u8, u8);
extern void Model_InitSystem(s32);
extern void func_800129e4(s32);
extern f32 float_fmod_wrap(f32, f32);
extern void cast_walk_rec_init_triple(f32 *, f32, f32, f32);
extern void actor_send_msg(u16, s32, void *);
extern void func_8003cef0(f32);
extern void func_8003d814(f32);
extern void L3d_UpdateTriggers(void);
extern void func_800475c0(void);
extern void func_8004a484(void);
extern void func_8004ab7c(void);
extern void func_8004abf0(f32);
extern void func_8004be50(f32);
extern void func_8004c5c8(f32);
extern void func_8004d3c8(HalView *);
extern void func_8004d544(f32);
extern void matrix_scatter_copy_orthonormalize(Vec3 *, void *);
extern void func_8005b12c(f32);
extern void speech_update(f32);
extern void ovl0_func_800b065c(f32);
extern void Demo_Start(u8);
extern f32 ovl0_func_800b0b10(f32);
extern void ovl0_func_800b8c28(f32);
extern void SongMgr_Update(f32);
extern void ovl0_func_800ebb90(f32);
extern void ovl0_func_800ed6ac(f32);
extern void ovl0_func_800ed708(f32);
extern void ovl0_func_800ed764(f32);
extern void ovl0_func_800ed76c(f32);
extern void ovl0_func_800ed810(f32);
extern s32 sprintf(char *, const char *, ...);
extern s32 pad_controllers_reset_all(void);
extern s32 func_80012b88(void);
extern s32 speech_pause(void);
extern s32 func_8008da34(s32, s32, s32);
extern s32 pad_record_flags_clear_by_channel(u8);
extern s32 func_8005c414(void);
extern void ovl0_func_800e1744(s32, s32, s32, s32);
extern void ovl0_func_800f09f4(void);
extern void func_800129f4(s32, s32, u16, u16, u16, s32, s32, s32);
extern void func_8003cb3c(f32);
extern void func_8003f804(void);
extern void func_80049f00(s32, const char *);
extern void func_8004f1dc(s32);
extern u16 Subtitles_LayoutWidth(void);
extern u16 Subtitles_LayoutHeight(void);
extern void ovl0_func_800f2154(s32);
extern void func_80012a40(void);
extern void func_8004a3b0(s32);
extern void Craft_PlaceAtStart(void *, void *);
extern void ovl0_func_800f090c(void);
void ovl0_func_800ec9ac(f32 arg0);

void level_load_init(void) {
    extern void Actor_Find(const char *);
    extern Bind24 ovl0_D_800fda08[];
    extern s32 ovl0_D_800fe5d0;
    extern s32 ovl0_D_800fe5e8[8];
    extern s32 ovl0_D_800fe60c;
    extern S_121710 D_80121710;
    extern s16 D_80121772;
    extern s8 D_801288c4;
    extern s8 D_80129408;
    extern s8 D_801294f5;
    extern Vp144 D_801298e8[];

    char unused[0x50];
    s32 crafts[1];
    s32 i;
    if (D_80121710.f10 & 0x60) {
        func_80003b90(1);
    }
    func_80035930();
    actor_pool_init();
    func_80053e30();
    func_8004dbe0();
    func_80012988(1);
    func_8004c218(0x10);
    func_8004c454();
    func_8005ae00();
    ovl0_func_800ebaec();
    ovl0_func_800ddf98();
    ovl0_func_800ebcf4();
    particles_init();
    func_800610f8();
    hal_SetDefaultRenderMode(1);
    if (D_8002e4e6 >= 0x11) {
        hal_SetDefaultRenderMode(0);
        hal_IsRenderReady(0);
    }
    func_8004d080("game_TXT");
    Subtitles_Init();
    func_8004da40((D_80121710.f1 != 4) ? 0x24 : 0, -10);
    ovl0_D_800fe610 = 0;
    ovl0_D_800fe60c = 0;
    ovl0_D_800fe5d0 = 0;
    ovl0_D_800fe5d8 = 0;
    D_801288b4 = D_80121710.f2;
    D_80121740 = D_80121710.f0;
    func_80063470();
    func_80063884();
    if (D_80121740 == 0xA) {
        ovl0_D_800fe60c |= 0x200;
    }
    if (D_80121740 == 0x14) {
        ovl0_D_800fe60c |= 0x800;
    }
    if (D_80121710.fC & 8) {
        ovl0_D_800fe60c &= ~0x80;
    } else {
        ovl0_D_800fe60c |= 0x80;
    }
    D_801288c4 = 0;
    D_80129460 = 0;
    D_801294f5 = 0;
    D_80129408 = 0;
    D_80129409 = 0;
    D_801294f7 = 0;
    D_801294f4 = 0;
    D_801298e0 = 0;
    D_8012946c = 0;
    func_80007ff0(&D_80128c30, 0, 0x200);
    func_80007ff0(&D_80129470, 0, 0x80);
    func_8004cdf0();
    shadow_system_init();
    for (i = 0; i < 1; i++) {
        ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f0;
        ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f4;
        ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f2;
        ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f1E;
        if (D_80121710.f1 != 1) {
            ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f22;
        }
    }
    func_8004aafc();
    Camera_Init();
    for (i = 0; i < 1; i++) {
        if (D_801298e8[i].active != 0) {
            D_80128e38[i].f0 &= ~1;
            D_80128e38[i].f74 = &D_80128bdc[i];
            func_8004a778(&D_80128e38[i], &D_80092d14, &D_80092d14);
            D_80128e38[i].f2 = 2;
        }
    }
    weapons_init();
    World_Init(func_800600b0());
    D_80121772 = actor_create((void *)&func_8003bab4, NULL, 4, 0x64);
    for (i = 0; i < 1; i++) {
        crafts[i] = D_80121710.f1;
    }
    GameLoop_CreatePlayerCraft(crafts);
    ovl0_func_800b57fc();
    Speech_Init(0, D_80121732);
    sound_listener_init();
    ovl0_func_800e0b08();
    ovl0_func_800e1654();
    func_8008d91c(0x7A, 0x3E8, 0xFE);
    D_80121774 = 0.0f;
    ovl0_D_800fe5d4 = 0.0f;
    for (i = 7; i >= 0; i--) {
        ovl0_D_800fe5e8[i] = 0;
    }
    D_80121748.f0 = 0;
    D_80121748.f4 = 0;
    D_80121748.f8 = 0;
    D_80121748.fC = 0;
    D_80121748.fE = 0;
    D_80121748.fF = 0;
    ovl0_func_800b5878();
    Actor_Find("player_StartPosition");
    ovl0_func_800b8b80();
    fb_reinit_then_dc0_lock_sequence();
    if (D_80121740 != 0xA) {
        func_8003f4d4(0x1000);
    }
}

void ovl0_func_800ec264(void) {
    extern u32 ovl0_D_800fe5d0;
    extern f32 ovl0_D_800fe5e8[8];
    extern s32 ovl0_D_800fe60c;
    extern S_121710_u1 D_80121710;
    extern u16 D_80121772;
    extern Viewport D_801298e8[];

    HalFrameTiming timing;
    DrawMsgArgs draw;
    f32 upd;
    ovl0_D_800fe5d8 = 3;
    if (D_80121710.f10 & 0x20) {
        Demo_Start(D_80121710.f14);
    }
    while (!(ovl0_D_800fe60c & 0x40)) {
        f32 dt;
        f32 rem;
        f32 zero = 0.0f;
        s32 i;
        func_80009f70(&timing);
        dt = timing.sinceLastCall;
        rem = float_fmod_wrap(dt, timing.frameStep);
        if (rem > zero) {
            if ((rem / timing.frameStep) < 0.5f) {
                dt -= rem;
            } else {
                dt = (dt + timing.frameStep) - rem;
            }
        }
        if (dt <= zero) {
            dt = 0.033333335f;
        }
        if (dt > 0.1f) {
            dt = 0.1f;
        }
        if (D_80121720 & 0x20) {
            dt = ovl0_func_800b0b10(dt);
        }
        upd = dt;
        pad_records_pump();
        ovl0_func_800b065c(dt);
        for (i = 0; ovl0_D_800fcf40[i].id != 0xFF; i++) {
            u8 id = ovl0_D_800fcf40[i].id;
            if ((ovl0_D_800fe5d0 & (1U << id)) && ovl0_D_800fcf40[i].fn(id, dt) != 0) {
                ovl0_D_800fe5d0 &= ~(1U << ovl0_D_800fcf40[i].id);
            }
        }
        switch (ovl0_D_800fe610) {
        case 5:
            ovl0_func_800ed764(dt);
            break;
        case 6:
            ovl0_func_800ed76c(dt);
            break;
        case 1:
            ovl0_func_800ed810(dt);
            break;
        case 4:
            ovl0_func_800ed6ac(dt);
            break;
        case 3:
            ovl0_func_800ed708(dt);
            break;
        case 0:
            ovl0_func_800ec9ac(dt);
            break;
        }
        if (!(ovl0_D_800fe60c & 1)) {
            D_80121774 += dt;
            ovl0_D_800fe5d4 += dt;
            for (i = 0; i < 8; i++) {
                ovl0_D_800fe5e8[i] += dt;
            }
            if (ovl0_D_800fe610 == 0) {
                ovl0_func_800b8c28(dt);
            }
            actor_send_msg(D_8012a130.f6, 3, &upd);
            actor_send_msg(D_8012a130.f8, 3, &upd);
            actor_send_msg(D_8012a130.f2, 3, &upd);
            actor_send_msg(D_8012a130.f14, 3, &upd);
            actor_send_msg(D_8012a130.fA, 3, &upd);
            actor_send_msg(D_8012a130.f0, 3, &upd);
            actor_send_msg(D_8012a130.fC, 3, &upd);
            actor_send_msg(D_8012a130.f10, 3, &upd);
            actor_send_msg(D_8012a130.fE, 3, &upd);
            actor_send_msg(D_8012a130.f12, 3, &upd);
            actor_send_msg(D_8012a130.f3E, 3, &upd);
            actor_send_msg(D_8012a130.f36, 3, &upd);
            actor_send_msg(D_8012a130.f38, 3, &upd);
            actor_send_msg(D_8012a130.f3C, 3, &upd);
            func_8003cef0(dt);
            ovl0_func_800ebb90(dt);
        } else {
            func_8003cef0(0.0f);
        }
        speech_update(dt);
        func_8004d544(dt);
        actor_send_msg(D_8012a130.f16, 3, &upd);
        func_800475c0();
        func_8004abf0(dt);
        func_8005b12c(dt);
        SongMgr_Update(dt);
        L3d_UpdateTriggers();
        D_801298e0++;
        func_8001277c();
        func_800097c4();
        func_8004ab7c();
        for (i = 0; i < 1; i++) {
            Viewport *vp = &D_801298e8[i];
            if (vp->active != 0) {
                HalNode *head;
                draw.view = &vp->view;
                draw.drawList[0] = &vp->drawList[0];
                draw.drawList[1] = &vp->drawList[1];
                draw.drawList[2] = &vp->drawList[2];
                draw.drawList[3] = &vp->drawList[3];
                draw.clear = &vp->clearCount;
                vp->clearCount = 0;
                vp->clearRectsPtr = vp->clearRects;
                matrix_scatter_copy_orthonormalize(&draw.camPos, &vp->camera->f28);
                vp->overlayNode.children = NULL;
                vp->overlayNode.parent = NULL;
                vp->overlayNode.prev = NULL;
                vp->overlayNode.next = NULL;
                vp->overlayNode.unk14 = 0;
                vp->overlayNode.objects = &vp->overlayObj;
                cast_walk_rec_init_triple(vp->overlayNode.local, draw.camPos.x, draw.camPos.y, draw.camPos.z);
                vp->overlayObj.next = NULL;
                vp->overlayObj.prev = NULL;
                vp->overlayObj.source = NULL;
                vp->overlayObj.flags = 0x49000000;
                vp->overlayObj.lights = NULL;
                vp->overlayObj.numVerts = 0;
                vp->overlayObj.numNormals = 0;
                vp->overlayObj.prims = NULL;
                func_80012900(&vp->overlayObj);
                draw.overlay = &vp->overlayObj;
                actor_send_msg(D_8012a130.f6, 4, &draw);
                actor_send_msg(D_8012a130.f8, 4, &draw);
                actor_send_msg(D_8012a130.f2, 4, &draw);
                actor_send_msg(D_8012a130.fA, 4, &draw);
                actor_send_msg(D_8012a130.f0, 4, &draw);
                actor_send_msg(D_8012a130.fC, 4, &draw);
                actor_send_msg(D_8012a130.f10, 4, &draw);
                actor_send_msg(D_8012a130.fE, 4, &draw);
                actor_send_msg(D_8012a130.f12, 4, &draw);
                actor_send_msg(D_8012a130.f14, 4, &draw);
                actor_send_msg(D_8012a130.f34, 4, &draw);
                actor_send_msg(D_8012a130.f16, 4, &draw);
                if (D_80128e30 == 1 && D_80121772 != 0xFFFF) {
                    actor_send_msg(D_80121772, 4, &draw);
                }
                func_8004d3c8(&vp->view);
                head = vp->view.root;
                vp->overlayNode.next = head;
                if (head != NULL) {
                    head->prev = &vp->overlayNode;
                }
                vp->overlayNode.prev = NULL;
                vp->view.root = &vp->overlayNode;
            }
        }
        if (!(ovl0_D_800fe60c & 1)) {
            func_8004be50(dt);
            func_8004c5c8(dt);
        }
        func_8003d814(dt);
        if (ovl0_D_800fe5d8 > 0) {
            func_80012998(0, 0, 0);
            for (i = 0; i < 1; i++) {
                Viewport *vp = &D_801298e8[i];
                if (vp->active != 0) {
                    vp->drawList[0] = NULL;
                    vp->drawList[1] = NULL;
                    vp->drawList[2] = NULL;
                    vp->drawList[3] = NULL;
                    vp->clearCount = 0;
                    vp->clearRectsPtr = vp->clearRects;
                    func_800129e4(0);
                    Model_InitSystem(1);
                    vp->view.root = NULL;
                    vp->view.backBitmaps = NULL;
                    vp->view.bitmaps = NULL;
                    dl_segment_begin(&vp->view);
                }
            }
            ovl0_D_800fe5d8--;
        } else {
            func_80012998(D_801279e8[0], D_801279e8[1], D_801279e8[2]);
            func_8004a484();
        }
        D_8012946c++;
        dl_frame_seal();
        func_8000a3a8();
    }
    present_barrier_and_frame_record_drain();
}

void ovl0_func_800ec9ac(f32 arg0) {
    extern Cfg_800ec9ac ovl0_D_800fda08[];
    extern Pad_800ec9ac D_80121758[];
    extern Player_800ec9ac D_80128988[];
    extern u8 D_801288c4;
    extern u8 D_80129408;
    extern u8 D_801294f5;
    extern u32 ovl0_D_800fe5d0;

    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_80128988[i].unk0 != 0 && (D_80121758[i].unk0 & ovl0_D_800fda08[i].unk0) && D_801288c4 == 0 && D_80129408 == 0) {
            ovl0_D_800fe5d0 |= 0x10;
            D_801294f5 = 1;
            D_80128988[i].unk298 = 0;
            D_80128988[i].unk29C = 0x1D;
            ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].unk1A;
        }
    }
    if (D_8012171c & 0x04000000) {
        sprintf(D_80129410, "\nX %.3f Y %.3f Z %.3f\n", (f64)D_80128988[0].unk278, (f64)D_80128988[0].unk27C, (f64)D_80128988[0].unk280);
    }
}

s32 ovl0_func_800ecacc(void) {
    extern Cfg_800ecacc ovl0_D_800fda08[];
    extern u32 ovl0_D_800fe60c;
    extern Pad_800ecacc D_80121758[];
    extern u8 D_801288c4;
    extern Player_800ecacc D_80128988[];
    extern u8 D_80129408;
    extern u8 D_801294f5;

    s32 i;

    if (func_80012b88() < 0x3A98) {
        return 0;
    }
    if (ovl0_D_800fe610 == 0) {
        ovl0_D_800fe610 = 5;
        D_801288c4 = 1;
        D_801294f5 = 1;
        ovl0_D_800fe60c |= 1;
        ovl0_D_800fe5e1 = ((ovl0_D_800fe60c & 0x100) == 0);
        ovl0_D_800fe60c |= 0x100;
        pad_controllers_reset_all();
        func_8008da34(0x32, 0x1F4, 0xFD);
        func_8008da34(0, 0x1F4, 0xFE);
        speech_pause();
        D_8012a82f = 0;
        for (i = 0; i < 1; i++) {
            if (D_80128988[i].unk0 != 0 && (D_80121758[i].unk0 & ovl0_D_800fda08[i].unk0) && D_801288c4 == 0 && D_80129408 == 0) {
                D_80128988[i].unk298 = 0;
                D_80128988[i].unk29C = 0x1D;
                ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].unk1A;
            }
        }
    }
    return 1;
}

s32 ovl0_func_800ecc1c(void) {
    extern BindEC ovl0_D_800fda08[];
    extern s32 ovl0_D_800fe60c;
    extern u8 D_801288c4;
    extern CraftEC D_80128988[];
    extern u8 D_80129408;
    extern u8 D_801294f5;

    s32 i;

    if (ovl0_D_800fe610 == 5) {
        ovl0_D_800fe610 = 0;
        ovl0_D_800fe60c &= ~1;
        if (ovl0_D_800fe5e1 != 0) {
            ovl0_D_800fe60c &= ~0x100;
        }
        D_801288c4 = 0;
        D_801294f5 = 0;
        func_8008da34(0x7F, 0x1F4, 0xFD);
        func_8008da34(0x7F, 0x1F4, 0xFE);
        func_8005c414();
        for (i = 0; i < 1; i++) {
            if (D_80128988[i].f0 != 0 && D_801288c4 == 0 && D_80129408 == 0) {
                ovl0_D_800fdb98[i] &= ~ovl0_D_800fda08[i].f1A;
            }
            pad_record_flags_clear_by_channel(i);
        }
    }
    return 1;
}

s32 ovl0_func_800ecd50(s32 arg0) {
    extern s32 ovl0_D_800fe5d0;
    extern S_1216e0 D_801216e0;
    extern S_121710_u5 D_80121710;

    if (ovl0_D_800fe610 != 0) {
        return 0;
    }
    if (arg0 == 3) {
        ovl0_D_800fe610 = 3;
    } else if (arg0 == 2) {
        ovl0_D_800fe610 = 4;
    } else {
        if (D_80121710.f10 & 0x20) {
            ovl0_D_800fe5d0 |= 1;
            D_801216e4 = 4;
            return 1;
        }
        ovl0_func_800f09f4();
        if (D_80121740 == 0x10) {
            ovl0_D_800fe5d0 |= 4;
            return 1;
        }
        if (D_80121710.f18 & 0x400000) {
            D_801216e0.f0[ovl0_D_800fe608]++;
        }
        if (--D_801216e0.f0[ovl0_D_800fe608] == 0) {
            D_801216e0.f4 = 3;
            ovl0_D_800fe5d0 |= 1;
        } else {
            ovl0_func_800e1744(0x1D, 0x37, 0, 1);
            ovl0_D_800fe610 = 1;
        }
    }
    ovl0_D_800fe5e0 = 0;
    ovl0_D_800fe5dc = 0.0f;
    return 1;
}

s32 ovl0_func_800eceb8(void) {
    extern Actor_eceb8 *Actor_Find(const char *);
    extern s32 ovl0_D_800fe60c;

    Cam_801298f0 *view;
    s32 y0;
    if (ovl0_D_800fe610 != 7 && ovl0_D_800fe610 != 0) {
        return 0;
    }
    if (D_80092ce0 != D_80092c90) {
        Actor_eceb8 *actor = Actor_Find(D_80092ce0);
        D_801281c8 = actor->pos;
        ovl0_D_800fe60c |= 8;
        L3d_UpdateTriggers();
    }
    func_80049f00(0, D_80092ce0);
    view = &D_801298f0;
    func_8003cb3c(1.3176471f);
    view->f20 = 49.330357f;
    view->f14 = ((s32)Subtitles_LayoutHeight() * 0xAA) / 224;
    y0 = ((s32)Subtitles_LayoutHeight() - view->f14) / 2;
    func_800129f4(0, 0, (u16)y0, Subtitles_LayoutWidth(), (u16)(Subtitles_LayoutHeight() - 1 - y0), 0, 0, 0);
    func_8004da40(0, -4);
    ovl0_D_800fe60c |= 4;
    ovl0_D_800fe60c |= 0x100;
    ovl0_D_800fdbcc = 0.0f;
    ovl0_D_800fe610 = 7;
    ovl0_D_800fe5e0 = 0;
    ovl0_D_800fe5dc = 0.0f;
    ovl0_D_800fe5d8 = 3;
    func_8003f804();
    func_8004f1dc(0);
    ovl0_func_800f2154(0);
    return 1;
}

s32 ovl0_func_800ed070(void) {
    extern s32 ovl0_D_800fe5d0;
    extern s32 ovl0_D_800fe60c;
    extern S_1216e0_u7 D_801216e0;

    Cam_801298f0 *view;
    if (D_8012898c.f180 & 0x380000) {
        if (--D_801216e0.f0[ovl0_D_800fe608] == 0) {
            D_801216e0.f4 = 3;
            ovl0_D_800fe5d0 |= 1;
            return 1;
        }
    }
    if (ovl0_D_800fe5d0 & 0xC) {
        ovl0_D_800fe610 = (ovl0_D_800fe5d0 & 4) ? 4 : 3;
        ovl0_D_800fe5d0 &= ~4;
        ovl0_D_800fe5d0 &= ~8;
        ovl0_D_800fe5e0 = 0;
        ovl0_D_800fe5dc = 0.0f;
        return 1;
    }
    ovl0_D_800fe60c &= ~8;
    ovl0_func_800f090c();
    ovl0_func_800f2154(0);
    Craft_PlaceAtStart(&D_8012898c, (u8 *)&D_8012898c + 4);
    func_8004a3b0(0);
    view = &D_801298f0;
    func_8003cb3c(1.0f);
    view->f14 = Subtitles_LayoutHeight();
    view->f20 = 65.0f;
    func_80012a40();
    func_8004da40((D_80121711 != 4) ? 0x24 : 0, -10);
    ovl0_D_800fe60c &= ~4;
    ovl0_D_800fe60c &= ~0x100;
    ovl0_D_800fe610 = 0;
    ovl0_D_800fe5e0 = 0;
    ovl0_D_800fe5dc = 0.0f;
    ovl0_D_800fe5d8 = 3;
    func_8003f804();
    func_8004f1dc(0);
    if (D_8012898c.f180 & 0x780000) {
        ovl0_func_800f09f4();
        ovl0_D_800fe610 = 1;
        ovl0_D_800fe5e0 = 1;
        ovl0_D_800fe5dc = 0.0f;
        ovl0_D_800fe5d0 &= ~2;
    }
    return 1;
}
