/* Merged Pure-C TU: main/engine/rs3d/camera_core (35 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"

typedef enum CameraType {
    CAMTYPE_FIXED  = 0,
    CAMTYPE_ATTACH = 1,
    CAMTYPE_EULER  = 2,
    CAMTYPE_CHASE  = 3,
    CAM_HAND_OFF   = 4
} CameraType;

typedef enum CameraMode {
    CAMMODE_FREE    = 0,
    CAMMODE_CHASE_1 = 1,
    CAMMODE_CHASE_2 = 2,
    CAMMODE_COCKPIT = 3,
    CAMMODE_ORBIT   = 4
} CameraMode;

typedef enum DeathCamKind {
    DEATHCAM_FLYBY       = 0,
    DEATHCAM_ORBIT_ZOOM  = 1,
    DEATHCAM_ORBIT_FIXED = 2,
    DEATHCAM_CHASE       = 3
} DeathCamKind;

typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mtx3x4;
typedef struct {
    s32 listHead;
    s32 curNode;
} Iter;
typedef struct {
    f32 yawMax;
    f32 pitchMin;
    f32 pitchMax;
} LookLimit;
typedef struct {
    f32 x;
    f32 y;
} StickAxis;
typedef struct {
    s32 w;
    s32 h;
    s32 cx;
    s32 cy;
} ViewportRect;
typedef struct {
    u16 mode;
    u16 type;
    u16 flags;
    f32 speed;
    Vec3f pos;
    Vec3f euler;
    Vec3f offset;
    Vec3f targetOffset;
} CameraDef;
typedef struct Camera Camera;
struct Camera {
    union {
        u32 allFlags;
        struct {
            u16 flags;    /* +0x00 */
            u16 type;     /* +0x02 */
        } s;
    } u;
    u16 mode;             /* +0x04 */
    s32 slot;             /* +0x08 */
    s32 vp;               /* +0x0C */
    Vec3f pos;            /* +0x10 */
    Vec3f euler;          /* +0x1C */
    Mtx3x4 view;          /* +0x28 */
    Vec3f offset;         /* +0x58 */
    Vec3f offsetAlt;      /* +0x64 */
    F5_PTR_CELL(Mtx3x4) follow;       /* +0x70 */
    F5_PTR_CELL(Mtx3x4) targetMtx;    /* +0x74 */
    Vec3f targetOffset;   /* +0x78 */
    Vec3f lerpFrom;       /* +0x84 */
    F5_PTR_CELL(Vec3f) eulerSrc;      /* +0x90 */
    f32 restDist;         /* +0x94 */
    f32 speed;            /* +0x98 */
    f32 maxSpeed;         /* +0x9C */
    f32 baseSpeed;        /* +0xA0 */
    f32 minDt;            /* +0xA4 */
    f32 blendTimer;       /* +0xA8 */
    f32 rollRate;         /* +0xAC */
    f32 dampScale;        /* +0xB0 */
    f32 blockedTimer;     /* +0xB4 */
    f32 groundClearance;  /* +0xB8 */
    F5_PTR_CELL(Camera) blendA;       /* +0xBC */
    F5_PTR_CELL(Camera) blendB;       /* +0xC0 */
    union {
        f32 f;
        s32 bits;
    } blendTime;          /* +0xC4 */
    f32 blendDur;         /* +0xC8 */
    f32 blendDelay;       /* +0xCC */
    f32 lookYaw;          /* +0xD0 */
    f32 lookYawMax;       /* +0xD4 */
    f32 orbitYawRate;     /* +0xD8 */
    f32 orbitDistRate;    /* +0xDC */
    f32 lookPitch;        /* +0xE0 */
    f32 lookPitchMin;     /* +0xE4 */
    f32 lookPitchMax;     /* +0xE8 */
    f32 respawnTimer;     /* +0xEC */
    F5_PTR_CELL(char) respawnRef;     /* +0xF0 */
    u16 targetRef;        /* +0xF4 */
};
typedef struct {
    HalView hal;
    s32 listBg;
    s32 listWorld;
    s32 listCockpit;
    s32 listHud;
    s32 clearRects;
    u8 pad70[0xCC];
} ViewportView;
typedef struct {
    u8 active;
    F5_PTR_CELL(Camera) cam;
    ViewportView view;
} Viewport;
typedef struct {
    CraftVars craft;
    u32 pad29C;
} PlayerCraftVarsSlot;
typedef struct {
    Mtx3x4 mtx;
    u8 pad30[0x2A0 - 0x30];
} PlayerOrientSlot;
typedef struct {
    u16 type;
    u8 pad02[4];
    u16 objHandle;
    u8 pad08[8];
    Vec3f pos;
    Vec3f rot;
    u8 pad28[0x38];
    f32 duration;
    s32 targetOff;
    s32 nameOff;
} ScriptActor;
typedef struct {
    s32 state0;
    s32 state1;
    s8 active;
    s32 vecA0;
    s32 vecA1;
    s32 vecA2;
    s32 vecB0;
    s32 vecB1;
    s32 vecB2;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    s32 extra0;
    f32 weight;
    u8 pad38[0x58 - 0x38];
} CameraSlot;
typedef struct {
    CameraSlot slots[2];
} CameraSlotGroup;

extern s32 g_CurrentLevelId;
extern s32 g_HeightCache;
extern u8 g_PauseActive;
extern u8 g_PlayerDying;
extern s32 g_LoopMode;
extern u16 g_ObjListSolid;
extern u16 g_CtrlLookButton;
extern u16 g_CtrlFreeCamAltButton;
extern u8 g_CameraTracking;
extern u8 g_PauseRequested;
extern u8 g_MissionOver;
extern ViewportRect g_ViewportRects[];
extern s32 g_DrawPlayerList;
extern s32 g_CtrlKeyLatch[2][16];
extern u32 g_LoopFlags;
extern u16 g_TowCamObj;
extern PlayerOrientSlot g_PlayerOrientMtx[];
extern Camera g_TrackCameraAlt[][4];
extern s32 g_LoopEvents;
extern PlayerCraftVarsSlot g_PlayerCraftVars[];
extern F5_PTR_CELL(u8) g_CableCamName;
extern CameraSlotGroup g_CameraSlots[1];
extern F5_PTR_CELL(u8) cut_scene_camera_name;
extern F5_PTR_CELL(Viewport) g_AltViewport;
extern Mtx3x4 g_CamCutsceneMtx;
extern Camera g_Cameras[2][6];
extern StickAxis g_CtrlAxes[];
extern PadState g_PadStates[];
extern PlayerEntry g_Players[];
extern Camera g_TrackCameras[1][4];

extern void *Actor_Find(const void *);
extern void Mtx_FromPosEuler(void *, void *, void *);
extern s16 Rand_Next(void);
extern f64 fabs(f64);
extern void hal_MtxIdentity(void *);
extern void hal_MtxInverse(void *, void *);
extern void hal_MtxMul(void *, Mtx3x4 *, Mtx3x4 *);
extern void hal_MtxTransformPoint(void *, Vec3f *, Vec3f *);
extern void mtx43_decompose_pos_euler(Mtx3x4 *, Vec3f *, void *);
extern void quat_from_cardinal_axis_angle(Quat *, u8, f32);
extern f32 vec3_length(void *);

