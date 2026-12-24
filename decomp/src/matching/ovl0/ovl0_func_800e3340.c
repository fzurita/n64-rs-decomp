/* @rodata_f32 0x42c80000=ovl0_D_80099c6c */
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
    s16 count;
    u16 ids[8];
    u16 pad12;
    f32 range;
    u8 pad18[0x48];
} RayQuery_800e3340;

typedef struct {
    u8 pad0[0x136];
    u8 unk136;
    u8 pad137[0x21];
    f32 unk158;
    s16 unk15C;
    u8 pad15E[3];
    s8 unk161;
    u8 pad162[0x22];
    f32 unk184;
    s16 unk188;
    u8 pad18A[3];
    s8 unk18D;
    u8 pad18E[0xA];
    u16 myId;
    s16 side;
} Ai_800e3340;

typedef struct {
    u8 pad0[0x20];
    f32 unk20;
    s16 unk24;
    u8 pad26[3];
    s8 unk29;
} Gun_800e3340;

typedef struct {
    u8 pad0[0x10];
    Ai_800e3340 *ai;
    u8 unk14;
    u8 unk15;
} GameObj_800e3340;

extern GameObj_800e3340 *func_8003750c(u16);
extern s32 ovl0_func_800e2de0(void *, u16, RayQuery_800e3340 *);
extern u16 D_8012a14c;

static inline s32 get_side_800e3340(u16 id) {
    GameObj_800e3340 *obj = func_8003750c(id);
    if (obj->ai != NULL) {
        return obj->ai->side;
    }
    return 3 - (obj->unk15 >> 6);
}

s32 ovl0_func_800e3340(Ai_800e3340 *arg0, void *arg1, Gun_800e3340 *arg2, f32 *arg3) {
    RayQuery_800e3340 q;
    f32 maxRange;
    s8 hitTerrain;
    s32 n;
    s32 i;
    s32 rawRange;

    switch ((s32)arg2) {
    case 0:
        maxRange = (f32)arg0->unk15C / 100.0f;
        break;
    case 1:
        maxRange = (f32)arg0->unk188 / 100.0f;
        break;
    default:
        maxRange = (f32)arg2->unk24 / 100.0f;
        break;
    }
    hitTerrain = 0;
    q.range = maxRange;
    n = ovl0_func_800e2de0(arg1, D_8012a14c, &q);
    if (q.range != maxRange) {
        hitTerrain = 1;
        if (arg3 != NULL) {
            *arg3 = q.range;
        }
    } else if (arg3 != NULL) {
        *arg3 = 0.0f;
    }
    switch ((s32)arg2) {
    case 0:
        arg0->unk161 = hitTerrain;
        arg0->unk158 = q.range;
        break;
    case 1:
        arg0->unk18D = hitTerrain;
        arg0->unk184 = q.range;
        break;
    default:
        arg2->unk29 = hitTerrain;
        arg2->unk20 = q.range;
        break;
    }
    if (n == 0) {
        return 1;
    }
    {
        if (arg0->side == 1) {
            if (arg0->unk136 == 0) {
                for (i = 0; i < n; i++) {
                    if (q.ids[i] == arg0->myId) {
                        if (i + 1 == n) {
                            return 1;
                        }
                    } else {
                        if (get_side_800e3340(q.ids[i]) != 1) {
                            return 1;
                        }
                        break;
                    }
                }
            } else {
                for (i = 0; i < n; i++) {
                    if (q.ids[i] == arg0->myId) {
                        if (i + 1 == n) {
                            return 1;
                        }
                    } else {
                        if (get_side_800e3340(q.ids[i]) == 0) {
                            return 1;
                        }
                        break;
                    }
                }
            }
        } else {
            for (i = 0; i < n; i++) {
                if (q.ids[i] == arg0->myId) {
                    if (i + 1 == n) {
                        return 1;
                    }
                } else {
                    if (get_side_800e3340(q.ids[i]) == 1) {
                        return 1;
                    }
                    break;
                }
            }
        }
        return 0;
    }
}
