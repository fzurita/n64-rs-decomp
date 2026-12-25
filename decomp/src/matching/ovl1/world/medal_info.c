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

extern s32 k_str_medal_info;

extern void * asset_load_file();
u8 medal_eval_criteria_mask(MedalReq_u4 *req, MedalStats *stats);

void medal_info_load(void) {
    extern s32 g_MedalRawRequirements;

    g_MedalRawRequirements = asset_load_file(&k_str_medal_info);
}

u8 medal_eval_level_tier(u8 arg0, u8 *arg1) {
    extern MedalCheck g_MedalReqTemp;
    extern MedalReq *g_MedalRawRequirements;

    s32 i;

    if (arg0 == 16) {
        return arg1[0xE];
    }
    for (i = 3; i > 0; i--) {
        MedalReq *req = &g_MedalRawRequirements[arg0 * 3 + (u8)i - 1];
        g_MedalReqTemp.time = (u32)(req->time * 60.0f);
        g_MedalReqTemp.f04 = req->f04;
        g_MedalReqTemp.f06 = req->f07;
        g_MedalReqTemp.f07 = req->f09;
        g_MedalReqTemp.f08 = req->f0B;
        if (medal_eval_criteria_mask(&g_MedalReqTemp, arg1) == 0x1F) {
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
    extern MedalCur g_MedalReqTemp;
    extern MedalReq_u3 *g_MedalRawRequirements;

    MedalReq_u3 *req = &g_MedalRawRequirements[(arg0 * 3) + arg1 - 1];
    u8 t;
    g_MedalReqTemp.time = (u32)(req->time * 60.0f);
    g_MedalReqTemp.f04 = req->f04;
    t = req->f07; g_MedalReqTemp.f06 = t;
    t = req->f09; g_MedalReqTemp.f07 = t;
    t = req->f0B; g_MedalReqTemp.f08 = t;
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
