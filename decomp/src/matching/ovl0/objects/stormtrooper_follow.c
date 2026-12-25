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
} Vec3_800d8c40;

typedef struct {
    Vec3_800d8c40 pos;
    Vec3_800d8c40 dir;
    Vec3_800d8c40 up;
    Vec3_800d8c40 right;
} Transform_800d8c40;

typedef struct {
    Transform_800d8c40 tf;
    u8 pad30[8];
    s32 unk38;
    u8 pad3C[0xC];
    f32 unk48;
    f32 unk4C;
    u8 pad50[0x14];
    s16 unk64;
} Obj_800d8c40;

typedef struct {
    f32 m[12];
} Mat34_800d8c40;

extern void hal_MtxTransformPoint(void *, void *, void *);
extern s32 rot_matrix_angle_neg_call(void *, f32);
extern s32 sincos_rotate_buffer_apply(void *, f32);
extern f32 Trooper_GunCallback();
extern u8 ai_has_valid_target(s32);
extern u8 ai_is_target_in_alt_cone(s32);
extern s32 ai_set_weapon_slot(s32, f32, f32, f32, f32, void *, s32, f32, f32, f32);
static __inline__ void call_4674(Obj_800d8c40 *obj, f32 a, f32 b, f32 c, f32 d, void *fn, s32 e, f32 f, f32 g, f32 k) {
    ai_set_weapon_slot(obj->unk38, a, b, c, d, fn, e, f, g, k);
}
extern s32 ai_update_weapon(s32, f32, f32, s32);
static __inline__ void call_4824(Obj_800d8c40 *obj, f32 t, f32 x, s32 y) {
    ai_update_weapon(obj->unk38, t, x, y);
}
extern u8 g_ExpansionPakPresent;

void Trooper_UpdateFollowLeader(Obj_800d8c40 *arg0, f32 arg1) {
    Transform_800d8c40 saved;
    Mat34_800d8c40 mat;

    if (ai_has_valid_target(arg0->unk38) == 1) {
        saved = arg0->tf;
        sincos_rotate_buffer_apply(&mat, arg0->unk4C);
        rot_matrix_angle_neg_call(&mat, arg0->unk48);
        hal_MtxTransformPoint(&mat, &saved.dir, &arg0->tf.dir);
        hal_MtxTransformPoint(&mat, &saved.up, &arg0->tf.up);
        if (ai_is_target_in_alt_cone(arg0->unk38) == 1) {
            if (g_ExpansionPakPresent != 0) {
                arg0->unk64 = 3;
            } else if (ai_has_valid_target(arg0->unk38) == 1 && ai_is_target_in_alt_cone(arg0->unk38) == 1) {
                call_4674(arg0, 1.0f, 0.0f, 1.0f, 0.0f, (void *)&Trooper_GunCallback, 0, 10.0f, 15.0f, 0.0f);
                call_4824(arg0, arg1, 0.0f, 0);
            }
        }
        arg0->tf = saved;
    }
}