extern f32 hal_VecNormalize(Vec3f *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern f32 World_GetHeight(f32, f32, void *, Vec3f *);
extern void Vec_AddScaled(Vec3f *, Vec3f *, f32, Vec3f *);
extern void hal_MtxRotateVector(Mtx3x4 *, Vec3f *, Vec3f *);
extern f32 float_fmod_wrap(f32, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern void quat_to_matrix_convert(Quat *, Mtx3x4 *);
extern void sound_listener_snap_to_camera(void);
extern u16 List_Next(Iter *);
extern u16 actor_list_iter_begin(u16, Iter *);
extern Vec3f *Obj_GetFrame(u16);
extern s32 coll_ray_vs_model(void *, Vec3f *, Vec3f *, WorldHit *);
extern void mtx33_from_euler_deg(Mtx3x4 *, f32, f32, f32);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern f32 math_scalar_util(f32);
extern f32 math_scalar_util_1(f32, f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void hal_QuatToMtx(Quat *, Mtx3x4 *);
extern void List_Free(u16);
extern void Euler_Lerp(f32 *, f32 *, f32, f32 *);
extern void Mtx_SetEulerRot(Mtx3x4 *, f32, f32, f32);
extern f32 Cockpit_GetHideTimer(void);
extern u8 Secondary_IsType4Active(void);
extern u8 Secondary_GetAmmo(void);
extern u16 Ref_GetId(u16);
extern u16 Subtitles_LayoutWidth(void);
extern u16 Subtitles_LayoutHeight(void);
extern s32 Ctrl_ButtonBitIndex(u16);
extern f32 fabsf(f32);
extern u16 Obj_MakeRef(u16, u16);
extern void sincos_rotate_buffer_scaled(Mtx3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mtx3x4 *, f32);
extern void rot_matrix_angle_fill(Mtx3x4 *, f32);
extern void hud_target_visibility(void);
extern void Craft_PlaceAtStart(void *, void *);
extern void craft_contrail_stop_all(s32);
extern u8 dl_segment_begin(void *);
extern s32 frame_counter_reset(void);
extern s32 Model_InitSystem(u8);
extern s32 dl_append_rect_arg_b_set(u8);
extern s32 dl_append_rect_arg_a_set(u8);
extern s32 dl_ushort_table_ptr_set(void *);
extern void Cockpit_GetClipRange(f32 *, f32 *);
void Camera_ResetViewport(s32 vp);
void Camera_Respawn(s32 vp, u8 *actorName);

extern s32 World_LineOfSight(Vec3f *, Vec3f *, void *, WorldHit *);
extern void Vec_SafeNormalize(Vec3f *);
extern Viewport g_Viewports[];
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern GameObj *Obj_Get(u16);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern u16 g_CtrlBindings[][18];
extern GameInfo g_GameInfo;
extern LookLimit g_CockpitLookLimits[];
extern Mtx3x4 g_CamDefaultMtx;
extern void Vec_Scale(Vec3f *, f32, Vec3f *);
extern F5_PTR_CELL(void) g_CraftCameraTables[];

void camera_clamp_above_terrain(Camera *cam) {
    Viewport *v = &g_Viewports[cam->vp];
    WorldHit hit;
    Vec3f c;
    Vec3f corner[4];
    WorldHit groundHit;
    Vec3f diff;
    f32 d;
    s32 i;
    f32 groundY;
    f32 dy;

    if (g_CurrentLevelId == 10 || F5_PTR_GET(v->cam, Camera)->mode == 3) {
        return;
    }
    if (cam->u.s.flags & 0x20) {
        if (cam->mode == 3) {
            return;
        }
    } else {
        if (cam == F5_PTR_GET(v->cam, Camera)) {

            c.x = (f32)((f64)(f32)(-v->view.hal.width) * 0.5 * (240.0 / (f64)v->view.hal.height));
            c.y = (f32)((f64)(f32)(-v->view.hal.height) * 0.5 * (240.0 / (f64)v->view.hal.height));
            d = ((v->view.hal.fovDeg + 2.0f) * 0.5f * 3.1415927f) / 180.0f;
            c.z = 120.0f / (__sinf(d) / __cosf(d));
            d = 2.0f * v->view.hal.zNear;
            hal_VecNormalize(&c);
            c.x *= d;
            c.y *= d;
            c.z *= d;
            hal_MtxTransformPoint(&cam->view, &c, &corner[0]);
            c.x = -c.x;
            hal_MtxTransformPoint(&cam->view, &c, &corner[1]);
            c.y = -c.y;
            hal_MtxTransformPoint(&cam->view, &c, &corner[2]);
            c.x = -c.x;
            hal_MtxTransformPoint(&cam->view, &c, &corner[3]);
            for (i = 0; i < 3; i++) {
                c.x = (&corner[i])->x - cam->pos.x;
                c.y = (&corner[i])->y - cam->pos.y;
                c.z = (&corner[i])->z - cam->pos.z;
                if (World_LineOfSight(&cam->pos, &c, &g_HeightCache, &hit) != 0) {
                    Vec_SafeNormalize(&c);
                    c.x = -c.x;
                    c.y = -c.y;
                    c.z = -c.z;
                    Vec_AddScaled(&cam->pos, &hit.pos, d, &c);
                    cam->view.pos.x = cam->pos.x;
                    cam->view.pos.y = cam->pos.y;
                    cam->view.pos.z = cam->pos.z;
                }
            }
        }
        if (g_CurrentLevelId == 10 || cam->mode == 3) {
            return;
        }
    }

    {

        groundY = World_GetHeight(cam->view.pos.x, cam->view.pos.z, &g_HeightCache, &groundHit.pos);
        dy = groundY - cam->view.pos.y;
        diff.x = cam->pos.x - groundHit.pos.x;
        diff.y = cam->pos.y - groundHit.pos.y;
        diff.z = cam->pos.z - groundHit.pos.z;
        vec3_length(&diff);
        if (dy < cam->groundClearance) {
            f32 newY = groundHit.pos.y - cam->groundClearance;
            cam->view.pos.y = newY;
            cam->pos.y = newY;
        }
    }
}

void Camera_UpdateOrbit(Camera *cam, f32 dt) {
    Mtx3x4 mtx;
    Vec3f v40;
    Vec3f v50;
    Vec3f v60;
    Quat q1;
    Quat q2;
    Quat q3;

    mtx = *F5_PTR_GET(cam->targetMtx, Mtx3x4);
    v50 = cam->offset;
    if (v50.x != 0.0f || v50.y != 0.0f || v50.z != 0.0f) {
        hal_MtxTransformPoint(&mtx, &v50, &v40);
        mtx.pos.x = v40.x;
        mtx.pos.y = v40.y;
        mtx.pos.z = v40.z;
    } else {
        v40.x = mtx.pos.x;
        v40.y = mtx.pos.y;
        v40.z = mtx.pos.z;
    }

    quat_from_cardinal_axis_angle(&q1, 1, cam->lookYaw);
    quat_from_cardinal_axis_angle(&q2, 0, cam->lookPitch);
    hal_QuatMul(&q1, &q2, &q3);
    quat_to_matrix_convert(&q3, &mtx);

    cam->restDist += cam->orbitDistRate * dt;
    if (cam->restDist < 1.5f) {
        cam->restDist = 1.5f;
        cam->orbitDistRate = 0.0f;
    }

    v50.x = 0.0f;
    v50.y = 0.0f;
    v50.z = cam->restDist;
    hal_MtxRotateVector(&mtx, &v50, &v50);

    v60.x = F5_PTR_GET(cam->targetMtx, Mtx3x4)->pos.x;
    v60.y = F5_PTR_GET(cam->targetMtx, Mtx3x4)->pos.y;
    v60.z = F5_PTR_GET(cam->targetMtx, Mtx3x4)->pos.z;
    v50.x += v60.x;
    v50.y += v60.y;
    v50.z += v60.z;

    cam->view.pos.x = v50.x;
    cam->view.pos.y = v50.y;
    cam->view.pos.z = v50.z;
    cam->pos = v50;

    cam->lookYaw += cam->orbitYawRate * dt;
    cam->lookYaw = float_fmod_wrap(cam->lookYaw + 180.0f, 360.0f) - 180.0f;
}

void Camera_UpdateChase(Camera *cam, f32 dt) {
    Vec3f v1;
    Vec3f v2;
    Vec3f v3;
    Mtx3x4 tmpMtx;
    Vec3f diff;
    Vec3f bA;
    Vec3f bB;
    Vec3f oldPos;
    f32 desiredSpeed = 0.0f;

    if (g_PauseActive != 0) {
        return;
    }
    if (g_PlayerDying != 0 && cam->u.s.type != 4) {
        return;
    }

    oldPos = cam->pos;

    switch (cam->u.s.type) {
        case CAMTYPE_FIXED:
            Mtx_FromPosEuler(&cam->view, &cam->pos, &cam->euler);
            break;

        case CAMTYPE_EULER:
            v1 = cam->offset;
            Mtx_FromPosEuler(&cam->view, &cam->pos, &cam->euler);
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                hal_MtxTransformPoint(&cam->view, &v1, &v2);
                cam->view.pos.x = v2.x;
                cam->view.pos.y = v2.y;
                cam->view.pos.z = v2.z;
            }
            break;

        case CAMTYPE_ATTACH:
            if (cam->u.s.flags & 0x200) {
                mtx43_decompose_pos_euler(F5_PTR_GET(cam->follow, Mtx3x4), &cam->pos, &cam->euler);
                cam->euler.y = 0.0f;
                cam->euler.z = 0.0f;
                Mtx_FromPosEuler(&cam->view, &cam->pos, &cam->euler);
            } else {
                cam->view = *F5_PTR_GET(cam->follow, Mtx3x4);
            }
            if (F5_PTR_GET(cam->eulerSrc, Vec3f) != NULL) {
                cam->euler = *F5_PTR_GET(cam->eulerSrc, Vec3f);
                cam->pos.x = F5_PTR_GET(cam->follow, Mtx3x4)->pos.x;
                cam->pos.y = F5_PTR_GET(cam->follow, Mtx3x4)->pos.y;
                cam->pos.z = F5_PTR_GET(cam->follow, Mtx3x4)->pos.z;
            } else {
                mtx43_decompose_pos_euler(&cam->view, &cam->pos, &cam->euler);
            }
            v1 = cam->offset;
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                hal_MtxTransformPoint(&cam->view, &v1, &v2);
                cam->view.pos.x = v2.x;
                cam->view.pos.y = v2.y;
                cam->view.pos.z = v2.z;
            }
            break;

        case CAMTYPE_CHASE: {
            f32 dist;
            tmpMtx = *F5_PTR_GET(cam->follow, Mtx3x4);
            v1 = cam->offset;
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                hal_MtxTransformPoint(&tmpMtx, &v1, &v2);
                tmpMtx.pos.x = v2.x;
                tmpMtx.pos.y = v2.y;
                tmpMtx.pos.z = v2.z;
            } else {
                v2.x = tmpMtx.pos.x;
                v2.y = tmpMtx.pos.y;
                v2.z = tmpMtx.pos.z;
            }
            if (cam->minDt < dt && cam->minDt != 0.0f) {
                v1.x = v2.x - cam->pos.x;
                v1.y = v2.y - cam->pos.y;
                v1.z = v2.z - cam->pos.z;
                Vec_SafeNormalize(&v1);
                cam->pos.x += cam->speed * (dt - cam->minDt) * v1.x;
                cam->pos.y += cam->speed * (dt - cam->minDt) * v1.y;
                cam->pos.z += cam->speed * (dt - cam->minDt) * v1.z;
                dt = cam->minDt;
                cam->view.pos.y = cam->pos.y;
                cam->view.pos.x = cam->pos.x;
                cam->view.pos.z = cam->pos.z;
            }
            cam->minDt = dt;
            diff.x = v2.x - cam->pos.x;
            diff.y = v2.y - cam->pos.y;
            diff.z = v2.z - cam->pos.z;
            dist = vec3_length(&diff);
            if (dist > 0.01f) {
                f32 ratio = fabsf(dist - cam->restDist);
                f32 dv;
                f32 step;
                f32 absStep;

                if (ratio > 1.0f) {
                    ratio = 1.0f;
                }
                desiredSpeed = ratio * cam->maxSpeed;
                dv = desiredSpeed - cam->speed;
                step = cam->maxSpeed * dt;
                absStep = (f32)(fabs((f64)dv) * (f64)dt);
                if (absStep < step) {
                    step = absStep;
                }
                if (step < 0.01f) {
                    step = 0.0f;
                }
                if (dv > 0.0f) {
                    cam->speed += step;
                } else {
                    cam->speed -= step;
                }
                if (desiredSpeed < cam->speed) {
                    cam->speed = desiredSpeed;
                }
                Vec_SafeNormalize(&diff);
                cam->pos.x += cam->speed * dt * diff.x;
                cam->pos.y += cam->speed * dt * diff.y;
                cam->pos.z += cam->speed * dt * diff.z;
                cam->view.pos.y = cam->pos.y;
                cam->view.pos.x = cam->pos.x;
                cam->view.pos.z = cam->pos.z;
            } else {
                cam->view.pos.x = tmpMtx.pos.x;
                cam->view.pos.y = tmpMtx.pos.y;
                cam->view.pos.z = tmpMtx.pos.z;
                cam->pos.y = cam->view.pos.y;
                cam->pos.x = cam->view.pos.x;
                cam->pos.z = cam->view.pos.z;
            }
            if (F5_PTR_GET(g_Viewports[cam->vp].cam, Camera)->u.s.type == 4 && F5_PTR_GET(F5_PTR_GET(g_Viewports[cam->vp].cam, Camera)->blendB, Camera) == cam) {
                cam->speed = desiredSpeed;
            }
            break;
        }

        case CAM_HAND_OFF:
            if (cam->blendDelay > 0.0f) {
                break;
            }
            {
                f32 t = cam->blendTime.f / cam->blendDur;
                if ((f64)t > 1.0) {
                    t = 1.0f;
                }
                bA.x = F5_PTR_GET(cam->blendA, Camera)->view.pos.x;
                bA.y = F5_PTR_GET(cam->blendA, Camera)->view.pos.y;
                bA.z = F5_PTR_GET(cam->blendA, Camera)->view.pos.z;
                bB.x = F5_PTR_GET(cam->blendB, Camera)->view.pos.x;
                bB.y = F5_PTR_GET(cam->blendB, Camera)->view.pos.y;
                bB.z = F5_PTR_GET(cam->blendB, Camera)->view.pos.z;
                cam->pos.x = bB.x - bA.x;
                cam->pos.y = bB.y - bA.y;
                cam->pos.z = bB.z - bA.z;
                Vec_AddScaled(&cam->pos, &bA, t, &cam->pos);
                cam->view.pos.x = cam->pos.x;
                cam->view.pos.y = cam->pos.y;
                cam->view.pos.z = cam->pos.z;
                if (cam == F5_PTR_GET(g_Viewports[cam->vp].cam, Camera)) {
                    sound_listener_snap_to_camera();
                }
            }
            break;
    }

    if (cam->mode == 4) {
        Camera_UpdateOrbit(cam, dt);
    }

    if (cam->u.s.flags & 8) {
        v1.x = F5_PTR_GET(cam->targetMtx, Mtx3x4)->m[0][2];
        v1.y = F5_PTR_GET(cam->targetMtx, Mtx3x4)->m[1][2];
        v1.z = F5_PTR_GET(cam->targetMtx, Mtx3x4)->m[2][2];
        v1.y = 0.0f;
        Vec_SafeNormalize(&v1);
        v3.x = cam->view.m[0][2];
        v3.y = cam->view.m[1][2];
        v3.z = cam->view.m[2][2];
        v3.y = 0.0f;
        Vec_SafeNormalize(&v3);
        if (three_component_dot_product(&v1, &v3) < 0.0f) {
            cam->pos = oldPos;
            cam->view.pos.x = cam->pos.x;
            cam->view.pos.y = cam->pos.y;
            cam->view.pos.z = cam->pos.z;
        } else {
            hal_MtxTransformPoint(F5_PTR_GET(cam->targetMtx, Mtx3x4), &cam->targetOffset, &v2);
            diff.x = cam->pos.x - v2.x;
            diff.y = cam->pos.y - v2.y;
            diff.z = cam->pos.z - v2.z;
            if (diff.x != 0.0f || diff.y != 0.0f || diff.z != 0.0f) {
                if (vec3_length(&diff) >= 2.5f) {
                    Vec_SafeNormalize(&diff);
                    Vec_AddScaled(&cam->pos, &v2, 2.5f, &diff);
                    cam->view.pos.x = cam->pos.x;
                    cam->view.pos.y = cam->pos.y;
                    cam->view.pos.z = cam->pos.z;
                }
            }
        }
    }

#ifdef PC_PORT
    /* On N64 big-endian, u16 flags sits in the high 16 bits of u32 allFlags
     * (0x04100000); on little-endian PC hosts it sits in u.s.flags (low 16 bits). */
    if (cam->mode == 0 && !(cam->u.s.flags & 0x0410)) {
#else
    if (cam->mode == 0 && !(cam->u.allFlags & 0x04100000)) {
#endif
        hal_MtxTransformPoint(F5_PTR_GET(cam->targetMtx, Mtx3x4), &cam->targetOffset, &v2);
        diff.x = cam->pos.x - v2.x;
        diff.y = cam->pos.y - v2.y;
        diff.z = cam->pos.z - v2.z;
        if (diff.x != 0.0f || diff.y != 0.0f || diff.z != 0.0f) {
            if (vec3_length(&diff) >= 8.75f) {
                cam->view = *F5_PTR_GET(cam->targetMtx, Mtx3x4);
                cam->pos.x = cam->view.pos.x;
                cam->pos.y = cam->view.pos.y;
                cam->pos.z = cam->view.pos.z;
                sound_listener_snap_to_camera();
            }
        }
    }

    camera_clamp_above_terrain(cam);
}

static inline u16 RaycastObjs(Vec3f *origin, Vec3f *dir, WorldHit *hit, s32 vp, u16 listId) {
    Iter iter;
    u16 skipHandle;
    u16 h;

    if (g_LoopMode == 5) {
        return 0xFFFF;
    }
    skipHandle = g_Players[vp].playerObjId;
    for (h = actor_list_iter_begin(listId, &iter); h != 0xFFFF; h = List_Next(&iter)) {
        void *inst = F5_PTR_GET(Obj_Get(h)->inst, ModelInst);
        if (inst != NULL && h != skipHandle && coll_ray_vs_model(inst, origin, dir, hit) != 0) {
            return h;
        }
    }
    return 0xFFFF;
}

void Ai_FindNearest(Camera *cam, f32 dt) {
    Vec3f target;
    Vec3f dir;
    Vec3f delta;
    WorldHit hit;

    if (g_CurrentLevelId == 10 || g_LoopMode == 5 || F5_PTR_GET(cam->targetMtx, Mtx3x4) == NULL) {
        return;
    }

    dir = cam->targetOffset;
    hal_MtxTransformPoint(F5_PTR_GET(cam->targetMtx, Mtx3x4), &dir, &target);
    dir.x = cam->pos.x - target.x;
    dir.y = cam->pos.y - target.y;
    dir.z = cam->pos.z - target.z;

    if (World_LineOfSight(&target, &dir, &g_HeightCache, &hit) != 0) {
        cam->blockedTimer += dt;
        if (cam->blockedTimer > 0.5f) {
            cam->pos = hit.pos;
            cam->view.pos.x = cam->pos.x;
            cam->view.pos.y = cam->pos.y;
            cam->view.pos.z = cam->pos.z;
            camera_clamp_above_terrain(cam);
            sound_listener_snap_to_camera();
            cam->blockedTimer = 0.0f;
        }
    } else {
        u16 hitHandle = RaycastObjs(&target, &dir, &hit, cam->vp, g_ObjListSolid);
        if (hitHandle != 0xFFFF) {
            cam->blockedTimer += dt;
            if (cam->blockedTimer > 0.5f) {
                Vec3f *objPos = Obj_GetFrame(hitHandle);
                delta.x = target.x - objPos->x;
                delta.y = target.y - objPos->y;
                delta.z = target.z - objPos->z;
                cam->pos.y -= dt;
                cam->view.pos.y = cam->pos.y;
                camera_clamp_above_terrain(cam);
                sound_listener_snap_to_camera();
            }
        } else {
            cam->blockedTimer = 0.0f;
        }
    }
}

void Camera_UpdateFreeLook(Camera *cam, f32 dt) {
    Mtx3x4 rot;
    Vec3f savedVec;
    f32 speed;
    f32 roll;
    f32 pitch;
    f32 yaw;

    if (cam->mode != 0) {
        return;
    }

    speed = 0.0f;
    roll = 0.0f;
    pitch = 0.0f;
    yaw = 0.0f;

    if ((g_PadStates[0].buttons & g_CtrlLookButton) &&
        (fabs(g_CtrlAxes[0].x) > (f64)0.1f || fabs(g_CtrlAxes[0].y) > (f64)0.1f)) {
        if (fabs(g_CtrlAxes[0].x) > (f64)0.1f) {
            yaw = g_CtrlAxes[0].x * -90.0f * dt;
        }
        if (fabs(g_CtrlAxes[0].y) > (f64)0.1f) {
            pitch = g_CtrlAxes[0].y * 90.0f * dt;
        }
    } else if (g_PadStates[0].buttons & g_CtrlFreeCamAltButton) {
        if (fabs(g_CtrlAxes[0].x) > (f64)0.1f) {
            roll = g_CtrlAxes[0].x * -90.0f * dt;
        }
    } else {
        if (fabs(g_CtrlAxes[0].y) > (f64)0.1f) {
            speed = (f32)(g_CtrlAxes[0].y * 2.5);
        }
        if (fabs(g_CtrlAxes[0].x) > (f64)0.1f) {
            yaw = g_CtrlAxes[0].x * -90.0f * dt;
        }
    }

    if (g_PadStates[0].buttons & 0x2000) {
        speed *= 10.0f;
    }
    if (g_PadStates[0].buttons & 2) {
        speed /= 10.0f;
    }

    mtx33_from_euler_deg(&rot, yaw, pitch, roll);
    savedVec.x = cam->view.pos.x;
    savedVec.y = cam->view.pos.y;
    savedVec.z = cam->view.pos.z;
    hal_MtxMul(&cam->view, &rot, &cam->view);
    cam->view.pos.x = savedVec.x;
    cam->view.pos.y = savedVec.y;
    cam->view.pos.z = savedVec.z;
    mtx43_decompose_pos_euler(&cam->view, &cam->pos, &cam->euler);

    if (speed != 0.0f) {
        savedVec.x = cam->view.m[0][2];
        savedVec.y = cam->view.m[1][2];
        savedVec.z = cam->view.m[2][2];
        cam->pos.x += speed * dt * savedVec.x;
        cam->pos.y += speed * dt * savedVec.y;
        cam->pos.z += speed * dt * savedVec.z;
        cam->view.pos.y = cam->pos.y;
        cam->view.pos.x = cam->pos.x;
        cam->view.pos.z = cam->pos.z;
    }
    camera_clamp_above_terrain(cam);
}

static __inline__ void Camera_LookAt(Mtx3x4 *view, Mtx3x4 *target, f32 *euler, f32 roll) {
    Vec3f diff;
    f32 len;

    diff.x = target->pos.x - view->pos.x;
    diff.y = target->pos.y - view->pos.y;
    diff.z = target->pos.z - view->pos.z;
    len = vec3_length(&diff);
    euler[2] = roll;
    if (len > 0.0001f) {
        f32 inv = 1.0f / len;
        diff.x = inv * diff.x;
        diff.y = inv * diff.y;
        diff.z = inv * diff.z;
        euler[1] = math_scalar_util(diff.y) * 57.29578f;
        euler[0] = math_scalar_util_1(-diff.x, diff.z) * 57.29578f;
    }
}

void Camera_Update(Viewport *mv, Camera *cam, f32 dt) {
    Mtx3x4 m;
    Mtx3x4 r;
    Vec3f v1;
    Vec3f v2;
    Vec3f v3;
    Vec3f tpos;
    f32 te[3];
    f32 ea[3];
    f32 eb[3];
    Quat q;
    f32 blendT;

    if (g_PauseActive != 0) {
        return;
    }

    blendT = cam->blendTime.f / cam->blendDur;
    if ((f64)blendT > 1.0) {
        blendT = 1.0f;
    }

    if (cam->u.s.flags & 0x20) {
        cam->respawnTimer -= dt;
        if (cam->respawnTimer <= 0.0f) {
            if (g_CameraTracking != 0 && cam->slot == 3) {
                g_CameraTracking = 0;
                Camera_Respawn(cam->vp, NULL);
            } else {
                Camera_Respawn(cam->vp, (u8 *)F5_PTR_GET(cam->respawnRef, char));
            }
            cam->respawnTimer = 1000.0f;
        }
    }

    if ((g_PauseRequested != 0 || g_MissionOver != 0) && g_PlayerDying != 0 && (cam->u.s.flags & 0x80)) {
        Camera_UpdateFreeLook(cam, dt);
        return;
    }

    switch (cam->u.s.type) {
    case CAMTYPE_EULER:
    case CAMTYPE_CHASE:
        m = *F5_PTR_GET(cam->targetMtx, Mtx3x4);
        v1 = cam->targetOffset;
        hal_MtxTransformPoint(&m, &v1, &v2);
        m.pos.x = v2.x;
        m.pos.y = v2.y;
        m.pos.z = v2.z;
        if (cam->mode == 1) {
            f32 angle;

            v1.x = cam->view.m[0][2];
            v1.y = cam->view.m[1][2];
            v1.z = cam->view.m[2][2];
            Vec_SafeNormalize(&v1);
            v2.x = cam->view.pos.x;
            v2.y = cam->view.pos.y;
            v2.z = cam->view.pos.z;
            v3.x = m.pos.x;
            v3.y = m.pos.y;
            v3.z = m.pos.z;
            v2.x = m.pos.x - v2.x;
            v2.y = m.pos.y - v2.y;
            v2.z = m.pos.z - v2.z;
            Vec_SafeNormalize(&v2);
            hal_VecCross(&v3, &v1, &v2);
            Vec_SafeNormalize(&v3);
            angle = 90.0f - math_scalar_util(three_component_dot_product(&v1, &v2)) * 57.29578f;
            if (fabs((f64)angle) > (f64)0.01f) {
                drive_trig_pair_step(&q, &v3, angle);
                hal_QuatToMtx(&q, &r);
                r.pos.x = 0.0f;
                r.pos.y = 0.0f;
                r.pos.z = 0.0f;
                v1.x = cam->view.pos.x;
                v1.y = cam->view.pos.y;
                v1.z = cam->view.pos.z;
                hal_MtxMul(&r, &cam->view, &cam->view);
                cam->view.pos.x = v1.x;
                cam->view.pos.y = v1.y;
                cam->view.pos.z = v1.z;
            }

            v1.x = cam->view.m[0][2];
            v1.y = cam->view.m[1][2];
            v1.z = cam->view.m[2][2];
            Vec_SafeNormalize(&v1);
            v2.x = m.m[0][2];
            v2.y = m.m[1][2];
            v2.z = m.m[2][2];
            Vec_SafeNormalize(&v2);
            hal_VecCross(&v3, &v2, &v1);
            Vec_SafeNormalize(&v3);
            angle = 90.0f - math_scalar_util(three_component_dot_product(&v1, &v2)) * 57.29578f;
            drive_trig_pair_step(&q, &v3, -angle);

            v2.x = cam->view.m[0][1];
            v2.y = cam->view.m[1][1];
            v2.z = cam->view.m[2][1];
            Vec_SafeNormalize(&v2);
            quat_rotate_vector(&q, &v2, &v1);
            Vec_SafeNormalize(&v1);
            v2.x = m.m[0][1];
            v2.y = m.m[1][1];
            v2.z = m.m[2][1];
            Vec_SafeNormalize(&v2);
            angle = 90.0f - math_scalar_util(three_component_dot_product(&v1, &v2)) * 57.29578f;
            hal_VecCross(&v1, &v1, &v2);
            v2.x = m.m[0][2];
            v2.y = m.m[1][2];
            v2.z = m.m[2][2];
            Vec_SafeNormalize(&v2);
            if (three_component_dot_product(&v1, &v2) < 0.0f) {
                angle = -angle;
            }

            if (!(((GameInfo *)((u32 *)&g_GameInfo + cam->vp))->cheatFlags & 0x01000000) ||
                (!(g_PadStates[cam->vp].buttons & g_CtrlBindings[cam->vp][16]) && cam->blendTimer == 0.0f)) {
                angle *= cam->rollRate;
            }
            if ((((GameInfo *)((u32 *)&g_GameInfo + cam->vp))->cheatFlags & 0x01000000) &&
                (g_PadStates[cam->vp].buttons & g_CtrlBindings[cam->vp][16]) &&
                cam->blendTimer != 0.0f &&
                !(g_Players[cam->vp].craft.statusFlags & 2)) {
                angle *= cam->blendTimer;
            }

            if (fabs((f64)angle) > (f64)0.01f) {
                v3.x = cam->view.m[0][2];
                v3.y = cam->view.m[1][2];
                v3.z = cam->view.m[2][2];
                Vec_SafeNormalize(&v3);
                drive_trig_pair_step(&q, &v3, angle);
                hal_QuatToMtx(&q, &m);
                m.pos.x = 0.0f;
                m.pos.y = 0.0f;
                m.pos.z = 0.0f;
                v1.x = cam->view.pos.x;
                v1.y = cam->view.pos.y;
                v1.z = cam->view.pos.z;
                hal_MtxMul(&m, &cam->view, &cam->view);
                cam->view.pos.x = v1.x;
                cam->view.pos.y = v1.y;
                cam->view.pos.z = v1.z;
            }
        } else {
            Camera_LookAt(&cam->view, &m, &cam->euler.x, 0.0f);
            Mtx_SetEulerRot(&cam->view, cam->euler.x, cam->euler.y, 0.0f);
        }
        if (F5_PTR_GET(cam->eulerSrc, Vec3f) != NULL && cam->mode == 2) {
            cam->view.m[0][0] = m.m[0][0];
            cam->view.m[0][1] = m.m[0][1];
            cam->view.m[0][2] = m.m[0][2];
            cam->view.m[1][0] = m.m[1][0];
            cam->view.m[1][1] = m.m[1][1];
            cam->view.m[1][2] = m.m[1][2];
            cam->view.m[2][0] = m.m[2][0];
            cam->view.m[2][1] = m.m[2][1];
            cam->view.m[2][2] = m.m[2][2];
            mtx43_decompose_pos_euler(&cam->view, &cam->pos, &cam->euler.x);
        }
        break;
    case CAMTYPE_ATTACH:
        if (F5_PTR_GET(cam->targetMtx, Mtx3x4) != NULL) {
            m = *F5_PTR_GET(cam->targetMtx, Mtx3x4);
            v1 = cam->targetOffset;
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                hal_MtxTransformPoint(&m, &v1, &v2);
                m.pos.x = v2.x;
                m.pos.y = v2.y;
                m.pos.z = v2.z;
            }
            mtx43_decompose_pos_euler(&m, &tpos, te);
            Camera_LookAt(&cam->view, &m, &cam->euler.x, te[2]);
            Mtx_SetEulerRot(&cam->view, cam->euler.x, cam->euler.y, cam->euler.z);
        }
        break;
    case CAM_HAND_OFF:
        if (cam->blendDelay > 0.0f) {
            cam->view = F5_PTR_GET(cam->blendA, Camera)->view;
        } else if (blendT >= 1.0f) {
            cam->u.s.flags &= ~1;
            if (cam->targetRef != 0xFFFF) {
                List_Free(cam->targetRef);
                cam->targetRef = 0xFFFF;
            }
            F5_PTR_SET(mv->cam, Camera, F5_PTR_GET(cam->blendB, Camera));
            F5_PTR_GET(cam->blendA, Camera)->u.s.flags &= ~1;
            {
                Camera *a = F5_PTR_GET(cam->blendA, Camera);
                if (a->targetRef != 0xFFFF) {
                    List_Free(a->targetRef);
                    a->targetRef = 0xFFFF;
                }
            }
        } else if (F5_PTR_GET(cam->blendA, Camera)->u.s.type == 2 && F5_PTR_GET(cam->blendB, Camera)->u.s.type == 2 && F5_PTR_GET(F5_PTR_GET(cam->blendA, Camera)->targetMtx, Mtx3x4) == F5_PTR_GET(F5_PTR_GET(cam->blendB, Camera)->targetMtx, Mtx3x4)) {
            m = *F5_PTR_GET(F5_PTR_GET(cam->blendA, Camera)->targetMtx, Mtx3x4);
            v1 = F5_PTR_GET(cam->blendA, Camera)->targetOffset;
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                hal_MtxTransformPoint(&m, &v1, &v2);
                m.pos.x = v2.x;
                m.pos.y = v2.y;
                m.pos.z = v2.z;
            }
            Camera_LookAt(&cam->view, &m, &cam->euler.x, cam->euler.z);
            Mtx_SetEulerRot(&cam->view, cam->euler.x, cam->euler.y, cam->euler.z);
        } else {
            mtx43_decompose_pos_euler(&F5_PTR_GET(cam->blendA, Camera)->view, &v1, ea);
            mtx43_decompose_pos_euler(&F5_PTR_GET(cam->blendB, Camera)->view, &v1, eb);
            Euler_Lerp(ea, eb, blendT, &cam->euler.x);
            Mtx_SetEulerRot(&cam->view, cam->euler.x, cam->euler.y, cam->euler.z);
        }
        break;
    default:
        Mtx_FromPosEuler(&cam->view, &cam->pos, &cam->euler.x);
        break;
    }

    mtx43_decompose_pos_euler(&cam->view, &cam->pos, &cam->euler.x);
    if ((cam->u.s.flags & 2) ||
        ((((GameInfo *)((u32 *)&g_GameInfo + cam->vp))->cheatFlags & 0x20) && cam->mode != 3 && cam->slot < 5)) {
        cam->euler.z = 0.0f;
        Mtx_SetEulerRot(&cam->view, cam->euler.x, cam->euler.y, cam->euler.z);
    }
}

