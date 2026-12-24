/* @rodata_f32 0x3f800000=ovl0_D_80099c00 0x40a00000=ovl0_D_80099c34 */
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
} Vec3_800e18a0;

typedef struct {
    Vec3_800e18a0 pos;
    Vec3_800e18a0 fwd;
    Vec3_800e18a0 up;
} Frame_800e18a0;

typedef struct {
    u8 pad0[0x06];
    u16 objId;
} Actor_800e18a0;

typedef struct {
    u8 pad0[0x14];
    u16 flags;
} GameObj_800e18a0;

typedef struct {
    f32 cosLimit;
    f32 range;
    f32 playerCosLimit;
    f32 playerRange;
    f32 timer;
    char *actorName;
    s8 mode1;
    s8 mode2;
    u16 id;
    u16 group;
    u16 node;
    u8 active;
    u8 enabled;
    s8 idleOnly;
    u8 playerLock;
} AiTarget_800e18a0;

typedef struct {
    u8 pad0[0x114];
    AiTarget_800e18a0 target;
    u8 pad138[0x60];
    u16 myId;
    s16 side;
} AiRec_800e18a0;

typedef struct {
    s32 a, b;
} Iter_800e18a0;

extern s32 func_80003b60(void);
extern f32 func_800188a4(Vec3_800e18a0 *);
extern f32 func_80018960(Vec3_800e18a0 *, Vec3_800e18a0 *);
extern u16 func_80035a54(u16, GameObj_800e18a0 *);
extern void func_80035ba0(u16, GameObj_800e18a0 *);
extern u16 func_800362c4(Iter_800e18a0 *);
extern u16 func_80036ff8(u16, Iter_800e18a0 *);
extern GameObj_800e18a0 *func_8003750c(u16);
extern Frame_800e18a0 *func_8003752c(u16);
extern Actor_800e18a0 *func_8003eed8(char *);
extern u16 func_800613c4(s32);
extern s32 ovl0_func_800e42dc(u16);
extern s32 ovl0_D_800fcf10[];
extern s32 ovl0_D_800fcf20[];
extern s32 D_801288b4;
extern u16 D_8012a130[];

static inline void link_clear_800e18a0(AiTarget_800e18a0 *t) {
    if (t->active == 1 && t->id != 0xFFFF) {
        if (func_80036ff8(t->group, NULL) != 0xFFFF) {
            func_80035ba0(t->node, func_8003750c(t->node));
        }
        t->id = 0xFFFF;
        t->node = 0xFFFF;
        t->active = 0;
    }
}

static inline u8 link_set_800e18a0(AiTarget_800e18a0 *t, u16 id) {
    if (id != 0xFFFF) {
        t->node = func_80035a54(t->group, func_8003750c(id));
        if (t->node != 0xFFFF) {
            t->id = id;
            t->active = 1;
            return 1;
        }
        t->id = 0xFFFF;
        t->active = 0;
    }
    return 0;
}

static inline u8 in_range_ex_800e18a0(Frame_800e18a0 *f, f32 range, f32 cosLimit, Frame_800e18a0 *tf, f32 *outDist) {
    Vec3_800e18a0 d;
    d.x = tf->pos.x - f->pos.x;
    d.y = tf->pos.y - f->pos.y;
    d.z = tf->pos.z - f->pos.z;
    if (d.x * d.x + d.z * d.z > range * range) {
        return 0;
    }
    if (func_80018960(&f->fwd, &d) / (func_800188a4(&f->fwd) * func_800188a4(&d)) < cosLimit) {
        return 0;
    }
    *outDist = func_800188a4(&d);
    return 1;
}

