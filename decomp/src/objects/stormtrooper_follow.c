/* @rodata_f32 0x41200000=k_trooper_weapon_range 0x41700000=k_trooper_weapon_cone_deg */
#include "types.h"
#include "rs_types.h"
#include "rs_libc.h"
#include "rs_math_api.h"
#include "rs_ai.h"
#include "rs_globals.h"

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

extern s32 Trooper_GunCallback(void *);
static __inline__ void trooper_set_weapon_slot(TrooperVars *obj, f32 a, f32 b, f32 c, f32 d, void *fn, s32 e, f32 f, f32 g, f32 k) {
    ai_set_weapon_slot(F5_PTR_GET(obj->ai, void), a, b, c, d, fn, e, f, g, k);
}
static __inline__ void trooper_update_weapon(TrooperVars *obj, f32 t, f32 x, s32 y) {
    ai_update_weapon(F5_PTR_GET(obj->ai, void), t, x, y);
}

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