void Camera_SetMode(s32 vp, s32 modeIdx, u8 preserveView) {
    Camera *oldObj = F5_PTR_GET(g_Viewports[vp].cam, Camera);
    Camera *newObj = &g_Cameras[vp][modeIdx];

    if (oldObj != newObj) {
        oldObj->u.s.flags &= ~1;
        if (oldObj->u.s.type == 4) {
            Camera *sub = F5_PTR_GET(oldObj->blendA, Camera);
            if (sub->targetRef != 0xFFFF) {
                List_Free(sub->targetRef);
                sub->targetRef = 0xFFFF;
            }
            F5_PTR_GET(oldObj->blendA, Camera)->u.s.flags &= ~1;
            sub = F5_PTR_GET(oldObj->blendB, Camera);
            if (sub->targetRef != 0xFFFF) {
                List_Free(sub->targetRef);
                sub->targetRef = 0xFFFF;
            }
            F5_PTR_GET(oldObj->blendB, Camera)->u.s.flags &= ~1;
        }
        if (oldObj->targetRef != 0xFFFF) {
            List_Free(oldObj->targetRef);
            oldObj->targetRef = 0xFFFF;
        }
        F5_PTR_SET(g_Viewports[vp].cam, Camera, newObj);
        newObj->u.s.flags |= 1;
        if (preserveView != 0) {
            newObj->view = oldObj->view;
            newObj->pos.x = newObj->view.pos.x;
            newObj->pos.y = newObj->view.pos.y;
            newObj->pos.z = newObj->view.pos.z;
        }
        newObj->speed = newObj->baseSpeed;
        newObj->maxSpeed = newObj->baseSpeed;
        Camera_UpdateChase(newObj, 1.0f / 30.0f);
        Camera_Update(&g_Viewports[newObj->vp], newObj, 1.0f / 30.0f);
        sound_listener_snap_to_camera();
    }
}