s32 ovl0_func_800e18a0(AiRec_800e18a0 *ai, s32 mode1, s32 mode2, f32 dt) {
    AiTarget_800e18a0 *t = &ai->target;
    Iter_800e18a0 it;
    u16 lists[8];
    s32 count;
    u8 noPlayerRoll;
    u8 idleOnly;
    u16 best;
    f32 bestDist;
    f32 dist;
    s32 i;

    if (t->enabled != 0) {
        t->timer -= dt;
        if (!(t->timer > 0.0f)) {
        t->timer = 1.0f;
    if (t->actorName != NULL) {
        Actor_800e18a0 *a = func_8003eed8(t->actorName);
        if (a != NULL && a->objId != 0xFFFF && !(func_8003750c(a->objId)->flags & 0x10)) {
            link_clear_800e18a0(t);
            if (link_set_800e18a0(t, a->objId) == 1) {
                return 1;
            }
        }
    }

    if (t->mode1 != 6) {
        mode1 = t->mode1;
    }
    if (t->mode2 != 6) {
        mode2 = t->mode2;
    }

    retry:
        do { count = 1; } while (0);
        noPlayerRoll = 0;
        idleOnly = 0;
        switch (mode1) {
        case 7:
            idleOnly = 1;
        case 0:
            lists[0] = 1;
            noPlayerRoll = 1;
            break;
        case 8:
            noPlayerRoll = 1;
            idleOnly = 1;
        case 1:
            if (ai->side == 1) {
                lists[0] = 9;
            } else {
                lists[0] = 7;
            }
            break;
        case 9:
            noPlayerRoll = 1;
            idleOnly = 1;
        case 2:
            if (ai->side == 1) {
                lists[0] = 0;
            } else {
                lists[0] = 5;
            }
            break;
        case 10:
            noPlayerRoll = 1;
            idleOnly = 1;
        case 3:
            if (ai->side == 1) {
                lists[0] = 8;
            } else {
                lists[0] = 6;
            }
            break;
        case 5:
            if (ai->side == 1) {
                lists[0] = 12;
            } else {
                lists[0] = 13;
            }
            break;
        case 4:
            count = 4;
            if (ai->side == 1) {
                lists[0] = 12;
                lists[1] = 0;
                lists[2] = 9;
                lists[3] = 8;
            } else {
                lists[0] = 13;
                lists[1] = 5;
                lists[2] = 7;
                lists[3] = 6;
            }
            break;
        case 6:
            link_clear_800e18a0(t);
            return 0;
        }

        best = 0xFFFF;
        bestDist = 0.0f;
        for (i = 0; i < count; i++) {
            u16 id = func_80036ff8(D_8012a130[lists[i]], &it);
            while (id != 0xFFFF && !(func_8003750c(id)->flags & 0x10)) {
                if (!idleOnly || ovl0_func_800e42dc(id) == 0) {
                    Frame_800e18a0 *f = func_8003752c(ai->myId);
                    Frame_800e18a0 *tf = func_8003752c(id);
                    if (in_range_ex_800e18a0(f, t->range, t->cosLimit, tf, &dist) == 1) {
                        if (best == 0xFFFF || dist < bestDist) {
                            bestDist = dist;
                            best = id;
                        }
                    }
                }
                id = func_800362c4(&it);
            }
        }
        if (best == 0xFFFF && mode2 != 6) {
            mode1 = mode2;
            mode2 = 6;
            goto retry;
        }

    if (!noPlayerRoll && ai->side == 1) {
        s32 playerFirst = 0;
        s32 roll = 0;
        f32 range, cosLimit;
        if (best == 0xFFFF || ((s16)func_80003b60()) % 100 < ovl0_D_800fcf10[D_801288b4]) {
            roll = 1;
        }
        if (((s16)func_80003b60()) % 100 < ovl0_D_800fcf20[D_801288b4]) {
            roll = 1;
            range = t->playerRange;
            cosLimit = t->playerCosLimit;
            playerFirst = 1;
        } else {
            range = t->range;
            cosLimit = t->cosLimit;
        }
        if (roll == 1) {
            u16 id = func_80036ff8(D_8012a130[1], &it);
            while (id != 0xFFFF && !(func_8003750c(id)->flags & 0x10)) {
                Frame_800e18a0 *f = func_8003752c(ai->myId);
                Frame_800e18a0 *tf = func_8003752c(id);
                if (in_range_ex_800e18a0(f, range, cosLimit, tf, &dist) == 1) {
                    if (playerFirst == 1) {
                        playerFirst = 0;
                        best = 0xFFFF;
                    }
                    if (best == 0xFFFF || dist < bestDist) {
                        bestDist = dist;
                        best = id;
                        idleOnly = 1;
                    }
                }
                id = func_800362c4(&it);
            }
        }
    }

    if (best == func_800613c4(0) || t->playerLock == 1) {
        t->playerLock = (t->playerLock == 0);
        t->timer = 5.0f;
    }
    t->idleOnly = idleOnly;
    link_clear_800e18a0(t);
    if (best == 0xFFFF) {
        return 0;
    }
    return link_set_800e18a0(t, best);
        }
    }
    return 0;
}
