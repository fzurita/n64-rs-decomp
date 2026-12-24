/* @rodata_base_mod8 4 */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define NULL ((void *)0)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

typedef struct {
    f32 m[12];
} Mat;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} ObjBody;

typedef struct {
    Vec3 pos;       /* 0x00 */
    Vec3 normal;    /* 0x0C */
    f32 dist;       /* 0x18 */
    f32 pad_1c;     /* 0x1C */
    f32 impact;     /* 0x20 */
    f32 pad_24;     /* 0x24 */
} WorldHit;         /* size 0x28 */

typedef struct {
    u8 kind;        /* 0x00 */
    u8 point;       /* 0x01 */
    u16 target;     /* 0x02 */
    WorldHit info;  /* 0x04..0x2B */
} CollideHit;       /* size 0x2C */

typedef struct {
    void *inst;     /* 0x00 */
    ObjBody body;   /* 0x04..0x33 */
    u8 pad_34[0x80];/* 0x34..0xB3 */
    u16 craftType;  /* 0xB4 */
    u16 objId;      /* 0xB6 */
    s32 player;     /* 0xB8 */
    u8 pad_bc[0x1C];/* 0xBC..0xD7 */
    f32 yawRate;    /* 0xD8 */
    f32 pitchRate;  /* 0xDC */
    u8 pad_e0[0x8]; /* 0xE0..0xE7 */
    f32 speed;      /* 0xE8 */
} CraftVars;

typedef struct {
    Mat orient;     /* 0x00..0x2F */
    u8 pad[0x270];  /* 0x30..0x29F */
} PlayerCraft;      /* size 0x2A0 */

typedef struct {
    u8 pad_0[4];
    u16 mode;
} Camera;

typedef struct {
    u8 pad_0[0xC];
    void *inst;
} GameObj;

typedef struct {
    u16 objId;
    u8 handled;
    u8 pad[5];
} ContactMsg;

typedef struct {
    s16 a0;
    s16 a2;
    s32 pad;
} QueryMsgB;

typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    void *pos;
} ObjHitMsg;

extern Camera *D_801298ec;
extern PlayerCraft D_80128bdc[];
extern u8 D_80128c28;
extern u16 D_8012a130[];
extern u16 ovl0_D_800fd0dc[];
extern char *ovl0_D_800fd0e0[];