void Camera_Switch(s32 vp, s32 slotIdx, u8 preserveView) {
    Camera *oldObj = F5_PTR_GET(g_Viewports[vp].cam, Camera);
    Camera *newObj = &g_TrackCameras[vp][slotIdx];

    if (oldObj != newObj) {
        oldObj->u.s.flags &= ~1;
        if (oldObj->u.s.type == 4) {
            Camera *sub = F5_PTR_GET(oldObj->blendA, Camera);
            if (sub->targetRef != 0xFFFF) {
                List_Free(sub->targetRef);
                sub->targetRef = 0xFFFF;
            }
            F5_PTR_GET(oldObj->blendA, Camera)->u.s.flags &= ~1;
            sub = F5_PTR_GET(oldObj->blendB, Camera);
            if (sub->targetRef != 0xFFFF) {
                List_Free(sub->targetRef);
                sub->targetRef = 0xFFFF;
            }
            F5_PTR_GET(oldObj->blendB, Camera)->u.s.flags &= ~1;
        }
        if (oldObj->targetRef != 0xFFFF) {
            List_Free(oldObj->targetRef);
            oldObj->targetRef = 0xFFFF;
        }
        F5_PTR_SET(g_Viewports[vp].cam, Camera, newObj);
        newObj->u.s.flags |= 1;
        if (!(newObj->u.s.flags & 0x20) && preserveView != 0) {
            newObj->view = oldObj->view;
            newObj->pos.x = newObj->view.pos.x;
            newObj->pos.y = newObj->view.pos.y;
            newObj->pos.z = newObj->view.pos.z;
            newObj->speed = newObj->baseSpeed;
            newObj->maxSpeed = newObj->baseSpeed;
        }
        Camera_UpdateChase(newObj, 1.0f / 30.0f);
        Camera_Update(&g_Viewports[newObj->vp], newObj, 1.0f / 30.0f);
        sound_listener_snap_to_camera();
    }
}

void Camera_UpdateLook(Camera *cam, f32 dt) {
    Mtx3x4 rot;
    Vec3f savedPos;

    if (cam->mode == 3) {
        cam->lookYawMax = g_CockpitLookLimits[g_Players[cam->vp].craft.craftType].yawMax;
        cam->lookPitchMin = g_CockpitLookLimits[g_Players[cam->vp].craft.craftType].pitchMin;
        cam->lookPitchMax = g_CockpitLookLimits[g_Players[cam->vp].craft.craftType].pitchMax;
    } else {
        cam->lookYawMax = 80.0f;
        cam->lookPitchMin = -45.0f;
        cam->lookPitchMax = 45.0f;
    }

    if ((cam->u.s.flags & 0x10) || g_PlayerDying != 0) {
        return;
    }

    if (!(g_Players[cam->vp].craft.statusFlags & 1)) {
        return;
    }

    if (g_LoopMode == 0) {
        switch (cam->mode) {
            case CAMMODE_CHASE_1:
            case CAMMODE_CHASE_2:
            case CAMMODE_COCKPIT:
            if (g_PadStates[cam->vp].buttons & g_CtrlBindings[cam->vp][3]) {
                if (g_CtrlAxes[cam->vp].x != 0.0f || g_CtrlAxes[cam->vp].y != 0.0f) {
                    if (g_CtrlAxes[cam->vp].x != 0.0f) {
                        cam->lookYaw += -g_CtrlAxes[cam->vp].x * 90.0f * dt;
                    }
                    if (g_CtrlAxes[cam->vp].y != 0.0f) {
                        cam->lookPitch += g_CtrlAxes[cam->vp].y * 90.0f * dt;
                    }
                }
                if ((g_PadStates[cam->vp].buttons & g_CtrlBindings[cam->vp][3]) &&
                    (g_CtrlAxes[cam->vp].x != 0.0f || g_CtrlAxes[cam->vp].y != 0.0f)) {
                    if (F5_PTR_GET(g_Viewports[cam->vp].cam, Camera)->mode == 3) {
                        if (cam->lookPitch < cam->lookPitchMin) {
                            cam->lookPitch = cam->lookPitchMin;
                        }
                    } else {
                        if (fabs((f64)cam->lookPitch) > fabs((f64)cam->lookPitchMin)) {
                            if (cam->lookPitch < 0.0f) {
                                cam->lookPitch = cam->lookPitchMin;
                            } else {
                                cam->lookPitch = -cam->lookPitchMin;
                            }
                        }
                    }
                    if (fabs((f64)cam->lookYaw) > (f64)cam->lookYawMax) {
                        if (cam->lookYaw > 0.0f) {
                            cam->lookYaw = cam->lookYawMax;
                        } else {
                            cam->lookYaw = -cam->lookYawMax;
                        }
                    }
                }
            }
            if (cam->lookPitch > cam->lookPitchMax) {
                cam->lookPitch = cam->lookPitchMax;
            }
            if ((((GameInfo *)((u32 *)&g_GameInfo + cam->vp))->cheatFlags & 0x100) || F5_PTR_GET(g_Viewports[cam->vp].cam, Camera)->mode != 3) {
                if (!(g_PadStates[cam->vp].buttons & g_CtrlBindings[cam->vp][3]) || g_CtrlAxes[cam->vp].x == 0.0f) {
                    if (cam->lookYaw > 0.0f) {
                        cam->lookYaw -= dt * 90.0f;
                        if (cam->lookYaw < 0.0f) {
                            cam->lookYaw = 0.0f;
                        }
                    } else {
                        cam->lookYaw += dt * 90.0f;
                        if (cam->lookYaw > 0.0f) {
                            cam->lookYaw = 0.0f;
                        }
                    }
                }
                if (!(g_PadStates[cam->vp].buttons & g_CtrlBindings[cam->vp][3]) || g_CtrlAxes[cam->vp].y == 0.0f) {
                    if (cam->lookPitch > 0.0f) {
                        cam->lookPitch -= dt * 90.0f;
                        if (cam->lookPitch < 0.0f) {
                            cam->lookPitch = 0.0f;
                        }
                    } else {
                        cam->lookPitch += dt * 90.0f;
                        if (cam->lookPitch > 0.0f) {
                            cam->lookPitch = 0.0f;
                        }
                    }
                }
            }
            if (g_Players[cam->vp].craft.craftType == 1 &&
                Secondary_GetAmmo() &&
                F5_PTR_GET(g_Viewports[cam->vp].cam, Camera)->mode == 3 &&
                (Cockpit_GetHideTimer() > 0.0f || Secondary_IsType4Active())) {
                cam->lookPitch = 45.0f;
            }
            break;
        }
    }

    savedPos.x = cam->view.pos.x;
    savedPos.y = cam->view.pos.y;
    savedPos.z = cam->view.pos.z;
    cam->view.pos.x = 0.0f;
    cam->view.pos.y = 0.0f;
    cam->view.pos.z = 0.0f;
    if (F5_PTR_GET(g_Viewports[cam->vp].cam, Camera)->mode == 3) {
        mtx33_from_euler_deg(&rot, cam->lookYaw, cam->lookPitch, 0.0f);
        hal_MtxMul(F5_PTR_GET(cam->follow, Mtx3x4), &rot, &cam->view);
    } else if (g_PauseActive == 0) {
        mtx33_from_euler_deg(&rot, cam->lookYaw, 0.0f, 0.0f);
        hal_MtxMul(&cam->view, &rot, &cam->view);
    }
    cam->view.pos.x = savedPos.x;
    cam->view.pos.y = savedPos.y;
    cam->view.pos.z = savedPos.z;
}

static inline void CheckTarget(Camera *cam) {
    if (cam->targetRef != 0xFFFF && Ref_GetId(cam->targetRef) == 0xFFFF) {
        cam->u.s.type = 0;
        cam->mode = 0;
        if (cam->targetRef != 0xFFFF) {
            List_Free(cam->targetRef);
            cam->targetRef = 0xFFFF;
        }
    }
}

void Camera_UpdateAll(f32 dt) {
    s32 i;
    s32 j;

    for (i = 0; i < 1; i++) {
        Viewport *vp = &g_Viewports[i];
        if (vp->active != 0) {
            if (g_LoopMode == 5) {
                CheckTarget(F5_PTR_GET(vp->cam, Camera));
                Camera_UpdateChase(F5_PTR_GET(vp->cam, Camera), dt);
                Camera_Update(vp, F5_PTR_GET(vp->cam, Camera), dt);
            } else {
                for (j = 0; j < 6; j++) {
                    Camera *cam = &g_Cameras[i][j];
                    if (cam->u.s.flags & 1) {
                        if (cam->blendDelay > 0.0f) {
                            cam->blendDelay -= dt;
                            if (cam->blendDelay < 0.0f) {
                                cam->blendTime.f = -cam->blendDelay;
                                cam->blendDelay = 0.0f;
                            }
                        } else {
                            cam->blendTime.f += dt;
                        }
                        CheckTarget(cam);
                        Camera_UpdateChase(cam, dt);
                        Camera_Update(vp, cam, dt);
                    }
                }
                for (j = 0; j < 4; j++) {
                    Camera *cam = &g_TrackCameras[i][j];
                    if (cam->u.s.flags & 1) {
                        if (cam->blendDelay > 0.0f) {
                            cam->blendDelay -= dt;
                            if (cam->blendDelay < 0.0f) {
                                cam->blendTime.f = -cam->blendDelay;
                                cam->blendDelay = 0.0f;
                            }
                        } else {
                            cam->blendTime.f += dt;
                        }
                        CheckTarget(cam);
                        Camera_UpdateChase(cam, dt);
                        Camera_Update(vp, cam, dt);
                    }
                }
            }
        }
        Camera_UpdateLook(F5_PTR_GET(g_Viewports[i].cam, Camera), dt);
        if (F5_PTR_GET(g_Viewports[i].cam, Camera)->u.s.flags & 0x40) {
            Ai_FindNearest(F5_PTR_GET(g_Viewports[i].cam, Camera), dt);
        }
    }
}

static inline void Vec_Lerp(Vec3f *out, Vec3f *to, Vec3f *from, f32 t) {
    Vec3f diff;
    diff.x = to->x - from->x;
    diff.y = to->y - from->y;
    diff.z = to->z - from->z;
    Vec_AddScaled(out, from, t, &diff);
}

void Camera_UpdateCraft(s32 vp, f32 chaseDist, f32 closeDist, void *targetMtx, f32 speedScale, f32 dt) {
    s32 i;

    if (g_PauseRequested != 0 || g_MissionOver != 0 || g_PauseActive != 0) {
        return;
    }

    for (i = 0; i < 6; i++) {
        Camera *cam = &g_Cameras[vp][i];
        if ((cam->u.s.flags & 1) && cam->u.s.type == 3 && F5_PTR_GET(cam->targetMtx, Mtx3x4) == (Mtx3x4 *)targetMtx) {
            Vec3f a;
            Vec3f b;

            switch (cam->mode) {
                case CAMMODE_CHASE_2:
                    cam->restDist = closeDist / 5.0f;
                    break;
                case CAMMODE_COCKPIT:
                    cam->restDist = closeDist;
                    break;
                default:
                    cam->restDist = chaseDist;
                    cam->maxSpeed = speedScale * cam->baseSpeed;
                    break;
            }

            if ((((GameInfo *)((u32 *)&g_GameInfo + vp))->cheatFlags & 0x01000000) &&
                (g_PadStates[vp].buttons & g_CtrlBindings[vp][16]) &&
                !(g_Players[vp].craft.statusFlags & 2) &&
                !(F5_PTR_GET(g_Viewports[vp].cam, Camera)->u.s.flags & 0x10)) {
                cam->blendTimer += dt;
                if (cam->blendTimer > 1.0f) {
                    cam->blendTimer = 1.0f;
                }
            } else {
                cam->blendTimer -= dt;
                if (cam->blendTimer < 0.0f) {
                    cam->blendTimer = 0.0f;
                }
            }

            if (g_Players[cam->vp].craft.craftType == 8 &&
                cam->slot < 2 &&
                (g_PadStates[cam->vp].buttons & g_CtrlBindings[cam->vp][16])) {
                cam->restDist = closeDist * 0.5f;
                if ((g_PadStates[cam->vp].buttons & g_CtrlBindings[cam->vp][10]) ||
                    (g_PadStates[cam->vp].buttons & g_CtrlBindings[cam->vp][11])) {
                    cam->restDist = closeDist;
                }
            }

            a.x = 0.0f;
            a.y = 0.0f;
            a.z = cam->offsetAlt.z;
            if (((u32)cam << 1) & 1U) {
                cam->restDist = chaseDist;
            }
            b.x = 0.0f;
            b.y = 0.0f;
            b.z = cam->lerpFrom.z;

            Vec_Lerp(&cam->offset, &a, &cam->offsetAlt, cam->blendTimer);
            Vec_Lerp(&cam->targetOffset, &b, &cam->lerpFrom, cam->blendTimer);
        }
    }
}

