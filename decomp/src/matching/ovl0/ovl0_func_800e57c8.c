/* @rodata_f32 0x3dcccccd=ovl0_D_80099e3c 0x3f800000=ovl0_D_80099e40,ovl0_D_80099e4c,ovl0_D_80099e54 0x3e800000=ovl0_D_80099e44,ovl0_D_80099e48 0xbf800000=ovl0_D_80099e50 */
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
    u8 pad0[0x24];
    f32 length;
} PathDef_800e57c8;

typedef struct {
    u8 pad0[0x24];
    PathDef_800e57c8 *def;
    u8 pad28[0x04];
    f32 paramRate;
    u8 pad30[0x18];
    f32 speed;
    f32 blendFrom;
    f32 targetSpeed;
    f32 blendDelta;
    f32 blendT;
    f32 blendRate;
    f32 maxVariance;
    u8 pad64[0x0C];
    f32 varianceTime;
    u8 pad74[0x80];
    f32 pitchRate;
    f32 pitch;
} AiPath_800e57c8;

typedef struct {
    u8 pad0[0x08];
    AiPath_800e57c8 path;
    u8 pad104[0x0C];
    u16 moveFlags;
    u8 pad112[0x12];
    f32 targetTimer;
    u8 *targetActorName;
    u8 targetMode1;
    u8 targetMode2;
    u8 pad12E[0x6A];
    u16 myId;
    u8 pad19A[0x0B];
    u8 applyFlags;
    u8 leftByPath;
} AiRec_800e57c8;

typedef struct {
    u16 type;
} ActorHead_800e57c8;

typedef struct {
    u16 type;
    u8 pad2[0x26];
    s32 needFlag;
    s32 needCounter;
    s32 needCount;
    s32 counter;
    s32 delta;
    s32 flag;
    s32 flagTo;
} PathEvBase_800e57c8;

typedef struct {
    PathEvBase_800e57c8 base;
    s32 a0;
    f32 a1;
    f32 a2;
    f32 a3;
    f32 a4;
    f32 a5;
} NoteEv_800e57c8;

typedef struct {
    PathEvBase_800e57c8 base;
    f32 value;
    s32 relative;
    f32 time;
} ChangeEv_800e57c8;

typedef struct {
    PathEvBase_800e57c8 base;
    s32 leaveOutcome;
} LeaveEv_800e57c8;

typedef struct {
    PathEvBase_800e57c8 base;
    s32 mode1;
    s32 mode2;
    s32 actorName;
    s32 weapon;
    s32 damageScale;
} TargetEv_800e57c8;

typedef struct {
    PathEvBase_800e57c8 base;
    f32 time;
    s32 flag;
    s32 flagTo;
    s32 counter;
    s32 count;
} WaitEv_800e57c8;

typedef struct {
    PathEvBase_800e57c8 base;
    s32 up;
    f32 time;
} PitchEv_800e57c8;

typedef struct {
    PathEvBase_800e57c8 base;
    s32 recordOfs;
} RecordEv_800e57c8;

typedef struct {
    union {
        s32 i;
        f32 f;
        u8 *p;
    } a0;
    union {
        s32 i;
        f32 f;
    } a1;
    union {
        f32 w;
        struct {
            u8 b8;
            u8 b9;
            u8 b10;
            u8 b11;
        } b;
    } a2;
    f32 a3;
    f32 a4;
    f32 a5;
    u8 kind;
} AiMsg_800e57c8;

extern s32 func_80035cac(u16, s32, AiMsg_800e57c8 *);
extern void ovl0_func_800e4aac(AiRec_800e57c8 *, s32);
extern u8 ovl0_func_800e4d44(AiRec_800e57c8 *, s32);
extern AiMsg_800e57c8 ovl0_D_800fe070;
extern s32 D_80128c30[];
extern u8 D_80129470[];

static inline u8 test_flag_800e57c8(AiRec_800e57c8 *ai, s32 flag) {
    if (flag < 0x81) {
        return D_80129470[flag - 1] != 0;
    }
    return ovl0_func_800e4d44(ai, flag);
}

