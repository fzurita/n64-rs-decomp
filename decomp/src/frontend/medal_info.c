/* Merged Pure-C TU: ovl1/world/medal_info (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 time;
    u16 score;
    u8 pad6;
    u8 percent;
    u8 pad8;
    u8 lives;
    u8 padA;
    u8 other;
} MedalRecord;
typedef struct {
    u32 maxTime;
    u16 minScore;
    u8 minPercent;
    u8 minLives;
    u8 minOther;
} MedalRequirement;
typedef struct {
    u32 time;
    u32 shotsFired;
    u32 shotsHit;
    u16 kills;
    u8 friendlies;
    u8 bonuses;
} MedalStats;
typedef struct StatRec {
    u32 time;
    u32 denom;
    u32 num;
} StatRec;

extern s32 k_str_medal_info;

extern void * asset_load_file(void *);
u8 medal_eval_criteria_mask(MedalRequirement *req, MedalStats *stats);

extern MedalRequirement g_MedalReqTemp;
extern F5_PTR_CELL(MedalRecord) g_MedalRawRequirements;

void medal_info_load(void) {
    F5_PTR_SET(g_MedalRawRequirements, MedalRecord, asset_load_file(&k_str_medal_info));
}

u8 medal_eval_level_tier(u8 levelId, u8 *stats) {
    s32 i;

    if (levelId == 16) {
        return stats[0xE];
    }
    for (i = 3; i > 0; i--) {
        MedalRecord *req = &F5_PTR_GET(g_MedalRawRequirements, MedalRecord)[levelId * 3 + (u8)i - 1];
        g_MedalReqTemp.maxTime = (u32)(req->time * 60.0f);
        g_MedalReqTemp.minScore = req->score;
        g_MedalReqTemp.minPercent = req->percent;
        g_MedalReqTemp.minLives = req->lives;
        g_MedalReqTemp.minOther = req->other;
        if (medal_eval_criteria_mask(&g_MedalReqTemp, stats) == 0x1F) {
            return i;
        }
    }
    return i;
}

u8 medal_calc_rank_from_levels(u8 *medals) {
    u8 i;
    u8 acc = 0;

    for (i = 0; i < 19; i++) {
        if (medals[i] != 0) {
            acc += 1 << (medals[i] - 1);
        }
    }
    acc >>= 2;
    if (acc >= 16) {
        acc = 15;
    }
    return acc;
}

MedalRequirement *medal_load_tier_threshold(u8 levelId, u8 tier) {
#ifdef PC_PORT
    /* PC_PORT: Bounds-check the 19-level x 3-tier (57-entry) medal_info table and
     * NULL pointer before indexing g_MedalRawRequirements; N64 KSEG0 tolerates OOB
     * reads silently while x86-64 immediately faults on unmapped addresses. */
    if (F5_PTR_GET(g_MedalRawRequirements, MedalRecord) == NULL || tier == 0 ||
        ((u32)levelId * 3U + (u32)tier - 1U) >= 57U) {
        g_MedalReqTemp.maxTime = 0;
        g_MedalReqTemp.minScore = 0;
        g_MedalReqTemp.minPercent = 0;
        g_MedalReqTemp.minLives = 0;
        g_MedalReqTemp.minOther = 0;
        return &g_MedalReqTemp;
    }
#endif
    MedalRecord *req = &F5_PTR_GET(g_MedalRawRequirements, MedalRecord)[(levelId * 3) + tier - 1];
    u8 t;
    g_MedalReqTemp.maxTime = (u32)(req->time * 60.0f);
    g_MedalReqTemp.minScore = req->score;
    t = req->percent; g_MedalReqTemp.minPercent = t;
    t = req->lives; g_MedalReqTemp.minLives = t;
    t = req->other; g_MedalReqTemp.minOther = t;
    return &g_MedalReqTemp;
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

u8 medal_eval_criteria_mask(MedalRequirement *req, MedalStats *stats) {
    u32 acc = calc_acc(stats);
    u8 res = 0x1F;
    if (stats->time > req->maxTime) {
        res &= 0xFE;
    }
    if (stats->kills < req->minScore) {
        res &= 0xFD;
    }
    if (acc < req->minPercent) {
        res &= 0xFB;
    }
    if (stats->friendlies < req->minLives) {
        res &= 0xF7;
    }
    if (stats->bonuses < req->minOther) {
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
