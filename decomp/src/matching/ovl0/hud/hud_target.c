/* Merged Pure-C TU: ovl0/hud/hud_target (14 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum SecondaryTapState {
    SECTAP_IDLE = 0,
    SECTAP_HELD = 1
} SecondaryTapState;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    Vec3 pos;
    Vec3 dir;
} TargetAimRay;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;
typedef struct {
    Vec3 pos;       /* 0x00 */
    Vec3 fwd;       /* 0x0C */
    Vec3 up;        /* 0x18 (up.y = 0x1C) */
    Vec3 vel;       /* 0x24 */
} ObjBody;
typedef struct { f32 m[3][4]; } Mat34;
typedef struct { Vec3 hit; u8 pad[0x1C]; } HitInfo;
typedef struct {
    u8 pad0[8];
    Vec3 *frame;
    void *inst;
    u8 pad10[4];
    u16 flags;
} GameObj;
typedef struct HudSprite {
    struct HudSprite *next; /* 0x00 */
    struct HudSprite *prev; /* 0x04 */
    s16 cols;               /* 0x08 */
    s16 rows;               /* 0x0A */
    u16 *tiles;             /* 0x0C */
    u8 pad10[4];            /* 0x10 */
    s32 flags;              /* 0x14 */
    f32 x;                  /* 0x18 */
    f32 y;                  /* 0x1C */
    s32 fog;                /* 0x20 */
    f32 scaleX;             /* 0x24 */
    f32 scaleY;             /* 0x28 */
    u8 rgba[4];             /* 0x2C..0x2F */
} HudSprite;
typedef struct {
    u8 type;
    u8 state;
    u8 ammo;
    u8 initialAmmo;
    u8 upgraded;
    u8 cheat100;
    u8 fireOnRelease;
    u8 pad7[3];
    u16 mid[10];
    u8 pad1E[6];
    f32 power;
    HudSprite hudSprites[10];
    u8 lockTargetBuf[8];
    u8 locked;
    u8 quickShot;
    u8 pad212[0x62];
    u8 emitterActive;
    u8 pad275[3];
} SecondarySlotInit;
typedef struct {
    u8 type;
    u8 state;
    u8 pad2[0x22];
    f32 power;
    u8 pad28[0x1E8];
    u8 locked;
    u8 quickShot;
    u16 lockRef;
    u8 pad214[0x1C];
    u8 emitter[0x44];
    u8 emitterActive;
    u8 pad275[3];
} SecondarySlotVis;
typedef struct {
    u8 pad0[0x214];
    f32 lockSwitchTime;
} SecondarySlotLock;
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
    u8 type;                /* 0x00 */
    u8 state;               /* 0x01 */
    u8 pad_2[0x3];          /* 0x02..0x04 */
    u8 cheat100;            /* 0x05 */
    u8 pad_6[0x2];          /* 0x06..0x07 */
    u8 gauge;               /* 0x08 */
    u8 pad_9[0x1B];         /* 0x09..0x23 */
    f32 power;              /* 0x24 */
    HudSprite hudSprites[10]; /* 0x28..0x207 */
    u16 lockTarget;         /* 0x208 */
    u8 pad_20a[0x6];        /* 0x20A..0x20F */
    u8 locked;              /* 0x210 */
    u8 pad_211;             /* 0x211 */
    u16 lockRef;            /* 0x212 */
    u8 pad_214[0x8];        /* 0x214..0x21B */
    Vec3 targetPos;         /* 0x21C */
    u8 launchPoint;         /* 0x228 */
    u8 pad_229[0x4F];       /* 0x229..0x277 */
} SecondarySlotReticle;
typedef struct {
    u8 pad_0[0x8];
    HudSprite *bitmaps;     /* 0x08 */
    u8 pad_c[0x4];
    s32 width;              /* 0x10 */
    s32 height;             /* 0x14 */
    u8 pad_18[0x8];
    f32 fovDeg;             /* 0x20 */
    f32 zNear;              /* 0x24 */
    f32 zFar;               /* 0x28 */
    u8 matrix[0x30];        /* 0x2C */
} HalView;
typedef struct {
    HalView *view;
} DrawMsgArgs;
typedef struct {
    u8 pad_0[0x24];
    Vec3 eye;               /* 0x24..0x2F (cam + 0x4C) */
} CamView;
typedef struct {
    u8 pad_0[0x4];
    u16 mode;               /* 0x04 */
    u8 pad_6[0x22];
    CamView view;           /* 0x28 */
} Camera;
typedef struct {
    u8 active;              /* 0x00 */
    u8 pad_1[3];
    Camera *cam;            /* 0x04 */
    u8 pad_8[0x13C];
} Viewport;
typedef struct {
    u8 ax;
    u8 ay;
} MarkerAnchor;
typedef struct {
    f32 ox;
    f32 oy;
} MarkerOfs;
typedef struct {
    u8 type;
    u8 pad1[9];
    u16 sounds[10];
    u8 pad1E[0x1F2];
    u8 f210;
    u8 pad211;
    u16 f212;
    u8 pad214[0x1C];
    u8 f230[0x44];
    u8 f274;
    u8 pad275[3];
} Sec278;
typedef struct {
    u16 kind;
    u16 target;
    s32 steerInterval;
    f32 maxActiveTime;
    f32 maxSpeed;
    f32 turnRate;
    u8 mode;
    u8 pad15[0x0B];
} HomingMsg;
typedef struct {
    u8 pad0[4];
    u8 upgraded;
    u8 pad5[0x20C];
    u8 quickShot;
    u8 pad212[0x1A];
    f32 charge;
    u8 pad230[0x48];
} SecondarySlotFire;
typedef struct {
    u8 pad0[4];
    u8 craft[0xB4];
    u16 craftType;
    u16 objId;
    s32 player;
} PlayerRec;
typedef struct { u8 f0; u8 f1; u8 f2; u8 f3; } S_1216e0;
typedef struct {
    u8 f0;
    s8 f1;
    u8 pad2[0x22];
    f32 f24;
    u8 pad28[0x1E8];
    s8 f210;
    s8 f211;
    u8 pad212[0x66];
} SecondarySlotReset;
typedef struct { u8 f0; u8 f1; u8 f2; u8 f3; u8 pad[0x274]; } SecondarySlotAmmo;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[0x21A];
    Vec3 f21C;
    u8 f228;
} S_fe620;

