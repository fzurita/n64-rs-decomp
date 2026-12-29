/* @rodata_base_mod8 4 */
/* Merged Pure-C TU: ovl0/gsys/cifr (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"

typedef enum CockpitLightPhase {
    COCKPIT_LIGHT_OFF      = 0,
    COCKPIT_LIGHT_FADE_IN  = 1,
    COCKPIT_LIGHT_ON       = 2,
    COCKPIT_LIGHT_FADE_OUT = 3
} CockpitLightPhase;

typedef struct {
    F5_PTR_CELL(u8) name;
    u8 pattern;
} LightDef;
typedef struct {
    u8 data[0x48];
} LightSlot;
typedef struct {
    u8 pad0[0x24];
    u16 mat;
} GlobalTex;
typedef struct RenderNode {
    F5_PTR_CELL(struct RenderNode) next;
    F5_PTR_CELL(F5Ptr32) prev_next;
} RenderNode;
typedef struct {
    F5_PTR_CELL(ModelInst) model;
    s32 player;
    f32 off_x;
    f32 off_y;
    f32 off_z;
    f32 timer;
    LightSlot slots[6];
    f32 light_timer[6];
    u8 count;
    u8 phase[6];
} CockpitData;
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
typedef struct { f32 v; } FloatBox;
typedef struct { s32 w[12]; } Mat34;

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
extern f32 g_CtrlAxes[][2];
extern u16 g_CtrlBindings[][18];
extern GameInfo g_GameInfo;
extern PadState g_PadStates[];
extern PlayerMat g_PlayerOrientMtx[];
extern PlayerCam g_Cameras[];
extern PlayerView g_Viewports[];
extern u16 g_ObjListMisc;
extern f32 g_CockpitBlink[][4];
extern F5_PTR_CELL(LightDef) g_CockpitLights[];
extern F5_PTR_CELL(CockpitData) g_Cockpit;
extern PlayerEntry g_Players[];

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
extern GameObj *Obj_Get(u16);
extern void hal_VecCross(void *, void *, void *);
extern void * hob_inst_find_tag_by_name(void *, void *);
void *Cockpit_FindNamed(const char *name);

void Cockpit_InitLights(CockpitData *ctrl, u8 craft_type) {
    u8 i;
    void *v;

    if (F5_PTR_GET(g_CockpitLights[(u8)craft_type], LightDef) != NULL) {
        ctrl->count = 0;
        for (i = 0; F5_PTR_GET(F5_PTR_GET(g_CockpitLights[(u8)craft_type], LightDef)[i].name, u8) != NULL; i++) {
            v = Cockpit_FindNamed((const char *)F5_PTR_GET(F5_PTR_GET(g_CockpitLights[(u8)craft_type], LightDef)[i].name, u8));
            if (v != NULL) {
                Hud_SetupFace(&ctrl->slots[ctrl->count], v, 1);
                ctrl->light_timer[ctrl->count] = g_CockpitBlink[F5_PTR_GET(g_CockpitLights[(u8)craft_type], LightDef)[ctrl->count].pattern][0];
                ctrl->phase[ctrl->count] = 0;
                ctrl->count++;
            }
        }
    }
}

void Cockpit_UpdateLights(CockpitData *ctrl, u8 craft_type, f32 dt) {
    u8 i;
    u8 alpha;
    u8 *col;

    if (F5_PTR_GET(g_CockpitLights[craft_type], LightDef) != NULL) {
        for (i = 0; i < ctrl->count; i++) {
            f32 t;
            ctrl->light_timer[i] -= dt;
            if (ctrl->light_timer[i] <= 0.0f) {
                ctrl->phase[i] = (ctrl->phase[i] + 1) & 3;
                ctrl->light_timer[i] = g_CockpitBlink[F5_PTR_GET(g_CockpitLights[craft_type], LightDef)[i].pattern][ctrl->phase[i]];
            }
            t = ctrl->light_timer[i] / g_CockpitBlink[F5_PTR_GET(g_CockpitLights[craft_type], LightDef)[i].pattern][ctrl->phase[i]];
            switch (ctrl->phase[i]) {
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
            switch (F5_PTR_GET(F5_PTR_GET(g_CockpitLights[craft_type], LightDef)[i].name, u8)[5]) {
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
            if (ctrl->phase[i] == 0) {
                hud_set_cockpit_face_tex(&ctrl->slots[i], 0xFFFF, col);
            } else {
                hud_set_cockpit_face_tex(&ctrl->slots[i], F5_PTR_GET(g_ParticleSprites, GlobalTex)->mat, col);
            }
        }
    }
}

s32 Cockpit_Handler(GameObj *obj, u16 msg, void *msg_data) {
    CockpitData *data = F5_PTR_GET(obj->data, CockpitData);
    f32 *pdt = (f32 *)msg_data;

    switch (msg) {
    case MSG_CREATE:
        data = heap_alloc(0x1E8, 0);
        F5_PTR_SET(obj->data, CockpitData, data);
        data->player = (s32)(*(f32 *)msg_data);
        F5_PTR_SET(data->model, ModelInst, hob_inst_create(F5_PTR(void, g_CockpitModels[Player_GetCraftType(data->player)])));
        hal_MtxIdentity((Mat3x4 *)F5_PTR_GET(data->model, ModelInst)->local);
        actor_list_add(g_ObjListMisc, obj);
        Model_SetDrawFlags(F5_PTR_GET(data->model, ModelInst), 0, 0x10008, 0);
        data->timer = 0.0f;
        F5_PTR_SET(g_Cockpit, CockpitData, data);
        data->off_x = 0.0f;
        data->off_y = 0.0f;
        data->off_z = 0.0f;
        g_CockpitHideTimer = data->timer;
        hal_MtxIdentity((Mat3x4 *)F5_PTR_GET(data->model, ModelInst)->local);
        Cockpit_InitLights(data, Player_GetCraftType(data->player));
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
        if (g_Players[p].craft.statusFlags & 1) {
            if (!(g_PadStates[p].buttons & g_CtrlBindings[p][16]) && !(g_PadStates[p].buttons & g_CtrlBindings[p][3])) {
                if (fabs((f64)g_CtrlAxes[p][0]) > (f64)0.1f) {
                    if (fabs((f64)data->off_x) < (f64)0.024999999f) {
                        data->off_x += g_CtrlAxes[p][0] * -0.005f;
                        if (fabs((f64)data->off_x) > (f64)0.024999999f) {
                            data->off_x = (data->off_x > 0.0f) ? 0.024999999f : -0.024999999f;
                        }
                    }
                    data->off_y += g_CtrlAxes[data->player][1] * 0.005f;
                    if (fabs((f64)data->off_y) > (f64)0.015f) {
                        data->off_y = (data->off_y > 0.0f) ? 0.015f : -0.015f;
                    }
                }
            }
            data->off_z = g_CtrlAxes[data->player][1] * 0.005f;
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
        *(Mat3x4 *)F5_PTR_GET(data->model, ModelInst)->local = mat;
        Cockpit_UpdateLights(data, Player_GetCraftType(data->player), *pdt);
        break;
    }
    case MSG_DRAW: {
        s32 p = data->player;
        DrawMsgArgs *da = (DrawMsgArgs *)msg_data;
        if (F5_PTR_GET(g_Viewports[p].cam, CamMode)->mode == 3 && (((GameInfo *)((u8 *)&g_GameInfo + p * 4))->cheatFlags & 0x10) && !(g_Players[p].craft.statusFlags & 0x100) && data->timer == 0.0f) {
            if (!Secondary_IsType4Active() || !Secondary_GetAmmo() || !(g_Players[data->player].craft.statusFlags & 1)) {
                g_CockpitClipFar = g_CockpitFarZ[Player_GetCraftType(data->player)];
                g_CockpitClipNear = g_CockpitNearZ[Player_GetCraftType(data->player)];
                if (F5_PTR_SET(F5_PTR_GET(data->model, ModelInst)->drawNext, RenderNode, F5_PTR_LOAD(F5_PTR_GET(da->drawList[2], F5Ptr32), RenderNode)) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(data->model, ModelInst)->drawNext, RenderNode)->prev_next, F5Ptr32, (F5Ptr32 *)&F5_PTR_GET(data->model, ModelInst)->drawNext);
                }
                F5_PTR_STORE(F5_PTR_GET(da->drawList[2], F5Ptr32), RenderNode, (RenderNode *)&F5_PTR_GET(data->model, ModelInst)->drawNext);
            }
        }
        break;
    }
    }
    return 1;
}

void Cockpit_HitShake(CraftVars *craft, Vec3f *hit_dir, f32 force) {
    f32 dir_y;
    CockpitData *sway;

    sway = F5_PTR_GET(Obj_Get(g_Players[craft->player].craft.cockpitId)->data, CockpitData);
    if (three_component_dot_product(hit_dir, &craft->fwd) > 0.0f) {
        sway->off_x -= 0.005f;
    } else {
        sway->off_x += 0.005f;
    }
    dir_y = hit_dir->y;
    if ((dir_y > 0.0f && craft->up.y > 0.0f) || (dir_y < 0.0f && craft->up.y < 0.0f)) {
        sway->off_y += 0.005f;
    } else {
        sway->off_y -= 0.005f;
    }
}

void Cockpit_GetClipRange(f32 *near_z, f32 *far_z) {
    *near_z = g_CockpitClipNear;
    *far_z = g_CockpitClipFar;
}

void FF_PlayEffect(Vec3f *dst, Vec3f *offset, CraftVars *axes) {
    f32 right[3];
    hal_VecCross(right, &axes->up, &axes->fwd);
    dst->x = (f32) (dst->x + ((right[0] * offset->x) + (axes->up.x * offset->y) + (axes->fwd.x * offset->z)));
    dst->y = (f32) (dst->y + ((right[1] * offset->x) + (axes->up.y * offset->y) + (axes->fwd.y * offset->z)));
    dst->z = (f32) (dst->z + ((right[2] * offset->x) + (axes->up.z * offset->y) + (axes->fwd.z * offset->z)));
}

f32 Cockpit_GetHideTimer(void) {
    return g_CockpitHideTimer;
}

void *Cockpit_FindNamed(const char *name) {
    return hob_inst_find_tag_by_name(F5_PTR_GET(F5_PTR_GET(g_Cockpit, CockpitData)->model, ModelInst), (void *)name);
}

void Cockpit_GetMatrix(Mat34 *out) {
    *out = *(Mat34 *)F5_PTR_GET(F5_PTR_GET(g_Cockpit, CockpitData)->model, ModelInst)->local;
}
