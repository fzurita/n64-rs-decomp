typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[3][4];
} Mat3x4;

typedef struct {
    Vec3f pos;
    f32 unk0C[6];
    Vec3f vel;
} ObjBody; /* 0x30 */

typedef struct {
    u8 pad00[0x14];
    u16 flags;
    u16 id;
    u8 pad18[0x04];
} ObjBase;

typedef struct {
    u8 pad00[0x04];
    void *data;
    void *frame;
    void *model;
    u8 pad10[0x04];
    u16 flags;
    u16 id;
} Obj;

typedef struct {
    u8 pad00[0x02];
    u8 kind;
} SpawnType;

typedef struct {
    char *pathName;
    SpawnType *type;
    Vec3f *pos;
    void *actor;
} SpawnMsg;

typedef struct {
    u8 pad00[0x10];
    Vec3f pos;       /* 0x10 */
    Vec3f euler;     /* 0x1C */
    Vec3f scale;     /* 0x28 */
    u8 zones[0x18];  /* 0x34 */
    s32 saved;       /* 0x4C */
    u8 pad50[0x1C];
    s32 health[3];   /* 0x6C */
    s32 evArg2;      /* 0x78 */
    s32 evArg3;      /* 0x7C */
    s32 evArg4;      /* 0x80 */
    s32 evArg5;      /* 0x84 */
    s32 removeFar;   /* 0x88 */
    s32 pathOffset;  /* 0x8C */
    f32 splineSpeed; /* 0x90 */
    f32 liftDist;    /* 0x94 */
    f32 liftRoll;    /* 0x98 */
    s32 pathStart;   /* 0x9C */
    s32 side;        /* 0xA0 */
    s32 inRadar;     /* 0xA4 */
    s32 targetMode1; /* 0xA8 */
    s32 targetMode2; /* 0xAC */
    u8 padB0[0x2C];
    f32 downHealth;  /* 0xDC */
} AtatActor;

typedef struct {
    u8 pad00[0x34];
    f32 radius;      /* 0x34 */
    u8 pad38[0x0C];
    f32 sphereScale; /* 0x44 */
} ModelDef;

typedef struct {
    u8 pad00[0x1C];
    Mat3x4 local;    /* 0x1C */
} ModelNode;

typedef struct {
    u8 pad00[0x4C];
    s32 flags;       /* 0x4C */
    Vec3f pivot;     /* 0x50 */
    Vec3f scale;     /* 0x5C */
    f32 rot[4];      /* 0x68 */
    Vec3f trans;     /* 0x78 */
} ModelNodeInfo;

typedef struct {
    ModelDef *def;   /* 0x00 */
    f32 *lodDist;    /* 0x04 */
    u16 flags;       /* 0x08 */
    u8 pad0A[0x0E];
    s32 child;       /* 0x18 */
    u8 pad1C[0x0C];
    Mat3x4 local;    /* 0x28 */
} ModelInst;

typedef struct {
    u8 pad00[0x04];
    f32 offsFwd;     /* 0x04 */
    u8 pad08[0x08];
    f32 heightShift; /* 0x10 */
    f32 fadeHeight;  /* 0x14 */
    f32 maxAlpha;    /* 0x18 */
} Shadow;

