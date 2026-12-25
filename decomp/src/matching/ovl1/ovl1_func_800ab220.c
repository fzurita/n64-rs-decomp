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
    u32 time;
    u16 kills;
    u8 accuracy;
    u8 friendlies;
    u8 bonuses;
} MedalReq;

typedef struct {
    u32 time;
    u32 shotsFired;
    u32 shotsHit;
    u16 kills;
    u8 friendlies;
    u8 bonuses;
} MedalStats;

static inline u8 calc_acc(MedalStats *stats) {
    u8 acc;
    if (stats->shotsFired != 0) {
        acc = (stats->shotsHit * 100) / stats->shotsFired;
        if (acc > 100) {
            acc = 100;
        }
    } else {
        acc = 0;
    }
    return acc;
}

u8 ovl1_func_800ab220(MedalReq *req, MedalStats *stats) {
    u32 acc = calc_acc(stats);
    u8 res = 0x1F;
    if (stats->time > req->time) {
        res &= 0xFE;
    }
    if (stats->kills < req->kills) {
        res &= 0xFD;
    }
    if (acc < req->accuracy) {
        res &= 0xFB;
    }
    if (stats->friendlies < req->friendlies) {
        res &= 0xF7;
    }
    if (stats->bonuses < req->bonuses) {
        res &= 0xEF;
    }
    return res;
}