u8 ovl0_func_800e57c8(AiRec_800e57c8 *arg0, void *arg1) {
    AiMsg_800e57c8 m;
    PathEvBase_800e57c8 *ev = (PathEvBase_800e57c8 *)arg1;

    if (ev->needFlag != 0 && test_flag_800e57c8(arg0, ev->needFlag) == 0) {
        return 0;
    }
    if (ev->needCounter != 0 && D_80128c30[ev->needCounter - 1] < ev->needCount) {
        return 0;
    }
    if (ev->flag != 0) {
        D_80129470[ev->flag - 1] = (u8)ev->flagTo;
    }
    if (ev->counter != 0) {
        D_80128c30[ev->counter - 1] += ev->delta;
    }

    switch (((ActorHead_800e57c8 *)arg1)->type) {
    case 0x1A: {
        NoteEv_800e57c8 *e = (NoteEv_800e57c8 *)arg1;
        m.kind = 0;
        m.a0.i = e->a0;
        m.a1.f = e->a1;
        m.a2.w = e->a2;
        m.a3 = e->a3;
        m.a4 = e->a4;
        m.a5 = e->a5;
        func_80035cac(arg0->myId, 9, &m);
        break;
    }
    case 0x1B: {
        ChangeEv_800e57c8 *e = (ChangeEv_800e57c8 *)arg1;
        if (!(arg0->moveFlags & 0x20)) {
            AiPath_800e57c8 *p = &arg0->path;
            if (e->relative != 0) {
                p->targetSpeed = p->speed * e->value;
            } else {
                p->targetSpeed = e->value;
            }
            if (p->targetSpeed <= 0.0f) {
                p->targetSpeed = 0.1f;
            }
            p->blendFrom = p->speed;
            p->blendDelta = p->targetSpeed - p->speed;
            if (p->blendDelta != 0.0f) {
                p->blendT = 0.0f;
                if (e->time > 0.0f) {
                    p->blendRate = 1.0f / e->time;
                } else {
                    p->speed = p->targetSpeed;
                    p->paramRate = p->speed / p->def->length;
                }
            }
        }
        break;
    }
    case 0x1C: {
        if (!(arg0->moveFlags & 0x20)) {
            ChangeEv_800e57c8 *e = (ChangeEv_800e57c8 *)arg1;
            if (e->relative == 0) {
                arg0->path.maxVariance = e->value * 0.25f;
            } else {
                arg0->path.maxVariance *= e->value * 0.25f;
            }
            arg0->path.varianceTime = e->time;
        }
        break;
    }
    case 0x1D: {
        LeaveEv_800e57c8 *e = (LeaveEv_800e57c8 *)arg1;
        if (e->leaveOutcome != 0) {
            arg0->applyFlags = 1;
        }
        arg0->leftByPath = 1;
        break;
    }
    case 0x20: {
        TargetEv_800e57c8 *e = (TargetEv_800e57c8 *)arg1;
        u8 *name;
        arg0->targetMode1 = (u8)e->mode1;
        arg0->targetMode2 = (u8)e->mode2;
        ovl0_func_800e4aac(arg0, e->damageScale);
        name = (u8 *)((u32)e->actorName + (u32)arg1);
        if (*name == 0 || *name == '-') {
            arg0->targetActorName = NULL;
        } else {
            arg0->targetActorName = name;
        }
        arg0->targetTimer = 0.0f;
        m.kind = 4;
        m.a0.i = e->weapon;
        m.a1.f = *(f32 *)&e->damageScale;
        func_80035cac(arg0->myId, 9, &m);
        break;
    }
    case 0x22: {
        if (!(arg0->moveFlags & 0x20)) {
            WaitEv_800e57c8 *e = (WaitEv_800e57c8 *)arg1;
            m.kind = 1;
            m.a0.f = e->time;
            if (e->flag != 0 && (s32)D_80129470[e->flag - 1] == e->flagTo) {
                m.a2.b.b9 = 0;
                m.a2.b.b10 = 0;
            } else {
                m.a2.b.b9 = (u8)e->flag;
                m.a2.b.b10 = (u8)e->flagTo;
            }
            if (e->counter != 0 && D_80128c30[e->counter - 1] >= e->count) {
                m.a2.b.b8 = 0;
                m.a1.i = 0;
            } else {
                m.a2.b.b8 = (u8)e->counter;
                m.a1.i = e->count;
            }
            if (m.a0.f != 0.0f || m.a2.b.b8 != 0 || m.a2.b.b9 != 0) {
                func_80035cac(arg0->myId, 9, &m);
            }
        }
        break;
    }
    case 0x23: {
        PitchEv_800e57c8 *e = (PitchEv_800e57c8 *)arg1;
        if (e->up != 0) {
            arg0->path.pitchRate = 1.0f / e->time;
            arg0->path.pitch = 0.0f;
        } else {
            arg0->path.pitchRate = -1.0f / e->time;
            arg0->path.pitch = 1.0f;
        }
        break;
    }
    case 0x4E: {
        RecordEv_800e57c8 *e = (RecordEv_800e57c8 *)arg1;
        ovl0_D_800fe070.kind = 7;
        ovl0_D_800fe070.a0.p = (u8 *)((u32)e->recordOfs + (u32)arg1);
        return 1;
    }
    }
    return 0;
}