typedef struct {
    ObjBody body;            /* 0x00..0x2F */
    ModelInst *inst;         /* 0x30 */
    AtatActor *l3dParam;     /* 0x34 */
    s32 ai;                  /* 0x38 */
    ModelNode *tnodeNeck;    /* 0x3C */
    ModelNode *tnodeHead;    /* 0x40 */
    ModelNodeInfo *neckInfo; /* 0x44 */
    ModelNodeInfo *headInfo; /* 0x48 */
    Shadow *shadow;          /* 0x4C */
    f32 radius;              /* 0x50 */
    f32 scale;               /* 0x54 */
    f32 yaw;                 /* 0x58 */
    f32 pitch;               /* 0x5C */
    u16 objNode;             /* 0x60 */
    u16 targetNode;          /* 0x62 */
    u16 unk64;               /* 0x64 */
    u16 sideNode;            /* 0x66 */
    u16 radarNode;           /* 0x68 */
    u16 walkerNode;          /* 0x6A */
    u8 scriptKill;           /* 0x6C */
    s8 fallStep;             /* 0x6D */
    s8 foot;                 /* 0x6E */
    u8 clip;                 /* 0x6F */
    s32 animData[2];         /* 0x70 */
    s32 animObj;             /* 0x78 */
    s32 animHandle;          /* 0x7C */
    f32 phase;               /* 0x80 */
    f32 clipLength;          /* 0x84 */
    f32 stride;              /* 0x88 */
    u8 pad8C[0x04];
    u8 nextClip;             /* 0x90 */
    u8 killed;               /* 0x91 */
    u8 destroyed;            /* 0x92 */
    u8 turnSoundOn;          /* 0x93 */
    u8 turnSound[0x44];      /* 0x94 */
    s32 unkD8;               /* 0xD8 */
    f32 savedSpeed;          /* 0xDC */
    u16 bodyTarget;          /* 0xE0 */
    u16 headTarget;          /* 0xE2 */
    s16 farTicks;            /* 0xE4 */
    u8 state;                /* 0xE6 */
    s8 soundIndex;           /* 0xE7 */
    u16 killReceiver;        /* 0xE8 */
    u16 unkEA;               /* 0xEA */
    void *killArg;           /* 0xEC */
    f32 soundPhase;          /* 0xF0 */
    f32 nextSound;           /* 0xF4 */
    f32 blowTimer;           /* 0xF8 */
    f32 lodTimer;            /* 0xFC */
} Atat;

typedef struct {
    void *view;
    void *pad04;
    void *shadowList;
} DrawMsgArgs;

typedef struct {
    u8 pad00[0x24];
    const char *part;
} WorldHit;

typedef struct {
    u16 sourceId;
    u8 pad02[0x04];
    u16 damage;
    WorldHit *pos;
} ObjHitMsg;

typedef struct {
    union {
        struct {
            u16 id;
            u16 pad02;
            void *arg;
        } kill;
        s32 side;
    } u;
    u8 pad08[0x10];
    u8 kind;
    u8 pad19[0x07];
} ActorNote; /* 0x20 */

typedef struct {
    u8 pad00[0x18];
    s32 life;
    u8 pad1C[0x14];
} SfxDetachParams; /* 0x30 */

typedef struct {
    u8 pad00[0x28];
    Mat3x4 view;
} ActiveCam;

extern float fabsf(float);

extern s32 D_801288b4;
extern u16 D_8012a130[];
extern u16 D_8012a150[];
extern ActiveCam *D_801298ec;
extern u8 D_80128c28[];

extern f32 ovl0_D_800fc200;
extern f32 ovl0_D_800fc204;
extern f32 ovl0_D_800fc220[];
extern u8 ovl0_D_800fc244[];
extern s32 ovl0_D_800fe5d0;

extern const char ovl0_D_80097e40[]; /* "a" */
extern const char ovl0_D_80097eac[]; /* "sb" */
extern const char ovl0_D_80097eb0[]; /* "sh" */

extern void ovl0_func_800bd95c(void);

