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
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} Quat;

typedef struct {
    u8 pad0[0xC];
    Vec3f normal;
    u8 pad18[0x10];
} WorldHit;

typedef struct {
    u8 pad0[0x184];
    u16 flags;
    u8 pad186[0xF2];
    Vec3f orient_t;
    u8 pad284[0x1C];
} PlayerCraft;

typedef struct {
    u8 pad0[4];
    u16 mode;
} CamState;

typedef struct {
    u8 pad0[4];
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    u8 pad28[0x8C];
    u16 craftType;
    u16 objId;
    s32 player;
    u8 padBC[0x20];
    f32 pitchRate;
    u8 padE0[8];
    f32 speed;
    u8 padEC[0x14];
    f32 altitude;
    u8 pad104[4];
    f32 hoverHeight;
    u8 pad10C[0x98];
    Vec3f groundNormal[2];
    u8 groundNormalValid;
    u8 pad1BD[0x4B];
    u8 emitter[0x44];
    u8 scrapeActive;
} CraftVars;

extern s32 ovl0_D_800fe610;
extern PlayerCraft D_80128988[];
extern u8 D_80128c28[];
extern CamState *D_801298ec;
extern f32 ovl0_D_800fd390;
extern f32 ovl0_D_800fd394;
extern f32 ovl0_D_800fd9c8;
extern f32 ovl0_D_800fd9cc;
extern f32 ovl0_D_800fd85c;
extern f32 ovl0_D_800fd860;
extern s32 D_80121740;

