/* @rodata_f32 0x41200000=k_trooper_weapon_range 0x41700000=k_trooper_weapon_cone_deg */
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
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f right;
} ObjBody;

typedef struct {
    ObjBody tf;
    u8 pad30[8];
    void *ai;
    u8 pad3C[0xC];
    f32 yaw;
    f32 pitch;
    u8 pad50[0x14];
    s16 state;
} TrooperVars;

typedef struct {
    f32 m[12];
} Mat34;

extern void hal_MtxTransformPoint(void *, void *, void *);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern s32 Trooper_GunCallback(void *);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_alt_cone(void *);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
static __inline__ void trooper_set_weapon_slot(TrooperVars *obj, f32 a, f32 b, f32 c, f32 d, void *fn, s32 e, f32 f, f32 g, f32 k) {
    ai_set_weapon_slot(obj->ai, a, b, c, d, fn, e, f, g, k);
}
extern void ai_update_weapon(void *, f32, f32, s32);
static __inline__ void trooper_update_weapon(TrooperVars *obj, f32 t, f32 x, s32 y) {
    ai_update_weapon(obj->ai, t, x, y);
}
extern u8 g_ExpansionPakPresent;

void Trooper_UpdateFollowLeader(TrooperVars *arg0, f32 arg1) {
    ObjBody saved;
    Mat34 mat;

    if (ai_has_valid_target(arg0->ai) == 1) {
        saved = arg0->tf;
        sincos_rotate_buffer_apply(&mat, arg0->pitch);
        rot_matrix_angle_neg_call(&mat, arg0->yaw);
        hal_MtxTransformPoint(&mat, &saved.dir, &arg0->tf.dir);
        hal_MtxTransformPoint(&mat, &saved.up, &arg0->tf.up);
        if (ai_is_target_in_alt_cone(arg0->ai) == 1) {
            if (g_ExpansionPakPresent != 0) {
                arg0->state = 3;
            } else if (ai_has_valid_target(arg0->ai) == 1 && ai_is_target_in_alt_cone(arg0->ai) == 1) {
                trooper_set_weapon_slot(arg0, 1.0f, 0.0f, 1.0f, 0.0f, (void *)&Trooper_GunCallback, 0, 10.0f, 15.0f, 0.0f);
                trooper_update_weapon(arg0, arg1, 0.0f, 0);
            }
        }
        arg0->tf = saved;
    }
}
