/* @rodata_f32 0x42652ee1=k_trooper_rad_to_deg_track,k_trooper_rad_to_deg_idle 0x3a83126f=k_trooper_aim_eps_track,k_trooper_aim_eps_idle 0x41f00000=k_trooper_turn_fps_track,k_trooper_turn_fps_idle */
#include "types.h"
#include "rs_types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quatf;

typedef struct {
    ObjFrame frame;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(void) actor;
    F5_PTR_CELL(AiRec) ai;
    F5_PTR_CELL(Shadow) shadow;
    f32 radius;
    f32 scale;
    f32 yaw;
    f32 pitch;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    f32 moveSpeed;
    f32 turnRate;
} TrooperObj;

extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void quat_rotate_vector(Quatf *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quatf *, Vec3f *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void pose_to_mtx34_scaled(Mat3x4 *, TrooperObj *, f32);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_cone(void *);
extern void * ai_get_target_pose(void *, void *);
extern Vec3f g_trooper_forward;

void Trooper_UpdateMove(TrooperObj *trooper, f32 dt) {
    if (ai_has_valid_target(F5_PTR_GET(trooper->ai, void)) == 1 && ai_is_target_in_cone(F5_PTR_GET(trooper->ai, void)) == 1) {
        Mat3x4 m0;
        Mat3x4 m1;
        Vec3f target;
        Vec3f cur;
        Mat3x4 tgtFrame;
        Vec3f *tgtPos;
        f32 angle;

        tgtPos = ai_get_target_pose(F5_PTR_GET(trooper->ai, void), &tgtFrame);
        pose_to_mtx34_scaled(&m0, trooper, 1.0f);
        hal_MtxInverse(&m1, &m0);
        hal_MtxTransformPoint(&m1, tgtPos, &cur);
        hal_VecNormalizeTo(&target, &cur);
        sincos_rotate_buffer_apply(&m0, trooper->pitch);
        rot_matrix_angle_neg_call(&m0, trooper->yaw);
        hal_MtxTransformPoint(&m0, &g_trooper_forward, &cur);
        angle = math_acos_via_asin_complement(three_component_dot_product(&cur, &target)) * 57.29578f;
        if (angle > 0.001f) {
            struct { Vec3f s; f32 pad; } v_w;
            Quatf q;
            Vec3f cross;
            struct { Vec3f s; f32 pad; } a_w;
            struct { Vec3f s; f32 pad; } b_w;
            f32 maxStep = trooper->turnRate * (dt * 30.0f);
            f32 yaw;
            f32 pitch;

            if (angle > maxStep) {
                angle = maxStep;
            }
            hal_VecCross(&v_w.s, &cur, &target);
            hal_VecNormalize(&v_w.s);
            quat_from_unit_axis_angle(&q, &v_w.s, angle);
            quat_rotate_vector(&q, &cur, &target);
            v_w.s.x = target.x;
            v_w.s.y = 0.0f;
            v_w.s.z = target.z;
            yaw = math_acos_via_asin_complement(three_component_dot_product(&g_trooper_forward, &v_w.s) / (vec3_length(&g_trooper_forward) * vec3_length(&v_w.s))) * 57.29578f;
            a_w.s = g_trooper_forward;
            a_w.s.y = 0.0f;
            b_w.s = v_w.s;
            b_w.s.y = 0.0f;
            hal_VecCross(&cross, &a_w.s, &b_w.s);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            rot_matrix_angle_fill_b(&m0, -yaw);
            hal_MtxTransformPoint(&m0, &target, &v_w.s);
            v_w.s.x = 0.0f;
            trooper->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_trooper_forward, &v_w.s) / (vec3_length(&g_trooper_forward) * vec3_length(&v_w.s))) * 57.29578f;
            if (!(v_w.s.y <= 0.0f)) {
                pitch = -pitch;
            }
            trooper->pitch = pitch;
        }
    } else {
        Mat3x4 m0;
        Vec3f target;
        Vec3f cur;
        f32 angle;

        sincos_rotate_buffer_apply(&m0, trooper->pitch);
        rot_matrix_angle_neg_call(&m0, trooper->yaw);
        hal_MtxTransformPoint(&m0, &g_trooper_forward, &cur);
        angle = math_acos_via_asin_complement(three_component_dot_product(&g_trooper_forward, &cur)) * 57.29578f;
        if (angle > 0.001f) {
            Vec3f v;
            Quatf q;
            Vec3f cross;
            Vec3f a;
            Vec3f b;
            f32 maxStep = trooper->turnRate * (dt * 30.0f);
            f32 yaw;
            f32 pitch;

            if (angle > maxStep) {
                angle = maxStep;
            }
            hal_VecCross(&v, &cur, &g_trooper_forward);
            hal_VecNormalize(&v);
            quat_from_unit_axis_angle(&q, &v, angle);
            quat_rotate_vector(&q, &cur, &target);
            v.x = target.x;
            v.y = 0.0f;
            v.z = target.z;
            yaw = math_acos_via_asin_complement(three_component_dot_product(&g_trooper_forward, &v) / (vec3_length(&g_trooper_forward) * vec3_length(&v))) * 57.29578f;
            a = g_trooper_forward;
            a.y = 0.0f;
            b = v;
            b.y = 0.0f;
            hal_VecCross(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            rot_matrix_angle_fill_b(&m0, -yaw);
            hal_MtxTransformPoint(&m0, &target, &v);
            v.x = 0.0f;
            trooper->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_trooper_forward, &v) / (vec3_length(&g_trooper_forward) * vec3_length(&v))) * 57.29578f;
            if (!(v.y <= 0.0f)) {
                pitch = -pitch;
            }
            trooper->pitch = pitch;
        }
    }
}
