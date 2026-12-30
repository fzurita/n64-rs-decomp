/* @rodata_f32 0x41200000=k_trooper_weapon_range 0x41700000=k_trooper_weapon_cone_deg */
#include "types.h"
#include "rs_types.h"

typedef struct {
    ObjFrame tf;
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
    f32 trackSpeed;
    s16 kind;
    s16 animFrame;
    s16 state;
} TrooperVars;

extern void hal_MtxTransformPoint(void *, void *, void *);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern s32 Trooper_GunCallback(void *);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_alt_cone(void *);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
static __inline__ void trooper_set_weapon_slot(TrooperVars *obj, f32 a, f32 b, f32 c, f32 d, void *fn, s32 e, f32 f, f32 g, f32 k) {
    ai_set_weapon_slot(F5_PTR_GET(obj->ai, void), a, b, c, d, fn, e, f, g, k);
}
extern void ai_update_weapon(void *, f32, f32, s32);
static __inline__ void trooper_update_weapon(TrooperVars *obj, f32 t, f32 x, s32 y) {
    ai_update_weapon(F5_PTR_GET(obj->ai, void), t, x, y);
}
extern u8 g_ExpansionPakPresent;

void Trooper_UpdateFollowLeader(TrooperVars *trooper, f32 dt) {
    ObjFrame saved;
    Mat3x4 mat;

    if (ai_has_valid_target(F5_PTR_GET(trooper->ai, void)) == 1) {
        saved = trooper->tf;
        sincos_rotate_buffer_apply(&mat, trooper->pitch);
        rot_matrix_angle_neg_call(&mat, trooper->yaw);
        hal_MtxTransformPoint(&mat, &saved.fwd, &trooper->tf.fwd);
        hal_MtxTransformPoint(&mat, &saved.up, &trooper->tf.up);
        if (ai_is_target_in_alt_cone(F5_PTR_GET(trooper->ai, void)) == 1) {
            if (g_ExpansionPakPresent != 0) {
                trooper->state = 3;
            } else if (ai_has_valid_target(F5_PTR_GET(trooper->ai, void)) == 1 && ai_is_target_in_alt_cone(F5_PTR_GET(trooper->ai, void)) == 1) {
                trooper_set_weapon_slot(trooper, 1.0f, 0.0f, 1.0f, 0.0f, (void *)&Trooper_GunCallback, 0, 10.0f, 15.0f, 0.0f);
                trooper_update_weapon(trooper, dt, 0.0f, 0);
            }
        }
        trooper->tf = saved;
    }
}
