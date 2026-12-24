/* @rodata_f32 0x3dcccccd=ovl0_D_80096aa8 0x3f8ccccd=ovl0_D_80096aac 0x3f800000=ovl0_D_80096ab0 0x43340000=ovl0_D_80096ab4 */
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
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} ObjBody;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
} ObjVars;

typedef struct {
    u8 pad0[8];
    ObjVars *vars;
    s32 model;
    u8 pad10[4];
    u16 flags;
} GameObj;

extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern u16 func_800362c4(s32 *);
extern u16 func_80036ff8(u16, s32 *);
extern GameObj *func_8003750c(u16);
extern void func_8005f6bc(s32, Vec3f *);
extern u16 ovl0_D_800fb464[];
extern u16 D_8012a130[];

u16 ovl0_func_800a7a58(ObjBody *arg0, Vec3f *arg1, u16 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6) {
    Vec3f dir;
    Vec3f lead_pos;
    Vec3f target_pos;
    Vec3f origin;
    s32 iter;
    f32 back;
    f32 best_score;
    u16 best_id;
    s32 i;

    back = arg3 * 0.1f;
    origin.x = arg0->pos.x - arg0->fwd.x * back;
    origin.y = arg0->pos.y - arg0->fwd.y * back;
    origin.z = arg0->pos.z - arg0->fwd.z * back;
    best_id = 0xFFFF;
    arg3 *= 1.1f;

    for (i = 0; ovl0_D_800fb464[i] != 0xFFFF; i++) {
        u16 id;
        for (id = func_80036ff8(D_8012a130[ovl0_D_800fb464[i]], &iter); id != 0xFFFF; id = func_800362c4(&iter)) {
            GameObj *obj = func_8003750c(id);
            if (!(obj->flags & 0x100)) {
                f32 dist;
                if (obj->model != 0) {
                    func_8005f6bc(obj->model, &target_pos);
                } else {
                    target_pos = obj->vars->pos;
                }
                dir.x = target_pos.x - origin.x;
                dir.y = target_pos.y - origin.y;
                dir.z = target_pos.z - origin.z;
                dist = func_800188a4(&dir);
                if (dist < arg3 && dist > back) {
                    f32 dot;
                    dir.x /= dist;
                    dir.y /= dist;
                    dir.z /= dist;
                    if (arg5 != 0.0f) {
                        f32 t = dist / arg5;
                        lead_pos.x = target_pos.x + obj->vars->vel.x * t;
                        lead_pos.y = target_pos.y + obj->vars->vel.y * t;
                        lead_pos.z = target_pos.z + obj->vars->vel.z * t;
                        dir.x = lead_pos.x - origin.x;
                        dir.y = lead_pos.y - origin.y;
                        dir.z = lead_pos.z - origin.z;
                        func_800188d0(&dir);
                    } else {
                        lead_pos = target_pos;
                    }
                    dot = func_80018960(&dir, &arg0->fwd);
                    if (dot > arg4) {
                        switch (arg6) {
                        case 1:
                            if (func_80018960(&arg0->up, &dir) > 0.0f) {
                                continue;
                            }
                            break;
                        case 2:
                            if (func_80018960(&arg0->up, &dir) < 0.0f) {
                                continue;
                            }
                            break;
                        }
                        if (id == arg2) {
                            *arg1 = lead_pos;
                            return id;
                        }
                        dist *= ((1.0f - dot) * 180.0f + 1.0f);
                        if (best_id == 0xFFFF || !(best_score < dist)) {
                            best_id = id;
                            best_score = dist;
                            *arg1 = lead_pos;
                        }
                    }
                }
            }
        }
    }
    return best_id;
}
