#ifndef RS_MATH_API_H
#define RS_MATH_API_H

/* Vector, matrix, quaternion, Euler, and frustum math prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern void Camera_SplineLookAt(void *, void *, void *, void *, f32);
extern void Camera_SplineLookAtEx(void *, void *, Vec3f *, Vec3f *, f32, f32, f32);
extern void Euler_Lerp(f32 *, f32 *, f32, f32 *);
extern void Frame_GetEuler(Vec3f *, Vec3f *);
extern u8 Frustum_TestBox(void *, void *, void *, void *, s32, s32);
extern void Mtx_FromPosEuler(void *, void *, void *);
extern void Mtx_SetEulerRot(void *, f32, f32, f32);
extern void Spline_EvalOffset(void *, Vec3f *, Vec3f *);
extern void Vec3_Lerp(void *, void *, void *, f32);
extern void Vec_AddScaled(void *, void *, f32, Vec3f *);
extern void Vec_SafeNormalize(Vec3f *);
extern void Vec_Scale(Vec3f *, f32, Vec3f *);
extern void basis_orthonormalize(void *);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void *dir_name_entry_walk(void *, void *);
extern void drive_trig_pair_step(void *, Vec3f *, f32);
extern f32 float_fmod_wrap(f32, f32);
extern u8 frustum_sphere_test(void *, void *, void *, f32, void *);
extern void hal_MtxIdentity(void *);
extern void hal_MtxInverse(void *, void *);
extern void hal_MtxSetRotZ(void *, f32);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern void hal_QuatMul(void *, void *, void *);
extern f32 hal_VecCross2D(Vec3f *, Vec3f *);
extern f32 hal_VecNormalize(void *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern void hob_node_tree_emit_meshes(void *, void *);
extern void hob_node_tree_set_flags(void *, s32, s32);
extern f32 math_acos_via_asin_complement(f32);
extern f32 math_ease_in_out_quad(f32);
extern f32 math_scalar_util(f32);
extern f32 math_scalar_util_1(f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void matrix_scatter_copy_orthonormalize(void *, void *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void mtx33_from_euler_deg(void *, f32, f32, f32);
extern void mtx43_decompose_pos_euler(void *, Vec3f *, void *);
extern void *name_table_entry_walk(void *, void *);
extern void pose_orthonormalize_clamp(void *);
extern void pose_set_euler(void *, f32, f32, f32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void pose_to_mtx34_vec_scale(void *, void *, Vec3f *);
extern void quat_from_cardinal_axis_angle(void *, u8, f32);
extern void quat_from_unit_axis_angle(void *, Vec3f *, f32);
extern void quat_rotate_vector(void *, void *, void *);
extern void quat_slerp_step(void *, void *, f32, void *);
extern void quat_to_matrix_convert(void *, Mat3x4 *);
extern void quat_to_matrix_convert_b(void *, void *);
extern void *record_name_field_copy(void *, void *, s32);
extern void rot_matrix_angle_fill(void *, f32);
extern void rot_matrix_angle_fill_b(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern s32 string_compare_max_len_bound(void *, void *, s32);
extern s32 string_compare_strlen_bound(void *, void *);
extern f32 three_component_dot_product(void *, void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern f32 vec3_length(void *);

#endif /* RS_MATH_API_H */
