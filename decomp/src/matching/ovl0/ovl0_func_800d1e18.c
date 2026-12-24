/* @rodata_f32 0x3e99999a=ovl0_D_800991c8 */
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
} Vec3_800d1e18;

typedef struct {
    Vec3_800d1e18 pos;
    Vec3_800d1e18 dir;
    Vec3_800d1e18 up;
    Vec3_800d1e18 vel;
} Body_800d1e18;

typedef struct {
    u8 pad0[0xF4];
    f32 unkF4;
} Sub_800d1e18;

typedef struct {
    u8 pad0[0x10];
    s32 unk10[2];
} AiSub_800d1e18;

typedef struct {
    u8 pad0[0x1A8];
    AiSub_800d1e18 *unk1A8;
} Ai_800d1e18;

typedef struct {
    Body_800d1e18 body;
    s32 unk30;
    Sub_800d1e18 *unk34;
    Ai_800d1e18 *unk38;
    u8 pad3C[0x76];
    u8 unkB2;
} ObjData_800d1e18;

typedef struct {
    u8 pad0[4];
    ObjData_800d1e18 *data;
} Obj_800d1e18;

typedef struct {
    Vec3_800d1e18 unk0[3];
    f32 unk24[3];
} Cfg_800d1e18;

extern s32 func_8004fbc4(s32, void *, s32, Body_800d1e18 *, Body_800d1e18 *, s32);
extern void ovl0_func_800e2a60(Ai_800d1e18 *, Body_800d1e18 *, f32, f32);
extern u8 ovl0_func_800e3340(Ai_800d1e18 *, Body_800d1e18 *, s32, f32 *);
extern u16 ovl0_func_800e4ab8(Ai_800d1e18 *, s32, Body_800d1e18 *, Vec3_800d1e18 *, s32, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800991a0;
extern s32 ovl0_D_800991a8;
extern Cfg_800d1e18 ovl0_D_800fc790[];
extern s32 D_801288b4;

s32 ovl0_func_800d1e18(Obj_800d1e18 *arg0, s32 arg1, s32 arg2) {
    Body_800d1e18 b0;
    Body_800d1e18 b1;
    Body_800d1e18 b2;
    Vec3_800d1e18 savedDir;
    f32 dist0;
    f32 dist1;
    ObjData_800d1e18 *s3 = arg0->data;
    AiSub_800d1e18 *s6 = s3->unk38->unk1A8;
    f32 lead;
    u8 canFire;

    func_8004fbc4(s3->unk30, arg2 == 0 ? &ovl0_D_800991a0 : &ovl0_D_800991a8, 0, &b0, &b2, 0);
    func_8004fbc4(s3->unk30, arg2 == 0 ? &ovl0_D_800991a0 : &ovl0_D_800991a8, 1, &b1, &b2, 1);
    lead = ((Sub_800d1e18 *)((u32)(D_801288b4 * 4) + (u32)s3->unk34))->unkF4;
    if (lead != 0.0f) {
        ovl0_func_800e2a60(s3->unk38, &b0, ovl0_D_800fc790[s3->unkB2].unk24[arg2], lead);
        ovl0_func_800e2a60(s3->unk38, &b1, ovl0_D_800fc790[s3->unkB2].unk24[arg2], lead);
    }
    canFire = 0;
    if (arg2 == 0) {
        if (ovl0_func_800e3340(s3->unk38, &b0, 0, &dist0) == 1) {
            canFire = ovl0_func_800e3340(s3->unk38, &b1, 0, &dist1) == 1;
        }
    } else {
        savedDir = s3->body.dir;
        s3->body.dir.x = -s3->body.dir.x;
        s3->body.dir.y = -s3->body.dir.y;
        s3->body.dir.z = -s3->body.dir.z;
        if (ovl0_func_800e3340(s3->unk38, &b0, 1, &dist0) == 1) {
            canFire = ovl0_func_800e3340(s3->unk38, &b1, 1, &dist1) == 1;
        }
        s3->body.dir = savedDir;
    }
    if (canFire == 1) {
        s6->unk10[arg2] = 0;
        ovl0_func_800e4ab8(s3->unk38, 2, &b0, &ovl0_D_800fc790[s3->unkB2].unk0[arg2], 0,
                           ovl0_D_800fc790[s3->unkB2].unk24[arg2], dist0);
        ovl0_func_800e4ab8(s3->unk38, 2, &b1, &ovl0_D_800fc790[s3->unkB2].unk0[arg2], 0,
                           ovl0_D_800fc790[s3->unkB2].unk24[arg2], dist1);
        func_800864bc(0, s3, &s3->body.vel, 15.0f, 0.3f, 0, 0xC, 0x6E, 0x28);
    }
    return 0;
}
