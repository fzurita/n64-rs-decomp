/* @rodata_f32 0x41000000=ovl2_D_80096258 0x40200000=ovl2_D_8009625c 0x3e800000=ovl2_D_80096260 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u32 d[3];
} CsKey;

typedef struct {
    s32 pos[3];
    s32 axis[3];
    s32 angle;
    s32 fov;
} CsCamera;

typedef struct {
    u8 pad0[0x1318];
    CsCamera cameras[0x94];
    u8 pad2598[0x14];
    CsKey keys[1];
} CsScript;

typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
} CsCamObj;

extern void func_8001700c(void *, void *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_800180f0(void *, f32, f32, f32);
extern void func_800183d4(void *, Vec3 *, f32);
extern void func_80018768(void *, void *);
extern void ovl2_func_800978d4(CsKey *, f32 *, f32, f32, s32);
extern void ovl2_func_800a0144(Vec3 *, void *);

extern Vec3 ovl2_D_800a1920;
extern u16 ovl2_D_800a1994;
extern u16 ovl2_D_800a1996;
extern CsCamObj ovl2_D_800a28f0;
extern CsCamObj *D_801298ec;

Vec3 *ovl2_func_800983b4(u8 *arg0, CsScript *arg1, u8 arg2, void *arg3, f32 arg4) {
    Vec3 target;
    f32 rotMtx[4];
    f32 bank;
    f32 aspect;
    CsCamera *cam;

    ovl2_func_800978d4(&arg1->keys[arg1->cameras[arg2].fov], (f32 *)(arg0 + 0x20), arg4, 8.0f, 1);
    ovl2_func_800978d4(&arg1->keys[arg1->cameras[arg2].pos[0]], &ovl2_D_800a1920.x, arg4, 8.0f, 0);
    ovl2_func_800978d4(&arg1->keys[arg1->cameras[arg2].pos[1]], &ovl2_D_800a1920.y, arg4, 8.0f, 0);
    ovl2_func_800978d4(&arg1->keys[arg1->cameras[arg2].pos[2]], &ovl2_D_800a1920.z, arg4, 8.0f, 0);
    ovl2_func_800978d4(&arg1->keys[arg1->cameras[arg2].angle], &bank, arg4, 2.5f, 1);
    ovl2_func_800978d4(&arg1->keys[arg1->cameras[arg2].axis[0]], &target.x, arg4, 2.5f, 1);
    ovl2_func_800978d4(&arg1->keys[arg1->cameras[arg2].axis[1]], &target.y, arg4, 2.5f, 1);
    ovl2_func_800978d4(&arg1->keys[arg1->cameras[arg2].axis[2]], &target.z, arg4, 2.5f, 1);
    aspect = (f32)ovl2_D_800a1994 / (f32)ovl2_D_800a1996;
    ovl2_D_800a1920.x *= 0.25f;
    ovl2_D_800a1920.y *= 0.25f;
    ovl2_D_800a1920.z *= 0.25f;
    func_800180f0(arg3, aspect, aspect, 1.0f);
    func_800183d4(rotMtx, &target, bank);
    func_80018768(arg3, rotMtx);
    func_80017e4c(arg3, ovl2_D_800a1920.x, ovl2_D_800a1920.y, ovl2_D_800a1920.z);
    D_801298ec = &ovl2_D_800a28f0;
    ovl2_D_800a28f0.pos = ovl2_D_800a1920;
    func_8001700c(arg0 + 0x2C, arg3);
    ovl2_func_800a0144(&ovl2_D_800a1920, rotMtx);
    return &ovl2_D_800a1920;
}
