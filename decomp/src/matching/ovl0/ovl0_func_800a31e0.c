/* @rodata_base_mod8 4 */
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

extern f64 fabs(f64);
extern f32 fabsf(f32);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjBody;

typedef struct {
    f32 m[12];
} Matrix3x4;

typedef struct {
    f32 m[16];
} Matrix4x4;

typedef struct {
    u8 pad0[0x28];
    Matrix3x4 local;
} CraftModel;

typedef struct {
    CraftModel *model;
    ObjBody body;
    u8 zones[0x80];
    u16 craftType;
    u8 padB6[2];
    s32 player;
    u8 padBC[3];
    u8 padPort;
    f32 health;
    f32 maxHealth;
    f32 crashGrace;
    Vec3f angles;
    f32 yawRate;
    f32 pitchRate;
    f32 rollRate;
    u8 padE4[4];
    f32 speed;
    u8 padEC[0xC];
    f32 turnScale;
    f32 bankTurnGain;
    u8 pad100[0x10];
    f32 rollGain;
    f32 pitchGain;
    f32 yawGain;
    u8 pad11C[4];
    f32 bankLimit;
    f32 pitchLimit;
    f32 deadzoneX;
    f32 deadzoneY;
    f32 pitchRecoverRate;
    f32 levelRate;
    u8 pad138[4];
    f32 rollImpulse;
    f32 rollImpulseDecay;
    u8 pad144[8];
    f32 pitchImpulse;
    f32 pitchImpulseDecay;
    u8 pad154[0x2C];
    s16 invulnDone;
    u8 pad182[2];
    f32 invulnTimer;
    u8 pad188[0x38];
    s32 ffHandle;
    s32 ffPrio;
} CraftVars;

typedef struct {
    u16 flags;
    u16 pad2;
    u16 mode;
} Camera;

typedef struct {
    u32 unk0;
    Camera *cam0;
    u8 pad8[0x13C];
} Viewport;

typedef struct {
    u8 level;
    u8 pad1[0xB];
    s32 playerCtrlFlags[1];
    s32 flags;
} GameInfo;

typedef struct {
    u8 pad0[0x184];
    u16 statusFlags;
    u8 pad186[0xCE];
    Matrix3x4 orient;
    Vec3f angles;
    u8 pad290[0x10];
} PlayerCraft;

typedef struct {
    u8 pad0[6];
    u16 lookMask;
    u8 pad8[0x18];
    u16 viewMask;
    u16 pad22;
} CtrlBindings;

typedef struct {
    u8 pad0[0xC];
} ForceEffect;

extern s32 ovl0_D_800fe610;
extern f32 ovl0_D_800fd9c8[][2];
extern Viewport D_801298e8[];
extern GameInfo D_80121710;
extern f32 ovl0_D_800fb2a0;
extern u8 D_80129408;
extern PlayerCraft D_80128988[];
extern s32 D_801288b4;
extern u8 ovl0_D_800fb2a8;
extern u8 ovl0_D_800fb2a9;
extern u16 D_80121758[][3];
extern CtrlBindings ovl0_D_800fda08[];
extern ForceEffect ovl0_D_800fd7c0[];
extern s32 D_80128c28;

extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_800188d0(Vec3f *);
extern f32 func_80016ce0(f32);
extern void ovl0_func_8009b62c(Vec3f *);
extern void ovl0_func_8009f8a4(CraftVars *, f32);
extern void ovl0_func_800a0334(CraftVars *, f32, f32 *, f32 *, f32 *, u8 *, u8 *);
extern void ovl0_func_8009ffd8(CraftVars *, f32);
extern u8 ovl0_func_800f0ad0(CraftVars *, f32, f32 *, f32 *, f32 *, u8 *);
extern void ovl0_func_800a2080(CraftVars *, f32);
extern void ovl0_func_800a261c(CraftVars *, f32);
extern void ovl0_func_800a1638(CraftVars *, s32);
extern void ovl0_func_800a1cb4(CraftVars *);
extern s16 func_80003b60(void);
extern void func_8005b934(s32, s32, s32, s32);
extern void ovl0_func_800f2268(s32);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u8 get_pad_record_active_flag(u8);
extern void func_800032d8(s32);
extern s32 pad_press_record_author(u8, ForceEffect *);
extern s32 func_8005e338(f32, f32, s32 *);
extern void func_80051770(ObjBody *);
extern void func_800513b0(Matrix3x4 *, ObjBody *, f32);
extern void func_80061124(ObjBody *, f32, f32, s32);
extern f32 func_80017dc0(f32, f32);
extern void ovl0_func_8009b84c(Matrix3x4 *, f32, f32, f32);
extern void func_80013c14(Matrix3x4 *, Matrix3x4 *, Matrix3x4 *);
extern void ovl0_func_8009b9b0(ObjBody *, f32, u8 *);
extern void ovl0_func_8009b6bc(ObjBody *, ObjBody *, f32, Vec3f *);
extern void func_800180f0(Matrix3x4 *, f32, f32, f32);

static __inline__ void Craft_PlayForceEffect(CraftVars *cv, s32 effect) {
    if (!(D_80121710.flags & 0x60) && ovl0_D_800fe610 == 0) {
        if (cv->ffPrio <= effect || !get_pad_record_active_flag((u8)cv->player)) {
            if (cv->ffHandle != -1) {
                func_800032d8(cv->ffHandle);
            }
            cv->ffHandle = pad_press_record_author((u8)cv->player, &ovl0_D_800fd7c0[effect]);
            if (cv->ffHandle != -1) {
                cv->ffPrio = effect;
            }
        }
    }
}

static __inline__ void Craft_SayHitComment(void) {
    s32 r = func_80003b60() & 3;
    if (r >= 3) {
        r = 2;
    }
    if (D_80121710.level != 0xF) {
        func_8005b934(r + 0x116, 0x73, 0, 0x30);
    } else {
        func_8005b934(r + 0x1FE, 0x73, 0, 0x30);
    }
}

static __inline__ u8 Craft_InCrashGrace(CraftVars *cv) {
    u8 grace = 0;
    if (cv->crashGrace > 0.0f) {
        grace = 1;
        if (cv->crashGrace == 1.0f) {
            cv->crashGrace -= 0.01f;
        }
    }
    return grace;
}

static __inline__ void Craft_PlayCrashSound(CraftVars *cv, s32 heavy) {
    if (heavy) {
        func_800864bc(0, &cv->body.pos, &cv->body.vel, 20.0f, 0.2f, 0, 0x3D, 0x7A, 0x28);
    } else {
        func_800864bc(0, &cv->body.pos, &cv->body.vel, 24.0f, 0.2f, 0, 0xB, 0x73, 0x28);
    }
}

static __inline__ void Craft_PlayWindSound(CraftVars *cv) {
    func_800864bc(0, &cv->body.pos, &cv->body.vel, 24.0f, 0.5f, 0, 0x21, 0x7E, 0x32);
}

static __inline__ void Mtx_SetUniformScale(Matrix3x4 *m, f32 s) {
    func_800180f0(m, s, s, s);
}

