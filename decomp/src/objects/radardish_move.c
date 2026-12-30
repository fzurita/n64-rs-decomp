/* @rodata_f32 0x42652ee1=k_radardish_rad_to_deg_aim,k_radardish_rad_to_deg_euler 0x3a83126f=k_radardish_aim_angle_eps 0x41200000=k_radardish_snd_angle_thresh 0x3dcccccd=k_radardish_snd_min_dist 0x41f00000=k_radardish_turn_fps_track,k_radardish_turn_fps_idle 0x41c00000=k_radardish_pitch_max_deg 0xc2480000=k_radardish_pitch_min_deg 0x43b40000=k_radardish_yaw_wrap_deg */
#include "types.h"
#include "rs_types.h"

typedef struct {
    f32 q[4];
} Quat;

typedef struct {
    ObjFrame frame;
    F5_PTR_CELL(ModelInst) model;
    F5_PTR_CELL(void) cfg;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(ModelNode) part1;
    F5_PTR_CELL(ModelNode) part2;
    F5_PTR_CELL(ModelNodeInfo) part1_def;
    F5_PTR_CELL(ModelNodeInfo) part2_def;
    f32 bound_r;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 pivot_y;
    f32 turn_rate;
    u16 g0;
    u16 g1;
    u16 g2;
    u16 g3;
    s32 sndEmitter[0x11];
    u8 snd_active;
} TurretObj;

extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 float_fmod_wrap(f32, f32);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void sincos_rotate_buffer_apply(Mat3x4 *, f32);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void pose_to_mtx34_scaled(Mat3x4 *, TurretObj *, f32);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_cone(void *);
extern void * ai_get_target_pose(void *, void *);
extern Vec3f g_radardish_back_vec;

void RadarDish_UpdateMove(TurretObj *dish, f32 dt) {
    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Vec3f axis;
    Quat q;
    Vec3f cross;
    Vec3f a;
    Vec3f b;
    Vec3f *target;
    f32 ang;
    f32 max_ang;
    f32 yaw;
    f32 pitch;

    if (ai_has_valid_target(F5_PTR_GET(dish->ai, void)) == 1 && ai_is_target_in_cone(F5_PTR_GET(dish->ai, void)) == 1) {
        target = ai_get_target_pose(F5_PTR_GET(dish->ai, void), 0);
        pose_to_mtx34_scaled(&mat, dish, 1.0f);
        hal_MtxInverse(&inv, &mat);
        hal_MtxTransformPoint(&inv, target, &cur);
        cur.y -= dish->pivot_y;
        hal_VecNormalizeTo(&dir, &cur);
        sincos_rotate_buffer_apply(&mat, dish->pitch);
        rot_matrix_angle_neg_call(&mat, dish->yaw);
        hal_MtxTransformPoint(&mat, &g_radardish_back_vec, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            if (ang > 10.0f && dish->snd_active == 0) {
                dish->snd_active = 1;
                sndAddEmitterEx(dish->sndEmitter, &dish->frame.pos, &dish->frame.vel, 8.0f, 0.1f, 7, 0x4A, 1, 0x64, 0x28);
            }
            max_ang = dish->turn_rate * (dt * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&axis, &cur, &dir);
            hal_VecNormalize(&axis);
            quat_from_unit_axis_angle(&q, &axis, ang);
            quat_rotate_vector(&q, &cur, &dir);
            axis.x = dir.x;
            axis.y = 0.0f;
            axis.z = dir.z;
            yaw = math_acos_via_asin_complement(three_component_dot_product(&g_radardish_back_vec, &axis) / (vec3_length(&g_radardish_back_vec) * vec3_length(&axis))) * 57.29578f;
            a = g_radardish_back_vec;
            a.y = 0.0f;
            b = axis;
            b.y = 0.0f;
            hal_VecCross(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &dir, &axis);
            axis.x = 0.0f;
            dish->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_radardish_back_vec, &axis) / (vec3_length(&g_radardish_back_vec) * vec3_length(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            dish->pitch = -pitch;
            if (dish->pitch > 24.0f) {
                dish->pitch = 24.0f;
            } else if (dish->pitch < -50.0f) {
                dish->pitch = -50.0f;
            }
        } else {
            if (dish->snd_active == 1) {
                dish->snd_active = 0;
                _sndRemoveEmitter(dish->sndEmitter);
            }
        }
    } else {
        dish->yaw = float_fmod_wrap(dish->yaw + dish->turn_rate * (dt * 30.0f), 360.0f);
    }
}
