/* @rodata_f32 0x40800000=ovl0_D_8009a644,ovl0_D_8009a648,ovl0_D_8009a658,ovl0_D_8009a684 0x41200000=ovl0_D_8009a64c,ovl0_D_8009a688 0x3e4ccccd=ovl0_D_8009a650,ovl0_D_8009a654,ovl0_D_8009a660,ovl0_D_8009a664,ovl0_D_8009a668,ovl0_D_8009a66c,ovl0_D_8009a68c 0x40000000=ovl0_D_8009a65c 0x3f800000=ovl0_D_8009a670 0x40400000=ovl0_D_8009a674 0x3e800000=ovl0_D_8009a678 0x40a00000=ovl0_D_8009a67c 0x3dcccccd=ovl0_D_8009a680 */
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
    f32 x, y, z;
} Vec3_800f00cc;

typedef struct {
    Vec3_800f00cc pos;
    Vec3_800f00cc fwd;
    Vec3_800f00cc up;
    Vec3_800f00cc vel;
} ObjBody_800f00cc;

typedef struct {
    f32 m[12];
} Mat_800f00cc;

typedef struct {
    u16 kind;
    u16 target;
    s32 steerInterval;
    f32 maxActiveTime;
    f32 maxSpeed;
    f32 turnRate;
    u8 mode;
    u8 pad15[0x0B];
} HomingMsg_800f00cc;

typedef struct {
    u8 pad0[4];
    u8 upgraded;
    u8 pad5[0x20C];
    u8 quickShot;
    u8 pad212[0x1A];
    f32 charge;
    u8 pad230[0x48];
} SecSlot_800f00cc;

typedef struct {
    u8 pad0[4];
    u16 mode;
} Cam_800f00cc;

typedef struct {
    u8 pad0[4];
    Cam_800f00cc *cam;
    u8 pad8[0x13C];
} Viewport_800f00cc;

typedef struct {
    u8 pad0[4];
    u8 craft[0xB4];
    u16 craftType;
    u16 objId;
    s32 player;
} PlayerRec_800f00cc;

