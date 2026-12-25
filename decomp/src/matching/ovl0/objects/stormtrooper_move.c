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
} Vec3f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quatf;

typedef struct {
    f32 m[12];
} Mat34f;

typedef struct {
    u8 pad0[0x38];
    void *ai;
    u8 pad3C[0xC];
    f32 yaw;
    f32 pitch;
    u8 pad50[0xC];
    f32 turnRate;
} TrooperObj;

extern void hal_MtxTransformPoint(Mat34f *, Vec3f *, Vec3f *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat34f *, Mat34f *);
extern void quat_rotate_vector(Quatf *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void rot_matrix_angle_fill_b(Mat34f *, f32);
extern void quat_from_unit_axis_angle(Quatf *, Vec3f *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void pose_to_mtx34_scaled(Mat34f *, TrooperObj *, f32);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_cone(void *);
extern void * ai_get_target_pose(void *, void *);
extern Vec3f g_trooper_forward;

void Trooper_UpdateMove(TrooperObj *arg0, f32 arg1) {
    if (ai_has_valid_target(arg0->ai) == 1 && ai_is_target_in_cone(arg0->ai) == 1) {
        Mat34f m0;
        Mat34f m1;
        Vec3f target;
        Vec3f cur;
        Mat34f tgtFrame;
        Vec3f *tgtPos;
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
            struct { Vec3f s; f32 pad; } v_w;
            Quatf q;
            Vec3f cross;
            struct { Vec3f s; f32 pad; } a_w;
            struct { Vec3f s; f32 pad; } b_w;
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
        Mat34f m0;
        Vec3f target;
        Vec3f cur;
        f32 angle;

        sincos_rotate_buffer_apply(&m0, arg0->pitch);
        rot_matrix_angle_neg_call(&m0, arg0->yaw);
        hal_MtxTransformPoint(&m0, &g_trooper_forward, &cur);
        angle = math_acos_via_asin_complement(three_component_dot_product(&g_trooper_forward, &cur)) * 57.29578f;
        if (angle > 0.001f) {
            Vec3f v;
            Quatf q;
            Vec3f cross;
            Vec3f a;
            Vec3f b;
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