extern void func_80013c14(Mat *, Mat *, Mat *);
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern f32 func_80016ce0(f32);
extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern f32 func_80017de4(f32);
extern void func_80017e0c(Mat *);
extern void func_80018128(Mat *, f32);
extern void func_800181b4(Mat *, f32);
extern void func_800183d4(Quat *, Vec3 *, f32);
extern void func_800188d0(Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
extern void func_80035cac(u16, s32, void *);
extern u16 func_800362c4(void *);
extern u16 func_80036ff8(u16, void *);
extern GameObj *func_8003750c(u16);
extern void func_8004fbc4(void *, char *, s32, ObjBody *, s32, s32);
extern void func_800513b0(Mat *, ObjBody *, f32);
extern void func_80051578(ObjBody *, Mat *);
extern f32 func_8005c7e0(f32, f32, void *, WorldHit *);
extern s32 func_8005d7a0(Vec3 *, Vec3 *, void *, WorldHit *);
extern s32 func_8005f388(void *, ObjBody *, Vec3 *, WorldHit *);
extern u16 func_800613c4(s32);
extern f32 ovl0_func_800a5878(void);
extern f64 fabs(f64);

static inline u16 Craft_SweepObjects(ObjBody *pt, Vec3 *delta, u16 selfId, f32 dt, WorldHit *out, u16 list) {
    ContactMsg iter;
    QueryMsgB msgB;
    u16 cand = func_80036ff8(list, &iter);
    (void)dt;
    while (cand != 0xFFFF) {
        if (selfId != cand) {
            GameObj *obj = func_8003750c(cand);
            if (obj->inst != NULL) {
                msgB.a2 = -1;
                func_80035cac(cand, 0xB, &msgB);
                if (msgB.a2 < 0x1000) {
                    if (func_8005f388(obj->inst, pt, delta, out) != 0) {
                        return cand;
                    }
                }
            }
        }
        cand = func_800362c4(&iter);
    }
    return 0xFFFF;
}

u8 ovl0_func_800f0ad0(CraftVars *cv, f32 dt, f32 *pitch, f32 *yaw, f32 *roll, u8 *groundHit) {
    Vec3 delta;
    Vec3 axis;
    Vec3 tmp;
    Vec3 dir;
    Vec3 side;
    Vec3 ofs;
    ObjBody pts[6];
    CollideHit hits[12];
    Mat copy;
    Mat rot;
    Quat q;
    WorldHit groundInfo;
    WorldHit objInfo;
    u32 best;
    u32 round;
    u8 result;
    Mat *m;
    u32 count;
    u32 i;
    u32 j;
    u16 id;
    f32 upAngle;
    f32 fwdAngle;

    (void)roll;
    result = 0;
    if (dt != 0.0f) {
        delta.x = cv->body.vel.x * dt;
        delta.y = cv->body.vel.y * dt;
        delta.z = cv->body.vel.z * dt;
        if (delta.x != 0.0f || delta.y != 0.0f || delta.z != 0.0f) {
            m = &D_80128bdc[cv->player].orient;
            round = 0;
retry:
                pts[0] = cv->body;
                for (i = 1; i < 6; i++) {
                    func_8004fbc4(cv->inst, ovl0_D_800fd0e0[i - 1], 0, &pts[i], 0, 0);
                }

                if (D_801298ec->mode == 3) {
                    switch (cv->craftType) {
                    case 0:
                        ofs.x = ofs.z = 0.0f;
                        ofs.y = -8.2f;
                        break;
                    case 3:
                        ofs.x = ofs.z = 0.0f;
                        ofs.y = -1.0f;
                        break;
                    default:
                        ofs.x = ofs.y = ofs.z = 0.0f;
                        break;
                    }
                    func_80013f98(&side, &pts[5].up, &pts[5].fwd);
                    pts[5].pos.x += side.x * ofs.x + pts[5].up.x * ofs.y + pts[5].fwd.x * ofs.z;
                    pts[5].pos.y += side.y * ofs.x + pts[5].up.y * ofs.y + pts[5].fwd.y * ofs.z;
                    pts[5].pos.z += side.z * ofs.x + pts[5].up.z * ofs.y + pts[5].fwd.z * ofs.z;
                }

                count = 0;
                for (i = 0; i < 6; i++) {
                    for (j = 0; ovl0_D_800fd0dc[j] != 0xFFFF; j++) {
                        id = Craft_SweepObjects(&pts[i], &delta, cv->objId, dt, &objInfo, D_8012a130[ovl0_D_800fd0dc[j]]);
                        if (id != 0xFFFF) {
                            break;
                        }
                    }
                    if (ovl0_D_800fd0dc[j] != 0xFFFF) {
                        hits[count].target = id;
                        hits[count].info = objInfo;
                        hits[count].kind = 0;
                        hits[count].point = (u8)i;
                        count++;
                    }
                }

                for (i = 0; i < 6; i++) {
                    if (func_8005d7a0(&pts[i].pos, &delta, &D_80128c28, &hits[count].info) != 0) {
                        hits[count].kind = 1;
                        hits[count].point = (u8)i;
                        count++;
                    }
                }

                if (count == 0) {
                    goto done_rounds;
                }

                best = 0;
                for (j = 1; j < count; j++) {
                    if (hits[best].info.dist > hits[j].info.dist) {
                        best = j;
                    }
                }

                switch (hits[best].point) {
                case 3:
                    func_800181b4(&rot, dt * 120.0f);
                    *yaw -= dt * 120.0f;
                    if (cv->yawRate > 0.0f) {
                        cv->yawRate = 0.0f;
                    }
                    break;
                case 4:
                    func_800181b4(&rot, dt * -120.0f);
                    *yaw += dt * 120.0f;
                    if (cv->yawRate < 0.0f) {
                        cv->yawRate = 0.0f;
                    }
                    break;
                case 1:
                    if (hits[best].kind == 1) {
                        goto groundBump;
                    }
                    func_80018128(&rot, dt * -180.0f);
                    *pitch += dt * 180.0f;
                    if (cv->pitchRate < 0.0f) {
                        cv->pitchRate = 0.0f;
                    }
                    break;
                case 2:
                    if (hits[best].kind == 1) {
                        goto groundBump;
                    }
                    func_80018128(&rot, dt * 180.0f);
                    *pitch -= dt * 180.0f;
                    if (cv->pitchRate > 0.0f) {
                        cv->pitchRate = 0.0f;
                    }
                    break;
                case 0:
                case 5:
                    upAngle = func_80016ce0(func_80018960(&cv->body.up, &hits[best].info.normal)) * 57.2957763671875f;
                    fwdAngle = func_80017de4(func_80018960(&cv->body.fwd, &hits[best].info.normal)) * 57.2957763671875f;
                    if (fabs((f64)upAngle) < 15.0) {
                        if (fwdAngle < 90.0f) {
                            switch (hits[best].kind) {
                            case 0:
                                if (hits[best].info.impact < 0.7f) {
                                    goto steep;
                                }
                            case 1:
                                result = 2;
                                cv->body.pos = hits[best].info.pos;
                                cv->speed = cv->body.vel.x = cv->body.vel.y = cv->body.vel.z = 0.0f;
                                goto finish;
                            default:
                                func_80017e0c(&rot);
                                break;
                            }
                        } else {
                            func_80017e0c(&rot);
                        }
                        break;
                    }
steep:
                    if (fwdAngle > 90.0f) {
                        if (hits[best].kind == 1) {
                            goto groundBump;
                        }
                        func_80018128(&rot, dt * -180.0f);
                        *pitch += dt * 180.0f;
                        if (cv->pitchRate < 0.0f) {
                            cv->pitchRate = 0.0f;
                        }
                    } else {
                        if (hits[best].kind == 1) {
groundBump:
                            if (hits[best].point == 0) {
                                cv->body.pos = hits[best].info.pos;
                                if (fwdAngle < 90.0f) {
                                    func_80013f98(&tmp, &cv->body.up, &hits[best].info.normal);
                                    func_800183d4(&q, &tmp, (90.0f - fwdAngle) * 1.25f);
                                    tmp = cv->body.fwd;
                                    func_8001721c(&q, &tmp, &cv->body.fwd);
                                    tmp = cv->body.up;
                                    func_8001721c(&q, &tmp, &cv->body.up);
                                }
                            }
                            func_80018128(&rot, dt * 180.0f);
                            *pitch -= dt * 180.0f;
                            if (cv->pitchRate > 0.0f) {
                                cv->pitchRate = 0.0f;
                            }
                        } else {
                            func_80018128(&rot, dt * 180.0f);
                            *pitch -= dt * 180.0f;
                            if (cv->pitchRate > 0.0f) {
                                cv->pitchRate = 0.0f;
                            }
                        }
                    }
                    break;
                }

                copy = *m;
                func_80013c14(&copy, &rot, m);
                func_80051578(&cv->body, m);
                cv->body.vel.x = cv->body.fwd.x * cv->speed;
                delta.x = cv->body.vel.x * dt;
                cv->body.vel.y = cv->body.fwd.y * cv->speed;
                delta.y = cv->body.vel.y * dt;
                cv->body.vel.z = cv->body.fwd.z * cv->speed;
                delta.z = cv->body.vel.z * dt;
                result = 1;
                round++;
                if (round < 5) {
                    goto retry;
                }
done_rounds:
            ;
        }

        {
            f32 ground = func_8005c7e0(cv->body.pos.x + delta.x, cv->body.pos.z + delta.z, &D_80128c28, &groundInfo);
            if (ground < ovl0_func_800a5878()) {
                ground = ovl0_func_800a5878();
            }
            if (ground < cv->body.pos.y + delta.y) {
                tmp.x = (cv->body.pos.x + delta.x) - groundInfo.normal.x * 0.02f;
                tmp.y = ground - groundInfo.normal.y * 0.02f;
                tmp.z = (cv->body.pos.z + delta.z) - groundInfo.normal.z * 0.02f;
                dir.x = tmp.x - cv->body.pos.x;
                dir.y = tmp.y - cv->body.pos.y;
                dir.z = tmp.z - cv->body.pos.z;
                func_800188d0(&dir);
                cv->body.pos = tmp;
                fwdAngle = func_80017de4(func_80018960(&cv->body.fwd, &dir)) * 57.2957763671875f;
                func_80013f98(&axis, &cv->body.fwd, &dir);
                func_800183d4(&q, &axis, fwdAngle);
                tmp = cv->body.fwd;
                func_8001721c(&q, &tmp, &cv->body.fwd);
                tmp = cv->body.up;
                func_8001721c(&q, &tmp, &cv->body.up);
                cv->body.vel.x = cv->body.fwd.x * cv->speed;
                cv->body.vel.y = cv->body.fwd.y * cv->speed;
                cv->body.vel.z = cv->body.fwd.z * cv->speed;
            }
        }

finish:
        if (result != 0) {
            *groundHit = hits[best].kind;
            if (*groundHit == 0) {
                ContactMsg query;
                query.objId = func_800613c4(0);
                query.handled = 0;
                func_80035cac(hits[best].target, 6, &query);
                if (query.handled == 0) {
                    ObjHitMsg hitMsg;
                    f32 dmg = (5.0f - hits[best].info.impact) * 8.0f;
                    if (dmg < 6.0f) {
                        dmg = 6.0f;
                    } else if (dmg > 40.0f) {
                        dmg = 40.0f;
                    }
                    hitMsg.sourceId = 0xFFFF;
                    hitMsg.shooterId = 0xFFFF;
                    hitMsg.type = 0;
                    hitMsg.damage = (result == 2) ? 500 : (u16)(u32)dmg;
                    hitMsg.pos = NULL;
                    func_80035cac(hits[best].target, 5, &hitMsg);
                }
            }
        }

        func_800513b0(&D_80128bdc[cv->player].orient, &cv->body, 1.0f);
    }
    return result;
}