void Camera_Init(void) {
    s32 i;
    ViewportView *v;
    g_DrawPlayerList = 1;
    for (i = 0; i < 1; i++) {
        Viewport *c;
        Camera_ResetViewport(i);
        c = &g_Viewports[i];
        c->active = 0;
        F5_PTR_SET(c->cam, Camera, &g_Cameras[i][0]);
        v = &c->view;
        F5_PTR_SET(v->hal.root, void, NULL);
        F5_PTR_SET(v->hal.lights, void, NULL);
        F5_PTR_SET(v->hal.backBitmaps, void, NULL);
        F5_PTR_SET(v->hal.bitmaps, void, NULL);
        v->hal.width = g_ViewportRects[i].w;
        v->hal.height = g_ViewportRects[i].h;
        v->hal.centerX = g_ViewportRects[i].cx;
        v->hal.centerY = g_ViewportRects[i].cy;
        v->hal.fovDeg = 65.0f;
        v->hal.zNear = 0.1171875f;
        v->hal.zFar = 93.75f;
        hal_MtxIdentity(c->view.hal.matrix);
    }
    F5_PTR_SET(g_AltViewport, Viewport, &g_Viewports[0]);
    if (g_DrawPlayerList == 1) {
        g_Viewports[0].active = 1;
        v = &g_Viewports[0].view;
        v->hal.width = Subtitles_LayoutWidth();
        v->hal.height = Subtitles_LayoutHeight();
        v->hal.centerY = (u32)v->hal.height >> 1;
        v->hal.centerX = v->hal.width / 2;
    } else {
        for (i = 0; i < 1; i++) {
            g_Viewports[i].active = 1;
        }
    }
}

static __inline__ void Camera_HandOff(s32 idx, Camera *from, Camera *to, Mtx3x4 *lookmtx, f32 dur, f32 delay) {
    if (from != to) {
        Camera *blend = &g_TrackCameras[idx][0];
        blend->u.s.type = 4;
        F5_PTR_SET(blend->blendA, Camera, from);
        F5_PTR_SET(blend->blendB, Camera, to);
        blend->blendTime.f = 0.0f;
        blend->blendDur = dur;
        blend->blendDelay = delay;
        F5_PTR_SET(blend->targetMtx, Mtx3x4, lookmtx);
        blend->u.s.flags |= 1;
        if (g_DrawPlayerList == 1) {
            F5_PTR_SET(F5_PTR_GET(g_AltViewport, Viewport)->cam, Camera, blend);
            F5_PTR_SET(g_Viewports[idx].cam, Camera, blend);
        } else {
            F5_PTR_SET(g_Viewports[idx].cam, Camera, blend);
        }
        blend->view = from->view;
        blend->pos = from->pos;
        blend->euler = from->euler;
        from->u.s.flags |= 1;
        to->u.s.flags |= 1;
        to->view = from->view;
        to->pos.x = to->view.pos.x;
        to->pos.y = to->view.pos.y;
        to->pos.z = to->view.pos.z;
        to->speed = to->baseSpeed;
        to->maxSpeed = to->baseSpeed;
        F5_PTR_SET(g_Viewports[idx].cam, Camera, blend);
        sound_listener_snap_to_camera();
    }
}

#define CRAFT_ORIENT(idx) ((Mtx3x4 *)g_Players[idx].craft.orient)
void Camera_Control(void) {
    s32 i;
    for (i = 0; i < 1; i++) {
        CraftVars *cv = &g_Players[i].craft;
        Camera *cur = F5_PTR_GET(g_Viewports[i].cam, Camera);
        if (!(cur->u.s.flags & 0x10) || (cur->slot == 3 && !(cur->u.s.flags & 0x20))) {
            PlayerEntry *p = &g_Players[i];
            if (p->active != 0) {
                u16 pflags = p->craft.statusFlags;
                if (!(pflags & 2) && g_PauseActive == 0 && g_PlayerDying == 0 && (pflags & 1)) {
                    u16 btns = g_PadStates[i].buttons;
                    Camera *target;
                    if (btns & g_CtrlBindings[i][2]) {
                        target = &g_Cameras[i][5];
                        target->u.s.flags &= ~0x400;
                        target->pos.x = ((Mtx3x4 *)p->craft.orient)->pos.x;
                        target->pos.y = ((Mtx3x4 *)p->craft.orient)->pos.y;
                        target->pos.z = ((Mtx3x4 *)p->craft.orient)->pos.z;
                        target->view = *CRAFT_ORIENT(i);
                        if (cur != target) {
                            Camera_SetMode(i, target->slot, 0);
                            g_LoopFlags |= 0x100;
                        }
                        sound_listener_snap_to_camera();
                        g_CtrlKeyLatch[i][Ctrl_ButtonBitIndex(g_CtrlBindings[i][2])] = 0;
                    } else if (btns & g_CtrlBindings[i][1]) {
                        if (cur->mode == 0) {
                            g_LoopFlags &= ~0x100;
                        }
                        if (cur->u.s.flags & 0x10) {
                            if (cur->slot == 3) {
                                target = &g_Cameras[i][(s32)cv->cameraMode];
                                Camera_SetMode(i, target->slot, 1);
                            }
                        } else if (g_CurrentLevelId == 0x14 && cur->slot >= 4) {
                            target = &g_Cameras[i][2];
                            Camera_HandOff(i, cur, target, CRAFT_ORIENT(i), 0.75f, 0.0f);
                            cv->cameraMode = target->slot;
                            return;
                        } else {
                            if (cur->slot >= 4) {
                                target = &g_Cameras[i][0];
                                target->pos.x = ((Mtx3x4 *)p->craft.orient)->pos.x;
                                target->pos.y = ((Mtx3x4 *)p->craft.orient)->pos.y;
                                target->pos.z = ((Mtx3x4 *)p->craft.orient)->pos.z;
                                target->view = *CRAFT_ORIENT(i);
                                Camera_SetMode(i, target->slot, 0);
                            } else {
                                target = &g_Cameras[i][(cur->slot + 1) % 5];
                                Camera_HandOff(i, cur, target, CRAFT_ORIENT(i), 0.75f, 0.0f);
                            }
                            cv->cameraMode = target->slot;
                        }
                    } else if (btns & g_CtrlBindings[i][4]) {
                        target = &g_Cameras[i][0];
                        target->pos.x = ((Mtx3x4 *)p->craft.orient)->pos.x;
                        target->pos.y = ((Mtx3x4 *)p->craft.orient)->pos.y;
                        target->pos.z = ((Mtx3x4 *)p->craft.orient)->pos.z;
                        target->view = *CRAFT_ORIENT(i);
                        Camera_SetMode(i, 0, 0);
                        cv->cameraMode = 0;
                        g_LoopFlags &= ~0x100;
                    } else if (btns & g_CtrlBindings[i][5]) {
                        target = &g_Cameras[i][1];
                        Camera_HandOff(i, cur, target, CRAFT_ORIENT(i), 0.75f, 0.0f);
                        cv->cameraMode = 1;
                        g_LoopFlags &= ~0x100;
                    } else if (btns & g_CtrlBindings[i][6]) {
                        target = &g_Cameras[i][2];
                        Camera_HandOff(i, cur, target, CRAFT_ORIENT(i), 0.75f, 0.0f);
                        cv->cameraMode = 2;
                        g_LoopFlags &= ~0x100;
                    }
                }
            }
        }
    }
}

static inline void Camera_ResetState(Camera *cam) {
    cam->u.s.type = 0;
    cam->mode = 0;
    cam->u.s.flags = 0;
    hal_MtxIdentity(&cam->view);
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->offsetAlt.x = 0.0f;
    cam->offsetAlt.y = 0.0f;
    cam->offsetAlt.z = 0.0f;
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 0.0f;
    cam->euler.x = 0.0f;
    cam->euler.y = 0.0f;
    cam->euler.z = 0.0f;
    F5_PTR_SET(cam->follow, Mtx3x4, &g_CamDefaultMtx);
    F5_PTR_SET(cam->targetMtx, Mtx3x4, &g_CamDefaultMtx);
    F5_PTR_SET(cam->eulerSrc, Vec3f, NULL);
    cam->restDist = 0.0f;
    cam->speed = 0.0f;
    cam->maxSpeed = 0.0f;
    cam->baseSpeed = 0.0f;
    F5_PTR_SET(cam->blendA, Camera, &g_Cameras[0][0]);
    F5_PTR_SET(cam->blendB, Camera, &g_Cameras[0][0]);
    cam->blendTime.f = 0.0f;
    cam->blendDelay = 0.0f;
    cam->lookYaw = 0.0f;
    cam->orbitYawRate = 0.0f;
    cam->lookPitch = 0.0f;
    cam->blendDur = 1.0f;
    cam->orbitDistRate = 0.0f;
    cam->lookYawMax = 80.0f;
    cam->lookPitchMin = -45.0f;
    cam->lookPitchMax = 45.0f;
    cam->minDt = 1.0f / 30.0f;
    cam->blendTimer = 0.0f;
    cam->rollRate = 0.075f;
    cam->dampScale = 10.0f;
    cam->respawnTimer = 0.0f;
    cam->targetRef = 0xFFFF;
    F5_PTR_SET(cam->respawnRef, char, NULL);
    cam->blockedTimer = 0.0f;
    cam->groundClearance = 0.3515625f;
}

void Camera_ResetViewport(s32 vp) {
    s32 i;

    F5_PTR_SET(g_Viewports[vp].cam, Camera, &g_Cameras[vp][2]);
    for (i = 0; i < 6; i++) {
        Camera *cam = &g_Cameras[vp][i];
        cam->slot = i;
        cam->vp = vp;
        Camera_ResetState(cam);
    }
    for (i = 0; i < 4; i++) {
        Camera *cam = &g_TrackCameras[vp][i];
        cam->slot = i;
        cam->vp = vp;
        Camera_ResetState(cam);
        cam->u.s.flags = 0x10;
    }
    sound_listener_snap_to_camera();
    g_CameraTracking = 0;
    g_TowCamObj = 0xFFFF;
    hal_MtxIdentity(&g_CamCutsceneMtx);
}

static inline void Camera_HandOff_Inline(s32 v, Camera *src, Camera *dst, Mtx3x4 *m, f32 duration, f32 delay) {
    Camera *hand;

    if (src == dst) {
        return;
    }
    hand = &g_TrackCameras[v][0];
    hand->u.s.type = 4;
    F5_PTR_SET(hand->blendA, Camera, src);
    F5_PTR_SET(hand->blendB, Camera, dst);
    hand->blendTime.f = 0.0f;
    hand->blendDur = duration;
    hand->blendDelay = delay;
    F5_PTR_SET(hand->targetMtx, Mtx3x4, m);
    hand->u.s.flags |= 1;
    if (g_DrawPlayerList == 1) {
        F5_PTR_SET(F5_PTR_GET(g_AltViewport, Viewport)->cam, Camera, hand);
        F5_PTR_SET(g_Viewports[v].cam, Camera, hand);
    } else {
        F5_PTR_SET(g_Viewports[v].cam, Camera, hand);
    }
    hand->view = src->view;
    hand->pos = src->pos;
    hand->euler = src->euler;
    src->u.s.flags |= 1;
    dst->u.s.flags |= 1;
    dst->view = src->view;
    dst->pos.x = dst->view.pos.x;
    dst->pos.y = dst->view.pos.y;
    dst->pos.z = dst->view.pos.z;
    dst->speed = dst->baseSpeed;
    dst->maxSpeed = dst->baseSpeed;
    F5_PTR_SET(g_Viewports[v].cam, Camera, hand);
    sound_listener_snap_to_camera();
}

void Camera_RestoreMode(s32 vp) {
    Camera *cam = &g_Cameras[vp][5];

    cam->u.s.flags |= 0x400;
    F5_PTR_SET(g_Viewports[vp].cam, Camera, cam);
    Camera_Update(&g_Viewports[vp], cam, 0.0f);
    cam = &g_Cameras[vp][(s32)g_Players[vp].craft.cameraMode];
    Camera_HandOff_Inline(vp, F5_PTR_GET(g_Viewports[vp].cam, Camera), cam, (Mtx3x4 *)g_Players[vp].craft.orient, 1.0f, 1.0f);
}

