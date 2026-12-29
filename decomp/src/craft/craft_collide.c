/* @rodata_base_mod8 4 */
/* Merged Pure-C TU: ovl0/hud/hud_target_2 (1 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"

typedef enum CollideKind {
    COLLIDE_OBJECT = 0,
    COLLIDE_GROUND = 1
} CollideKind;

typedef enum CollideProbe {
    PROBE_CENTER = 0,
    PROBE_TOP    = 1,
    PROBE_BOTTOM = 2,
    PROBE_LEFT   = 3,
    PROBE_RIGHT  = 4,
    PROBE_FRONT  = 5
} CollideProbe;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    u8 kind;        /* 0x00 */
    u8 point;       /* 0x01 */
    u16 target;     /* 0x02 */
    WorldHit info;  /* 0x04..0x2B */
} CollideHit;
typedef struct {
    Mat3x4 orient;  /* 0x00..0x2F */
    u8 pad[0x270];  /* 0x30..0x29F */
} PlayerCraft;
typedef struct {
    u16 objId;
    u8 handled;
    u8 pad[5];
} ContactMsg;
typedef struct {
    s16 a0;
    s16 a2;
    s32 pad;
} QueryMsgB;

extern F5_PTR_CELL(CamMode) g_ViewCamera;
extern PlayerCraft g_PlayerOrientMtx[];
extern u8 g_HeightCache;
extern u16 g_ObjListIds[];
extern u16 g_CollideClasses[];
extern F5_PTR_CELL(char) g_CollideLocators[];

extern void hal_MtxMul(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern f32 math_scalar_util(f32);
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern f32 math_acos_via_asin_complement(f32);
extern void hal_MtxIdentity(Mat3x4 *);
extern void sincos_rotate_buffer_apply(Mat3x4 *, f32);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern void drive_trig_pair_step(Quat *, Vec3 *, f32);
extern f32 hal_VecNormalize(void *);
extern f32 three_component_dot_product(Vec3 *, Vec3 *);
extern s32 actor_send_msg(u16, u32, void *);
extern u16 List_Next(void *);
extern u16 actor_list_iter_begin(u16, void *);
extern GameObj *Obj_Get(u16);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern void pose_to_mtx34_scaled(Mat3x4 *, ObjFrame *, f32);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Mat3x4 *);
extern f32 World_GetHeight(f32, f32, void *, WorldHit *);
extern s32 World_LineOfSight(Vec3 *, Vec3 *, void *, WorldHit *);
extern s32 coll_ray_vs_model(void *, ObjFrame *, Vec3 *, WorldHit *);
extern u16 Player_GetObjId(s32);
extern f32 Craft_GetMinHeight(void);
extern f64 fabs(f64);

static inline u16 Craft_SweepObjects(ObjFrame *pt, Vec3 *delta, u16 selfId, f32 dt, WorldHit *out, u16 list) {
    ContactMsg iter;
    QueryMsgB msgB;
    u16 cand = actor_list_iter_begin(list, &iter);
    (void)dt;
    while (cand != 0xFFFF) {
        if (selfId != cand) {
            GameObj *obj = Obj_Get(cand);
            if (F5_PTR_GET(obj->inst, void) != NULL) {
                msgB.a2 = -1;
                actor_send_msg(cand, 0xB, &msgB);
                if (msgB.a2 < 0x1000) {
                    if (coll_ray_vs_model(F5_PTR_GET(obj->inst, void), pt, delta, out) != 0) {
                        return cand;
                    }
                }
            }
        }
        cand = List_Next(&iter);
    }
    return 0xFFFF;
}