void ovl0_func_800a31e0(CraftVars *cv, f32 dt) {
    Vec3f a;
    Vec3f b;
    Vec3f moveFwd;
    Matrix4x4 rot;
    Vec3f fwd;
    Vec3f levelUp;
    Vec3f levelLeft;
    Vec3f right;
    Matrix3x4 scaleMtx;
    u8 padStack[0x60];
    f32 pitch0;
    f32 yaw0;
    f32 roll0;
    u8 autoLevel;
    u8 groundHit;
    u8 rightDown;
    ObjBody *body;
    f32 bankPull;
    f32 turnIn;
    f32 pitchIn;
    Matrix3x4 *m;
    f32 yawRate;
    f32 rollRate;
    f32 pitchRate;
    f32 bank;
    f32 pitchDeg;
    f32 bankTarget;
    f32 rollStep;
    f32 scaledTurn;

    autoLevel = 0;
    rightDown = 0;
    body = &cv->body;
    bankPull = 0.0f;
    bankTarget = 0.0f;
    rollStep = 0.0f;

    if (ovl0_D_800fe610 == 7) {
        return;
    }

    if (cv->crashGrace > 0.0f && cv->crashGrace < 1.0f) {
        cv->crashGrace -= dt;
        if (cv->crashGrace < 0.0f) {
            cv->crashGrace = 0.0f;
        }
    }

    if (cv->deadzoneX < fabs(ovl0_D_800fd9c8[cv->player][0])) {
        turnIn = ovl0_D_800fd9c8[cv->player][0] - ((ovl0_D_800fd9c8[cv->player][0] > 0.0f) ? cv->deadzoneX : -cv->deadzoneX);
    } else {
        turnIn = 0.0f;
    }
    if (cv->deadzoneY < fabs(ovl0_D_800fd9c8[cv->player][1])) {
        pitchIn = ovl0_D_800fd9c8[cv->player][1] - ((ovl0_D_800fd9c8[cv->player][1] > 0.0f) ? cv->deadzoneX : -cv->deadzoneY);
    } else {
        pitchIn = 0.0f;
    }

    if (D_801298e8[cv->player].cam0->mode == 2 || D_801298e8[cv->player].cam0->mode == 3) {
        turnIn *= 0.85f;
        pitchIn *= 0.85f;
    }
    if (!(D_80121710.playerCtrlFlags[cv->player] & 0x40)) {
        switch (cv->craftType) {
            case 3:
            case 4:
                break;
            default:
                turnIn = (f32)((f64)turnIn * fabs(turnIn));
                pitchIn = (f32)((f64)pitchIn * fabs(pitchIn));
                break;
        }
    }

    m = &D_80128988[cv->player].orient;
    if (ovl0_D_800fb2a0 > 0.0f) {
        ovl0_D_800fb2a0 -= dt;
    }

    if (D_80129408 != 0 && (D_801298e8[cv->player].cam0->flags & 0x80)) {
        return;
    }

    if (D_80128988[cv->player].statusFlags & 8) {
        ovl0_func_800a2080(cv, dt);
        return;
    }
    if (D_80128988[cv->player].statusFlags & 0x10) {
        ovl0_func_800a261c(cv, dt);
        return;
    }
    if (D_80128988[cv->player].statusFlags & 0x20) {
        return;
    }
    if (D_80128988[cv->player].statusFlags & 0x40) {
        cv->invulnTimer -= dt;
        if (cv->invulnTimer <= 0.0f) {
            cv->invulnDone = 1;
        }
    }

    if (!(cv->health <= 0.0f) && D_801288b4 != 3 && cv->health != cv->maxHealth && ovl0_D_800fb2a8 != 0) {
        switch (cv->craftType) {
            case 0:
            case 1:
            case 5:
            case 8:
                cv->health += (cv->maxHealth / 180.0f) * dt;
                if (cv->health > cv->maxHealth) {
                    cv->health = cv->maxHealth;
                }
                break;
        }
    }

    yaw0 = cv->angles.x;
    pitch0 = cv->angles.y;
    roll0 = cv->angles.z;
    yawRate = 0.0f;
    rollRate = 0.0f;
    pitchRate = 0.0f;

    a.x = m->m[0];
    a.y = m->m[3];
    a.z = m->m[6];
    b.x = 0.0f;
    b.y = -1.0f;
    b.z = 0.0f;
    if (func_80018960(&a, &b) > 0.0f) {
        rightDown = 1;
    }

    scaledTurn = turnIn * cv->turnScale;
    if ((D_80121710.playerCtrlFlags[cv->player] & 0x01000000) && (D_80121758[cv->player][0] & ovl0_D_800fda08[cv->player].viewMask)) {
        rollRate = scaledTurn * cv->rollGain * cv->bankTurnGain;
        if (cv->craftType == 0 || cv->craftType == 5) {
            rollRate *= 1.2f;
        }
    } else {
        rollRate -= -scaledTurn * cv->rollGain * cv->bankTurnGain;
    }

    if (!(D_80121710.playerCtrlFlags[cv->player] & 0x01000000) || !(D_80121758[cv->player][0] & ovl0_D_800fda08[cv->player].viewMask)) {
        scaledTurn = turnIn * cv->turnScale;
        yawRate -= scaledTurn * cv->yawGain * cv->turnScale;
        switch (cv->craftType) {
            case 0:
            case 1:
            case 2:
            case 5:
            case 6:
            case 7:
            case 8:
                levelUp.x = 0.0f;
                levelUp.y = 1.0f;
                levelUp.z = 0.0f;
                fwd.x = m->m[2];
                fwd.y = m->m[5];
                fwd.z = m->m[8];
                func_80013f98(&levelLeft, &levelUp, &fwd);
                func_800188d0(&levelLeft);
                func_80013f98(&levelUp, &fwd, &levelLeft);
                func_800188d0(&levelUp);
                right.x = m->m[0];
                right.y = m->m[3];
                right.z = m->m[6];
                bank = (-func_80016ce0(func_80018960(&right, &levelUp)) * 180.0f) / 3.1415927f;
                if (fabs(bank) >= cv->bankLimit) {
                    yawRate *= 0.5f;
                }
                bankPull = (f32)(fabs(yawRate) * (f64)dt);
                bankPull = (f32)((f64)bankPull * (fabs(turnIn) * 2.5 * (fabs(bank) / (f64)cv->bankLimit)));
                break;
        }
        if (yawRate < 0.0f) {
            if (rightDown) {
                yawRate *= 0.5f;
                rollRate *= 1.5f;
            }
        } else if (!rightDown) {
            yawRate *= 0.5f;
            rollRate *= 1.5f;
        }
    }

    if ((rightDown && turnIn > 0.0f) || (!rightDown && turnIn < 0.0f)) {
        bankPull = 0.0f;
    }

    {
        f32 pitchDelta = (cv->pitchGain * cv->turnScale) * -(pitchIn * cv->turnScale);
        if (D_80121710.playerCtrlFlags[cv->player] & 4) {
            pitchDelta = -pitchDelta;
        }
        pitchRate += pitchDelta;
    }

    cv->angles.z += cv->rollImpulse;
    if (cv->rollImpulse > 0.0f) {
        cv->rollImpulse -= cv->rollImpulseDecay;
        if (cv->rollImpulse < 0.0f) {
            cv->rollImpulse = 0.0f;
        }
    } else {
        cv->rollImpulse += cv->rollImpulseDecay;
        if (cv->rollImpulse > 0.0f) {
            cv->rollImpulse = 0.0f;
        }
    }
    cv->angles.y += cv->pitchImpulse;
    if (cv->pitchImpulse > 0.0f) {
        cv->pitchImpulse -= cv->pitchImpulseDecay;
        if (cv->pitchImpulse < 0.0f) {
            cv->pitchImpulse = 0.0f;
        }
    } else {
        cv->pitchImpulse += cv->pitchImpulseDecay;
        if (cv->pitchImpulse > 0.0f) {
            cv->pitchImpulse = 0.0f;
        }
    }

    if (!(D_80128988[cv->player].statusFlags & 2)) {
        cv->yawRate = yawRate;
        cv->pitchRate = pitchRate;
        cv->rollRate = rollRate;
    }
    cv->yawRate *= dt;
    cv->pitchRate *= dt;
    cv->rollRate *= dt;

    a.x = m->m[2];
    a.y = m->m[5];
    a.z = m->m[8];
    a.y = 0.0f;
    ovl0_func_8009b62c(&a);
    b.x = m->m[2];
    b.y = m->m[5];
    b.z = m->m[8];
    pitchDeg = 90.0f - func_80016ce0(func_80018960(&a, &b)) * 57.29578f;

    if (!(D_80121710.playerCtrlFlags[cv->player] & 1)) {
        ovl0_D_800fb2a9 = 0;
    } else if (pitchIn == 0.0f && turnIn == 0.0f && !(D_80121758[cv->player][0] & ovl0_D_800fda08[cv->player].viewMask)) {
        if (fabs(pitchDeg) > 60.0) {
            if (m->m[5] < 0.0f || D_80121710.level == 0xA) {
                ovl0_D_800fb2a9 = 1;
            }
        }
        if (fabs(pitchDeg) < 0.5) {
            ovl0_D_800fb2a9 = 0;
        }
    } else {
        ovl0_D_800fb2a9 = 0;
    }

    if ((D_80121710.playerCtrlFlags[cv->player] & 2) && pitchIn == 0.0f && turnIn == 0.0f) {
        if (D_80121710.playerCtrlFlags[cv->player] & 0x01000000) {
            if (D_80121758[cv->player][0] & ovl0_D_800fda08[cv->player].viewMask) {
                autoLevel = 0;
            } else {
                autoLevel = 1;
            }
        } else {
            autoLevel = 1;
        }
    }
    if (!(D_80121710.playerCtrlFlags[cv->player] & 0x01000000)) {
        if (pitchIn == 0.0f && turnIn == 0.0f) {
            autoLevel = 1;
        } else {
            autoLevel = 0;
        }
    }
    if (fabs(pitchDeg) >= 75.0) {
        autoLevel = 0;
    }
    if (fabs(pitchDeg) >= 60.0) {
        cv->yawRate = 0.0f;
    }
    if (fabs(pitchDeg) >= 45.0) {
        bankPull = (f32)((f64)bankPull * (1.0 - (fabs(pitchDeg) - 45.0) / 45.0));
    }
    cv->pitchRate -= bankPull;

    ovl0_func_8009f8a4(cv, dt);
    ovl0_func_800a0334(cv, dt, &pitch0, &yaw0, &roll0, &ovl0_D_800fb2a9, &autoLevel);

    if (D_80128988[cv->player].statusFlags & 2) {
        ovl0_D_800fb2a9 = 1;
        autoLevel = 1;
    } else if (D_80121758[cv->player][0] & ovl0_D_800fda08[cv->player].lookMask) {
        cv->yawRate = 0.0f;
        cv->pitchRate = 0.0f;
        cv->rollRate = 0.0f;
    }
    cv->pitchRate += cv->pitchImpulse;
    cv->rollRate += cv->rollImpulse;

    levelUp.x = 0.0f;
    levelUp.y = 1.0f;
    levelUp.z = 0.0f;
    fwd.x = m->m[2];
    fwd.y = m->m[5];
    fwd.z = m->m[8];
    func_80013f98(&levelLeft, &levelUp, &fwd);
    func_800188d0(&levelLeft);
    func_80013f98(&levelUp, &fwd, &levelLeft);
    func_800188d0(&levelUp);
    right.x = m->m[0];
    right.y = m->m[3];
    right.z = m->m[6];
    bank = (-func_80016ce0(func_80018960(&right, &levelUp)) * 180.0f) / 3.1415927f;

    ovl0_func_8009ffd8(cv, dt);

    a = cv->body.fwd;
    switch (ovl0_func_800f0ad0(cv, dt, &pitch0, &yaw0, &roll0, &groundHit)) {
        case 1:
            ovl0_D_800fb2a9 = 0;
            if (!(D_80121710.playerCtrlFlags[cv->player] & 0x800000) && !(D_80128988[cv->player].statusFlags & 0x78)) {
                cv->health = cv->health - (Craft_InCrashGrace(cv) ? 0.0f : 20.0f);
                if (cv->health <= 0.0f) {
                    if (groundHit == 0) {
                        ovl0_func_800a1638(cv, groundHit);
                        Craft_SayHitComment();
                    } else {
                        ovl0_func_800a1cb4(cv);
                    }
                    ovl0_func_800f2268(0);
                } else if (groundHit == 0) {
                    Craft_PlayCrashSound(cv, 1);
                    Craft_PlayForceEffect(cv, 7);
                } else {
                    f32 d = func_80018960(&a, &cv->body.fwd);
                    if (d > 0.9961946f) {
                        Craft_PlayForceEffect(cv, 4);
                    } else if (d > 0.9659258f) {
                        Craft_PlayForceEffect(cv, 5);
                    } else {
                        Craft_PlayForceEffect(cv, 6);
                    }
                    Craft_PlayCrashSound(cv, 0);
                }
            }
            break;
        case 2:
            ovl0_D_800fb2a9 = 0;
            Craft_PlayWindSound(cv);
            if (!(D_80121710.playerCtrlFlags[cv->player] & 0x800000) && !(D_80128988[cv->player].statusFlags & 0x78)) {
                if (groundHit == 0) {
                    Craft_PlayCrashSound(cv, 1);
                } else {
                    Craft_PlayCrashSound(cv, 0);
                    if (func_8005e338(cv->body.pos.x, cv->body.pos.z, &D_80128c28) != 1) {
                        cv->body.fwd.y = 0.0f;
                        func_800188d0(&cv->body.fwd);
                        cv->body.up.x = 0.0f;
                        cv->body.up.y = 1.0f;
                        cv->body.up.z = 0.0f;
                        func_80051770(&cv->body);
                        func_800513b0(&D_80128988[cv->player].orient, &cv->body, 1.0f);
                        func_80061124(&cv->body, 0.375f, 0.46875f, 0xC);
                    }
                }
                ovl0_func_800a1638(cv, groundHit);
                Craft_SayHitComment();
                ovl0_func_800f2268(0);
                func_80051770(&cv->body);
            }
            break;
    }

    if (cv->body.up.y < 0.0f) {
        bank = (rightDown ? 180.0f : -180.0f) - bank;
    }
    {
        f32 levelRoll = -bank * cv->levelRate;
        levelRoll *= dt;
        if (autoLevel && fabs(bank) > 0.1f) {
            cv->rollRate = levelRoll;
        }
        if (D_80128988[cv->player].statusFlags & 2) {
            cv->rollRate = levelRoll;
        }
    }

    if (ovl0_D_800fb2a9 != 0) {
        a.x = m->m[2];
        a.y = m->m[5];
        a.z = m->m[8];
        a.y = 0.0f;
        ovl0_func_8009b62c(&a);
        b.x = m->m[2];
        b.y = m->m[5];
        b.z = m->m[8];
        pitchDeg = 90.0f - func_80016ce0(func_80018960(&a, &b)) * 57.29578f;
        if (cv->body.fwd.y < 0.0f) {
            cv->pitchRate = pitchDeg * cv->pitchRecoverRate * dt;
        } else {
            cv->pitchRate = -pitchDeg * cv->pitchRecoverRate * dt;
        }
    }

    bankTarget = bank + cv->rollRate;
    if (!(D_80121758[cv->player][0] & ovl0_D_800fda08[cv->player].viewMask) &&
        (D_80121710.playerCtrlFlags[cv->player] & 0x01000000) &&
        !(D_80128988[cv->player].statusFlags & 2) &&
        !(D_80121758[cv->player][0] & ovl0_D_800fda08[cv->player].lookMask) &&
        fabs(m->m[5]) < 0.4f &&
        ovl0_D_800fd9c8[cv->player][1] < 0.5f) {
        bankTarget = -turnIn * cv->bankLimit * cv->bankTurnGain;
        if (turnIn != 0.0f) {
            rollStep = (f32)(fabs(bankTarget - bank) * (f64)dt);
            if (fabs(cv->rollRate) > rollStep) {
                cv->rollRate = rollStep;
            }
            cv->rollRate = fabsf(cv->rollRate);
            if (bankTarget > 0.0f) {
                if (bank > bankTarget) {
                    cv->rollRate = -cv->rollRate;
                }
            } else if (bank > bankTarget) {
                cv->rollRate = -cv->rollRate;
            }
        }
    }

    if ((!(D_80121710.playerCtrlFlags[cv->player] & 0x01000000) ||
         (!(D_80128988[cv->player].statusFlags & 2) &&
          !(D_80121758[cv->player][0] & ovl0_D_800fda08[cv->player].viewMask) &&
          !autoLevel)) &&
        cv->bankLimit <= fabs(bankTarget) &&
        ((rightDown && turnIn < 0.0f) || (!rightDown && turnIn > 0.0f)) &&
        (!(D_80121710.playerCtrlFlags[cv->player] & 0x01000000) || fabs(m->m[5]) < 0.3f)) {
        if (rightDown) {
            cv->rollRate = (f32)(((f64)cv->bankLimit - fabs(bank)) * (f64)dt);
        } else {
            cv->rollRate = (f32)(-((f64)cv->bankLimit - fabs(bank)) * (f64)dt);
        }
    }

    if (fabs(cv->yawRate) < 0.1f) {
        cv->yawRate = 0.0f;
    }
    if (fabs(cv->pitchRate) < 0.1f) {
        cv->pitchRate = 0.0f;
    }
    if (fabs(cv->rollRate) < 0.1f) {
        cv->rollRate = 0.0f;
    }

    cv->angles.x = yaw0 + cv->yawRate;
    cv->angles.x = func_80017dc0(cv->angles.x + 180.0f, 360.0f) - 180.0f;
    cv->angles.y = pitch0 + cv->pitchRate;
    cv->angles.y = func_80017dc0(cv->angles.y + 180.0f, 360.0f) - 180.0f;
    cv->angles.z = roll0 + cv->rollRate;
    cv->angles.z = func_80017dc0(cv->angles.z + 180.0f, 360.0f) - 180.0f;

    a.x = m->m[2];
    a.y = m->m[5];
    a.z = m->m[8];
    b.x = 0.0f;
    b.y = -1.0f;
    b.z = 0.0f;
    {
        f32 climb = func_80016ce0(func_80018960(&a, &b)) * 57.29578f;
        if (climb > cv->pitchLimit && cv->pitchRate < 0.0f) {
            cv->pitchRate = 0.0f;
            cv->angles.y = pitch0;
        }
        if (climb < -cv->pitchLimit && cv->pitchRate > 0.0f) {
            cv->pitchRate = 0.0f;
            cv->angles.y = pitch0;
        }
    }

    switch (cv->craftType) {
        case 3:
        case 4:
            ovl0_func_8009b84c(m, cv->angles.x, cv->angles.y, 0.0f);
            break;
        case 0:
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            ovl0_func_8009b84c((Matrix3x4 *)&rot, cv->yawRate, cv->pitchRate, cv->rollRate);
            func_80013c14(m, (Matrix3x4 *)&rot, m);
            break;
    }
    switch (cv->craftType) {
        case 3:
        case 4:
            ovl0_func_8009b84c((Matrix3x4 *)&rot, 0.0f, 0.0f, cv->angles.z);
            func_80013c14(m, (Matrix3x4 *)&rot, m);
            break;
    }

    moveFwd.x = m->m[2];
    moveFwd.y = m->m[5];
    moveFwd.z = m->m[8];
    ovl0_func_8009b62c(&moveFwd);
    body->vel.x = cv->speed * moveFwd.x;
    body->vel.y = cv->speed * moveFwd.y;
    body->vel.z = cv->speed * moveFwd.z;
    body->fwd = moveFwd;
    ovl0_func_8009b9b0(body, dt, cv->zones);
    ovl0_func_8009b6bc(body, body, dt, &body->vel);
    body->up.x = m->m[1];
    body->up.y = m->m[4];
    body->up.z = m->m[7];

    {
        Matrix3x4 *om = &D_80128988[cv->player].orient;
        om->m[9] = cv->body.pos.x;
        om->m[10] = cv->body.pos.y;
        om->m[11] = cv->body.pos.z;
        if (cv->craftType == 5) {
            Mtx_SetUniformScale(&scaleMtx, 0.021875f);
        } else {
            Mtx_SetUniformScale(&scaleMtx, 0.0125f);
        }
        func_80013c14(om, &scaleMtx, &cv->model->local);
        {
            u8 *base = (u8 *)&D_80128988[0].angles;
            *(Vec3f *)(base + cv->player * (s32)sizeof(PlayerCraft)) = cv->angles;
        }
    }
}
