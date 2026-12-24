typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define NULL ((void *)0)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    Vec3 pos;       /* 0x00 */
    Vec3 fwd;       /* 0x0C */
    Vec3 up;        /* 0x18 (up.y = 0x1C) */
    Vec3 vel;       /* 0x24 */
} ObjBody;

typedef struct {
    u8 type;        /* 0x00 */
    u8 state;       /* 0x01 */
    u8 ammo;        /* 0x02 */
    u8 pad_3[2];    /* 0x03 */
    s8 cheat100;    /* 0x05 */
    u8 fireOnRel;   /* 0x06 */
    u8 released;    /* 0x07 */
    u8 gauge;       /* 0x08 */
    u8 pad_9[0x17]; /* 0x09..0x1F */
    f32 timer;      /* 0x20 */
    f32 power;      /* 0x24 */
    u8 pad_28[0x1E0];/* 0x28..0x207 */
    u16 lockTarget; /* 0x208 */
    u8 pad_20a[2];  /* 0x20A */
    f32 lockTimer;  /* 0x20C */
    u8 locked;      /* 0x210 */
    s8 quickShot;   /* 0x211 */
    u16 lockRef;    /* 0x212 */
    u8 pad_214[4];  /* 0x214 */
    f32 holdTime;   /* 0x218 */
    Vec3 targetPos; /* 0x21C */
    s8 launchPt;    /* 0x228 */
    u8 pad_229[3];  /* 0x229 */
    f32 charge;     /* 0x22C */
    u8 emitter[0x44];/* 0x230..0x273 */
    s8 emitActive;  /* 0x274 */
    u8 pad_275[3];  /* 0x275..0x277 */
} SecondarySlot;

typedef struct {
    u8 pad_0[0x8];
    Vec3 *frame;    /* 0x08 */
    void *inst;     /* 0x0C */
} GameObj;

extern u32 D_8012171c;
extern SecondarySlot ovl0_D_800fe620[];

