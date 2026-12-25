/* @rodata_base_mod8 4 */
/* Merged Pure-C TU: ovl0/gsys/cifr (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum CockpitLightPhase {
    COCKPIT_LIGHT_OFF      = 0,
    COCKPIT_LIGHT_FADE_IN  = 1,
    COCKPIT_LIGHT_ON       = 2,
    COCKPIT_LIGHT_FADE_OUT = 3
} CockpitLightPhase;

typedef struct { s32 name; u8 blink; u8 pad[3]; } CockpitLightEntry;
typedef struct { f32 first; u8 pad[12]; } CockpitBlinkRow;
typedef struct {
    F5_PTR_CELL(u8) name;
    u8 pattern;
    u8 pad5[3];
} LightDef;
typedef struct {
    u8 data[0x48];
} LightSlot;
typedef struct {
    u8 pad0[0x18];
    LightSlot slots[6];
    f32 timer[6];
    u8 count;
    s8 phase[6];
} CockpitLightInit;
typedef struct {
    u8 pad0[0x18];
    LightSlot slots[6];
    f32 timer[6];
    u8 count;
    u8 phase[6];
} LightCtrl;
typedef struct {
    u8 pad0[0x24];
    u16 mat;
} GlobalTex;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct RenderNode {
    F5_PTR_CELL(struct RenderNode) next;
    F5_PTR_CELL(F5Ptr32) prev_next;
} RenderNode;
typedef struct {
    u8 pad0[0xC];
    RenderNode node;
    u8 pad14[0x14];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    F5_PTR_CELL(ModelInst) model;
    s32 player;
    f32 off_x;
    f32 off_y;
    f32 off_z;
    f32 timer;
} CockpitData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(CockpitData) data;
} ObjHandle;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(F5Ptr32) list_head;
} DrawArg;
typedef struct {
    u8 pad0[0x184];
    u16 flags;
    u8 pad186[0x292 - 0x186];
    u16 cockpitId;
    u8 pad294[0x2A0 - 0x294];
} PlayerCraft;
typedef struct {
    Mat3x4 mat;
    u8 pad30[0x2A0 - 0x30];
} PlayerMat;
typedef struct {
    u8 pad0[0x58];
    Vec3f offset;
    Vec3f offsetAlt;
    u8 pad70[0x5D0 - 0x70];
} PlayerCam;
typedef struct {
    u8 pad0[4];
    u16 mode;
} PlayerViewInner;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(PlayerViewInner) view;
    u8 pad8[0x144 - 8];
} PlayerViewWrap;
typedef struct {
    u8 pad0[6];
    u16 btn1;
    u8 pad8[0x18];
    u16 btn2;
    u8 pad22[2];
} InputCfg;
typedef struct {
    f32 x;
    f32 y;
} StickXY;
typedef struct {
    u8 pad0[0xC];
    s32 flags[4];
} GlobalFlags;
typedef struct { f32 v; } FloatBox;
typedef struct {
    u16 held;
    u16 pad2;
    u16 pad4;
} PadState;
typedef struct { u8 pad_0[0x20]; f32 upY; u8 pad_1[0x94]; s32 player; } CraftShakeVars;
typedef struct { u8 pad_0[0x8]; f32 swayX; f32 swayY; } CockpitSway;
typedef struct { u8 pad_0[0x292]; u16 cockpitId; u8 pad_end[0xC]; } PlayerCockpitSlot;
typedef struct { u8 pad_0[0x10]; f32 fwdX; f32 fwdY; f32 fwdZ; f32 upX; f32 upY; f32 upZ; } FrameAxes;
typedef struct { s32 w[12]; } Mat34;
typedef struct { u8 pad[0x28]; Mat34 mat; } CockpitModelMat;
typedef struct { F5_PTR_CELL(CockpitModelMat) model; } CockpitModelHolder;

extern u8 g_CockpitWhite[4];
extern u8 g_CockpitGreen[4];
extern u8 g_CockpitRed[4];
extern F5_PTR_CELL(GlobalTex) g_ParticleSprites;
extern Vec3f g_CockpitOffsets[];
extern s32 g_CockpitModels[];
extern f32 g_CockpitScales[];
extern f32 g_CockpitNearZ[];
extern f32 g_CockpitFarZ[];
extern f32 g_CockpitClipNear;
extern f32 g_CockpitClipFar;
extern f32 g_CockpitHideTimer;
extern StickXY g_CtrlAxes[];
extern InputCfg g_CtrlBindings[];
extern GlobalFlags g_GameInfo;
extern PadState g_PadStates[];
extern PlayerMat g_PlayerOrientMtx[];
extern PlayerCam g_Cameras[];
extern PlayerViewWrap g_Viewports[];
extern u16 g_ObjListMisc;
extern f32 g_CockpitBlink[][4];
extern F5_PTR_CELL(LightDef) g_CockpitLights[];
extern F5_PTR_CELL(CockpitData) g_Cockpit;
extern PlayerCraft g_Players[];

extern void Hud_SetupFace(void *, void *, u8);
extern void hud_set_cockpit_face_tex(LightSlot *, u16, u8 *);
extern f64 fabs(f64);
extern void *heap_alloc(s32, s32);
extern void hal_MtxMul(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_MtxIdentity(Mat3x4 *);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern u16 actor_list_add(u16, void *);
extern void * hob_inst_create(void *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_SetDrawFlags(void *, void *, s32, s32);
extern s32 Player_GetCraftType(s32);
extern void Vec_Scale(Vec3f *, f32, Vec3f *);
extern u8 Secondary_IsType4Active(void);
extern u8 Secondary_GetAmmo(void);
extern f32 three_component_dot_product(void *, void *);
extern void *Obj_Get(u16);
extern void hal_VecCross(void *, void *, void *);
extern void * hob_inst_find_tag_by_name(void *, void *);
void *Cockpit_FindNamed(const char *arg0);

void Cockpit_InitLights(CockpitLightInit *arg0, u8 arg1) {
    u8 i;
    void *v;

    if (F5_PTR_GET(g_CockpitLights[(u8)arg1], LightDef) != NULL) {
        arg0->count = 0;
        for (i = 0; F5_PTR_GET(F5_PTR_GET(g_CockpitLights[(u8)arg1], LightDef)[i].name, u8) != NULL; i++) {
            v = Cockpit_FindNamed((const char *)F5_PTR_GET(F5_PTR_GET(g_CockpitLights[(u8)arg1], LightDef)[i].name, u8));
            if (v != NULL) {
                Hud_SetupFace(&arg0->slots[arg0->count], v, 1);
                arg0->timer[arg0->count] = g_CockpitBlink[F5_PTR_GET(g_CockpitLights[(u8)arg1], LightDef)[arg0->count].pattern][0];
                arg0->phase[arg0->count] = 0;
                arg0->count++;
            }
        }
    }
}

void Cockpit_UpdateLights(LightCtrl *arg0, u8 arg1, f32 arg2) {
    u8 i;
    u8 alpha;
    u8 *col;

    if (F5_PTR_GET(g_CockpitLights[arg1], LightDef) != NULL) {
        for (i = 0; i < arg0->count; i++) {
            f32 t;
            arg0->timer[i] -= arg2;
            if (arg0->timer[i] <= 0.0f) {
                arg0->phase[i] = (arg0->phase[i] + 1) & 3;
                arg0->timer[i] = g_CockpitBlink[F5_PTR_GET(g_CockpitLights[arg1], LightDef)[i].pattern][arg0->phase[i]];
            }
            t = arg0->timer[i] / g_CockpitBlink[F5_PTR_GET(g_CockpitLights[arg1], LightDef)[i].pattern][arg0->phase[i]];
            switch (arg0->phase[i]) {
                case COCKPIT_LIGHT_OFF:
                    alpha = 0;
                    break;
                case COCKPIT_LIGHT_FADE_IN:
                    alpha = (u32)((1.0f - t) * 255.0f);
                    break;
                case COCKPIT_LIGHT_ON:
                    alpha = 0xFF;
                    break;
                case COCKPIT_LIGHT_FADE_OUT:
                    alpha = (u32)(t * 255.0f);
                    break;
            }
            switch (F5_PTR_GET(F5_PTR_GET(g_CockpitLights[arg1], LightDef)[i].name, u8)[5]) {
                case 'r':
                    col = g_CockpitRed;
                    break;
                case 'g':
                    col = g_CockpitGreen;
                    break;
                case 'w':
                    col = g_CockpitWhite;
                    break;
            }
            col[3] = alpha;
            if (arg0->phase[i] == 0) {
                hud_set_cockpit_face_tex(&arg0->slots[i], 0xFFFF, col);
            } else {
                hud_set_cockpit_face_tex(&arg0->slots[i], F5_PTR_GET(g_ParticleSprites, GlobalTex)->mat, col);
            }
        }
    }
}

s32 Cockpit_Handler(ObjHandle *arg0, u16 arg1, void *arg2) {
    CockpitData *data = F5_PTR_GET(arg0->data, CockpitData);
    f32 *pdt = (f32 *)arg2;

    switch (arg1) {
    case MSG_CREATE:
        data = heap_alloc(0x1E8, 0);
        F5_PTR_SET(arg0->data, CockpitData, data);
        data->player = (s32)(*(f32 *)arg2);
        F5_PTR_SET(data->model, ModelInst, hob_inst_create(F5_PTR(void, g_CockpitModels[Player_GetCraftType(data->player)])));
        hal_MtxIdentity(&F5_PTR_GET(data->model, ModelInst)->mat);
        actor_list_add(g_ObjListMisc, arg0);
        Model_SetDrawFlags(F5_PTR_GET(data->model, ModelInst), 0, 0x10008, 0);
        data->timer = 0.0f;
        F5_PTR_SET(g_Cockpit, CockpitData, data);
        data->off_x = 0.0f;
        data->off_y = 0.0f;
        data->off_z = 0.0f;
        g_CockpitHideTimer = data->timer;
        hal_MtxIdentity(&F5_PTR_GET(data->model, ModelInst)->mat);
        Cockpit_InitLights((CockpitLightInit *)data, Player_GetCraftType(data->player));
        break;
    case MSG_DESTROY:
        hob_inst_destroy(F5_PTR_GET(data->model, ModelInst));
        break;
    case MSG_UPDATE: {
        Vec3f v1;
        Vec3f v2;
        Vec3f v3;
        Mat3x4 mat;
        Mat3x4 smat;
        f32 scale;
        s32 craft;
        s32 p;

        g_CockpitHideTimer = data->timer;
        scale = g_CockpitScales[Player_GetCraftType(data->player)];
        Vec_Scale(&v1, scale, &g_CockpitOffsets[Player_GetCraftType(data->player)]);
        mat = g_PlayerOrientMtx[data->player].mat;
        craft = Player_GetCraftType(data->player);
        if (craft == 1) {
        } else if (craft == 5) {
            v2.x = v1.x;
            v2.y = 0.0f;
            v2.z = 0.0f;
            hal_MtxTransformPoint(&mat, &v2, &v3);
            mat.m[9] = v3.x;
            mat.m[10] = v3.y;
            mat.m[11] = v3.z;
        }
        p = data->player;
        if (g_Players[p].flags & 1) {
            if (!(g_PadStates[p].held & g_CtrlBindings[p].btn2) && !(g_PadStates[p].held & g_CtrlBindings[p].btn1)) {
                if (fabs((f64)g_CtrlAxes[p].x) > (f64)0.1f) {
                    if (fabs((f64)data->off_x) < (f64)0.024999999f) {
                        data->off_x += g_CtrlAxes[p].x * -0.005f;
                        if (fabs((f64)data->off_x) > (f64)0.024999999f) {
                            data->off_x = (data->off_x > 0.0f) ? 0.024999999f : -0.024999999f;
                        }
                    }
                    data->off_y += g_CtrlAxes[data->player].y * 0.005f;
                    if (fabs((f64)data->off_y) > (f64)0.015f) {
                        data->off_y = (data->off_y > 0.0f) ? 0.015f : -0.015f;
                    }
                }
            }
            data->off_z = g_CtrlAxes[data->player].y * 0.005f;
            if (data->off_x > 0.0f) {
                data->off_x -= 0.00125f;
                if (data->off_x < 0.0f) {
                    data->off_x = 0.0f;
                }
            } else {
                data->off_x += 0.00125f;
                if (data->off_x > 0.0f) {
                    data->off_x = 0.0f;
                }
            }
            if (data->off_y > 0.0f) {
                data->off_y -= 0.00125f;
                if (data->off_y < 0.0f) {
                    data->off_y = 0.0f;
                }
            } else {
                data->off_y += 0.00125f;
                if (data->off_y > 0.0f) {
                    data->off_y = 0.0f;
                }
            }
            data->timer -= *pdt;
            if (data->timer < 0.0f) {
                data->timer = 0.0f;
            }
        } else {
            data->timer = 0.0f;
        }
        ((FloatBox *)&g_CockpitHideTimer)->v = data->timer;
        {
            PlayerCam *cam = &g_Cameras[data->player];
            cam->offset.x = v1.x;
            cam->offset.y = cam->offsetAlt.y - v1.y;
            cam->offset.z = cam->offsetAlt.z - v1.z;
        }
        v1.x = data->off_x;
        v1.y = data->off_y;
        v1.z = data->off_z;
        hal_MtxTransformPoint(&mat, &v1, &v2);
        hal_MtxSetScale(&smat, scale, scale, scale);
        hal_MtxMul(&mat, &smat, &mat);
        mat.m[9] = v2.x;
        mat.m[10] = v2.y;
        mat.m[11] = v2.z;
        F5_PTR_GET(data->model, ModelInst)->mat = mat;
        Cockpit_UpdateLights((LightCtrl *)data, Player_GetCraftType(data->player), *pdt);
        break;
    }
    case MSG_DRAW: {
        s32 p = data->player;
        DrawArg *da = (DrawArg *)arg2;
        if (F5_PTR_GET(g_Viewports[p].view, PlayerViewInner)->mode == 3 && (g_GameInfo.flags[p] & 0x10) && !(g_Players[p].flags & 0x100) && data->timer == 0.0f) {
            if (!Secondary_IsType4Active() || !Secondary_GetAmmo() || !(g_Players[data->player].flags & 1)) {
                g_CockpitClipFar = g_CockpitFarZ[Player_GetCraftType(data->player)];
                g_CockpitClipNear = g_CockpitNearZ[Player_GetCraftType(data->player)];
                if (F5_PTR_SET(F5_PTR_GET(data->model, ModelInst)->node.next, RenderNode, F5_PTR_LOAD(F5_PTR_GET(da->list_head, F5Ptr32), RenderNode)) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(data->model, ModelInst)->node.next, RenderNode)->prev_next, F5Ptr32, (F5Ptr32 *)&F5_PTR_GET(data->model, ModelInst)->node.next);
                }
                F5_PTR_STORE(F5_PTR_GET(da->list_head, F5Ptr32), RenderNode, &F5_PTR_GET(data->model, ModelInst)->node);
            }
        }
        break;
    }
    }
    return 1;
}

void Cockpit_HitShake(CraftShakeVars *arg0, Vec3f *arg1, f32 arg2) {
    f32 temp_f4;
    CockpitSway *temp_s0;

    temp_s0 = F5_PTR_LOAD((s8 *)Obj_Get(g_Players[arg0->player].cockpitId) + 4, CockpitSway);
    if (three_component_dot_product(arg1, (u8 *)arg0 + 0x10) > 0.0f) {
        temp_s0->swayX -= 0.005f;
    } else {
        temp_s0->swayX += 0.005f;
    }
    temp_f4 = arg1->y;
    if ((temp_f4 > 0.0f && arg0->upY > 0.0f) || (temp_f4 < 0.0f && arg0->upY < 0.0f)) {
        temp_s0->swayY += 0.005f;
    } else {
        temp_s0->swayY -= 0.005f;
    }
}

void Cockpit_GetClipRange(f32 *arg0, f32 *arg1) {
    *arg0 = g_CockpitClipNear;
    *arg1 = g_CockpitClipFar;
}

void FF_PlayEffect(Vec3f *arg0, Vec3f *arg1, FrameAxes *arg2) {
    f32 sp10[3];
    hal_VecCross(sp10, (unsigned char *)(arg2) + 0x1C, (unsigned char *)(arg2) + 0x10);
    arg0->x = (f32) (arg0->x + ((sp10[0] * arg1->x) + (arg2->upX * arg1->y) + (arg2->fwdX * arg1->z)));
    arg0->y = (f32) (arg0->y + ((sp10[1] * arg1->x) + (arg2->upY * arg1->y) + (arg2->fwdY * arg1->z)));
    arg0->z = (f32) (arg0->z + ((sp10[2] * arg1->x) + (arg2->upZ * arg1->y) + (arg2->fwdZ * arg1->z)));
}

f32 Cockpit_GetHideTimer(void) {
    return g_CockpitHideTimer;
}

void *Cockpit_FindNamed(const char *arg0) {
    return hob_inst_find_tag_by_name(F5_PTR_GET(F5_PTR_GET(g_Cockpit, CockpitData)->model, ModelInst), (void *)arg0);
}

void Cockpit_GetMatrix(Mat34 *arg0) {
    CockpitModelHolder *holder = (CockpitModelHolder *)F5_PTR_GET(g_Cockpit, CockpitData);
    *arg0 = F5_PTR_GET(holder->model, CockpitModelMat)->mat;
}