void Camera_SetupForCraft(CameraDef *defs, s32 vp, void *unused, f32 scale, s32 savedCamId) {
    s32 i;
    Camera *cam;
    Vec3f local;
    Vec3f p;

    Camera_ResetViewport(vp);
    for (i = 0; i < 6; i++) {
        cam = &g_Cameras[vp][i];
        cam->mode = defs->mode;
        cam->u.s.type = defs->type;
        cam->u.s.flags = defs->flags;
        cam->maxSpeed = defs->speed;
        cam->baseSpeed = defs->speed;
        cam->speed = defs->speed;
        Vec_Scale(&cam->pos, scale, &defs->pos);
        cam->view.pos.x = cam->pos.x;
        cam->view.pos.y = cam->pos.y;
        cam->view.pos.z = cam->pos.z;
        Vec_Scale(&cam->euler, scale, &defs->euler);
        Vec_Scale(&cam->offset, scale, &defs->offset);
        Vec_Scale(&cam->offsetAlt, scale, &defs->offset);
        Vec_Scale(&cam->targetOffset, scale, &defs->targetOffset);
        Vec_Scale(&cam->lerpFrom, scale, &defs->targetOffset);
        switch (cam->u.s.type) {
            case CAMTYPE_ATTACH:
                F5_PTR_SET(cam->follow, Mtx3x4, (Mtx3x4 *)((u8 *)&g_Players[vp] + 0x254));
                if (cam->mode != 3) {
                    F5_PTR_SET(cam->targetMtx, Mtx3x4, (Mtx3x4 *)((u8 *)&g_Players[vp] + 0x254));
                } else {
                    F5_PTR_SET(cam->targetMtx, Mtx3x4, NULL);
                    cam->lookYawMax = g_CockpitLookLimits[g_Players[vp].craft.craftType].yawMax;
                    cam->lookPitchMin = g_CockpitLookLimits[g_Players[vp].craft.craftType].pitchMin;
                    cam->lookPitchMax = 5.0f;
                }
                F5_PTR_SET(cam->eulerSrc, Vec3f, (Vec3f *)((u8 *)&g_Players[vp] + 0x284));
                cam->view = *F5_PTR_GET(cam->follow, Mtx3x4);
                local = cam->offset;
                hal_MtxTransformPoint(&cam->view, &local, &p);
                cam->view.pos.x = p.x;
                cam->view.pos.y = p.y;
                cam->view.pos.z = p.z;
                cam->pos = p;
                break;
            case CAMTYPE_EULER:
            case CAMTYPE_CHASE:
                if (cam->mode == 2) {
                    F5_PTR_SET(cam->eulerSrc, Vec3f, (Vec3f *)((u8 *)&g_Players[vp] + 0x284));
                }
                cam->speed = cam->maxSpeed;
                F5_PTR_SET(cam->follow, Mtx3x4, (Mtx3x4 *)((u8 *)&g_Players[vp] + 0x254));
                F5_PTR_SET(cam->targetMtx, Mtx3x4, (Mtx3x4 *)((u8 *)&g_Players[vp] + 0x254));
                cam->view = *F5_PTR_GET(cam->targetMtx, Mtx3x4);
                Vec_Scale(&local, 0.25f, &defs->pos);
                hal_MtxTransformPoint(&cam->view, &local, &p);
                cam->view.pos.x = p.x;
                cam->view.pos.y = p.y;
                cam->view.pos.z = p.z;
                cam->pos = p;
                break;
            default:
                F5_PTR_SET(cam->targetMtx, Mtx3x4, &g_CamDefaultMtx);
                break;
        }
        switch (g_Players[vp].craft.craftType) {
            case CRAFT_SPEEDER:
                cam->rollRate = 0.065f;
                break;
            case CRAFT_VWING:
                cam->rollRate = 0.05f;
                break;
            default:
                cam->rollRate = 0.075f;
                break;
        }
        camera_clamp_above_terrain(cam);
        defs++;
    }
    Camera_RestoreMode(vp);
    sound_listener_snap_to_camera();
    g_CameraTracking = 0;
    g_TowCamObj = 0xFFFF;
    hal_MtxIdentity(&g_CamCutsceneMtx);
}

static inline void Camera_ResetState_Explode(Camera *cam) {
    cam->u.s.type = 0;
    cam->mode = 0;
    cam->u.s.flags = 0;
    hal_MtxIdentity(&cam->view);
    F5_PTR_SET(cam->follow, Mtx3x4, &g_CamDefaultMtx);
    F5_PTR_SET(cam->targetMtx, Mtx3x4, &g_CamDefaultMtx);
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->offsetAlt.x = 0.0f;
    cam->offsetAlt.y = 0.0f;
    cam->offsetAlt.z = 0.0f;
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 0.0f;
    cam->euler.x = 0.0f;
    cam->euler.y = 0.0f;
    cam->euler.z = 0.0f;
    F5_PTR_SET(cam->eulerSrc, Vec3f, NULL);
    cam->restDist = 0.0f;
    cam->speed = 0.0f;
    cam->maxSpeed = 0.0f;
    cam->baseSpeed = 0.0f;
    F5_PTR_SET(cam->blendA, Camera, &g_Cameras[0][0]);
    F5_PTR_SET(cam->blendB, Camera, &g_Cameras[0][0]);
    cam->blendTime.f = 0.0f;
    cam->blendDelay = 0.0f;
    cam->lookYaw = 0.0f;
    cam->orbitYawRate = 0.0f;
    cam->lookPitch = 0.0f;
    cam->blendDur = 1.0f;
    cam->orbitDistRate = 0.0f;
    cam->lookYawMax = 80.0f;
    cam->targetRef = 0xFFFF;
    cam->groundClearance = 0.3515625f;
    cam->lookPitchMin = -45.0f;
    cam->lookPitchMax = 45.0f;
    cam->minDt = 1.0f / 30.0f;
    cam->blendTimer = 0.0f;
    cam->rollRate = 0.075f;
    cam->dampScale = 10.0f;
    cam->respawnTimer = 0.0f;
    F5_PTR_SET(cam->respawnRef, char, NULL);
    cam->blockedTimer = 0.0f;
}

void Camera_StartExplodeView(CraftVars *craft) {
    Vec3f fwd;
    s32 vp = craft->player;
    Camera *cam = &g_TrackCameras[vp][1];
    Mtx3x4 *orient = (Mtx3x4 *)((u8 *)&g_Players[vp] + 0x254);

    Camera_ResetState_Explode(cam);
    cam->u.s.flags = 0x53;
    cam->restDist = 1.0f;
    cam->groundClearance = 1.5f;
    fwd.x = orient->m[0][2];
    fwd.y = orient->m[1][2];
    fwd.z = orient->m[2][2];
    cam->u.s.type = 2;
    cam->mode = 0;
    cam->maxSpeed = 0.0f;
    cam->speed = 0.0f;
    cam->restDist = (f32)((fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 6.4f) + 10.0) * 0.25);
    cam->orbitDistRate = 0.0f;
    cam->rollRate = 0.075f;
    cam->lookYaw = (f32)fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.17777778f);
    cam->orbitYawRate = 0.0f;
    cam->lookPitch = (f32)fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 1.0666667f);
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->offsetAlt = cam->offset;
    cam->view = F5_PTR_GET(g_Viewports[craft->player].cam, Camera)->view;
    cam->pos.x = cam->view.pos.x;
    cam->pos.y = cam->view.pos.y;
    cam->pos.z = cam->view.pos.z;
    camera_clamp_above_terrain(cam);
    F5_PTR_SET(cam->follow, Mtx3x4, orient);
    F5_PTR_SET(cam->targetMtx, Mtx3x4, orient);
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    Camera_UpdateOrbit(cam, 1.0f / 30.0f);
    Camera_Switch(craft->player, 1, 0);
}

static inline void Camera_ResetState_Death(Camera *cam) {
    cam->u.s.type = 0;
    cam->mode = 0;
    cam->u.s.flags = 0;
    hal_MtxIdentity(&cam->view);
    F5_PTR_SET(cam->follow, Mtx3x4, &g_CamDefaultMtx);
    F5_PTR_SET(cam->targetMtx, Mtx3x4, &g_CamDefaultMtx);
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->offsetAlt.x = 0.0f;
    cam->offsetAlt.y = 0.0f;
    cam->offsetAlt.z = 0.0f;
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 0.0f;
    cam->euler.x = 0.0f;
    cam->euler.y = 0.0f;
    cam->euler.z = 0.0f;
    F5_PTR_SET(cam->eulerSrc, Vec3f, NULL);
    cam->restDist = 0.0f;
    cam->speed = 0.0f;
    cam->maxSpeed = 0.0f;
    cam->baseSpeed = 0.0f;
    F5_PTR_SET(cam->blendA, Camera, &g_Cameras[0][0]);
    F5_PTR_SET(cam->blendB, Camera, &g_Cameras[0][0]);
    cam->blendTime.f = 0.0f;
    cam->blendDelay = 0.0f;
    cam->lookYaw = 0.0f;
    cam->orbitYawRate = 0.0f;
    cam->lookPitch = 0.0f;
    cam->blendDur = 1.0f;
    cam->orbitDistRate = 0.0f;
    cam->lookYawMax = 80.0f;
    cam->lookPitchMin = -45.0f;
    cam->lookPitchMax = 45.0f;
    cam->minDt = 1.0f / 30.0f;
    cam->blendTimer = 0.0f;
    cam->rollRate = 0.075f;
    cam->dampScale = 10.0f;
    cam->respawnTimer = 0.0f;
    cam->targetRef = 0xFFFF;
    F5_PTR_SET(cam->respawnRef, char, NULL);
    cam->blockedTimer = 0.0f;
    cam->groundClearance = 0.3515625f;
}

void Camera_StartDeathView(CraftVars *craft) {
    Mtx3x4 *orient;
    Camera *cam;
    u16 kind;
    Vec3f dir;
    Vec3f p;
    Vec3f d;
    Quat q;

    if (F5_PTR_GET(g_Viewports[craft->player].cam, Camera)->mode == 3 && (Rand_Next() & 3) != 0) {
        return;
    }

    cam = &g_TrackCameras[craft->player][1];
    orient = (Mtx3x4 *)((u8 *)&g_Players[craft->player] + 0x254);
    Camera_ResetState_Death(cam);
    cam->u.s.flags |= 0x53;
    cam->restDist = 1.0f;
    cam->groundClearance = 1.5f;

    kind = (u16)(Rand_Next() & 3);
    if (F5_PTR_GET(g_Viewports[craft->player].cam, Camera)->mode == 2) {
        kind = 3;
    }

    dir.x = orient->m[0][2];
    dir.y = orient->m[1][2];
    dir.z = orient->m[2][2];

    switch (kind) {
        case DEATHCAM_FLYBY:
        default:
            cam->u.s.type = 2;
            cam->mode = 0;
            cam->u.s.flags |= 0x48;
            cam->view = *orient;
            cam->targetOffset.x = 0.0f;
            cam->targetOffset.y = 0.0f;
            cam->targetOffset.z = 0.0f;
            dir.y = 0.0f;
            Vec_SafeNormalize(&dir);
            Vec_Scale(&d, 2.0f * craft->speed, &dir);
            p.x = orient->pos.x;
            p.y = orient->pos.y;
            p.z = orient->pos.z;
            p.x = d.x + p.x;
            p.y = d.y + p.y;
            p.z = d.z + p.z;
            quat_from_cardinal_axis_angle(&q, 1, ((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.7111111f);
            dir.y = 0.0f;
            Vec_SafeNormalize(&dir);
            Vec_Scale(&dir, (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f)) + 1.0), &dir);
            quat_rotate_vector(&q, &dir, &d);
            p.x = d.x + p.x;
            p.y = d.y + p.y;
            p.z = d.z + p.z;
            cam->view.pos.x = p.x;
            cam->view.pos.y = p.y;
            cam->view.pos.z = p.z;
            camera_clamp_above_terrain(cam);
            break;
        case DEATHCAM_ORBIT_ZOOM:
            cam->u.s.type = 2;
            cam->mode = 4;
            cam->restDist = (f32)((fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 6.4f)) + 10.0) * 0.25);
            cam->orbitDistRate = -0.125f;
            cam->lookYaw = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.17777778f);
            if (fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f)) < 0.5) {
                cam->orbitYawRate = 45.0f;
            } else {
                cam->orbitYawRate = -45.0f;
            }
            cam->lookPitch = 45.0f;
            cam->offset.x = 0.0f;
            cam->offset.y = 0.0f;
            cam->offset.z = 0.0f;
            cam->view = F5_PTR_GET(g_Viewports[craft->player].cam, Camera)->view;
            break;
        case DEATHCAM_ORBIT_FIXED:
            cam->u.s.type = 2;
            cam->mode = 4;
            cam->maxSpeed = 5.0f;
            cam->speed = 5.0f;
            cam->restDist = (f32)((fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 6.4f)) + 10.0) * 0.25);
            cam->orbitDistRate = 0.0f;
            cam->rollRate = 0.075f;
            cam->u.s.flags |= 0x40;
            cam->lookYaw = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.17777778f);
            cam->orbitYawRate = 0.0f;
            if (fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f)) < 0.5) {
                cam->lookYaw = -cam->lookYaw;
            }
            cam->lookPitch = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) / 1.0666667f);
            cam->offset.x = 0.0f;
            cam->offset.y = 0.0f;
            cam->offset.z = 0.0f;
            cam->view = F5_PTR_GET(g_Viewports[craft->player].cam, Camera)->view;
            break;
        case DEATHCAM_CHASE:
            cam->u.s.type = 3;
            cam->mode = 1;
            cam->maxSpeed = 6.0f;
            cam->speed = 6.0f;
            cam->restDist = 0.625f;
            cam->orbitDistRate = 0.0f;
            cam->offset.x = (((f32)(Rand_Next() & 0x7F) - 64.0f) / 21.333334f) * 0.25f;
            cam->offset.y = -0.375f;
            cam->offset.z = -0.75f;
            cam->rollRate = 0.05f;
            cam->view = F5_PTR_GET(g_Viewports[craft->player].cam, Camera)->view;
            break;
    }

    if (F5_PTR_GET(g_Viewports[craft->player].cam, Camera)->mode == 3) {
        cam->pos.x = cam->view.pos.x;
        cam->pos.y = cam->view.pos.y;
        cam->pos.z = cam->view.pos.z;
    } else if (F5_PTR_GET(g_Viewports[craft->player].cam, Camera)->mode == 2) {
        cam->pos.x = cam->view.pos.x;
        cam->pos.y = cam->view.pos.y;
        cam->pos.z = cam->view.pos.z;
    } else {
        cam->pos.x = cam->view.pos.x;
        cam->pos.y = cam->view.pos.y;
        cam->pos.z = cam->view.pos.z;
    }
    cam->offsetAlt = cam->offset;
    camera_clamp_above_terrain(cam);
    F5_PTR_SET(cam->follow, Mtx3x4, orient);
    F5_PTR_SET(cam->targetMtx, Mtx3x4, orient);
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    F5_PTR_SET(cam->eulerSrc, Vec3f, NULL);
    cam->minDt = 0.0f;
    cam->groundClearance = 0.3515625f;
    cam->baseSpeed = cam->maxSpeed;
    Camera_Switch(craft->player, 1, 0);
}