extern void func_8000227c(void *);
extern s16 func_80003b60(void);
extern s32 func_80007e08(const char *, const char *);
extern void c_memcpy(void *, const void *, s32);
extern void func_80013c14(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void func_80017e0c(Mat3x4 *);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018014(Mat3x4 *, f32);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern void func_800181b4(Mat3x4 *, f32);
extern void func_80018768(Mat3x4 *, f32 *);
extern u16 func_80035a54(u16, Obj *);
extern void func_80035ba0(u16, Obj *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern u16 func_80036de4(u16, const char *, Vec3f *);
extern void *func_8003eed8(const char *);
extern s32 func_8003f0d0(Atat *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, ObjBody *, f32);
extern void func_8004fbc4(ModelInst *, const char *, s32, ObjBody *, s32, s32);
extern s32 func_80050c70(void *, ModelInst *, ObjBody *, f32);
extern ModelNode *func_80050c98(ModelInst *, const char *, ModelNodeInfo **);
extern void func_800511d4(ModelInst *);
extern void func_800513b0(Mat3x4 *, ObjBody *, f32);
extern void func_800515d8(ObjBody *, f32, f32, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern s32 func_8005d7a0(Vec3f *, Vec3f *, u8 *, s32);
extern Shadow *func_80060798(f32, f32, s32);
extern void func_80060948(void *, void *, ObjBody *, Shadow *);
extern void func_8006ad68(void *);
extern void func_8006e5e4(SfxDetachParams *);
extern void func_8006e718(SfxDetachParams *, Obj *, const char *);
extern s32 func_8007a540(s32, s32);
extern void func_8007a73c(s32);
extern s32 func_8007a858(s32, s32);
extern void func_8007a8e0(s32);
extern void func_8007aa48(s32, f32);
extern void func_8007ac98(s32, f32);
extern void func_8007aea8(s32);
extern void func_800864bc(s32, Atat *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_800868bc(void *);
extern void sndUpdateEmitter(void *, Atat *, Vec3f *, s32);

extern void ovl0_func_8009b9b0(Atat *, f32, u8 *);
extern void ovl0_func_800bdbcc(Atat *, f32);
extern void ovl0_func_800be2d8(Atat *);
extern void ovl0_func_800be43c(Atat *);
extern void ovl0_func_800be5b8(Atat *, s32);
extern void ovl0_func_800beea0(Atat *);
extern void ovl0_func_800de048(s32 *, s32, Obj *, void (*)(void), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e1840(Obj *, void *);
extern void ovl0_func_800e18a0(s32, s32, s32, f32);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e226c(s32);
extern void ovl0_func_800e3968(s32, u8, AtatActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, s32);
extern void ovl0_func_800e431c(s32, s32);
extern void ovl0_func_800e4510(s32);
extern void ovl0_func_800e4590(Obj *);
extern void ovl0_func_800e4824(s32, f32, f32, s32);
extern void ovl0_func_800e4d4c(Obj *);
extern void ovl0_func_800eb004(s32, void *, f32, s32, f32, f32, s32);
extern void ovl0_func_800eb59c(s32, f32);
extern void ovl0_func_800eb67c(s32, s32, s32);
extern void ovl0_func_800eb6bc(s32, f32, f32, f32, s32);
extern f32 ovl0_func_800eb774(s32);
extern s32 ovl0_func_800eba00(const char *);

s32 ovl0_func_800bf064(Obj *obj, u16 msg, void *data) {
    Atat *atat;
    union {
        struct {
            Vec3f off;
            u32 pad0C;
            SfxDetachParams detach;
        } c1;
        struct {
            ActorNote note;
            u8 pad20[0x20];
            ObjBody saved;
        } c3;
        struct {
            Mat3x4 rot;
            Mat3x4 node;
            Vec3f target;
            u32 pad6C;
            Vec3f from;
            u32 pad7C;
            Vec3f delta;
            u32 pad8C;
            ObjBody at;
        } c4;
        struct {
            u8 pad00[0x90];
            SfxDetachParams detach;
        } c5;
    } stk;

    atat = (Atat *)obj->data;
    switch (msg) {
    case 1:
    case 8: {
        AtatActor *a;
        void *savedData;
        const u8 *pathName;
        s32 health;
        f32 inv;

        a = (AtatActor *)data;
        savedData = data;
        obj->flags |= 0x100;
        if (!(obj->flags & 0x20)) {
            atat->l3dParam = a;
            atat->body.pos.x = a->pos.x;
            atat->body.pos.y = a->pos.y;
            atat->body.pos.z = a->pos.z;
            pathName = (const u8 *)((u32)a->pathOffset + (u32)a);
        } else {
            a = (AtatActor *)((SpawnMsg *)data)->actor;
            atat->l3dParam = a;
            if (((SpawnMsg *)data)->type->kind == 3) {
                atat->body.pos = *((SpawnMsg *)data)->pos;
                pathName = (const u8 *)((SpawnMsg *)data)->pathName;
            } else {
                pathName = (const u8 *)"-";
                atat->body.pos.x = 0.0f;
                atat->body.pos.y = 0.0f;
                atat->body.pos.z = 0.0f;
            }
        }
        health = ((AtatActor *)((D_801288b4 * 4) + (u8 *)atat->l3dParam))->health[0];
        atat->inst = func_8004e714("atat");
        atat->inst->lodDist = &ovl0_D_800fc200;
        func_800515d8(&atat->body, a->euler.x, a->euler.y, a->euler.z);
        atat->body.vel.x = atat->body.vel.y = atat->body.vel.z = 0.0f;
        inv = 1.0f / atat->inst->def->radius;
        atat->scale = inv * a->scale.x;
        func_800180f0(&atat->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        func_80017edc(&atat->inst->local, a->euler.x);
        func_80017f78(&atat->inst->local, a->euler.y);
        func_80018014(&atat->inst->local, a->euler.z);
        func_80017e4c(&atat->inst->local, atat->body.pos.x, atat->body.pos.y, atat->body.pos.z);
        obj->frame = &atat->body;
        obj->model = atat->inst;
        if (health > 0) {
            atat->objNode = func_80035a54(D_8012a130[14], obj);
            atat->tnodeNeck = func_80050c98(atat->inst, "joint_4", &atat->neckInfo);
            atat->tnodeHead = func_80050c98(atat->inst, "head", &atat->headInfo);
            atat->sideNode = func_80035a54(D_8012a130[a->side == 1 ? 7 : 9], obj);
            if (a->inRadar != 0) {
                atat->radarNode = func_80035a54(D_8012a130[a->side == 1 ? 13 : 12], obj);
            } else {
                atat->radarNode = 0xFFFF;
            }
            if (!(atat->l3dParam->saved & 0x40000000)) {
                stk.c1.off.z = 0.0f;
                stk.c1.off.x = 0.0f;
                stk.c1.off.y = atat->scale * -20.0f;
                atat->bodyTarget = func_80036de4(obj->id, ovl0_D_80097eac, &stk.c1.off);
                stk.c1.off.y = atat->scale * -5.0f;
                atat->headTarget = func_80036de4(obj->id, ovl0_D_80097eb0, &stk.c1.off);
            } else {
                atat->bodyTarget = 0xFFFF;
                atat->headTarget = 0xFFFF;
            }
            if (!(atat->l3dParam->saved & 0xC0000000)) {
                atat->targetNode = func_80035a54(D_8012a130[a->side == 1 ? 23 : 22], obj);
            } else {
                atat->targetNode = 0xFFFF;
            }
        } else {
            atat->objNode = func_80035a54(D_8012a130[14], obj);
            func_80035a54(D_8012a130[10], obj);
            atat->tnodeNeck = func_80050c98(atat->inst, "joint_4", &atat->neckInfo);
            atat->tnodeHead = func_80050c98(atat->inst, "head", &atat->headInfo);
            atat->bodyTarget = 0xFFFF;
            atat->headTarget = 0xFFFF;
        }
        atat->radius = atat->inst->def->sphereScale * atat->scale;
        atat->yaw = 0.0f;
        atat->pitch = 0.0f;
        atat->killed = 0;
        atat->scriptKill = 0;
        atat->destroyed = 0;
        atat->foot = 0;
        atat->farTicks = 0;
        atat->turnSoundOn = 0;
        atat->shadow = func_80060798(atat->scale * 12.0f, atat->scale * 32.0f, 0xB);
        atat->shadow->fadeHeight = 7.0f;
        atat->shadow->offsFwd = atat->scale * 0.0f;
        atat->shadow->heightShift = 0.0f;
        atat->shadow->maxAlpha = 0.6f;
        ovl0_func_800de048(&atat->ai, 0, obj, ovl0_func_800bd95c, msg != 1 ? savedData : NULL);
        atat->lodTimer = 0.0f;
        if (health > 0) {
            atat->unkD8 = 0;
            if (atat->l3dParam->saved >= 0 && pathName[0] != '-') {
                void *spline = func_8003eed8((const char *)pathName);
                AtatActor *act = atat->l3dParam;
                ovl0_func_800eb004(atat->ai, spline, act->splineSpeed, act->pathStart, act->liftDist, atat->l3dParam->liftRoll, 0);
                ovl0_func_800eb67c(atat->ai, 0x24, 0);
            }
        }
        atat->nextClip = 0;
        atat->animData[0] = ovl0_func_800eba00("imp_stuff/atat_walk");
        atat->animData[1] = ovl0_func_800eba00("imp_stuff/atat_die");
        if (health > 0 && atat->l3dParam->saved >= 0) {
            atat->clip = 0;
            atat->soundPhase = 0.0f;
            atat->stride = 0.0379575f / atat->scale;
            atat->nextSound = ovl0_D_800fc220[0];
            atat->soundIndex = 0;
            atat->phase = fabsf(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f);
            atat->walkerNode = func_80035a54(D_8012a150[0], obj);
        } else {
            atat->clip = 1;
            atat->stride = 0.101220004f / atat->scale;
            atat->soundPhase = 2.0f;
            atat->nextSound = ovl0_D_800fc220[0];
            atat->soundIndex = 0;
            atat->phase = 1.0f;
            atat->inst->flags |= 0x40;
            atat->killed = 1;
            atat->walkerNode = 0xFFFF;
            ovl0_func_800e4510(atat->ai);
            ovl0_func_800e4590(obj);
        }
        atat->animObj = func_8007a540(atat->inst->child, atat->animData[atat->clip]);
        atat->animHandle = func_8007a858(atat->animObj, 0);
        atat->clipLength = 1.0f / (atat->l3dParam->splineSpeed * atat->stride);
        if (atat->state != 4 && !(atat->l3dParam->saved & 0x40000000)) {
            func_8007ac98(atat->animObj, atat->clipLength);
            func_8007aa48(atat->animObj, atat->phase);
        } else {
            func_8007ac98(atat->animObj, 1.0f);
            func_8007aa48(atat->animObj, 1.0f);
            func_8006e5e4(&stk.c1.detach);
            stk.c1.detach.life = 0;
            func_8006e718(&stk.c1.detach, obj, "joint_4");
        }
        return 1;
    }
    case 2:
        if (atat->animData[0] != 0) {
            atat->animData[0] = 0;
            func_8007a8e0(atat->animHandle);
            func_8007a73c(atat->animObj);
        }
        if (atat->turnSoundOn == 1) {
            atat->turnSoundOn = 0;
            func_800868bc(atat->turnSound);
        }
        func_8000227c(atat->shadow);
        if (atat->bodyTarget != 0xFFFF) {
            func_80036144(atat->bodyTarget);
            atat->bodyTarget = 0xFFFF;
        }
        if (atat->headTarget != 0xFFFF) {
            func_80036144(atat->headTarget);
            atat->headTarget = 0xFFFF;
        }
        ovl0_func_800e3968(atat->ai, atat->destroyed, atat->l3dParam, 0, &atat->l3dParam->health[1]);
        ovl0_func_800de144(&atat->ai);
        func_8004f000(atat->inst);
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;
        switch (atat->state) {
        case 0:
            atat->state = 1;
            /* fallthrough */
        case 1: {
            s32 followOk;
            if (atat->clip == 0) {
                ovl0_func_8009b9b0(atat, dt, atat->l3dParam->zones);
                ovl0_func_800eb59c(atat->ai, dt);
                atat->phase += dt / atat->clipLength;
                if (atat->scriptKill == 1) {
                    atat->phase = 1.0f;
                }
                if (atat->phase >= 1.0f) {
                    atat->phase -= 1.0f;
                    if (atat->killed == 1) {
                        if (atat->scriptKill != 0) {
                            stk.c3.note.kind = 0xE;
                            stk.c3.note.u.kill.id = obj->id;
                            stk.c3.note.u.kill.arg = atat->killArg;
                            func_80035cac(atat->killReceiver, 9, &stk.c3.note);
                        }
                        atat->nextClip = 1;
                        atat->state = 2;
                        atat->inst->flags |= 0x40;
                    }
                    if (atat->nextClip != 0) {
                        ovl0_func_800be2d8(atat);
                    }
                }
                if (atat->clip == 0) {
                    const f32 *times = ovl0_D_800fc220;
                    const u8 *kinds = ovl0_D_800fc244;
                    atat->soundPhase += dt / atat->clipLength;
                    if (atat->soundPhase > 1.0f) {
                        atat->soundIndex = 0;
                        atat->soundPhase = atat->phase;
                        atat->nextSound = ovl0_D_800fc220[0];
                    } else if (atat->nextSound <= atat->soundPhase) {
                        if (kinds[atat->soundIndex++] == 0) {
                            func_800864bc(0, atat, &atat->body.vel, 24.0f, 0.5f, 0, 7, 0x7F, 0x5A);
                        } else {
                            func_800864bc(0, atat, &atat->body.vel, 15.0f, 0.6f, 0, 8, 0x78, 0x28);
                        }
                        atat->nextSound = times[atat->soundIndex];
                    }
                }
            }
            followOk = 0;
            func_8007aa48(atat->animObj, atat->phase * atat->clipLength);
            ovl0_func_800e18a0(atat->ai, atat->l3dParam->targetMode1, atat->l3dParam->targetMode2, dt);
            ovl0_func_800bdbcc(atat, dt);
            if (ovl0_func_800e217c(atat->ai) == 1) {
                stk.c3.saved = atat->body;
                func_8004fbc4(atat->inst, ovl0_D_80097e40, 0, &atat->body, 0, 0);
                if (ovl0_func_800e226c(atat->ai) == 1) {
                    followOk = 1;
                }
                atat->body = stk.c3.saved;
            }
            if (followOk == 1) {
                ovl0_func_800e4824(atat->ai, dt, 0.0f, 0);
            }
            ovl0_func_800be43c(atat);
            break;
        }
        case 2:
            atat->phase += dt / atat->clipLength;
            switch (atat->fallStep) {
            case 0:
                if (atat->phase > 0.42f) {
                    atat->fallStep++;
                    func_800864bc(0, atat, &atat->body.vel, 24.0f, 0.8f, 0, 0x60, 0x7F, 0x7F);
                }
                break;
            case 1:
                if (atat->phase > 0.68f) {
                    atat->fallStep++;
                    func_800864bc(0, atat, &atat->body.vel, 24.0f, 0.8f, 0, 0x60, 0x7F, 0x7F);
                }
                break;
            case 2:
                if (atat->phase > 0.75f) {
                    atat->fallStep++;
                    ovl0_func_800beea0(atat);
                }
                /* fallthrough */
            case 3:
                if (atat->phase > 0.92f) {
                    atat->fallStep++;
                    func_800864bc(0, atat, &atat->body.vel, 24.0f, 0.6f, 0, 0x76, 0x7D, 0x7D);
                }
                break;
            }
            if (atat->phase > 1.0f) {
                s32 health;
                f32 fraction;
                if (atat->scriptKill != 0) {
                    ovl0_D_800fe5d0 |= 0x80;
                }
                atat->phase = 1.0f;
                atat->state = 3;
                health = ovl0_func_800e3bd8(atat->ai);
                fraction = atat->l3dParam->downHealth;
                if (fraction > 0.0f && fraction < 1.0f) {
                    ovl0_func_800e3c0c(atat->ai, (s32)((f32)health * fraction));
                } else if (atat->l3dParam->downHealth == 0.0f) {
                    ovl0_func_800e3c0c(atat->ai, health + 10);
                    ovl0_func_800be5b8(atat, 0);
                    atat->state = 5;
                    ovl0_D_800fe5d0 &= ~0x80;
                    atat->blowTimer = 1.0f;
                    atat->destroyed = 1;
                    return 1;
                } else if (health > (s32)atat->l3dParam->downHealth) {
                    ovl0_func_800e3c0c(atat->ai, health - (s32)atat->l3dParam->downHealth);
                }
                func_8005a334(atat->l3dParam->evArg2, atat->l3dParam->evArg3, atat->l3dParam->health[1], atat->l3dParam->health[2], atat->l3dParam->evArg4, atat->l3dParam->evArg5);
                ovl0_func_800e4d4c(obj);
                func_80035ba0(atat->targetNode, obj);
            }
            func_8007aa48(atat->animObj, atat->phase * atat->clipLength);
            ovl0_func_800e18a0(atat->ai, 6, 6, dt);
            ovl0_func_800bdbcc(atat, dt);
            break;
        case 3:
            func_8007ac98(atat->animObj, 1.0f);
            func_8007aa48(atat->animObj, 1.0f);
            if (ovl0_func_800e3bd8(atat->ai) <= 0) {
                ovl0_func_800be5b8(atat, 0);
                func_80036144(obj->id);
                return 1;
            }
            break;
        case 5:
            atat->blowTimer -= dt;
            if (atat->blowTimer <= 0.0f) {
                ovl0_D_800fe5d0 |= 0x80;
                atat->destroyed = 1;
                func_80036144(obj->id);
            }
            return 1;
        case 4:
        default:
            break;
        }
        if (atat->lodTimer != 0.0f) {
            atat->lodTimer -= dt;
            if (atat->lodTimer <= 0.0f) {
                atat->lodTimer = 0.0f;
                atat->inst->lodDist = &ovl0_D_800fc200;
            }
        }
        if (atat->l3dParam->removeFar == 0 || func_8003f0d0(atat) != 0) {
            atat->farTicks = 0;
        } else {
            atat->farTicks++;
            if (atat->farTicks > 20) {
                func_80036144(obj->id);
                return 1;
            }
        }
        ovl0_func_800de180(atat->ai);
        return 1;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        if (atat->state == 5) {
            return 1;
        }
        if (func_80050c70(args->view, atat->inst, &atat->body, atat->radius) != 0) {
            if (atat->state != 4) {
                Mat3x4 *m;
                ModelNodeInfo *info;

                stk.c4.target.x = atat->body.pos.x;
                stk.c4.target.y = atat->body.pos.y - atat->scale * 80.0f;
                stk.c4.target.z = atat->body.pos.z;
                m = &D_801298ec->view;
                stk.c4.from.x = m->m[2][1];
                stk.c4.from.y = m->m[2][2];
                stk.c4.from.z = m->m[2][3];
                stk.c4.delta.x = stk.c4.target.x - stk.c4.from.x;
                stk.c4.delta.y = stk.c4.target.y - stk.c4.from.y;
                stk.c4.delta.z = stk.c4.target.z - stk.c4.from.z;
                if (func_8005d7a0(&stk.c4.from, &stk.c4.delta, D_80128c28, 0) == 0) {
                    func_8007aea8(atat->animObj);
                }
                m = &atat->tnodeNeck->local;
                info = atat->neckInfo;
                func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                func_80017edc(m, atat->pitch * 0.5f);
                func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
                func_800181b4(&stk.c4.rot, atat->yaw * 0.25f);
                c_memcpy(&stk.c4.node, m, 0x30);
                func_80013c14(&stk.c4.node, &stk.c4.rot, m);

                m = &atat->tnodeHead->local;
                info = atat->headInfo;
                func_80017e0c(m);
                if (info->flags & 1) {
                    func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                }
                if (info->flags & 2) {
                    func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
                }
                if (info->flags & 4) {
                    func_80018768(m, info->rot);
                }
                func_80017edc(m, atat->pitch * 0.5f);
                func_80017f78(m, atat->yaw);
                if ((info->flags & 9) == 9) {
                    func_80017e4c(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
                } else if ((info->flags & 9) == 8) {
                    func_80017e4c(m, info->trans.x, info->trans.y, info->trans.z);
                } else if (info->flags & 1) {
                    func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
                }
            }
            func_800513b0(&atat->inst->local, &atat->body, atat->scale);
            func_8004f4f0(args->view, atat->inst, &atat->body, atat->radius);
        } else {
            func_800511d4(atat->inst);
            func_800513b0(&atat->inst->local, &atat->body, atat->scale);
        }
        if (atat->turnSoundOn != 0) {
            sndUpdateEmitter(atat->turnSound, atat, &atat->body.vel, 0x64);
        }
        if (atat->shadow != NULL) {
            func_8004fbc4(atat->inst, ovl0_D_80097eac, 0, &stk.c4.at, 0, 0);
            func_80060948(args->shadowList, args->view, &stk.c4.at, atat->shadow);
            return 1;
        }
        break;
    }
    case 5: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        func_8006ad68(data);
        func_800864bc(0, atat, &atat->body.vel, 20.0f, 0.5f, 0, 0x29, 0x78, 0x50);
        if (ovl0_func_800e3bd8(atat->ai) > 0) {
            u8 headHit = 0;
            f32 factor;
            s32 early;

            if (hit->pos != NULL && hit->pos->part != NULL) {
                if (func_80007e08(hit->pos->part, "body") == 0) {
                    factor = atat->state < 2 ? 0.1f : 0.2f;
                } else if (func_80007e08(hit->pos->part, "head") == 0) {
                    factor = 0.6f;
                    headHit = 1;
                } else if (func_80007e08(hit->pos->part, "neck") == 0) {
                    factor = 1.0f;
                    headHit = 1;
                } else {
                    factor = atat->state < 2 ? 0.1f : 0.2f;
                }
            } else {
                factor = atat->state < 2 ? 0.1f : 0.2f;
            }
            early = 0;
            switch (atat->state) {
            case 0:
            case 1:
                early = 1;
                /* fallthrough */
            case 2:
            case 3:
                hit->damage = (u16)((f32)hit->damage * factor);
                break;
            }
            if (ovl0_func_800e3c0c(atat->ai, hit->damage) <= 0) {
                if (early == 1 || !headHit) {
                    if (atat->killed == 0) {
                        func_8005a334(atat->l3dParam->evArg2, atat->l3dParam->evArg3, atat->l3dParam->health[1], atat->l3dParam->health[2], atat->l3dParam->evArg4, atat->l3dParam->evArg5);
                    }
                    ovl0_func_800be5b8(atat, 0);
                    atat->destroyed = 1;
                    func_80036144(obj->id);
                } else {
                    if (atat->turnSoundOn == 1) {
                        atat->turnSoundOn = 0;
                        func_800868bc(atat->turnSound);
                    }
                    ovl0_func_800be5b8(atat, 1);
                    func_8006e5e4(&stk.c5.detach);
                    stk.c5.detach.life = 0;
                    func_8006e718(&stk.c5.detach, obj, "joint_4");
                    atat->state = 4;
                    atat->inst->flags &= ~0x40;
                    if (atat->headTarget != 0xFFFF) {
                        func_80036144(atat->headTarget);
                        atat->headTarget = 0xFFFF;
                    }
                    ovl0_func_800e3c0c(atat->ai, ovl0_func_800e3c0c(atat->ai, 0) - 500);
                }
                ovl0_func_800e4510(atat->ai);
                ovl0_func_800e4590(obj);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        return 1;
    }
    case 9: {
        ActorNote *note = (ActorNote *)data;
        switch (note->kind) {
        case 12:
            atat->savedSpeed = ovl0_func_800eb774(atat->ai);
            ovl0_func_800eb6bc(atat->ai, 0.0f, 0.0f, 0.0f, 0);
            atat->inst->lodDist = &ovl0_D_800fc204;
            atat->lodTimer = 0.0f;
            break;
        case 13:
            ovl0_func_800eb6bc(atat->ai, atat->savedSpeed, 0.0f, 0.0f, 0);
            atat->lodTimer = 3.0f;
            break;
        case 14:
            atat->killed = 1;
            atat->l3dParam->saved |= 0x80000000;
            atat->killArg = note->u.kill.arg;
            atat->killReceiver = note->u.kill.id;
            atat->scriptKill = 1;
            atat->lodTimer = 3.0f;
            if (atat->walkerNode != 0xFFFF) {
                func_80035ba0(atat->walkerNode, obj);
                atat->walkerNode = 0xFFFF;
            }
            ovl0_func_800e4510(atat->ai);
            ovl0_func_800e4590(obj);
            return 1;
        case 8:
            if (ovl0_func_800e3bd8(atat->ai) > 0) {
                func_80035ba0(atat->targetNode, obj);
                atat->targetNode = func_80035a54(D_8012a130[note->u.side == 1 ? 23 : 22], obj);
                func_80035ba0(atat->sideNode, obj);
                atat->sideNode = func_80035a54(D_8012a130[note->u.side == 1 ? 7 : 9], obj);
                if (atat->radarNode != 0xFFFF) {
                    func_80035ba0(atat->radarNode, obj);
                    if (atat->l3dParam->inRadar != 0) {
                        atat->radarNode = func_80035a54(D_8012a130[note->u.side == 1 ? 13 : 12], obj);
                    }
                }
                ovl0_func_800e431c(atat->ai, note->u.side);
            }
            return 1;
        default:
            return 1;
        }
        break;
    }
    case 7:
        ovl0_func_800e1840(obj, data);
        break;
    }
    return 1;
}