extern void func_80007ff0(void *, s32, s32);
extern void func_80086958(void *, Vec3f *, Vec3f *, s32);
extern void func_800868bc(void *);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern f32 func_8005cbd0(f32, f32, void *, WorldHit *);
extern void func_8006bd80(u16, Vec3f *, f32, f32, f32, f32, f32, Vec3f *, f32);
extern void ovl0_func_800a0238(CraftVars *);
extern void func_800188d0(Vec3f *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 __sinf(f32);
extern f32 __cosf(f32);
extern f32 func_80016ce0(f32);
extern f64 fabs(f64);

void ovl0_func_800a0334(CraftVars *cv, f32 dt, f32 *pitch, f32 *yaw, f32 *roll, u8 *autoPitch, u8 *autoLevel) {
    WorldHit ground[2];
    f32 gp[2];
    f32 gr[2];
    Vec3f oldFwd;
    Vec3f probePos;
    Vec3f axis;
    Quat q;
    Vec3f zero;
    f32 sfxSize;
    f32 sfxScale;
    f32 scrapeHeight;
    f32 clearance;
    f32 groundAhead;
    f32 ceiling;
    f32 floorAlt;
    f32 t;

    func_80007ff0(&zero, 0, sizeof(Vec3f));
    if (cv->scrapeActive != 0) {
        if (ovl0_D_800fe610 == 0 && (D_80128988[cv->player].flags & 1)) {
            func_80086958(&cv->emitter, &cv->pos, &cv->fwd, 0x7D);
        }
    }

    clearance = func_8005c7e0(cv->pos.x, cv->pos.z, D_80128c28, 0) - cv->pos.y;
    sfxSize = 0.4f;
    sfxScale = 0.7f;
    scrapeHeight = 0.2f;

    switch (cv->craftType) {
    case 0:
    case 1:
        break;
    case 2:
        sfxSize = 0.2f;
        break;
    case 3:
        scrapeHeight = 0.3f;
        break;
    case 4:
        scrapeHeight = 0.25f;
        sfxSize = -0.2f;
        sfxScale = 0.2f;
        if (clearance < scrapeHeight) {
            if (D_801298ec->mode != 3) {
                func_8006bd80(cv->objId, &cv->pos, sfxSize, 4.0f, -85.0f, 0.05f, 0.2f, &zero, sfxScale);
            }
            ovl0_func_800a0238(cv);
        } else {
            if (cv->scrapeActive != 0) {
                cv->scrapeActive = 0;
                func_800868bc(&cv->emitter);
            }
        }
        scrapeHeight = -10.0f;
        break;
    case 5:
        scrapeHeight = 0.4f;
        sfxSize = 1.0f;
        sfxScale = 1.8f;
        break;
    case 6:
        sfxSize = 0.2f;
        sfxScale = 0.5f;
        break;
    case 7:
        sfxSize = 0.5f;
        scrapeHeight = 0.4f;
        sfxScale = 1.0f;
        break;
    case 8:
        sfxSize = 0.2f;
        sfxScale = 0.2f;
        break;
    }

    if (clearance < scrapeHeight) {
        if (D_801298ec->mode != 3) {
            func_8006bd80(cv->objId, &cv->pos, sfxSize, 10.0f, 60.0f, 0.2f, 0.5f, &zero, sfxScale);
        }
        ovl0_func_800a0238(cv);
    } else {
        if (cv->scrapeActive != 0) {
            cv->scrapeActive = 0;
            func_800868bc(&cv->emitter);
        }
    }

    {
        s32 ct = cv->craftType;
        if (ct < 5) {
            if (ct >= 3) {
            t = cv->speed * dt;
            probePos.x = cv->pos.x + cv->fwd.x * t;
            probePos.y = cv->pos.y + cv->fwd.y * t;
            probePos.z = cv->pos.z + cv->fwd.z * t;
            groundAhead = -func_8005cbd0(probePos.x, probePos.z, D_80128c28, &ground[0]);
            ceiling = cv->hoverHeight + groundAhead;
            floorAlt = -ovl0_D_800fd394;
            if (ceiling > -ovl0_D_800fd390) {
                ceiling = -ovl0_D_800fd390;
            }
            cv->altitude = -cv->pos.y;
            t = cv->speed * dt * 10.0f;
            probePos.x = cv->pos.x + cv->fwd.x * t;
            probePos.y = cv->pos.y + cv->fwd.y * t;
            probePos.z = cv->pos.z + cv->fwd.z * t;
            func_8005cbd0(probePos.x, probePos.z, D_80128c28, &ground[1]);
        } else {
            goto flying_alt;
        }
    } else {
flying_alt:
        cv->altitude = -cv->pos.y;
        floorAlt = -ovl0_D_800fd394;
        ceiling = -ovl0_D_800fd390;
    }
    }

    if (cv->altitude >= ceiling - 2.5f) {
        if (cv->altitude < ceiling) {
            t = 1.0f - (cv->altitude - (ceiling - 2.5f)) / 2.5f;
        } else {
            t = 0.0f;
        }
        if (cv->fwd.y < 0.0f && cv->speed > 0.0f) {
            oldFwd = cv->fwd;
            cv->fwd.y *= t;
            func_800188d0(&cv->fwd);
            func_80013f98(&axis, &oldFwd, &cv->fwd);
            func_800183d4(&q, &axis, func_80017de4(func_80018960(&oldFwd, &cv->fwd)) * 57.2957763671875f);
            func_8001721c(&q, &oldFwd, &cv->fwd);
            oldFwd = cv->up;
            func_8001721c(&q, &oldFwd, &cv->up);
            *pitch *= t;
            if (cv->pitchRate < 0.0f) {
                cv->pitchRate *= t;
            }
        }
        if (t == 0.0f) {
            cv->pos.y += (cv->altitude - ceiling) * 0.5f;
        }
    } else if (cv->craftType == 3 || cv->craftType == 4) {
        f32 above = -groundAhead - cv->pos.y;
        f32 far;
        f32 near;
        if (cv->craftType == 4) {
            far = 0.5f;
            near = 0.25f;
        } else {
            far = 0.7f;
            near = 0.35f;
        }
        if (above <= far) {
            if (above > near) {
                t = (far - above) / (far - near);
            } else {
                t = 1.0f;
            }
            if (cv->groundNormalValid != 0) {
                u32 i;
                for (i = 0; i < 2; i++) {
                    if (cv->groundNormal[i].x < ground[i].normal.x) {
                        cv->groundNormal[i].x += dt * 0.5f;
                        if (cv->groundNormal[i].x > ground[i].normal.x) {
                            cv->groundNormal[i].x = ground[i].normal.x;
                        }
                    } else if (cv->groundNormal[i].x > ground[i].normal.x) {
                        cv->groundNormal[i].x -= dt * 0.5f;
                        if (cv->groundNormal[i].x < ground[i].normal.x) {
                            cv->groundNormal[i].x = ground[i].normal.x;
                        }
                    }
                    if (cv->groundNormal[i].y < ground[i].normal.y) {
                        cv->groundNormal[i].y += dt * 0.5f;
                        if (cv->groundNormal[i].y > ground[i].normal.y) {
                            cv->groundNormal[i].y = ground[i].normal.y;
                        }
                    } else if (cv->groundNormal[i].y > ground[i].normal.y) {
                        cv->groundNormal[i].y -= dt * 0.5f;
                        if (cv->groundNormal[i].y < ground[i].normal.y) {
                            cv->groundNormal[i].y = ground[i].normal.y;
                        }
                    }
                    if (cv->groundNormal[i].z < ground[i].normal.z) {
                        cv->groundNormal[i].z += dt * 0.5f;
                        if (cv->groundNormal[i].z > ground[i].normal.z) {
                            cv->groundNormal[i].z = ground[i].normal.z;
                        }
                    } else if (cv->groundNormal[i].z > ground[i].normal.z) {
                        cv->groundNormal[i].z -= dt * 0.5f;
                        if (cv->groundNormal[i].z < ground[i].normal.z) {
                            cv->groundNormal[i].z = ground[i].normal.z;
                        }
                    }
                    func_800188d0(&cv->groundNormal[i]);
                }
            } else {
                cv->groundNormal[0] = ground[0].normal;
                cv->groundNormal[1] = ground[1].normal;
                cv->groundNormalValid = 1;
            }
            {
                f32 tmp;
                oldFwd.x = __sinf(*yaw * -0.01745329238474369f);
                oldFwd.y = 0.0f;
                oldFwd.z = __cosf(*yaw * -0.01745329238474369f);
                gp[0] = -func_80016ce0(func_80018960(&cv->groundNormal[0], &oldFwd)) * 57.2957763671875f;
                gp[1] = -func_80016ce0(func_80018960(&cv->groundNormal[1], &oldFwd)) * 57.2957763671875f;
                tmp = oldFwd.z;
                oldFwd.z = -oldFwd.x;
                oldFwd.x = tmp;
                gr[0] = -func_80016ce0(func_80018960(&cv->groundNormal[0], &oldFwd)) * 57.2957763671875f;
                gr[1] = -func_80016ce0(func_80018960(&cv->groundNormal[1], &oldFwd)) * 57.2957763671875f;
                gp[0] = gp[0] * 0.6f + gp[1] * 0.4f;
                gr[0] = -(gr[0] * 0.6f + gr[1] * 0.4f);
            }
            if (cv->pitchRate > 0.0f) {
                cv->pitchRate = 0.0f;
            }
            if (ovl0_D_800fd9cc < -0.2f) {
                ovl0_D_800fd85c = 0.0f;
            } else {
                if (ovl0_D_800fd85c != t) {
                    if (ovl0_D_800fd85c < t) {
                        ovl0_D_800fd85c += dt * 1.25f;
                        if (ovl0_D_800fd85c > t) {
                            ovl0_D_800fd85c = t;
                        }
                    } else {
                        ovl0_D_800fd85c -= dt * 1.25f;
                        if (ovl0_D_800fd85c < t) {
                            ovl0_D_800fd85c = t;
                        }
                    }
                }
                *autoPitch = 0;
                *pitch = (1.0f - ovl0_D_800fd85c) * *pitch + gp[0] * ovl0_D_800fd85c;
            }
            if (fabs((f64)ovl0_D_800fd9c8) > (f64)0.2f) {
                ovl0_D_800fd860 = 0.0f;
            } else {
                if (ovl0_D_800fd860 != t) {
                    if (ovl0_D_800fd860 < t) {
                        ovl0_D_800fd860 += dt;
                        if (ovl0_D_800fd860 > t) {
                            ovl0_D_800fd860 = t;
                        }
                    } else {
                        ovl0_D_800fd860 -= dt;
                        if (ovl0_D_800fd860 < t) {
                            ovl0_D_800fd860 = t;
                        }
                    }
                }
                *autoLevel = 0;
                *roll = (1.0f - ovl0_D_800fd860) * *roll + gr[0] * ovl0_D_800fd860;
            }
            if (t == 1.0f) {
                cv->pos.y -= (near - above) * 0.5f;
            }
        }
    } else if (D_80121740 != 10) {
        if (cv->altitude < floorAlt - 2.5f) {
            if (cv->altitude < floorAlt) {
                t = 1.0f - (floorAlt - cv->altitude) / 2.5f;
            } else {
                t = 0.0f;
            }
            if (cv->fwd.y > 0.0f && cv->speed > 0.0f) {
                oldFwd = cv->fwd;
                cv->fwd.y *= t;
                func_800188d0(&cv->fwd);
                func_80013f98(&axis, &oldFwd, &cv->fwd);
                func_800183d4(&q, &axis, func_80017de4(func_80018960(&oldFwd, &cv->fwd)) * 57.2957763671875f);
                func_8001721c(&q, &oldFwd, &cv->fwd);
                oldFwd = cv->up;
                func_8001721c(&q, &oldFwd, &cv->up);
                *pitch *= t;
                if (cv->pitchRate > 0.0f) {
                    cv->pitchRate *= t;
                }
            }
            if (t == 0.0f) {
                cv->pos.y -= (cv->altitude - floorAlt) * 0.5f;
            }
        }
    } else {
        if (cv->altitude < floorAlt + 2.5f) {
            if (cv->altitude > floorAlt) {
                t = (cv->altitude - floorAlt) / 2.5f;
            } else {
                t = 0.0f;
            }
            if (cv->fwd.y > 0.0f && cv->speed > 0.0f) {
                oldFwd = cv->fwd;
                cv->fwd.y *= t;
                func_800188d0(&cv->fwd);
                func_80013f98(&axis, &oldFwd, &cv->fwd);
                func_800183d4(&q, &axis, func_80017de4(func_80018960(&oldFwd, &cv->fwd)) * 57.2957763671875f);
                func_8001721c(&q, &oldFwd, &cv->fwd);
                oldFwd = cv->up;
                func_8001721c(&q, &oldFwd, &cv->up);
                *pitch *= t;
                if (cv->pitchRate > 0.0f) {
                    cv->pitchRate *= t;
                }
            }
            if (t == 0.0f) {
                cv->pos.y -= (floorAlt - cv->altitude) * 0.5f;
            }
        }
    }

    D_80128988[cv->player].orient_t.x = cv->pos.x;
    D_80128988[cv->player].orient_t.y = cv->pos.y;
    D_80128988[cv->player].orient_t.z = cv->pos.z;
}