void Camera_UpdateTowView(s32 vp, f32 dt) {
    if (g_CameraTracking == 0) {
        Camera *ship = &g_TrackCameraAlt[vp][0];
        if (ship->u.s.flags & 1) {
            Vec3f v1;
            Vec3f v2;
            Vec3f v3;

            *F5_PTR_GET(ship->follow, Mtx3x4) = g_PlayerOrientMtx[vp].mtx;
            v1.x = 0.0f;
            v1.y = -1.0f;
            v1.z = 0.75f;
            hal_MtxTransformPoint(F5_PTR_GET(ship->follow, Mtx3x4), &v1, &v1);
            v2.x = F5_PTR_GET(ship->targetMtx, Mtx3x4)->pos.x;
            v2.y = F5_PTR_GET(ship->targetMtx, Mtx3x4)->pos.y;
            v2.z = F5_PTR_GET(ship->targetMtx, Mtx3x4)->pos.z;
            v1.x -= v2.x;
            v1.y -= v2.y;
            v1.z -= v2.z;
            v3 = v1;
            v3.y = 0.0f;
            Vec_SafeNormalize(&v3);
            Vec_Scale(&v3, 2.0f, &v3);
            v3.x = v1.x + v3.x;
            v3.y = v1.y + v3.y;
            v3.z = v1.z + v3.z;
            v1.x = v2.x + v3.x;
            v1.y = v2.y + v3.y;
            v1.z = v2.z + v3.z;
            v1.y -= 0.25f;
            g_CamCutsceneMtx.pos.x = v1.x;
            g_CamCutsceneMtx.pos.y = v1.y;
            g_CamCutsceneMtx.pos.z = v1.z;
        }
    }
}

static inline void Camera_ResetState_Track(Camera *cam) {
    cam->u.s.type = 0;
    cam->mode = 0;
    cam->u.s.flags = 0;
    hal_MtxIdentity(&cam->view);
    F5_PTR_SET(cam->follow, Mtx3x4, &g_CamDefaultMtx);
    F5_PTR_SET(cam->targetMtx, Mtx3x4, &g_CamDefaultMtx);
    F5_PTR_SET(cam->blendA, Camera, &g_Cameras[0][0]);
    F5_PTR_SET(cam->blendB, Camera, &g_Cameras[0][0]);
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->offsetAlt.x = 0.0f;
    cam->offsetAlt.y = 0.0f;
    cam->offsetAlt.z = 0.0f;
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 0.0f;
    cam->euler.x = 0.0f;
    cam->euler.y = 0.0f;
    cam->euler.z = 0.0f;
    F5_PTR_SET(cam->eulerSrc, Vec3f, NULL);
    cam->restDist = 0.0f;
    cam->speed = 0.0f;
    cam->maxSpeed = 0.0f;
    cam->baseSpeed = 0.0f;
    cam->blendTime.f = 0.0f;
    cam->blendDelay = 0.0f;
    cam->lookYaw = 0.0f;
    cam->orbitYawRate = 0.0f;
    cam->lookPitch = 0.0f;
    cam->blendDur = 1.0f;
    cam->orbitDistRate = 0.0f;
    cam->lookYawMax = 80.0f;
    cam->lookPitchMin = -45.0f;
    cam->lookPitchMax = 45.0f;
    cam->minDt = 1.0f / 30.0f;
    cam->blendTimer = 0.0f;
    cam->rollRate = 0.075f;
    cam->dampScale = 10.0f;
    cam->respawnTimer = 0.0f;
    cam->targetRef = 0xFFFF;
    F5_PTR_SET(cam->respawnRef, char, NULL);
    cam->blockedTimer = 0.0f;
    cam->groundClearance = 0.3515625f;
}

static inline void Camera_HandOff_Track(s32 v, Camera *src, Camera *dst, Mtx3x4 *m, f32 duration, f32 delay) {
    Camera *hand;

    if (src == dst) {
        return;
    }
    hand = &g_TrackCameras[v][0];
    hand->u.s.type = 4;
    F5_PTR_SET(hand->blendA, Camera, src);
    F5_PTR_SET(hand->blendB, Camera, dst);
    hand->blendTime.f = 0.0f;
    hand->blendDelay = delay;
    F5_PTR_SET(hand->targetMtx, Mtx3x4, m);
    hand->u.s.flags |= 1;
    hand->blendDur = duration;
    if (g_DrawPlayerList == 1) {
        F5_PTR_SET(F5_PTR_GET(g_AltViewport, Viewport)->cam, Camera, hand);
        F5_PTR_SET(g_Viewports[v].cam, Camera, hand);
    } else {
        F5_PTR_SET(g_Viewports[v].cam, Camera, hand);
    }
    hand->view = src->view;
    hand->pos = src->pos;
    hand->euler = src->euler;
    src->u.s.flags |= 1;
    dst->u.s.flags |= 1;
    dst->view = src->view;
    dst->pos.x = dst->view.pos.x;
    dst->pos.y = dst->view.pos.y;
    dst->pos.z = dst->view.pos.z;
    dst->speed = dst->baseSpeed;
    dst->maxSpeed = dst->baseSpeed;
    F5_PTR_SET(g_Viewports[v].cam, Camera, hand);
    sound_listener_snap_to_camera();
}

void Camera_TrackObject(s32 vp, u16 objId) {
    Camera *cam = &g_TrackCameras[vp][3];
    ModelInst *inst;

    Camera_ResetState_Track(cam);
    inst = F5_PTR_GET(Obj_Get(objId)->inst, ModelInst);
    if (inst != NULL) {
        cam->targetRef = Obj_MakeRef(0xFFFF, objId);
        cam->u.s.flags = 0x13;
        F5_PTR_SET(cam->targetMtx, Mtx3x4, (Mtx3x4 *)inst->local);
        F5_PTR_SET(cam->follow, Mtx3x4, &g_CamCutsceneMtx);
        cam->offset.x = 0.0f;
        cam->offset.y = 0.0f;
        cam->offset.z = 0.0f;
        cam->offsetAlt = cam->offset;
        cam->targetOffset.x = 0.0f;
        cam->targetOffset.y = -7.5f;
        cam->targetOffset.z = 0.0f;
        cam->lerpFrom = cam->targetOffset;
        F5_PTR_SET(cam->eulerSrc, Vec3f, NULL);
        cam->blendTimer = 0.0f;
        cam->minDt = 0.0f;
        cam->respawnTimer = 0.0f;
        g_CameraTracking = 0;
        g_TowCamObj = objId;
        Camera_UpdateTowView(vp, 0.0f);
        cam->u.s.type = 3;
        cam->mode = 1;
        cam->orbitDistRate = 0.0f;
        cam->speed = 0.0f;
        cam->groundClearance = 0.3515625f;
        cam->restDist = 0.5f;
        cam->maxSpeed = 3.5f;
        cam->baseSpeed = 3.5f;
        cam->view = F5_PTR_GET(g_Viewports[vp].cam, Camera)->view;
        mtx43_decompose_pos_euler(&cam->view, &cam->pos, &cam->euler);

        if (F5_PTR_GET(g_Viewports[vp].cam, Camera)->u.s.type == 4) {
            Camera_Switch(vp, 3, 1);
        } else {
            Camera_HandOff_Track(vp, F5_PTR_GET(g_Viewports[vp].cam, Camera), cam, NULL, 1.0f, 0.0f);
        }
    }
}

void Camera_UpdateCutscene(s32 vp, Camera *cam) {
    Vec3f local;
    f32 side;
    Camera *active;

    active = F5_PTR_GET(g_Viewports[vp].cam, Camera);
    if ((active->u.s.flags & 0x10) && active->slot != 3) {
        g_CameraTracking = 0;
        return;
    }

    *cam = *F5_PTR_GET(g_Viewports[vp].cam, Camera);
    F5_PTR_GET(g_Viewports[vp].cam, Camera)->targetRef = 0xFFFF;
    cam->slot = 2;
    cam->u.s.type = 2;
    cam->mode = 0;
    cam->respawnTimer = 7.0f;
    cam->speed = 0.0f;
    cam->maxSpeed = 0.0f;

    if (fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f) > 0.5) {
        side = 37.5f;
        if (fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f) > 0.5) {
            side = -37.5f;
        }
        local.x = side;
        local.y = -100.0f;
        local.z = 150.0f;
        cam->targetOffset.x = 0.0f;
        cam->targetOffset.y = 0.0f;
        cam->targetOffset.z = 0.0f;
    } else {
        side = 50.0f;
        if (fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f) > 0.5) {
            side = -50.0f;
        }
        local.x = side;
        local.y = 0.0f;
        local.z = 112.5f;
        cam->targetOffset.x = 0.0f;
        cam->targetOffset.y = -12.5f;
        cam->targetOffset.z = 50.0f;
    }

    if (g_TowCamObj != 0xFFFF) {
        ModelInst *inst = F5_PTR_GET(Obj_Get(g_TowCamObj)->inst, ModelInst);
        if (inst != NULL) {
            cam->u.s.flags = 0x33;
            F5_PTR_SET(cam->targetMtx, Mtx3x4, (Mtx3x4 *)inst->local);
            hal_MtxTransformPoint(F5_PTR_GET(cam->targetMtx, Mtx3x4), &local, &cam->pos);
            cam->lerpFrom = cam->targetOffset;
            F5_PTR_SET(cam->follow, Mtx3x4, NULL);
            F5_PTR_SET(cam->eulerSrc, Vec3f, NULL);
            cam->view.pos.x = cam->pos.x;
            cam->view.pos.y = cam->pos.y;
            cam->view.pos.z = cam->pos.z;
            camera_clamp_above_terrain(cam);
        }
    }
}

static inline void Camera_ResetState_Cutscene(Camera *cam) {
    cam->u.s.type = 0;
    cam->mode = 0;
    cam->u.s.flags = 0;
    hal_MtxIdentity(&cam->view);
    F5_PTR_SET(cam->follow, Mtx3x4, &g_CamDefaultMtx);
    F5_PTR_SET(cam->targetMtx, Mtx3x4, &g_CamDefaultMtx);
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->offsetAlt.x = 0.0f;
    cam->offsetAlt.y = 0.0f;
    cam->offsetAlt.z = 0.0f;
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 0.0f;
    cam->euler.x = 0.0f;
    cam->euler.y = 0.0f;
    cam->euler.z = 0.0f;
    F5_PTR_SET(cam->eulerSrc, Vec3f, NULL);
    cam->restDist = 0.0f;
    cam->speed = 0.0f;
    cam->maxSpeed = 0.0f;
    cam->baseSpeed = 0.0f;
    F5_PTR_SET(cam->blendA, Camera, &g_Cameras[0][0]);
    F5_PTR_SET(cam->blendB, Camera, &g_Cameras[0][0]);
    cam->blendTime.f = 0.0f;
    cam->blendDelay = 0.0f;
    cam->lookYaw = 0.0f;
    cam->orbitYawRate = 0.0f;
    cam->lookPitch = 0.0f;
    cam->blendDur = 1.0f;
    cam->orbitDistRate = 0.0f;
    cam->targetRef = 0xFFFF;
    cam->groundClearance = 0.3515625f;
    cam->lookYawMax = 80.0f;
    cam->lookPitchMin = -45.0f;
    cam->lookPitchMax = 45.0f;
    cam->minDt = 1.0f / 30.0f;
    cam->blendTimer = 0.0f;
    cam->rollRate = 0.075f;
    cam->dampScale = 10.0f;
    cam->respawnTimer = 0.0f;
    F5_PTR_SET(cam->respawnRef, char, NULL);
    cam->blockedTimer = 0.0f;
}

void Camera_StartCutscene(s32 vp, char *actorName) {
    Vec3f unusedPos;
    Camera *cam;

    hud_target_visibility();
    if (g_LoopMode != 0 && g_LoopMode != 7) {
        return;
    }

    cam = &g_TrackCameras[vp][2];
    if (F5_PTR_GET(g_Viewports[vp].cam, Camera)->u.s.flags & 0x20) {
        g_CameraTracking = 0;
    }

    Camera_ResetState_Cutscene(cam);
    cam->u.s.flags = 0x33;

    if (g_CameraTracking == 0) {
        ScriptActor *actor = Actor_Find(actorName);
        u8 *targetName;

        cam->pos = actor->pos;
        mtx33_from_euler_deg(&cam->view, 0.0f, 0.0f, 0.0f);
        sincos_rotate_buffer_scaled(&cam->view, actor->rot.x);
        rot_matrix_angle_neg_call(&cam->view, actor->rot.y);
        rot_matrix_angle_fill(&cam->view, actor->rot.z);
        cam->view.pos.x = cam->pos.x;
        cam->view.pos.y = cam->pos.y;
        cam->view.pos.z = cam->pos.z;
        mtx43_decompose_pos_euler(&cam->view, &unusedPos, &cam->euler);
        camera_clamp_above_terrain(cam);
        cam->respawnTimer = actor->duration;

        targetName = F5_PTR(u8, actor->targetOff + F5_PTR_ADDR(actor));
        if (*targetName != '-') {
            ScriptActor *tgt = Actor_Find((char *)targetName);
            if (tgt != NULL) {
                u16 handle = tgt->objHandle;
                if (handle != 0xFFFF) {
                    ModelInst *inst = F5_PTR_GET(Obj_Get(handle)->inst, ModelInst);
                    if (inst != NULL) {
                        F5_PTR_SET(cam->targetMtx, Mtx3x4, (Mtx3x4 *)inst->local);
                        cam->offset.x = 0.0f;
                        cam->offset.y = 0.0f;
                        cam->offset.z = 0.0f;
                        cam->targetOffset.x = 0.0f;
                        cam->targetOffset.y = 0.0f;
                        cam->targetOffset.z = 0.0f;
                        cam->lerpFrom.x = 0.0f;
                        cam->lerpFrom.y = 0.0f;
                        cam->lerpFrom.z = 0.0f;
                        cam->u.s.type = 2;
                        cam->mode = 0;
                        cam->targetRef = Obj_MakeRef(0xFFFF, handle);
                    }
                }
            }
        }
    } else {
        Camera_UpdateCutscene(vp, cam);
    }

    Camera_Switch(vp, 2, 0);
    F5_PTR_SET(cam->respawnRef, char, actorName);
}