extern void func_80036498(u16);
extern GameObj *func_8003750c(u16);
extern u16 func_80037558(u16, u16);
extern u16 func_800375e8(u16);
extern void func_8005f6bc(void *, Vec3 *);
extern s32 func_80061370(s32);
extern s32 func_80086458(void *);
extern void func_800864bc(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void func_800868bc(void *);
extern void func_8008db88(s32, s32, s32);
extern u8 ovl0_func_800a6eec(s32);
extern u16 ovl0_func_800ede20(ObjBody *, u16, Vec3 *, SecondarySlot *, u8 *, f32);
extern s8 ovl0_func_800ee124(Vec3 *, ObjBody *, void *);
extern void sndFXPitchbend(s32, u16);
extern void sndUpdateEmitter(void *, Vec3 *, Vec3 *, s32);

u8 ovl0_func_800ee2e0(u8 slot, f32 dt, ObjBody *body, void *inst, u8 held, u16 *outTarget, u16 objId) {
    Vec3 pos;
    u8 cls;
    SecondarySlot *s = &ovl0_D_800fe620[slot];
    u8 fire = 0;
    u8 offline;

    s->cheat100 = (D_8012171c >> 7) & 1;
    if (func_80061370(0) == 0 && !ovl0_func_800a6eec(0)) {
        if (s->power > 0.0f) {
            s->power -= dt * 4.0f;
            if (s->power < 0.0f) {
                s->power = 0.0f;
            }
        }
        offline = 1;
    } else {
        if (s->power < 1.0f) {
            s->power += dt * 4.0f;
            if (s->power > 1.0f) {
                s->power = 1.0f;
            }
        }
        offline = 0;
    }

    switch (s->type) {
    case 3:
    case 8:
        switch (s->state) {
        case 0:
            if (held) {
                if (s->ammo != 0 && !offline) {
                    s->state = 1;
                    s->gauge = 0;
                    s->released = 0;
                    s->holdTime = 0.0f;
                    s->timer = 0.5f;
                } else {
                    func_8008db88(0x66, 0x5A, 0x40);
                    s->state = 4;
                }
            }
            break;
        case 1:
            if (!offline) {
                s->holdTime += dt;
                s->timer -= dt;
                if (s->timer > 0.0f) {
                    s->gauge = 190 - (u8)(u32)(190.0f * s->timer / 0.5f);
                    if (!s->fireOnRel) {
                        if (!held) {
                            s->released = 1;
                            break;
                        }
                        if (!(s->released && held)) {
                            break;
                        }
                        s->released = 0;
                        if (s->holdTime < 0.42f) {
                            fire = 1;
                            s->quickShot = 1;
                        }
                    } else {
                        if (held) {
                            break;
                        }
                        s->released = 1;
                    }
                } else {
                    s->gauge = 190;
                    s->state = 2;
                    s->lockTarget = 0xFFFF;
                    s->locked = 0;
                    s->lockRef = 0xFFFF;
                    break;
                }
            }
            s->state = 3;
            s->timer = 0.5f - s->timer;
            break;
        case 2:
            if (offline) {
                if (s->locked) {
                    func_80036498(s->lockRef);
                }
                s->lockTarget = 0xFFFF;
                s->locked = 0;
                s->state = 3;
                s->timer = 0.5f;
                break;
            }
            {
                u16 found = ovl0_func_800ede20(body, s->lockTarget, &pos, s, &cls, dt);
                if (!s->locked) {
                    if (found != 0xFFFF && found == s->lockTarget) {
                        s->lockTimer -= dt;
                        if (s->lockTimer < 0.0f) {
                            s->locked = 1;
                            s->targetPos = pos;
                            s->lockTimer = 2.5f;
                            s->lockRef = func_80037558(objId, s->lockTarget);
                            if (cls >= 4) {
                                func_8008db88(0x68, 0x6E, 0xFF);
                            } else {
                                func_8008db88(0x67, 0x6E, 0xFF);
                            }
                        }
                    } else {
                        s->lockTarget = found;
                        s->lockTimer = 0.8f;
                    }
                } else {
                    if (found != s->lockTarget) {
                        s->lockTimer -= dt;
                        if (s->lockTimer >= 0.0f) {
                            if (func_800375e8(s->lockRef) != 0xFFFF) {
                                GameObj *obj = func_8003750c(s->lockTarget);
                                if (obj != NULL) {
                                    if (obj->inst != NULL) {
                                        func_8005f6bc(obj->inst, &s->targetPos);
                                    } else {
                                        s->targetPos = *obj->frame;
                                    }
                                }
                            } else {
reset_lock_timer:
                                s->lockTimer = 0.8f;
                                goto clear_lock;
                            }
                        } else {
clear_lock:
                            s->locked = 0;
                            s->lockTarget = 0xFFFF;
                            func_80036498(s->lockRef);
                        }
                    } else {
                        s->targetPos = pos;
                        s->lockTimer = 2.5f;
                        if (func_800375e8(s->lockRef) == 0xFFFF) {
                            goto reset_lock_timer;
                        }
                    }
                }
            }
            if (!s->fireOnRel) {
                if (!held) {
                    s->released = 1;
                    break;
                }
                if (!(s->released && held)) {
                    break;
                }
                s->released = 0;
            } else if (held) {
                break;
            }
            if (s->locked) {
                *outTarget = s->lockTarget;
                fire = 1;
                func_80036498(s->lockRef);
            }
            s->lockTarget = 0xFFFF;
            s->locked = 0;
            s->state = 3;
            s->timer = 0.5f;
            break;
        case 3:
            s->timer -= dt;
            if (s->timer > 0.0f) {
                s->gauge = (u8)(u32)(190.0f * s->timer / 0.5f);
                if (!offline) {
                    if (!s->fireOnRel) {
                        if (!held) {
                            s->released = 1;
                            break;
                        }
                        if (!(s->released && held)) {
                            break;
                        }
                        s->released = 0;
                    } else if (!held) {
                        break;
                    }
                    if (s->ammo != 0) {
                        s->state = 1;
                        s->timer = 0.5f;
                    }
                }
            } else {
                s->gauge = 0;
                s->state = 0;
            }
            break;
        case 4:
            if (!held) {
                s->state = 0;
            }
            break;
        }
        break;
    case 4:
        switch (s->state) {
        case 0:
            if (held) {
                if (s->ammo != 0 && !offline) {
                    if (body->up.y > 0.0f) {
                        s->state = 1;
                        s->gauge = 0;
                        s->released = 0;
                        s->timer = 0.5f;
                    }
                } else {
                    func_8008db88(0x66, 0x5A, 0x40);
                    s->state = 4;
                }
            }
            break;
        case 1:
            if (!offline) {
                s->timer -= dt;
                if (s->timer > 0.0f) {
                    s->gauge = 200 - (u8)(u32)(200.0f * s->timer / 0.5f);
                } else {
                    s->gauge = 200;
                    s->state = 2;
                }
                s->launchPt = ovl0_func_800ee124(&s->targetPos, body, inst);
                if (!s->fireOnRel) {
                    if (!held) {
                        s->released = 1;
                    } else if (s->released && held) {
                        s->released = 0;
                        fire = 1;
                        goto bomb_cd1;
                    }
                } else if (!held) {
                    fire = 1;
                    goto bomb_cd1;
                }
                if (body->up.y <= 0.0f) {
                    goto bomb_cd1;
                }
                break;
            }
bomb_cd1:
            s->state = 3;
            s->timer = 0.5f - s->timer;
            break;
        case 2:
            s->launchPt = ovl0_func_800ee124(&s->targetPos, body, inst);
            if (!offline) {
                if (s->fireOnRel) {
                    if (!held) {
                        fire = 1;
                        goto bomb_cd2;
                    }
                } else {
                    if (held) {
                        if (s->released) {
                            s->released = 0;
                            fire = 1;
                            goto bomb_cd2;
                        }
                    } else {
                        s->released = 1;
                    }
                }
                if (body->up.y <= 0.0f) {
                    goto bomb_cd2;
                }
                break;
            }
bomb_cd2:
            s->state = 3;
            s->timer = 0.5f;
            break;
        case 3:
            s->timer -= dt;
            if (s->timer > 0.0f) {
                s->gauge = (u8)(u32)(200.0f * s->timer / 0.5f);
            } else {
                s->gauge = 0;
                if (held) {
                    s->state = 4;
                } else {
                    s->state = 0;
                }
            }
            s->launchPt = ovl0_func_800ee124(&s->targetPos, body, inst);
            if (!offline && s->ammo != 0 && body->up.y > 0.0f) {
                if (!s->fireOnRel) {
                    if (!held) {
                        s->released = 1;
                        break;
                    }
                    if (!(s->released && held)) {
                        break;
                    }
                    s->released = 0;
                } else if (!held) {
                    break;
                }
                s->state = 1;
                s->timer = 0.5f;
            }
            break;
        case 4:
            if (!held) {
                s->state = 0;
            }
            break;
        }
        break;
    case 2:
    case 5:
    case 7:
    case 9:
        switch (s->state) {
        case 0:
            if (held) {
                if (s->ammo != 0 && !offline) {
                    fire = 1;
                } else {
                    func_8008db88(0x66, 0x5A, 0x40);
                }
                s->state = 1;
            }
            break;
        case 1:
            if (!held) {
                s->state = 0;
            }
            break;
        }
        break;
    case 1:
        switch (s->state) {
        case 0:
            if (held) {
                if (s->ammo != 0 && !offline) {
                    s->state = 1;
                    s->charge = 0.0f;
                    func_800864bc(s->emitter, &body->pos, &body->vel, 18.0f, 0.2f, 7, 0x39, 0x64, 0x3C);
                    sndFXPitchbend(func_80086458(s->emitter), 0);
                    s->emitActive = 1;
                } else {
                    func_8008db88(0x66, 0x5A, 0x40);
                    s->state = 2;
                }
            }
            break;
        case 1: {
            f32 level;
            s->charge += dt;
            level = s->charge / 3.0f + 0.1f;
            if (level > 1.0f) {
                level = 1.0f;
            }
            if (!held || offline) {
                func_800868bc(s->emitter);
                s->emitActive = 0;
                if (offline) {
                    s->state = 2;
                } else {
                    s->state = 0;
                    if (s->charge > 0.0f) {
                        fire = 1;
                    }
                }
            } else {
                sndUpdateEmitter(s->emitter, &body->pos, &body->vel, 0x64);
                sndFXPitchbend(func_80086458(s->emitter), (u16)(u32)(level * 16383.0f));
            }
            break;
        }
        case 2:
            if (!held) {
                s->state = 0;
            }
            break;
        }
        break;
    case 6:
        break;
    }

    if (s->ammo != 0xFF && fire && s->ammo != 0) {
        s->ammo--;
    }
    return fire;
}
