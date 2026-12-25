/* @rodata_f32 0x42652ee1=k_trooper_rad_to_deg_track,k_trooper_rad_to_deg_idle 0x3a83126f=k_trooper_aim_eps_track,k_trooper_aim_eps_idle 0x41f00000=k_trooper_turn_fps_track,k_trooper_turn_fps_idle */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d8e00;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat_800d8e00;

typedef struct {
    f32 m[12];
} Mat34_800d8e00;

typedef struct {
    u8 pad0[0x38];
    s32 ai;
    u8 pad3C[0xC];
    f32 yaw;
    f32 pitch;
    u8 pad50[0xC];
    f32 turnRate;
} Obj_800d8e00;

extern void hal_MtxTransformPoint(Mat34_800d8e00 *, Vec3_800d8e00 *, Vec3_800d8e00 *);
extern void hal_VecCross(Vec3_800d8e00 *, Vec3_800d8e00 *, Vec3_800d8e00 *);
extern void hal_MtxInverse(Mat34_800d8e00 *, Mat34_800d8e00 *);
extern void quat_rotate_vector(Quat_800d8e00 *, Vec3_800d8e00 *, Vec3_800d8e00 *);
extern f32 math_acos_via_asin_complement(f32);
extern s32 rot_matrix_angle_neg_call(Mat34_800d8e00 *, f32);
extern s32 sincos_rotate_buffer_apply(Mat34_800d8e00 *, f32);
extern void rot_matrix_angle_fill_b(Mat34_800d8e00 *, f32);
extern void quat_from_unit_axis_angle(Quat_800d8e00 *, Vec3_800d8e00 *, f32);
extern f32 vec3_length(Vec3_800d8e00 *);
extern f32 hal_VecNormalize(Vec3_800d8e00 *);
extern f32 hal_VecNormalizeTo(Vec3_800d8e00 *, Vec3_800d8e00 *);
extern f32 three_component_dot_product(Vec3_800d8e00 *, Vec3_800d8e00 *);
extern void pose_to_mtx34_scaled(Mat34_800d8e00 *, Obj_800d8e00 *, f32);
extern u8 ai_has_valid_target(s32);
extern u8 ai_is_target_in_cone(s32);
extern Vec3_800d8e00 *ai_get_target_pose(s32, Mat34_800d8e00 *);
extern Vec3_800d8e00 g_trooper_forward;

void Trooper_UpdateMove(Obj_800d8e00 *arg0, f32 arg1) {
    if (ai_has_valid_target(arg0->ai) == 1 && ai_is_target_in_cone(arg0->ai) == 1) {
        Mat34_800d8e00 m0;
        Mat34_800d8e00 m1;
        Vec3_800d8e00 target;
        Vec3_800d8e00 cur;
        Mat34_800d8e00 tgtFrame;
        Vec3_800d8e00 *tgtPos;
        f32 angle;

        tgtPos = ai_get_target_pose(arg0->ai, &tgtFrame);
        pose_to_mtx34_scaled(&m0, arg0, 1.0f);
        hal_MtxInverse(&m1, &m0);
        hal_MtxTransformPoint(&m1, tgtPos, &cur);
        hal_VecNormalizeTo(&target, &cur);
        sincos_rotate_buffer_apply(&m0, arg0->pitch);
        rot_matrix_angle_neg_call(&m0, arg0->yaw);
        hal_MtxTransformPoint(&m0, &g_trooper_forward, &cur);
        angle = math_acos_via_asin_complement(three_component_dot_product(&cur, &target)) * 57.29578f;
        if (angle > 0.001f) {
            struct { Vec3_800d8e00 s; f32 pad; } v_w;
            Quat_800d8e00 q;
            Vec3_800d8e00 cross;
            struct { Vec3_800d8e00 s; f32 pad; } a_w;
            struct { Vec3_800d8e00 s; f32 pad; } b_w;
            f32 maxStep = arg0->turnRate * (arg1 * 30.0f);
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
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_trooper_forward, &v_w.s) / (vec3_length(&g_trooper_forward) * vec3_length(&v_w.s))) * 57.29578f;
            if (!(v_w.s.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
        }
    } else {
        Mat34_800d8e00 m0;
        Vec3_800d8e00 target;
        Vec3_800d8e00 cur;
        f32 angle;

        sincos_rotate_buffer_apply(&m0, arg0->pitch);
        rot_matrix_angle_neg_call(&m0, arg0->yaw);
        hal_MtxTransformPoint(&m0, &g_trooper_forward, &cur);
        angle = math_acos_via_asin_complement(three_component_dot_product(&g_trooper_forward, &cur)) * 57.29578f;
        if (angle > 0.001f) {
            Vec3_800d8e00 v;
            Quat_800d8e00 q;
            Vec3_800d8e00 cross;
            Vec3_800d8e00 a;
            Vec3_800d8e00 b;
            f32 maxStep = arg0->turnRate * (arg1 * 30.0f);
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
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_trooper_forward, &v) / (vec3_length(&g_trooper_forward) * vec3_length(&v))) * 57.29578f;
            if (!(v.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
        }
    }
}
