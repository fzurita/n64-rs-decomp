typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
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
    f32 m[3][3];
    Vec3f pos;
} Mtx3x4;

typedef struct {
    u16 flags;
    u16 type;
    u16 mode;
    u16 pad6;
    s32 slot;
    s32 vp;
    Vec3f pos;
    Vec3f euler;
    Mtx3x4 view;
    Vec3f offset;
    Vec3f offsetAlt;
    void *follow;
    void *targetMtx;
    u8 pad78[0x58];
    f32 lookYaw;
    f32 lookYawMax;
    f32 orbitYawRate;
    f32 orbitDistRate;
    f32 lookPitch;
    f32 lookPitchMin;
    f32 lookPitchMax;
} ShipObj;

typedef struct {
    f32 yawMax;
    f32 pitchMin;
    f32 pitchMax;
} LookLimit;

typedef struct {
    f32 x;
    f32 y;
} StickAxis;

typedef struct {
    u8 pad0[6];
    u16 lookBtn;
    u8 pad8[0x1C];
} CtrlMap;

typedef struct {
    u32 pad0[3];
    u32 flags[4];
} CtrlState;

typedef struct {
    u16 buttons;
    u16 pad2;
    u16 pad4;
} PadState;

typedef struct {
    u8 pad0[0xB8];
    u16 craftType;
    u8 padBA[0xCA];
    u16 flags184;
    u8 pad186[0x11A];
} CraftVars;

typedef struct {
    u8 pad0[4];
    ShipObj *cam;
    u8 pad8[0x13C];
} Viewport;

extern f64 fabs(f64);
extern void func_80013c14(void *, Mtx3x4 *, Mtx3x4 *);
extern void func_8009b84c(Mtx3x4 *, f32, f32, f32);
extern f32 func_800b8af4(void);
extern u8 func_800f0a98(void);
extern u8 func_800f0ac0(void);

extern LookLimit D_800fbd34[];
extern StickAxis D_800fd9c8[];
extern CtrlMap D_800fda08[];
extern s32 D_800fe610;
extern CtrlState D_80121710;
extern PadState D_80121758[];
extern u8 D_801288c4;
extern CraftVars D_80128988[];
extern u8 D_80129408;
extern Viewport D_801298e8[];

void func_80046670(ShipObj *arg0, f32 arg1) {
    Mtx3x4 rot;
    Vec3f savedPos;

    if (arg0->mode == 3) {
        arg0->lookYawMax = D_800fbd34[D_80128988[arg0->vp].craftType].yawMax;
        arg0->lookPitchMin = D_800fbd34[D_80128988[arg0->vp].craftType].pitchMin;
        arg0->lookPitchMax = D_800fbd34[D_80128988[arg0->vp].craftType].pitchMax;
    } else {
        arg0->lookYawMax = 80.0f;
        arg0->lookPitchMin = -45.0f;
        arg0->lookPitchMax = 45.0f;
    }

    if ((arg0->flags & 0x10) || D_80129408 != 0) {
        return;
    }

    if (!(D_80128988[arg0->vp].flags184 & 1)) {
        return;
    }

    if (D_800fe610 == 0) {
        switch (arg0->mode) {
            case 1:
            case 2:
            case 3:
            if (D_80121758[arg0->vp].buttons & D_800fda08[arg0->vp].lookBtn) {
                if (D_800fd9c8[arg0->vp].x != 0.0f || D_800fd9c8[arg0->vp].y != 0.0f) {
                    if (D_800fd9c8[arg0->vp].x != 0.0f) {
                        arg0->lookYaw += -D_800fd9c8[arg0->vp].x * 90.0f * arg1;
                    }
                    if (D_800fd9c8[arg0->vp].y != 0.0f) {
                        arg0->lookPitch += D_800fd9c8[arg0->vp].y * 90.0f * arg1;
                    }
                }
                if ((D_80121758[arg0->vp].buttons & D_800fda08[arg0->vp].lookBtn) &&
                    (D_800fd9c8[arg0->vp].x != 0.0f || D_800fd9c8[arg0->vp].y != 0.0f)) {
                    if (D_801298e8[arg0->vp].cam->mode == 3) {
                        if (arg0->lookPitch < arg0->lookPitchMin) {
                            arg0->lookPitch = arg0->lookPitchMin;
                        }
                    } else {
                        if (fabs((f64)arg0->lookPitch) > fabs((f64)arg0->lookPitchMin)) {
                            if (arg0->lookPitch < 0.0f) {
                                arg0->lookPitch = arg0->lookPitchMin;
                            } else {
                                arg0->lookPitch = -arg0->lookPitchMin;
                            }
                        }
                    }
                    if (fabs((f64)arg0->lookYaw) > (f64)arg0->lookYawMax) {
                        if (arg0->lookYaw > 0.0f) {
                            arg0->lookYaw = arg0->lookYawMax;
                        } else {
                            arg0->lookYaw = -arg0->lookYawMax;
                        }
                    }
                }
            }
            if (arg0->lookPitch > arg0->lookPitchMax) {
                arg0->lookPitch = arg0->lookPitchMax;
            }
            if ((D_80121710.flags[arg0->vp] & 0x100) || D_801298e8[arg0->vp].cam->mode != 3) {
                if (!(D_80121758[arg0->vp].buttons & D_800fda08[arg0->vp].lookBtn) || D_800fd9c8[arg0->vp].x == 0.0f) {
                    if (arg0->lookYaw > 0.0f) {
                        arg0->lookYaw -= arg1 * 90.0f;
                        if (arg0->lookYaw < 0.0f) {
                            arg0->lookYaw = 0.0f;
                        }
                    } else {
                        arg0->lookYaw += arg1 * 90.0f;
                        if (arg0->lookYaw > 0.0f) {
                            arg0->lookYaw = 0.0f;
                        }
                    }
                }
                if (!(D_80121758[arg0->vp].buttons & D_800fda08[arg0->vp].lookBtn) || D_800fd9c8[arg0->vp].y == 0.0f) {
                    if (arg0->lookPitch > 0.0f) {
                        arg0->lookPitch -= arg1 * 90.0f;
                        if (arg0->lookPitch < 0.0f) {
                            arg0->lookPitch = 0.0f;
                        }
                    } else {
                        arg0->lookPitch += arg1 * 90.0f;
                        if (arg0->lookPitch > 0.0f) {
                            arg0->lookPitch = 0.0f;
                        }
                    }
                }
            }
            if (D_80128988[arg0->vp].craftType == 1 &&
                func_800f0ac0() &&
                D_801298e8[arg0->vp].cam->mode == 3 &&
                (func_800b8af4() > 0.0f || func_800f0a98())) {
                arg0->lookPitch = 45.0f;
            }
            break;
        }
    }

    savedPos.x = arg0->view.pos.x;
    savedPos.y = arg0->view.pos.y;
    savedPos.z = arg0->view.pos.z;
    arg0->view.pos.x = 0.0f;
    arg0->view.pos.y = 0.0f;
    arg0->view.pos.z = 0.0f;
    if (D_801298e8[arg0->vp].cam->mode == 3) {
        func_8009b84c(&rot, arg0->lookYaw, arg0->lookPitch, 0.0f);
        func_80013c14(arg0->follow, &rot, &arg0->view);
    } else if (D_801288c4 == 0) {
        func_8009b84c(&rot, arg0->lookYaw, 0.0f, 0.0f);
        func_80013c14(&arg0->view, &rot, &arg0->view);
    }
    arg0->view.pos.x = savedPos.x;
    arg0->view.pos.y = savedPos.y;
    arg0->view.pos.z = savedPos.z;
}
