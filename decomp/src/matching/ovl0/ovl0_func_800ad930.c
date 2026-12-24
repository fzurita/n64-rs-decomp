/* @rodata_f32 0x42652ee0=ovl0_D_80096f9c */
/* @rodata_f32 0x3f4ccccd=ovl0_D_80096fa0 */
/* @rodata_f32 0x41480000=ovl0_D_80096fa4 */
/* @rodata_f32 0x3e4ccccd=ovl0_D_80096fa8 */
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
    s32 craft_idx;
    s32 pad4;
    u16 target_id;
    u16 padA;
    Vec3f target_pos;
} LaserArg;

typedef struct {
    s32 model;
    u8 pad4[0x24];
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    u8 padB8[0x16C - 0xB8];
    f32 speed;
    u8 pad170[0x2A0 - 0x170];
} CraftSlot;

typedef struct {
    u8 pad0[4];
    u16 mode;
} CamMode;

typedef struct {
    s32 pad0;
    CamMode *cam;
    u8 pad8[0x13C];
} PlayerView;

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern s32 func_80055c10(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern u8 ovl0_func_800b8a04(Mat3x4 *, Vec3f *, CraftSlot *);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80096f94;
extern s32 ovl0_D_80096f98;
extern s32 ovl0_D_800fb5a0;
extern Vec3f ovl0_D_800fb5b4[];
extern CraftSlot D_8012898c[];
extern PlayerView D_801298e8[];

void ovl0_func_800ad930(LaserArg *arg0, s32 arg1) {
    Mat3x4 mat;
    Vec3f dir;
    Vec3f axis;
    Quat rot;
    CraftSlot *c = &D_8012898c[arg0->craft_idx];
    f32 ang;

    if ((arg1 & 2) != 0) {
        func_8004fbc4(c->model, &ovl0_D_80096f94, arg1 & 1, &mat, 0, 0);
    } else {
        func_8004fbc4(c->model, &ovl0_D_80096f98, arg1 & 1, &mat, 0, 0);
    }
    if (D_801298e8[arg0->craft_idx].cam->mode == 3) {
        ovl0_func_800b8a04(&mat, &ovl0_D_800fb5b4[arg1 & 3], c);
        if (arg0->target_id != 0xFFFF) {
            dir.x = arg0->target_pos.x - mat.pos.x;
            dir.y = arg0->target_pos.y - mat.pos.y;
            dir.z = arg0->target_pos.z - mat.pos.z;
            func_800188d0(&dir);
            ang = func_80017de4(func_80018960(&mat.fwd, &dir)) * 57.295776f;
            func_80013f98(&axis, &mat.fwd, &dir);
            func_800183d4(&rot, &axis, ang * 0.8f);
            dir = mat.fwd;
            func_8001721c(&rot, &dir, &mat.fwd);
            dir = mat.up;
            func_8001721c(&rot, &dir, &mat.up);
        }
    }
    func_80055c10(2, c->obj_id, &mat, &ovl0_D_800fb5a0, 1, 12.5f, c->speed);
    func_800864bc(NULL, &mat, &c->vel, 15.0f, 0.2f, 0, 10, 110, 60);
}