extern void *g_hud_target_tex_names[];
extern u32 g_LoopFlags;
extern u16 g_LockLists[];
extern u16 g_ObjListIds[];
extern s32 g_HeightCache;
extern MarkerAnchor kLockMarkerAnchor[];
extern MarkerOfs kLockMarkerOfs[];
extern f32 g_SecSpeedType2[];
extern f32 g_SecDamageType2[];
extern f32 g_SecSpeedType5[];
extern f32 g_SecDamageType5[];
extern f32 g_SecHomingA3[];
extern f32 g_SecHomingB3[];
extern f32 g_SecDamageType3[];
extern f32 g_SecHomingA8[];
extern f32 g_SecHomingB8[];
extern f32 g_SecDamageType8[];
extern f32 g_SecSpeedType7[];
extern f32 g_SecDamageType7[];
extern f32 g_SecDamageBomb[];
extern Vec3 g_SecParamsOne;
extern Vec3 g_SecCockpitOffset;
extern PlayerRec g_Players;
extern S_1216e0 g_GameState;
extern u8 g_ProfileSecondary;
extern u8 g_SecondaryAmmo;

extern u16 tex_load_single(void *, s32, s32);
extern s32 Player_GetCraftType(s32);
extern u8 Craft_IsBoosting(s32);
extern void List_Free(u16);
extern f32 vec3_length(Vec3 *);
extern f32 three_component_dot_product(Vec3 *, Vec3 *);
extern u16 List_Next(void *);
extern u16 actor_list_iter_begin(u16, void *);
extern s32 World_LineOfSight(Vec3 *, Vec3 *, void *, HitInfo *);
extern u16 Obj_MakeRef(u16, u16);
extern u16 Ref_GetId(u16);
extern s32 sndEmitterVoiceID(void *);
extern void sndFXStart(s32, s32, s32);
extern void sndFXPitchbend(s32, u16);
extern void sndUpdateEmitter(void *, Vec3 *, Vec3 *, s32);
extern void hal_MtxTransformPoint(void *, Vec3 *, Vec3 *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern u8 TowCable_IsIdle(void);
extern f64 fabs(f64);
extern void hal_MaterialFree(u16);
extern void actor_send_msg(u16, s32, HomingMsg *);
extern void pose_to_mtx34_scaled(Mat34 *, ObjBody *, f32);
extern s32 weapon_fire_projectile(s32, u16, ObjBody *, Vec3 *, s32, f32, f32);
extern void FF_PlayEffect(ObjBody *, Vec3 *, void *);

u8 hud_target_entry_init(u8 slot, u8 type, u8 ammo, u8 upgraded) {
    extern SecondarySlotInit g_Secondary[];
    extern u32 g_PlayerCtrlFlags;

    SecondarySlotInit *l = &g_Secondary[slot];
    u32 i;

    l->type = type;
    l->ammo = ammo;
    l->initialAmmo = ammo;
    l->upgraded = upgraded;
    l->cheat100 = (g_PlayerCtrlFlags & 0x80) != 0;
    l->fireOnRelease = (g_LoopFlags & 0x400) != 0;
    for (i = 0; i < 10; i++) {
        l->mid[i] = tex_load_single(g_hud_target_tex_names[i], 0, 0x2000);
    }
    l->hudSprites[0].cols = 1;
    l->hudSprites[0].rows = 1;
    l->hudSprites[0].flags = 3;
    l->hudSprites[0].fog = 0;
    l->hudSprites[0].tiles = &l->mid[0];
    l->hudSprites[1] = l->hudSprites[0];
    l->hudSprites[1].tiles = &l->mid[1];
    l->hudSprites[8] = l->hudSprites[0];
    l->hudSprites[8].tiles = &l->mid[8];
    l->hudSprites[8].rgba[0] = 0xFF;
    l->hudSprites[8].rgba[1] = 0xD2;
    l->hudSprites[8].rgba[2] = 0;
    l->hudSprites[9] = l->hudSprites[8];
    l->hudSprites[9].tiles = &l->mid[9];
    l->hudSprites[2].cols = 1;
    l->hudSprites[2].rows = 1;
    l->hudSprites[2].flags = 3;
    l->hudSprites[2].rgba[0] = 0xFF;
    l->hudSprites[2].rgba[1] = 0xD2;
    l->hudSprites[2].fog = 0;
    l->hudSprites[2].rgba[2] = 0;
    l->hudSprites[2].tiles = &l->mid[2];
    for (i = 0; i < 5; i++) {
        l->hudSprites[3 + i].cols = 1;
        l->hudSprites[3 + i].rows = 1;
        l->hudSprites[3 + i].fog = 0;
        l->hudSprites[3 + i].flags = 3;
        l->hudSprites[3 + i].rgba[0] = 0xFF;
        l->hudSprites[3 + i].rgba[1] = 0;
        l->hudSprites[3 + i].rgba[2] = 0;
        l->hudSprites[3 + i].rgba[3] = 0xBE;
        l->hudSprites[3 + i].tiles = &l->mid[3 + i];
    }
    switch (l->type) {
    case SECONDARY_HOMING_MISSILE:
    case SECONDARY_HOMING_TORPEDO:
        l->state = 0;
        l->locked = 0;
        l->quickShot = 0;
        break;
    case SECONDARY_CHARGED:
    case SECONDARY_MISSILE:
    case SECONDARY_BOMB:
    case SECONDARY_TORPEDO:
        l->state = 0;
        break;
    }
    if (Player_GetCraftType(0) == 0 && Craft_IsBoosting(0) == 0) {
        l->power = 0.0f;
    } else {
        l->power = 1.0f;
    }
    for (i = 0; i < 2; i++) {
        g_Secondary[i].emitterActive = 0;
    }
    return l->type;
}

void hud_target_visibility(void) {
    extern s32 _sndRemoveEmitter(void *);
    extern SecondarySlotVis g_Secondary[2];

    u8 i;

    for (i = 0; i < 2; i++) {
        SecondarySlotVis *slot;
        if (g_Secondary[i].type == 3 || g_Secondary[i].type == 8) {
            if (g_Secondary[i].locked != 0) {
                List_Free(g_Secondary[i].lockRef);
            }
        }
        slot = &g_Secondary[i];
        if (slot->emitterActive != 0) {
            _sndRemoveEmitter(g_Secondary[i].emitter);
            slot->emitterActive = 0;
        }
        switch (slot->type) {
        case SECONDARY_HOMING_MISSILE:
        case SECONDARY_HOMING_TORPEDO:
            slot->state = 0;
            slot->locked = 0;
            slot->quickShot = 0;
            break;
        case SECONDARY_CHARGED:
        case SECONDARY_MISSILE:
        case SECONDARY_BOMB:
        case SECONDARY_TORPEDO:
            slot->state = 0;
            break;
        }
        if (Player_GetCraftType(0) == 0 && Craft_IsBoosting(0) == 0) {
            slot->power = 0.0f;
        } else {
            slot->power = 1.0f;
        }
    }
}

u16 hud_target_raycast(TargetAimRay *body, u16 curTarget, Vec3 *outPos, SecondarySlotLock *slot, u8 *outClass, f32 dt) {
    extern GameObj *Obj_Get(u16);
    extern void coll_model_world_center_get(void *, Vec3 *);

    Vec3 d;
    Vec3 c;
    Vec3 curPos;
    Vec3 bestPos;
    s32 it[2];
    u8 bestClass;
    u8 curClass;
    u16 best = 0xFFFF;
    u8 curSeen = 0;
    f32 bestDist;
    s32 cls;

    for (cls = 0; g_LockLists[cls] != 0xFFFF; cls++) {
        u16 id;
        for (id = actor_list_iter_begin(g_ObjListIds[g_LockLists[cls]], it); id != 0xFFFF; id = List_Next(it)) {
            GameObj *obj = Obj_Get(id);
            f32 dist;

            if ((obj->flags & 0x100) != 0) {
                continue;
            }
            if (obj->inst != NULL) {
                coll_model_world_center_get(obj->inst, &c);
            } else {
                c = *obj->frame;
            }
            d.x = c.x - body->pos.x;
            d.y = c.y - body->pos.y;
            d.z = c.z - body->pos.z;
            dist = vec3_length(&d);
            if (dist > 0.0f && dist < 20.0f) {
                d.x /= dist;
                d.y /= dist;
                d.z /= dist;
                if (three_component_dot_product(&d, &body->dir) > 0.985f) {
                    if (id == curTarget) {
                        curSeen = 1;
                        curPos = c;
                        curClass = cls;
                    }
                    if (best == 0xFFFF || !(bestDist < dist)) {
                        best = id;
                        bestDist = dist;
                        bestPos = c;
                        bestClass = cls;
                    }
                }
            }
        }
    }

    if (curSeen && best != curTarget) {
        slot->lockSwitchTime += dt;
        if (slot->lockSwitchTime < 2.0f) {
            *outPos = curPos;
            *outClass = curClass;
            return curTarget;
        }
    }
    slot->lockSwitchTime = 0.0f;
    if (best != 0xFFFF) {
        *outPos = bestPos;
        *outClass = bestClass;
    }
    return best;
}

s32 hud_target_weapon_raycast(Vec3 *arg0, ObjBody *arg1, s32 arg2) {
    extern void hob_inst_get_hardpoint(s32, const char *, s32, ObjBody *, Mat34 *, s32);

    HitInfo hit;
    Vec3 p0, p1, vel, dir;
    Mat34 mat;
    ObjBody launch;
    f32 t;
    hob_inst_get_hardpoint(arg2, "a", 0, &launch, &mat, 0);
    p0 = launch.pos;
    vel.x = arg1->fwd.x * 4.0f + arg1->vel.x;
    vel.y = arg1->fwd.y * 4.0f + arg1->vel.y + 2.0f;
    vel.z = arg1->fwd.z * 4.0f + arg1->vel.z;
    for (t = 0.0f; t < 5.0f; t += 0.1f) {
        p1.x = p0.x + vel.x * 0.1f;
        p1.y = p0.y + vel.y * 0.1f;
        p1.z = p0.z + vel.z * 0.1f;
        vel.y += 1.2f;
        dir.x = p1.x - p0.x;
        dir.y = p1.y - p0.y;
        dir.z = p1.z - p0.z;
        if (World_LineOfSight(&p0, &dir, &g_HeightCache, &hit) != 0) {
            *arg0 = hit.hit;
            return 1;
        }
        p0 = p1;
    }
    return 0;
}

#define NULL ((void *)0)
u8 hud_target_update(u8 slot, f32 dt, ObjBody *body, void *inst, u8 held, u16 *outTarget, u16 objId) {
    extern u32 g_PlayerCtrlFlags;
    extern SecondarySlot g_Secondary[];
    extern GameObj *Obj_Get(u16);
    extern void coll_model_world_center_get(void *, Vec3 *);
    extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern void _sndRemoveEmitter(void *);

    Vec3 pos;
    u8 cls;
    SecondarySlot *s = &g_Secondary[slot];
    u8 fire = 0;
    u8 offline;

    s->cheat100 = (g_PlayerCtrlFlags >> 7) & 1;
    if (Player_GetCraftType(0) == 0 && !Craft_IsBoosting(0)) {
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
    case SECONDARY_HOMING_MISSILE:
    case SECONDARY_HOMING_TORPEDO:
        switch (s->state) {
        case SECLOCK_IDLE:
            if (held) {
                if (s->ammo != 0 && !offline) {
                    s->state = 1;
                    s->gauge = 0;
                    s->released = 0;
                    s->holdTime = 0.0f;
                    s->timer = 0.5f;
                } else {
                    sndFXStart(0x66, 0x5A, 0x40);
                    s->state = 4;
                }
            }
            break;
        case SECLOCK_ARMING:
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
        case SECLOCK_READY:
            if (offline) {
                if (s->locked) {
                    List_Free(s->lockRef);
                }
                s->lockTarget = 0xFFFF;
                s->locked = 0;
                s->state = 3;
                s->timer = 0.5f;
                break;
            }
            {
                u16 found = hud_target_raycast(body, s->lockTarget, &pos, s, &cls, dt);
                if (!s->locked) {
                    if (found != 0xFFFF && found == s->lockTarget) {
                        s->lockTimer -= dt;
                        if (s->lockTimer < 0.0f) {
                            s->locked = 1;
                            s->targetPos = pos;
                            s->lockTimer = 2.5f;
                            s->lockRef = Obj_MakeRef(objId, s->lockTarget);
                            if (cls >= 4) {
                                sndFXStart(0x68, 0x6E, 0xFF);
                            } else {
                                sndFXStart(0x67, 0x6E, 0xFF);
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
                            if (Ref_GetId(s->lockRef) != 0xFFFF) {
                                GameObj *obj = Obj_Get(s->lockTarget);
                                if (obj != NULL) {
                                    if (obj->inst != NULL) {
                                        coll_model_world_center_get(obj->inst, &s->targetPos);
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
                            List_Free(s->lockRef);
                        }
                    } else {
                        s->targetPos = pos;
                        s->lockTimer = 2.5f;
                        if (Ref_GetId(s->lockRef) == 0xFFFF) {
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
                List_Free(s->lockRef);
            }
            s->lockTarget = 0xFFFF;
            s->locked = 0;
            s->state = 3;
            s->timer = 0.5f;
            break;
        case SECLOCK_COOLDOWN:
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
        case SECLOCK_WAIT:
            if (!held) {
                s->state = 0;
            }
            break;
        }
        break;
    case SECONDARY_BOMB:
        switch (s->state) {
        case SECLOCK_IDLE:
            if (held) {
                if (s->ammo != 0 && !offline) {
                    if (body->up.y > 0.0f) {
                        s->state = 1;
                        s->gauge = 0;
                        s->released = 0;
                        s->timer = 0.5f;
                    }
                } else {
                    sndFXStart(0x66, 0x5A, 0x40);
                    s->state = 4;
                }
            }
            break;
        case SECLOCK_ARMING:
            if (!offline) {
                s->timer -= dt;
                if (s->timer > 0.0f) {
                    s->gauge = 200 - (u8)(u32)(200.0f * s->timer / 0.5f);
                } else {
                    s->gauge = 200;
                    s->state = 2;
                }
                s->launchPt = hud_target_weapon_raycast(&s->targetPos, body, inst);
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
        case SECLOCK_READY:
            s->launchPt = hud_target_weapon_raycast(&s->targetPos, body, inst);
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
        case SECLOCK_COOLDOWN:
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
            s->launchPt = hud_target_weapon_raycast(&s->targetPos, body, inst);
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
        case SECLOCK_WAIT:
            if (!held) {
                s->state = 0;
            }
            break;
        }
        break;
    case SECONDARY_MISSILE:
    case SECONDARY_TORPEDO:
    case SECONDARY_CLUSTER:
    case SECONDARY_HOMING_CLUSTER:
        switch (s->state) {
        case SECTAP_IDLE:
            if (held) {
                if (s->ammo != 0 && !offline) {
                    fire = 1;
                } else {
                    sndFXStart(0x66, 0x5A, 0x40);
                }
                s->state = 1;
            }
            break;
        case SECTAP_HELD:
            if (!held) {
                s->state = 0;
            }
            break;
        }
        break;
    case SECONDARY_CHARGED:
        switch (s->state) {
        case SECCHARGE_IDLE:
            if (held) {
                if (s->ammo != 0 && !offline) {
                    s->state = 1;
                    s->charge = 0.0f;
                    sndAddEmitter(s->emitter, &body->pos, &body->vel, 18.0f, 0.2f, 7, 0x39, 0x64, 0x3C);
                    sndFXPitchbend(sndEmitterVoiceID(s->emitter), 0);
                    s->emitActive = 1;
                } else {
                    sndFXStart(0x66, 0x5A, 0x40);
                    s->state = 2;
                }
            }
            break;
        case SECCHARGE_CHARGING: {
            f32 level;
            s->charge += dt;
            level = s->charge / 3.0f + 0.1f;
            if (level > 1.0f) {
                level = 1.0f;
            }
            if (!held || offline) {
                _sndRemoveEmitter(s->emitter);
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
                sndFXPitchbend(sndEmitterVoiceID(s->emitter), (u16)(u32)(level * 16383.0f));
            }
            break;
        }
        case SECCHARGE_WAIT:
            if (!held) {
                s->state = 0;
            }
            break;
        }
        break;
    case SECONDARY_TOW_CABLE:
        break;
    }

    if (s->ammo != 0xFF && fire && s->ammo != 0) {
        s->ammo--;
    }
    return fire;
}

static inline void Hud_SetColor(u8 *rgba, u8 gauge, u8 on, u8 armed, u8 bomb, f32 power) {
    if (on) {
        if (bomb) {
            rgba[0] = 0;
            rgba[1] = 0xFF;
            rgba[2] = 0;
            rgba[3] = (u8)(u32)((1.0f - (f32)gauge / 200.0f) * 100.0f);
        } else if (armed) {
            rgba[0] = 0;
            rgba[1] = 0xFF;
            rgba[2] = 0;
            rgba[3] = (u8)(u32)((1.0f - (f32)gauge / 190.0f) * 100.0f);
        } else {
            rgba[0] = 0;
            rgba[1] = 0xFF;
            rgba[2] = 0;
            rgba[3] = 100;
        }
    }
    rgba[3] = (u8)(u32)((f32)rgba[3] * power);
}

#define HUD_PUSH_OBJ(drawArgs, sprObj) \
    { \
        (sprObj).next = (drawArgs)->view->bitmaps; \
        if ((sprObj).next != NULL) { \
            (drawArgs)->view->bitmaps->prev = &(sprObj); \
        } \
        (sprObj).prev = NULL; \
        (drawArgs)->view->bitmaps = &(sprObj); \
    }
void hud_target_reticle_update(u8 slot, DrawMsgArgs *drawArgs, ObjFrame *frame) {
    extern SecondarySlotReticle g_Secondary[];
    extern Viewport g_Viewports[];

    Vec3 pt[2];
    Vec3 padVec;
    Vec3 tmp;
    SecondarySlotReticle *s;
    f32 sx;
    f32 sy;
    CamView *camView;
    u32 i;

    (void)padVec;
    if (g_LoopFlags & 0x100) {
        return;
    }
    s = &g_Secondary[slot];
    if (s->cheat100 && Player_GetCraftType(0) == 4 && !TowCable_IsIdle()) {
        return;
    }

    sx = (f32)drawArgs->view->width / 320.0f;
    sy = (f32)drawArgs->view->height / 240.0f;

    if (s->cheat100 || ((s->type == 3 || s->type == 8) && s->state != 0)) {
        if (Player_GetCraftType(0) == 4) {
            tmp.x = frame->up.x * 0.35f;
            tmp.y = frame->up.y * 0.35f;
            tmp.z = frame->up.z * 0.35f;
        } else if (Player_GetCraftType(0) == 7) {
            tmp.x = frame->up.x * 0.7f;
            tmp.y = frame->up.y * 0.7f;
            tmp.z = frame->up.z * 0.7f;
        } else {
            f32 z = 0.0f;
            tmp.z = z;
            tmp.y = z;
            tmp.x = z;
        }

        if (g_Viewports[0].cam->mode != 3) {
            pt[0].x = frame->pos.x + tmp.x * 0.3f + frame->fwd.x * 2.0f;
            pt[0].y = frame->pos.y + tmp.y * 0.3f + frame->fwd.y * 2.0f;
            pt[0].z = frame->pos.z + tmp.z * 0.3f + frame->fwd.z * 2.0f;
            pt[1].x = frame->pos.x + tmp.x + frame->fwd.x * 6.0f;
            pt[1].y = frame->pos.y + tmp.y + frame->fwd.y * 6.0f;
            pt[1].z = frame->pos.z + tmp.z + frame->fwd.z * 6.0f;
        } else {
            for (i = 0; i < 1; i++) {
                if (g_Viewports[i].active) {
                    camView = &g_Viewports[i].cam->view;
                    break;
                }
            }
            if (Player_GetCraftType(0) != 4) {
                pt[1].x = camView->eye.x + frame->fwd.x * 2.0f;
                pt[0].x = pt[1].x;
                pt[1].y = camView->eye.y + frame->fwd.y * 2.0f;
                pt[0].y = pt[1].y;
                pt[1].z = camView->eye.z + frame->fwd.z * 2.0f;
                pt[0].z = pt[1].z;
            } else {
                pt[1].x = camView->eye.x + frame->fwd.x * 2.0f;
                pt[0].x = pt[1].x;
                pt[1].y = camView->eye.y + frame->fwd.y * 2.0f + 0.2f;
                pt[0].y = pt[1].y;
                pt[1].z = camView->eye.z + frame->fwd.z * 2.0f;
                pt[0].z = pt[1].z;
            }
        }

        {
            f32 cot = drawArgs->view->fovDeg * 0.008726646f;
            cot = __cosf(cot) / __sinf(cot);
            for (i = 0; i < 2; i++) {
                hal_MtxTransformPoint(drawArgs->view->matrix, &pt[i], &tmp);
                pt[i].x = tmp.x * cot / tmp.z * 0.75f;
                pt[i].y = tmp.y * cot / tmp.z;
                pt[i].z = tmp.z;
            }
        }

        s->hudSprites[0].x = (f32)(drawArgs->view->width / 2) * pt[0].x - sx * 16.0f;
        s->hudSprites[0].y = (f32)(drawArgs->view->height / 2) * pt[0].y - sy * 16.0f;
        s->hudSprites[0].scaleX = (f32)drawArgs->view->width * 0.003125f;
        s->hudSprites[0].scaleY = (f32)drawArgs->view->height * 0.004166667f;
        Hud_SetColor(s->hudSprites[0].rgba, s->gauge, s->cheat100, s->state != 0, s->type == 4 && s->state != 0, s->power);
        HUD_PUSH_OBJ(drawArgs, s->hudSprites[0]);

        s->hudSprites[1].x = (f32)(drawArgs->view->width / 2) * pt[1].x - sx * 8.0f;
        s->hudSprites[1].y = (f32)(drawArgs->view->height / 2) * pt[1].y - sy * 8.0f;
        s->hudSprites[1].scaleX = (f32)drawArgs->view->width * 0.003125f;
        s->hudSprites[1].scaleY = (f32)drawArgs->view->height * 0.004166667f;
        Hud_SetColor(s->hudSprites[1].rgba, s->gauge, s->cheat100, s->state != 0, s->type == 4 && s->state != 0, s->power);
        HUD_PUSH_OBJ(drawArgs, s->hudSprites[1]);
    }

    switch (s->type) {
    case SECONDARY_HOMING_MISSILE:
    case SECONDARY_HOMING_TORPEDO:
        if (s->state != 0) {
                if (g_Viewports[0].cam->mode != 3) {
                pt[0].x = frame->pos.x + frame->fwd.x * 2.0f;
                pt[0].y = frame->pos.y + frame->fwd.y * 2.0f;
                pt[0].z = frame->pos.z + frame->fwd.z * 2.0f;
                pt[1].x = frame->pos.x + frame->fwd.x * 6.0f;
                pt[1].y = frame->pos.y + frame->fwd.y * 6.0f;
                pt[1].z = frame->pos.z + frame->fwd.z * 6.0f;
            } else {
                for (i = 0; i < 1; i++) {
                    if (g_Viewports[i].active) {
                        camView = &g_Viewports[i].cam->view;
                        break;
                    }
                }
                if (Player_GetCraftType(0) != 4) {
                    pt[1].x = camView->eye.x + frame->fwd.x * 2.0f;
                    pt[0].x = pt[1].x;
                    pt[1].y = camView->eye.y + frame->fwd.y * 2.0f;
                    pt[0].y = pt[1].y;
                    pt[1].z = camView->eye.z + frame->fwd.z * 2.0f;
                    pt[0].z = pt[1].z;
                } else {
                    pt[1].x = camView->eye.x + frame->fwd.x * 2.0f;
                    pt[0].x = pt[1].x;
                    pt[1].y = camView->eye.y + frame->fwd.y * 2.0f + 0.2f;
                    pt[0].y = pt[1].y;
                    pt[1].z = camView->eye.z + frame->fwd.z * 2.0f;
                    pt[0].z = pt[1].z;
                }
            }

            {
                f32 cot = drawArgs->view->fovDeg * 0.008726646f;
            cot = __cosf(cot) / __sinf(cot);
                for (i = 0; i < 2; i++) {
                    hal_MtxTransformPoint(drawArgs->view->matrix, &pt[i], &tmp);
                    pt[i].x = tmp.x * cot / tmp.z * 0.75f;
                    pt[i].y = tmp.y * cot / tmp.z;
                    pt[i].z = tmp.z;
                }
            }

            s->hudSprites[8].x = (f32)(drawArgs->view->width / 2) * pt[0].x - sx * 16.0f;
            s->hudSprites[8].y = (f32)(drawArgs->view->height / 2) * pt[0].y - sy * 16.0f;
            s->hudSprites[8].scaleX = (f32)drawArgs->view->width * 0.003125f;
            s->hudSprites[8].scaleY = (f32)drawArgs->view->height * 0.004166667f;
            s->hudSprites[8].rgba[3] = (u8)(u32)((f32)s->gauge * s->power);
            HUD_PUSH_OBJ(drawArgs, s->hudSprites[8]);

            s->hudSprites[9].x = (f32)(drawArgs->view->width / 2) * pt[1].x - sx * 8.0f;
            s->hudSprites[9].y = (f32)(drawArgs->view->height / 2) * pt[1].y - sy * 8.0f;
            s->hudSprites[9].scaleX = (f32)drawArgs->view->width * 0.003125f;
            s->hudSprites[9].scaleY = (f32)drawArgs->view->height * 0.004166667f;
            s->hudSprites[9].rgba[3] = s->hudSprites[8].rgba[3];
            HUD_PUSH_OBJ(drawArgs, s->hudSprites[9]);

            if (s->locked && Ref_GetId(s->lockRef) != 0xFFFF) {
                f32 cot;
                pt[0] = s->targetPos;
                cot = drawArgs->view->fovDeg * 0.008726646f;
                cot = __cosf(cot) / __sinf(cot);
                hal_MtxTransformPoint(drawArgs->view->matrix, &pt[0], &tmp);
                if (tmp.z < 0.1f ||
                    (pt[0].x = tmp.x * cot / tmp.z * 0.75f,
                     pt[0].y = tmp.y * cot / tmp.z,
                     pt[0].z = tmp.z,
                     fabs((f64)pt[0].x) > (f64)1.1f) ||
                    fabs((f64)pt[0].y) > (f64)1.1f) {
                    List_Free(s->lockRef);
                    s->locked = 0;
                    s->lockTarget = 0xFFFF;
                    return;
                }
                {
                    f32 k = cot * 3.0f / tmp.z;
                    f32 ky;
                    HalView *v;
                    k = (k < 1.0f) ? 1.0f : ((k > 5.0f) ? 5.0f : k);
                    v = drawArgs->view;
                    ky = (k * (f32)v->height) / 240.0f;
                    k = k * ((f32)v->width / 320.0f);
                    for (i = 0; i < 5; i++) {
                        s->hudSprites[3 + i].x = (f32)(drawArgs->view->width / 2) * pt[0].x + kLockMarkerOfs[i].ox * k - (f32)kLockMarkerAnchor[i].ax * sx;
                        s->hudSprites[3 + i].y = (f32)(drawArgs->view->height / 2) * pt[0].y + kLockMarkerOfs[i].oy * ky - (f32)kLockMarkerAnchor[i].ay * sy;
                        s->hudSprites[3 + i].scaleX = (f32)drawArgs->view->width * 0.003125f;
                        s->hudSprites[3 + i].scaleY = (f32)drawArgs->view->height * 0.004166667f;
                        HUD_PUSH_OBJ(drawArgs, s->hudSprites[3 + i]);
                    }
                }
            }
        }
        break;
    case SECONDARY_BOMB:
        if (s->state != 0 && s->launchPoint != 0) {
            f32 cot;
            HalView *v;
            cot = drawArgs->view->fovDeg * 0.008726646f;
            cot = __cosf(cot) / __sinf(cot);
            hal_MtxTransformPoint(drawArgs->view->matrix, &s->targetPos, &pt[0]);
            v = drawArgs->view;
            if (pt[0].z > v->zNear && pt[0].z < v->zFar) {
                pt[0].x = pt[0].x * cot / pt[0].z * 0.75f;
                pt[0].y = pt[0].y * cot / pt[0].z;
                if (fabs((f64)pt[0].x) < (f64)1.1f && fabs((f64)pt[0].y) < (f64)1.1f) {
                    s->hudSprites[2].x = (f32)(drawArgs->view->width / 2) * pt[0].x - sx * 10.0f;
                    s->hudSprites[2].y = (f32)(drawArgs->view->height / 2) * pt[0].y - sy * 10.0f;
                    s->hudSprites[2].scaleX = (f32)drawArgs->view->width * 0.003125f;
                    s->hudSprites[2].scaleY = (f32)drawArgs->view->height * 0.004166667f;
                    s->hudSprites[2].rgba[3] = s->gauge;
                    HUD_PUSH_OBJ(drawArgs, s->hudSprites[2]);
                }
            }
        }
        break;
    }
}

void hud_target_emitter_cleanup(void) {
    extern void _sndRemoveEmitter(void *);
    extern Sec278 g_Secondary[2];

    u32 i;
    for (i = 0; i < 10; i++) {
        hal_MaterialFree(g_Secondary[0].sounds[i]);
    }
    for (i = 0; i < 2; i++) {
        if ((g_Secondary[i].type == 3 || g_Secondary[i].type == 8) && g_Secondary[i].f210 != 0) {
            List_Free(g_Secondary[i].f212);
        }
        if (g_Secondary[i].f274 != 0) {
            _sndRemoveEmitter(g_Secondary[i].f230);
        }
    }
}

void hud_target_fire(u8 arg0, u16 arg1, ObjBody *arg2, void *arg3, s32 arg4, s32 arg5, u16 arg6) {
    extern void hob_inst_get_hardpoint(void *, char *, s32, ObjBody *, Mat34 *, s32);
    extern void sndAddEmitter(s32, ObjBody *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern SecondarySlotFire g_Secondary[];
    extern Viewport g_Viewports[];

    ObjBody shot;
    Mat34 locMtx;
    Mat34 unused;
    HomingMsg msg;
    Vec3 params;
    u16 proj;

    switch (arg4) {
    case SECONDARY_HOMING_MISSILE:
    case SECONDARY_HOMING_TORPEDO:
        if (g_Secondary[arg0].quickShot != 0) {
            g_Secondary[arg0].quickShot = 0;
            goto unguided;
        } else {
            hob_inst_get_hardpoint(arg3, "scnd", arg5, &shot, &locMtx, 0);
            if (arg4 == 3) {
                proj = weapon_fire_projectile(0xA, arg1, &shot, &g_SecParamsOne, 1, 4.0f, g_SecDamageType3[g_Secondary[arg0].upgraded]);
                msg.maxSpeed = g_SecHomingA3[g_Secondary[arg0].upgraded];
                msg.turnRate = g_SecHomingB3[g_Secondary[arg0].upgraded];
            } else {
                proj = weapon_fire_projectile(0xD, arg1, &shot, &g_SecParamsOne, 1, 4.0f, g_SecDamageType8[g_Secondary[arg0].upgraded]);
                msg.maxSpeed = g_SecHomingA8[g_Secondary[arg0].upgraded];
                msg.turnRate = g_SecHomingB8[g_Secondary[arg0].upgraded];
            }
            msg.kind = 0;
            msg.target = arg6;
            msg.steerInterval = 0;
            msg.maxActiveTime = 10.0f;
            msg.mode = 0;
            actor_send_msg(proj, 0xA, &msg);
            if (arg4 == 3) {
                sndAddEmitter(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
            } else {
                sndAddEmitter(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
            }
        }
        break;
    case SECONDARY_BOMB:
        hob_inst_get_hardpoint(arg3, "zb", 0, &shot, &locMtx, 0);
        shot.vel.x = arg2->fwd.x * 4.0f + arg2->vel.x;
        shot.vel.y = arg2->fwd.y * 4.0f + arg2->vel.y + 2.0f;
        shot.vel.z = arg2->fwd.z * 4.0f + arg2->vel.z;
        weapon_fire_projectile(8, arg1, &shot, NULL, 0, 0.0f, g_SecDamageBomb[g_Secondary[arg0].upgraded]);
        sndAddEmitter(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x46, 0x78, 0);
        break;
    case SECONDARY_MISSILE:
    case SECONDARY_TORPEDO:
    unguided:
        hob_inst_get_hardpoint(arg3, "scnd", arg5, &shot, &locMtx, 0);
        if (arg4 == 2) {
            weapon_fire_projectile(0xA, arg1, &shot, &g_SecParamsOne, 1, g_SecSpeedType2[g_Secondary[arg0].upgraded], g_SecDamageType2[g_Secondary[arg0].upgraded]);
            sndAddEmitter(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
        } else {
            weapon_fire_projectile(0xD, arg1, &shot, &g_SecParamsOne, 1, g_SecSpeedType5[g_Secondary[arg0].upgraded], g_SecDamageType5[g_Secondary[arg0].upgraded]);
            sndAddEmitter(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
        }
        break;
    case SECONDARY_CLUSTER:
    case SECONDARY_HOMING_CLUSTER:
        hob_inst_get_hardpoint(arg3, "scnd", arg5, &shot, &locMtx, 0);
        proj = weapon_fire_projectile(0xE, arg1, &shot, &g_SecParamsOne, 1, g_SecSpeedType7[g_Secondary[arg0].upgraded], g_SecDamageType7[g_Secondary[arg0].upgraded]);
        if (arg4 == 9) {
            msg.kind = 0;
            actor_send_msg(proj, 0xA, &msg);
        }
        sndAddEmitter(0, arg2, &arg2->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
        break;
    case SECONDARY_CHARGED: {
        f32 level;
        f32 size;
        hob_inst_get_hardpoint(arg3, "scnd", arg5, &shot, &locMtx, 0);
        if (g_Viewports[g_Players.player].cam->mode == 3 && g_Players.craftType == 1) {
            FF_PlayEffect(&shot, &g_SecCockpitOffset, &g_Players.craft);
        }
        pose_to_mtx34_scaled(&unused, &shot, 1.0f);
        level = g_Secondary[arg0].charge / 3.0f;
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
        weapon_fire_projectile(0xC, arg1, &shot, &params, 1, 10.0f, level * 4.0f);
        sndAddEmitter(0, arg2, &arg2->vel, 20.0f, 0.2f, 0, 0x33, 0x78, 0x3C);
        break;
    }
    }
}

s32 hud_target_craft_state(u8 arg0) {
    extern s32 g_PlayerCtrlFlags;

    s32 var_a3;

    if (!arg0) {
        switch (g_ProfileSecondary) {
        case SECONDARY_MISSILE:
        case SECONDARY_HOMING_MISSILE:
            var_a3 = ((u32) g_PlayerCtrlFlags >> 0xA) & 1;
            break;
        case SECONDARY_TORPEDO:
        case SECONDARY_HOMING_TORPEDO:
            var_a3 = ((u32) g_PlayerCtrlFlags >> 0xC) & 1;
            break;
        case SECONDARY_BOMB:
            var_a3 = ((u32) g_PlayerCtrlFlags >> 0xF) & 1;
            break;
        default:
            var_a3 = 0;
            break;
        }
    } else {
        var_a3 = 0;
    }
    return hud_target_entry_init(arg0, g_GameState.f2, g_GameState.f3, var_a3);
}

void hud_target_entry_reset(void) {
    extern SecondarySlotReset g_Secondary[];

    u8 i;
    for (i = 0; i < 2; i++) {
        SecondarySlotReset *e = &g_Secondary[i];
        switch (e->f0) {
        case SECONDARY_HOMING_MISSILE:
        case SECONDARY_HOMING_TORPEDO:
            e->f1 = 0;
            e->f210 = 0;
            e->f211 = 0;
            break;
        case SECONDARY_CHARGED:
        case SECONDARY_MISSILE:
        case SECONDARY_BOMB:
        case SECONDARY_TORPEDO:
            e->f1 = 0;
            break;
        }
        if (Player_GetCraftType(0) == 0 && Craft_IsBoosting(0) == 0) {
            e->f24 = 0.0f;
        } else {
            e->f24 = 1.0f;
        }
    }
}

void hud_target_entry_update(void) {
    extern SecondarySlotAmmo g_Secondary[];

    u8 i;
    for (i = 0; i < 2; i++) {
        g_Secondary[i].f2 = g_Secondary[i].f3;
    }
}

s32 Secondary_GetBombTarget(Vec3 *arg0) {
    extern S_fe620 g_Secondary;

    if (g_Secondary.f0 == 4 && g_Secondary.f1 != 0 && g_Secondary.f228 != 0) {
        *arg0 = g_Secondary.f21C;
        return 1;
    }
    return 0;
}

s32 Secondary_IsType4Active(void) {
    extern u8 g_Secondary;

    s32 var_a0;

    var_a0 = 0;
    if ((*(u8 *)(&g_Secondary)) == 4) {
        var_a0 = (u8) (*(u8 *)((s8 *)(&g_Secondary) + (1))) > 0U;
    }
    return var_a0;
}

u8 Secondary_GetAmmo(void) {
    return g_SecondaryAmmo;
}