u8 Craft_Collide(CraftVars *cv, f32 dt, f32 *pitch, f32 *yaw, f32 *roll, u8 *groundHit) {
    Vec3 delta;
    Vec3 axis;
    Vec3 scratch;
    Vec3 dir;
    Vec3 side;
    Vec3 ofs;
    ObjFrame pts[6];
    CollideHit hits[12];
    Mat3x4 copy;
    Mat3x4 rot;
    Quat q;
    WorldHit groundInfo;
    WorldHit objInfo;
    u32 best;
    u32 round;
    u8 result;
    Mat3x4 *m;
    u32 count;
    u32 i;
    u32 j;
    u16 id;
    f32 upAngle;
    f32 fwdAngle;

    (void)roll;
    result = 0;
    if (dt != 0.0f) {
        delta.x = cv->vel.x * dt;
        delta.y = cv->vel.y * dt;
        delta.z = cv->vel.z * dt;
        if (delta.x != 0.0f || delta.y != 0.0f || delta.z != 0.0f) {
            m = &g_PlayerOrientMtx[cv->player].orient;
            round = 0;
retry:
                pts[0] = *(ObjFrame *)&cv->pos;
                for (i = 1; i < 6; i++) {
                    hob_inst_get_hardpoint(F5_PTR_GET(cv->inst, void), F5_PTR_GET(g_CollideLocators[i - 1], char), 0, &pts[i], 0, 0);
                }

                if (F5_PTR_GET(g_ViewCamera, CamMode)->mode == 3) {
                    switch (cv->craftType) {
                    case CRAFT_XWING:
                        ofs.x = ofs.z = 0.0f;
                        ofs.y = -8.2f;
                        break;
                    case CRAFT_VWING:
                        ofs.x = ofs.z = 0.0f;
                        ofs.y = -1.0f;
                        break;
                    default:
                        ofs.x = ofs.y = ofs.z = 0.0f;
                        break;
                    }
                    hal_VecCross(&side, &pts[5].up, &pts[5].fwd);
                    pts[5].pos.x += side.x * ofs.x + pts[5].up.x * ofs.y + pts[5].fwd.x * ofs.z;
                    pts[5].pos.y += side.y * ofs.x + pts[5].up.y * ofs.y + pts[5].fwd.y * ofs.z;
                    pts[5].pos.z += side.z * ofs.x + pts[5].up.z * ofs.y + pts[5].fwd.z * ofs.z;
                }

                count = 0;
                for (i = 0; i < 6; i++) {
                    for (j = 0; g_CollideClasses[j] != 0xFFFF; j++) {
                        id = Craft_SweepObjects(&pts[i], &delta, cv->objId, dt, &objInfo, g_ObjListIds[g_CollideClasses[j]]);
                        if (id != 0xFFFF) {
                            break;
                        }
                    }
                    if (g_CollideClasses[j] != 0xFFFF) {
                        hits[count].target = id;
                        hits[count].info = objInfo;
                        hits[count].kind = 0;
                        hits[count].point = (u8)i;
                        count++;
                    }
                }

                for (i = 0; i < 6; i++) {
                    if (World_LineOfSight(&pts[i].pos, &delta, &g_HeightCache, &hits[count].info) != 0) {
                        hits[count].kind = 1;
                        hits[count].point = (u8)i;
                        count++;
                    }
                }

                if (count == 0) {
                    goto done_rounds;
                }

                best = 0;
                for (j = 1; j < count; j++) {
                    if (hits[best].info.frac > hits[j].info.frac) {
                        best = j;
                    }
                }

                switch (hits[best].point) {
                case PROBE_LEFT:
                    rot_matrix_angle_fill_b(&rot, dt * 120.0f);
                    *yaw -= dt * 120.0f;
                    if (cv->yawRate > 0.0f) {
                        cv->yawRate = 0.0f;
                    }
                    break;
                case PROBE_RIGHT:
                    rot_matrix_angle_fill_b(&rot, dt * -120.0f);
                    *yaw += dt * 120.0f;
                    if (cv->yawRate < 0.0f) {
                        cv->yawRate = 0.0f;
                    }
                    break;
                case PROBE_TOP:
                    if (hits[best].kind == COLLIDE_GROUND) {
                        goto groundBump;
                    }
                    sincos_rotate_buffer_apply(&rot, dt * -180.0f);
                    *pitch += dt * 180.0f;
                    if (cv->pitchRate < 0.0f) {
                        cv->pitchRate = 0.0f;
                    }
                    break;
                case PROBE_BOTTOM:
                    if (hits[best].kind == COLLIDE_GROUND) {
                        goto groundBump;
                    }
                    sincos_rotate_buffer_apply(&rot, dt * 180.0f);
                    *pitch -= dt * 180.0f;
                    if (cv->pitchRate > 0.0f) {
                        cv->pitchRate = 0.0f;
                    }
                    break;
                case PROBE_CENTER:
                case PROBE_FRONT:
                    upAngle = math_scalar_util(three_component_dot_product(&cv->up, &hits[best].info.normal)) * 57.2957763671875f;
                    fwdAngle = math_acos_via_asin_complement(three_component_dot_product(&cv->fwd, &hits[best].info.normal)) * 57.2957763671875f;
                    if (fabs((f64)upAngle) < 15.0) {
                        if (fwdAngle < 90.0f) {
                            switch (hits[best].kind) {
                            case COLLIDE_OBJECT:
                                if (hits[best].info.impact < 0.7f) {
                                    goto steep;
                                }
                            case COLLIDE_GROUND:
                                result = 2;
                                cv->pos = hits[best].info.pos;
                                cv->speed = cv->vel.x = cv->vel.y = cv->vel.z = 0.0f;
                                goto finish;
                            default:
                                hal_MtxIdentity(&rot);
                                break;
                            }
                        } else {
                            hal_MtxIdentity(&rot);
                        }
                        break;
                    }
steep:
                    if (fwdAngle > 90.0f) {
                        if (hits[best].kind == 1) {
                            goto groundBump;
                        }
                        sincos_rotate_buffer_apply(&rot, dt * -180.0f);
                        *pitch += dt * 180.0f;
                        if (cv->pitchRate < 0.0f) {
                            cv->pitchRate = 0.0f;
                        }
                    } else {
                        if (hits[best].kind == 1) {
groundBump:
                            if (hits[best].point == 0) {
                                cv->pos = hits[best].info.pos;
                                if (fwdAngle < 90.0f) {
                                    hal_VecCross(&scratch, &cv->up, &hits[best].info.normal);
                                    drive_trig_pair_step(&q, &scratch, (90.0f - fwdAngle) * 1.25f);
                                    scratch = cv->fwd;
                                    quat_rotate_vector(&q, &scratch, &cv->fwd);
                                    scratch = cv->up;
                                    quat_rotate_vector(&q, &scratch, &cv->up);
                                }
                            }
                            sincos_rotate_buffer_apply(&rot, dt * 180.0f);
                            *pitch -= dt * 180.0f;
                            if (cv->pitchRate > 0.0f) {
                                cv->pitchRate = 0.0f;
                            }
                        } else {
                            sincos_rotate_buffer_apply(&rot, dt * 180.0f);
                            *pitch -= dt * 180.0f;
                            if (cv->pitchRate > 0.0f) {
                                cv->pitchRate = 0.0f;
                            }
                        }
                    }
                    break;
                }

                copy = *m;
                hal_MtxMul(&copy, &rot, m);
                matrix_scatter_copy_orthonormalize((ObjFrame *)&cv->pos, m);
                cv->vel.x = cv->fwd.x * cv->speed;
                delta.x = cv->vel.x * dt;
                cv->vel.y = cv->fwd.y * cv->speed;
                delta.y = cv->vel.y * dt;
                cv->vel.z = cv->fwd.z * cv->speed;
                delta.z = cv->vel.z * dt;
                result = 1;
                round++;
                if (round < 5) {
                    goto retry;
                }
done_rounds:
            ;
        }

        {
            f32 ground = World_GetHeight(cv->pos.x + delta.x, cv->pos.z + delta.z, &g_HeightCache, &groundInfo);
            if (ground < Craft_GetMinHeight()) {
                ground = Craft_GetMinHeight();
            }
            if (ground < cv->pos.y + delta.y) {
                scratch.x = (cv->pos.x + delta.x) - groundInfo.normal.x * 0.02f;
                scratch.y = ground - groundInfo.normal.y * 0.02f;
                scratch.z = (cv->pos.z + delta.z) - groundInfo.normal.z * 0.02f;
                dir.x = scratch.x - cv->pos.x;
                dir.y = scratch.y - cv->pos.y;
                dir.z = scratch.z - cv->pos.z;
                hal_VecNormalize(&dir);
                cv->pos = scratch;
                fwdAngle = math_acos_via_asin_complement(three_component_dot_product(&cv->fwd, &dir)) * 57.2957763671875f;
                hal_VecCross(&axis, &cv->fwd, &dir);
                drive_trig_pair_step(&q, &axis, fwdAngle);
                scratch = cv->fwd;
                quat_rotate_vector(&q, &scratch, &cv->fwd);
                scratch = cv->up;
                quat_rotate_vector(&q, &scratch, &cv->up);
                cv->vel.x = cv->fwd.x * cv->speed;
                cv->vel.y = cv->fwd.y * cv->speed;
                cv->vel.z = cv->fwd.z * cv->speed;
            }
        }

finish:
        if (result != 0) {
            *groundHit = hits[best].kind;
            if (*groundHit == 0) {
                ContactMsg query;
                query.objId = Player_GetObjId(0);
                query.handled = 0;
                actor_send_msg(hits[best].target, 6, &query);
                if (query.handled == 0) {
                    HitMsg hitMsg;
                    f32 dmg = (5.0f - hits[best].info.impact) * 8.0f;
                    if (dmg < 6.0f) {
                        dmg = 6.0f;
                    } else if (dmg > 40.0f) {
                        dmg = 40.0f;
                    }
                    hitMsg.sourceId = 0xFFFF;
                    hitMsg.shooterId = 0xFFFF;
                    hitMsg.type = 0;
                    hitMsg.damage = (result == 2) ? 500 : (u16)(u32)dmg;
                    F5_PTR_SET(hitMsg.pos, void, NULL);
                    actor_send_msg(hits[best].target, 5, &hitMsg);
                }
            }
        }

        pose_to_mtx34_scaled(&g_PlayerOrientMtx[cv->player].orient, (ObjFrame *)&cv->pos, 1.0f);
    }
    return result;
}