extern void func_80035cac(u16, s32, HomingMsg_800f00cc *);
extern void func_8004fbc4(void *, char *, s32, ObjBody_800f00cc *, Mat_800f00cc *, s32);
extern void func_800513b0(Mat_800f00cc *, ObjBody_800f00cc *, f32);
extern s32 func_80055c10(s32, u16, ObjBody_800f00cc *, Vec3_800f00cc *, s32, f32, f32);
extern void func_800864bc(s32, ObjBody_800f00cc *, Vec3_800f00cc *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800b8a04(ObjBody_800f00cc *, Vec3_800f00cc *, void *);

extern char ovl0_D_8009a614[];
extern char ovl0_D_8009a61c[];
extern f32 ovl0_D_800fd03c[];
extern f32 ovl0_D_800fd044[];
extern f32 ovl0_D_800fd04c[];
extern f32 ovl0_D_800fd054[];
extern f32 ovl0_D_800fd05c[];
extern f32 ovl0_D_800fd064[];
extern f32 ovl0_D_800fd06c[];
extern f32 ovl0_D_800fd074[];
extern f32 ovl0_D_800fd07c[];
extern f32 ovl0_D_800fd084[];
extern f32 ovl0_D_800fd08c[];
extern f32 ovl0_D_800fd094[];
extern f32 ovl0_D_800fd09c[];
extern Vec3_800f00cc ovl0_D_800fd0b0;
extern Vec3_800f00cc ovl0_D_800fd0bc;
extern SecSlot_800f00cc ovl0_D_800fe620[];
extern PlayerRec_800f00cc D_80128988;
extern Viewport_800f00cc D_801298e8[];

void ovl0_func_800f00cc(u8 arg0, u16 arg1, ObjBody_800f00cc *arg2, void *arg3, s32 arg4, s32 arg5, u16 arg6) {
    ObjBody_800f00cc shot;
    Mat_800f00cc locMtx;
    Mat_800f00cc unused;
    HomingMsg_800f00cc msg;
    Vec3_800f00cc params;
    u16 proj;

    switch (arg4) {
    case 3:
    case 8:
        if (ovl0_D_800fe620[arg0].quickShot != 0) {
            ovl0_D_800fe620[arg0].quickShot = 0;
            goto unguided;
        } else {
            func_8004fbc4(arg3, ovl0_D_8009a614, arg5, &shot, &locMtx, 0);
            if (arg4 == 3) {
                proj = func_80055c10(0xA, arg1, &shot, &ovl0_D_800fd0b0, 1, 4.0f, ovl0_D_800fd06c[ovl0_D_800fe620[arg0].upgraded]);
                msg.maxSpeed = ovl0_D_800fd05c[ovl0_D_800fe620[arg0].upgraded];
                msg.turnRate = ovl0_D_800fd064[ovl0_D_800fe620[arg0].upgraded];
            } else {
                proj = func_80055c10(0xD, arg1, &shot, &ovl0_D_800fd0b0, 1, 4.0f, ovl0_D_800fd084[ovl0_D_800fe620[arg0].upgraded]);
                msg.maxSpeed = ovl0_D_800fd074[ovl0_D_800fe620[arg0].upgraded];
                msg.turnRate = ovl0_D_800fd07c[ovl0_D_800fe620[arg0].upgraded];
            }
            msg.kind = 0;
            msg.target = arg6;
            msg.steerInterval = 0;
            msg.maxActiveTime = 10.0f;
            msg.mode = 0;
            func_80035cac(proj, 0xA, &msg);
            if (arg4 == 3) {
                func_800864bc(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
            } else {
                func_800864bc(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
            }
        }
        break;
    case 4:
        func_8004fbc4(arg3, ovl0_D_8009a61c, 0, &shot, &locMtx, 0);
        shot.vel.x = arg2->fwd.x * 4.0f + arg2->vel.x;
        shot.vel.y = arg2->fwd.y * 4.0f + arg2->vel.y + 2.0f;
        shot.vel.z = arg2->fwd.z * 4.0f + arg2->vel.z;
        func_80055c10(8, arg1, &shot, NULL, 0, 0.0f, ovl0_D_800fd09c[ovl0_D_800fe620[arg0].upgraded]);
        func_800864bc(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x46, 0x78, 0);
        break;
    case 2:
    case 5:
    unguided:
        func_8004fbc4(arg3, ovl0_D_8009a614, arg5, &shot, &locMtx, 0);
        if (arg4 == 2) {
            func_80055c10(0xA, arg1, &shot, &ovl0_D_800fd0b0, 1, ovl0_D_800fd03c[ovl0_D_800fe620[arg0].upgraded], ovl0_D_800fd044[ovl0_D_800fe620[arg0].upgraded]);
            func_800864bc(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
        } else {
            func_80055c10(0xD, arg1, &shot, &ovl0_D_800fd0b0, 1, ovl0_D_800fd04c[ovl0_D_800fe620[arg0].upgraded], ovl0_D_800fd054[ovl0_D_800fe620[arg0].upgraded]);
            func_800864bc(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
        }
        break;
    case 7:
    case 9:
        func_8004fbc4(arg3, ovl0_D_8009a614, arg5, &shot, &locMtx, 0);
        proj = func_80055c10(0xE, arg1, &shot, &ovl0_D_800fd0b0, 1, ovl0_D_800fd08c[ovl0_D_800fe620[arg0].upgraded], ovl0_D_800fd094[ovl0_D_800fe620[arg0].upgraded]);
        if (arg4 == 9) {
            msg.kind = 0;
            func_80035cac(proj, 0xA, &msg);
        }
        func_800864bc(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
        break;
    case 1: {
        f32 level;
        f32 size;
        func_8004fbc4(arg3, ovl0_D_8009a614, arg5, &shot, &locMtx, 0);
        if (D_801298e8[D_80128988.player].cam->mode == 3 && D_80128988.craftType == 1) {
            ovl0_func_800b8a04(&shot, &ovl0_D_800fd0bc, &D_80128988.craft);
        }
        func_800513b0(&unused, &shot, 1.0f);
        level = ovl0_D_800fe620[arg0].charge / 3.0f;
        if (level > 1.0f) {
            level = 1.0f;
        }
        size = level < 0.25f ? 0.25f : level;
        params.x = size * 3.0f;
        params.y = size * 3.0f;
        params.z = size * 5.0f;
        level += 0.1f;
        if (level > 1.0f) {
            level = 1.0f;
        }
        func_80055c10(0xC, arg1, &shot, &params, 1, 10.0f, level * 4.0f);
        func_800864bc(0, arg2, &arg2->vel, 20.0f, 0.2f, 0, 0x33, 0x78, 0x3C);
        break;
    }
    }
}
