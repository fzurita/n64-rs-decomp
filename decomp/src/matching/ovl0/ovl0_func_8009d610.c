/* @rodata_f32 0x42652ee0=ovl0_D_8009630c,ovl0_D_80096318 0x3f19999a=ovl0_D_80096310,ovl0_D_8009631c 0x41480000=ovl0_D_80096314,ovl0_D_80096320 0x3f000000=ovl0_D_80096324 0x3e4ccccd=ovl0_D_80096328 */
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
} Mat3x4;

typedef struct {
    f32 q[4];
} Quat;

typedef struct {
    u8 pad0[0x10C];
    u16 aim_id;
    u16 pad10E;
    Vec3f aim_pos;
} SpeederVars;

typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    s32 player;
    u8 padBC[0x16C - 0xBC];
    f32 damage_scale;
} CraftSlot;

typedef struct {
    u32 pad0;
    u16 mode;
} CamMode;

typedef struct {
    u32 pad0;
    CamMode *cam;
    u8 pad8[0x144 - 8];
} PlayerView;

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, Mat3x4 *, s32);
extern s32 func_80055c10(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u8 ovl0_func_800b8a04(Mat3x4 *, Vec3f *, CraftSlot *);

extern s32 ovl0_D_80096308;
extern s32 ovl0_D_800fb230;
extern Vec3f ovl0_D_800fb244[];
extern PlayerView D_801298e8[];

static __inline__ void speeder_aim_dir(SpeederVars *vars, Mat3x4 *shot) {
    if (vars->aim_id != 0xFFFF) {
        Vec3f dir;
        Vec3f axis;
        Quat rot;
        f32 ang;
        dir.x = vars->aim_pos.x - shot->pos.x;
        dir.y = vars->aim_pos.y - shot->pos.y;
        dir.z = vars->aim_pos.z - shot->pos.z;
        func_800188d0(&dir);
        ang = func_80017de4(func_80018960(&shot->fwd, &dir)) * 57.295776f;
        func_80013f98(&axis, &shot->fwd, &dir);
        func_800183d4(&rot, &axis, ang * 0.6f);
        dir = shot->fwd;
        func_8001721c(&rot, &dir, &shot->fwd);
        dir = shot->up;
        func_8001721c(&rot, &dir, &shot->up);
    }
}

void ovl0_func_8009d610(SpeederVars *arg0, CraftSlot *arg1) {
    Mat3x4 shot;
    Mat3x4 mtx;
    Vec3f mid;

    if (D_801298e8[arg1->player].cam->mode == 3) {
        func_8004fbc4(arg1->model, &ovl0_D_80096308, 0, &shot, &mtx, 0);
        ovl0_func_800b8a04(&shot, &ovl0_D_800fb244[0], arg1);
        speeder_aim_dir(arg0, &shot);
        func_80055c10(0, arg1->obj_id, &shot, &ovl0_D_800fb230, 1, 12.5f, arg1->damage_scale);
        mid = shot.pos;
        func_8004fbc4(arg1->model, &ovl0_D_80096308, 1, &shot, &mtx, 1);
        ovl0_func_800b8a04(&shot, &ovl0_D_800fb244[1], arg1);
        speeder_aim_dir(arg0, &shot);
        func_80055c10(0, arg1->obj_id, &shot, &ovl0_D_800fb230, 1, 12.5f, arg1->damage_scale);
    } else {
        func_8004fbc4(arg1->model, &ovl0_D_80096308, 0, &shot, &mtx, 0);
        func_80055c10(0, arg1->obj_id, &shot, &ovl0_D_800fb230, 1, 12.5f, arg1->damage_scale);
        mid = shot.pos;
        func_8004fbc4(arg1->model, &ovl0_D_80096308, 1, &shot, &mtx, 1);
        func_80055c10(0, arg1->obj_id, &shot, &ovl0_D_800fb230, 1, 12.5f, arg1->damage_scale);
    }
    mid.x = (shot.pos.x + mid.x) * 0.5f;
    mid.y = (shot.pos.y + mid.y) * 0.5f;
    mid.z = (shot.pos.z + mid.z) * 0.5f;
    func_800864bc(NULL, &mid, &arg1->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
}
