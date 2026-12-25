/* Merged Pure-C TU: ovl1/world/medal_info (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 time;
    u16 f04;
    u8 pad6;
    u8 f07;
    u8 pad8;
    u8 f09;
    u8 padA;
    u8 f0B;
} MedalReq;
typedef struct {
    u32 time;
    u16 f04;
    u8 f06;
    u8 f07;
    u8 f08;
} MedalCheck;
typedef struct {
    f32 time;
    u16 f04;
    u8 pad06;
    u8 f07;
    u8 pad08;
    u8 f09;
    u8 pad0A;
    u8 f0B;
} MedalReq_u3;
typedef struct {
    u32 time;
    u16 f04;
    u8 f06;
    u8 f07;
    u8 f08;
} MedalCur;
typedef struct {
    u32 time;
    u16 kills;
    u8 accuracy;
    u8 friendlies;
    u8 bonuses;
} MedalReq_u4;
typedef struct {
    u32 time;
    u32 shotsFired;
    u32 shotsHit;
    u16 kills;
    u8 friendlies;
    u8 bonuses;
} MedalStats;
typedef struct StatRec {
    u32 f00;
    u32 denom;
    u32 num;
} StatRec;

extern s32 ovl1_D_800972a0;

extern void * asset_load_file();
u8 medal_eval_criteria_mask(MedalReq_u4 *req, MedalStats *stats);

void medal_info_load(void) {
    extern s32 ovl1_D_800bfe8c;

    ovl1_D_800bfe8c = asset_load_file(&ovl1_D_800972a0);
}

u8 medal_eval_level_tier(u8 arg0, u8 *arg1) {
    extern MedalCheck ovl1_D_800bfe80;
    extern MedalReq *ovl1_D_800bfe8c;

    s32 i;

    if (arg0 == 16) {
        return arg1[0xE];
    }
    for (i = 3; i > 0; i--) {
        MedalReq *req = &ovl1_D_800bfe8c[arg0 * 3 + (u8)i - 1];
        ovl1_D_800bfe80.time = (u32)(req->time * 60.0f);
        ovl1_D_800bfe80.f04 = req->f04;
        ovl1_D_800bfe80.f06 = req->f07;
        ovl1_D_800bfe80.f07 = req->f09;
        ovl1_D_800bfe80.f08 = req->f0B;
        if (medal_eval_criteria_mask(&ovl1_D_800bfe80, arg1) == 0x1F) {
            return i;
        }
    }
    return i;
}

u8 medal_calc_rank_from_levels(u8 *arg0) {
    u8 i;
    u8 acc = 0;

    for (i = 0; i < 19; i++) {
        if (arg0[i] != 0) {
            acc += 1 << (arg0[i] - 1);
        }
    }
    acc >>= 2;
    if (acc >= 16) {
        acc = 15;
    }
    return acc;
}

void medal_load_tier_threshold(u8 arg0, u8 arg1) {
    extern MedalCur ovl1_D_800bfe80;
    extern MedalReq_u3 *ovl1_D_800bfe8c;

    MedalReq_u3 *req = &ovl1_D_800bfe8c[(arg0 * 3) + arg1 - 1];
    u8 t;
    ovl1_D_800bfe80.time = (u32)(req->time * 60.0f);
    ovl1_D_800bfe80.f04 = req->f04;
    t = req->f07; ovl1_D_800bfe80.f06 = t;
    t = req->f09; ovl1_D_800bfe80.f07 = t;
    t = req->f0B; ovl1_D_800bfe80.f08 = t;
}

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

u8 medal_eval_criteria_mask(MedalReq_u4 *req, MedalStats *stats) {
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

u8 medal_calc_accuracy_pct(StatRec *s) {
    u8 pct;
    if (s->denom != 0) {
        pct = (u8)((s->num * 100U) / s->denom);
        if (pct > 100) {
            pct = 100;
        }
    } else {
        pct = 0;
    }
    return pct;
}
