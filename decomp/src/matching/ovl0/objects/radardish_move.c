/* @rodata_f32 0x42652ee1=k_radardish_rad_to_deg_aim,k_radardish_rad_to_deg_euler 0x3a83126f=k_radardish_aim_angle_eps 0x41200000=k_radardish_snd_angle_thresh 0x3dcccccd=k_radardish_snd_min_dist 0x41f00000=k_radardish_turn_fps_track,k_radardish_turn_fps_idle 0x41c00000=k_radardish_pitch_max_deg 0xc2480000=k_radardish_pitch_min_deg 0x43b40000=k_radardish_yaw_wrap_deg */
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
    f32 m[12];
} Mat3x4;

typedef struct {
    f32 q[4];
} Quat;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    void *ai;
    u8 pad3C[0x18];
    f32 yaw;
    f32 pitch;
    f32 pivot_y;
    f32 turn_rate;
    u8 pad64[8];
    s32 snd_handle;
    u8 pad70[0x40];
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

void RadarDish_UpdateMove(TurretObj *arg0, f32 arg1) {
    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Vec3f tmp;
    Quat q;
    Vec3f cross;
    Vec3f a;
    Vec3f b;
    Vec3f *target;
    f32 ang;
    f32 max_ang;
    f32 yaw;
    f32 pitch;

    if (ai_has_valid_target(arg0->ai) == 1 && ai_is_target_in_cone(arg0->ai) == 1) {
        target = ai_get_target_pose(arg0->ai, 0);
        pose_to_mtx34_scaled(&mat, arg0, 1.0f);
        hal_MtxInverse(&inv, &mat);
        hal_MtxTransformPoint(&inv, target, &cur);
        cur.y -= arg0->pivot_y;
        hal_VecNormalizeTo(&dir, &cur);
        sincos_rotate_buffer_apply(&mat, arg0->pitch);
        rot_matrix_angle_neg_call(&mat, arg0->yaw);
        hal_MtxTransformPoint(&mat, &g_radardish_back_vec, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            if (ang > 10.0f && arg0->snd_active == 0) {
                arg0->snd_active = 1;
                sndAddEmitterEx(&arg0->snd_handle, &arg0->pos, &arg0->vel, 8.0f, 0.1f, 7, 0x4A, 1, 0x64, 0x28);
            }
            max_ang = arg0->turn_rate * (arg1 * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&tmp, &cur, &dir);
            hal_VecNormalize(&tmp);
            quat_from_unit_axis_angle(&q, &tmp, ang);
            quat_rotate_vector(&q, &cur, &dir);
            tmp.x = dir.x;
            tmp.y = 0.0f;
            tmp.z = dir.z;
            yaw = math_acos_via_asin_complement(three_component_dot_product(&g_radardish_back_vec, &tmp) / (vec3_length(&g_radardish_back_vec) * vec3_length(&tmp))) * 57.29578f;
            a = g_radardish_back_vec;
            a.y = 0.0f;
            b = tmp;
            b.y = 0.0f;
            hal_VecCross(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &dir, &tmp);
            tmp.x = 0.0f;
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_radardish_back_vec, &tmp) / (vec3_length(&g_radardish_back_vec) * vec3_length(&tmp))) * 57.29578f;
            if (!(tmp.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = -pitch;
            if (arg0->pitch > 24.0f) {
                arg0->pitch = 24.0f;
            } else if (arg0->pitch < -50.0f) {
                arg0->pitch = -50.0f;
            }
        } else {
            if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                _sndRemoveEmitter(&arg0->snd_handle);
            }
        }
    } else {
        arg0->yaw = float_fmod_wrap(arg0->yaw + arg0->turn_rate * (arg1 * 30.0f), 360.0f);
    }
}