void Camera_Respawn(s32 vp, u8 *actorName) {
    PlayerCraftVarsSlot *st = &g_PlayerCraftVars[vp];
    Camera *obj = F5_PTR_GET(g_Viewports[vp].cam, Camera);

    if (obj->targetRef != 0xFFFF) {
        List_Free(obj->targetRef);
        obj->targetRef = 0xFFFF;
    }
    if (actorName != NULL) {
        ScriptActor *sc = Actor_Find(actorName);
        u8 *nextName = F5_PTR(u8, (u32)sc->nameOff + F5_PTR_ADDR(sc));
        if (*nextName != '-' && *nextName != 0) {
            ScriptActor *target = Actor_Find(nextName);
            u16 type = target->type;
            switch (type) {
                case ACTORTYPE_CHECKPOINT:
                    st->craft.pos.x = target->pos.x;
                    st->craft.pos.y = target->pos.y;
                    g_LoopEvents |= 0x80;
                    st->craft.pos.z = target->pos.z;
                    if (((u32)nextName << 1) & 1U) {
                        do {
                            do {
                                g_LoopEvents = (s32)target->type;
                            } while (0);
                        } while (0);
                    }
                    return;
                case ACTORTYPE_START:
                    craft_contrail_stop_all(0);
                    Craft_PlaceAtStart(st, 0);
                    break;
                case ACTORTYPE_CUTSCENE_CAMERA:
                    F5_PTR_SET(cut_scene_camera_name, u8, nextName);
                    g_LoopEvents |= 0x40;
                    return;
            }
        }
    }
    g_LoopEvents |= 0x80;
}

void Camera_OnRespawn(s32 vp) {
    Camera *t;
    F5_PTR_GET(g_Viewports[vp].cam, Camera)->u.s.flags &= 0xFFFE;
    t = F5_PTR_GET(g_Viewports[vp].cam, Camera);
    if (t->targetRef != 0xFFFF) {
        List_Free(t->targetRef);
        t->targetRef = 0xFFFF;
    }
    Camera_SetupForCraft(F5_PTR_GET(g_CraftCameraTables[g_Players[vp].craft.craftType], void), vp, (u8 *)&g_Players[vp] + 8, 0.046875f, (s32)g_Players[vp].craft.cameraMode);
}

void Camera_RenderViews(void) {
    s32 i;

    for (i = 0; i < 1; i++) {
        Viewport *slot = &g_Viewports[i];

        if (slot->active != 0) {
            void *saved8;
            void *saved10;
            void *saved14;
            Mtx3x4 savedMtx;

            if (g_CurrentLevelId == 10) {
                Model_InitSystem(0);
            } else if (slot->view.clearRects == 0) {
                if (g_CurrentLevelId == 7) {
                    dl_ushort_table_ptr_set(NULL);
                    Model_InitSystem(1);
                } else {
                    Model_InitSystem(0);
                }
            } else {
                dl_ushort_table_ptr_set(&slot->view.clearRects);
                Model_InitSystem(1);
            }

            saved8 = F5_PTR_GET(slot->view.hal.root, void);
            F5_PTR_SET(slot->view.hal.root, void, F5_PTR(void, slot->view.listBg));
            saved10 = F5_PTR_GET(slot->view.hal.bitmaps, void);
            saved14 = F5_PTR_GET(slot->view.hal.backBitmaps, void);
            F5_PTR_SET(slot->view.hal.backBitmaps, void, NULL);
            F5_PTR_SET(slot->view.hal.bitmaps, void, NULL);
            dl_segment_begin(&slot->view.hal);
            frame_counter_reset();
            Model_InitSystem(0);

            F5_PTR_SET(slot->view.hal.root, void, F5_PTR(void, slot->view.listWorld));
            F5_PTR_SET(slot->view.hal.backBitmaps, void, NULL);
            F5_PTR_SET(slot->view.hal.bitmaps, void, NULL);
            dl_segment_begin(&slot->view.hal);
            frame_counter_reset();
            Model_InitSystem(0);

            F5_PTR_SET(slot->view.hal.root, void, saved8);
            dl_segment_begin(&slot->view.hal);

            F5_PTR_SET(slot->view.hal.root, void, F5_PTR(void, slot->view.listCockpit));
            if (F5_PTR_GET(slot->view.hal.root, void) != NULL) {
                f32 saved2C;
                f32 saved30;

                frame_counter_reset();
                saved2C = slot->view.hal.zNear;
                saved30 = slot->view.hal.zFar;
                Cockpit_GetClipRange(&slot->view.hal.zNear, &slot->view.hal.zFar);
                Model_InitSystem(1);
                dl_append_rect_arg_a_set(0);
                dl_append_rect_arg_b_set(1);
                dl_ushort_table_ptr_set(NULL);
                dl_segment_begin(&slot->view.hal);
                dl_append_rect_arg_a_set(1);
                Model_InitSystem(0);
                slot->view.hal.zNear = saved2C;
                slot->view.hal.zFar = saved30;
            }

            frame_counter_reset();
            F5_PTR_SET(slot->view.hal.bitmaps, void, saved10);
            F5_PTR_SET(slot->view.hal.backBitmaps, void, saved14);
            F5_PTR_SET(slot->view.hal.root, void, F5_PTR(void, slot->view.listHud));
            savedMtx = *(Mtx3x4 *)slot->view.hal.matrix;
            hal_MtxIdentity(slot->view.hal.matrix);
            dl_segment_begin(&slot->view.hal);
            *(Mtx3x4 *)slot->view.hal.matrix = savedMtx;
        }
    }
}

void Camera_Setup(s32 vp, s32 craftType, s32 targetPtr) {
    Camera_SetupForCraft(F5_PTR_GET(g_CraftCameraTables[craftType], void), vp, F5_PTR(void, targetPtr), 0.046875f, (s32)g_Players[vp].craft.cameraMode);
}

void Camera_ApplyView(ViewportView *view, Camera *cam) {
    if (g_DrawPlayerList == 1) {
        F5_PTR_SET(F5_PTR_GET(g_AltViewport, Viewport)->cam, Camera, cam);
    } else {
        F5_PTR_SET(g_Viewports[cam->vp].cam, Camera, cam);
    }
    hal_MtxInverse(view->hal.matrix, &cam->view);
}

void Camera_SetPosEuler(Camera *cam, Vec3f *pos, Vec3f *euler) {
    Mtx_FromPosEuler(&cam->view, pos, euler);
    cam->pos = *pos;
    cam->euler = *euler;
}

void Camera_LookAtMtx(Mtx3x4 *from, Mtx3x4 *to, Vec3f *outEuler, f32 roll) {
    f32 diff[3];
    f32 len;
    f32 inv;
    diff[0] = to->pos.x - from->pos.x;
    diff[1] = to->pos.y - from->pos.y;
    diff[2] = to->pos.z - from->pos.z;
    len = vec3_length(diff);
    outEuler->z = roll;
    if (len > 0.0001f) {
        inv = 1.0f / len;
        diff[0] = inv * diff[0];
        diff[1] = inv * diff[1];
        diff[2] = inv * diff[2];
        outEuler->y = math_scalar_util(diff[1]) * 57.29578f;
        outEuler->x = math_scalar_util_1(-diff[0], diff[2]) * 57.29578f;
    }
}

void Camera_StartHandOff(s32 vp, Camera *from, Camera *to, Mtx3x4 *targetMtx, f32 dur, f32 delay) {
    if (from != to) {
        Camera *dst = &g_TrackCameras[vp][0];
        dst->u.s.type = 4;
        F5_PTR_SET(dst->blendA, Camera, from);
        F5_PTR_SET(dst->blendB, Camera, to);
        dst->blendTime.bits = 0;
        dst->blendDur = dur;
        dst->blendDelay = delay;
        dst->u.s.flags |= 1;
        F5_PTR_SET(dst->targetMtx, Mtx3x4, targetMtx);
        if (g_DrawPlayerList == 1) {
            F5_PTR_SET(F5_PTR_GET(g_AltViewport, Viewport)->cam, Camera, dst);
            F5_PTR_SET(g_Viewports[vp].cam, Camera, dst);
        } else {
            F5_PTR_SET(g_Viewports[vp].cam, Camera, dst);
        }
        dst->view = from->view;
        dst->pos = from->pos;
        dst->euler = from->euler;
        from->u.s.flags |= 1;
        to->u.s.flags |= 1;
        to->view = from->view;
        to->pos.x = to->view.pos.x;
        to->pos.y = to->view.pos.y;
        to->pos.z = to->view.pos.z;
        to->speed = to->baseSpeed;
        to->maxSpeed = to->baseSpeed;
        F5_PTR_SET(g_Viewports[vp].cam, Camera, dst);
        sound_listener_snap_to_camera();
    }
}

void Camera_StartTowCutscene(s32 vp) {
    Camera *curCam;

    if ((g_LoopMode == 0) && ((curCam = F5_PTR_GET(g_Viewports[vp].cam, Camera), ((curCam->u.s.flags & 0x10) == 0)) || (curCam->slot == 3))) {
        g_CameraTracking = 1;
        F5_PTR_SET(cut_scene_camera_name, u8, F5_PTR_GET(g_CableCamName, u8));
        g_LoopEvents |= 0x40;
    }
}

void Camera_InitSlots(void) {
    s32 i, j;

    for (i = 0; i < 1; i++) {
        for (j = 0; j < 2; j++) {
            CameraSlot *p = &g_CameraSlots[i].slots[j];
            p->state0 = 0;
            p->state1 = 0;
            p->active = 0;
            p->vecA0 = 0;
            p->vecA1 = 0;
            p->vecA2 = 0;
            p->vecB0 = 0;
            p->vecB1 = 0;
            p->vecB2 = 0;
            p->scaleZ = 1.0f;
            p->scaleY = 1.0f;
            p->scaleX = 1.0f;
            p->extra0 = 0;
            p->weight = 1.0f;
        }
    }
}

void Camera_ResetDrawList(void) {
    s32 i;
    if (g_DrawPlayerList == 1) {
        F5_PTR_SET(F5_PTR_GET(g_AltViewport, Viewport)->view.hal.root, void, NULL);
        F5_PTR_SET(F5_PTR_GET(g_AltViewport, Viewport)->view.hal.backBitmaps, void, NULL);
        F5_PTR_SET(F5_PTR_GET(g_AltViewport, Viewport)->view.hal.bitmaps, void, NULL);
        F5_PTR_GET(g_AltViewport, Viewport)->view.listHud = 0;
        F5_PTR_GET(g_AltViewport, Viewport)->view.listCockpit = 0;
        F5_PTR_GET(g_AltViewport, Viewport)->view.listWorld = 0;
        F5_PTR_GET(g_AltViewport, Viewport)->view.listBg = 0;
    } else {
        for (i = 0; i < 1; i++) {
            F5_PTR_SET(g_Viewports[i].view.hal.root, void, NULL);
            F5_PTR_SET(g_Viewports[i].view.hal.backBitmaps, void, NULL);
            F5_PTR_SET(g_Viewports[i].view.hal.bitmaps, void, NULL);
            g_Viewports[i].view.listHud = 0;
            g_Viewports[i].view.listCockpit = 0;
            g_Viewports[i].view.listWorld = 0;
            g_Viewports[i].view.listBg = 0;
        }
    }
}

void Camera_Frame(f32 dt) {
    s32 i;

    Camera_UpdateAll(dt);
    for (i = 0; i < 1; i++) {
        Viewport *p = &g_Viewports[i];
        if (p->active != 0) {
            Camera *obj = F5_PTR_GET(p->cam, Camera);
            ViewportView *inn = &p->view;
            if (g_DrawPlayerList == 1) {
                F5_PTR_SET(F5_PTR_GET(g_AltViewport, Viewport)->cam, Camera, obj);
            } else {
                F5_PTR_SET(g_Viewports[obj->vp].cam, Camera, obj);
            }
            hal_MtxInverse(inn->hal.matrix, &obj->view);
        }
    }
}

void Camera_LookAtPoint(Vec3f *from, Vec3f *to, Vec3f *outEuler, f32 roll) {
    f32 diff[3];
    f32 len;
    f32 inv;
    f32 pitch;
    diff[0] = to->x - from->x;
    diff[1] = to->y - from->y;
    diff[2] = to->z - from->z;
    len = vec3_length(diff);
    if (len > 0.0001f) {
        inv = 1.0f / len;
        diff[0] = inv * diff[0];
        diff[1] = inv * diff[1];
        diff[2] = inv * diff[2];
        pitch = math_scalar_util(diff[1]) * 57.29578f;
        outEuler->z = roll;
        outEuler->y = pitch;
        outEuler->x = math_scalar_util_1(-diff[0], diff[2]) * 57.29578f;
    }
}
