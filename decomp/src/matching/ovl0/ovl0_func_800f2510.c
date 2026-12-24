/* @rodata_f32 0x3b656042=ovl0_D_8009a794 0x4f000000=ovl0_D_8009a798,ovl0_D_8009a7e0 0x40c00000=ovl0_D_8009a79c 0x40e00000=ovl0_D_8009a7a0 0x40900000=ovl0_D_8009a7cc 0x40666667=ovl0_D_8009a7d0 0x40799999=ovl0_D_8009a7d4 0x4099999a=ovl0_D_8009a7d8 0x3c03126f=ovl0_D_8009a7dc 0x40400000=ovl0_D_8009a7e4 */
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
    void *node;
    u8 sub;
    u8 flags;
    u16 pad6;
    f32 width;
    f32 life;
} TrailDef_800f2510;

typedef struct {
    u8 count;
    u8 pad1[3];
    TrailDef_800f2510 *defs;
} TrailParams_800f2510;

typedef struct {
    u8 pad0[0xB4];
    u16 craftType;
    u16 objId;
    u8 padB8[0x30];
    f32 speed;
} CraftVars_800f2510;

typedef struct {
    CraftVars_800f2510 *cv;
    TrailParams_800f2510 *params;
    u16 *loc[2];
    u8 state;
    u8 boostOn;
    u8 sfoilSet;
    u8 sfoil;
    f32 sfoilTime;
} TrailSet_800f2510;

extern s32 func_80067488(u16, f32, u8, void *, u8, u32 *, s32);
extern void func_800675cc(u16);
extern u8 ovl0_func_800a6eec(s32);
extern void ovl0_func_800f1d88(CraftVars_800f2510 *, f32);
extern u32 ovl0_D_800fd100;
extern u32 ovl0_D_800fd104[];
extern u32 ovl0_D_800fd114[];
extern TrailSet_800f2510 ovl0_D_800feb10[];
extern u32 D_80121740;

void ovl0_func_800f2510(u8 arg0, f32 arg1) {
    u8 enabled;
    TrailSet_800f2510 *t;
    u8 i;

    if (D_80121740 == 5 || D_80121740 == 0x11) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    t = &ovl0_D_800feb10[arg0];
    if (t->params->count != 0) {
        switch (t->state) {
        case 0:
            if (t->sfoilSet != 0) {
                for (i = 0; i < t->params->count; i++) {
                    if ((t->params->defs[i].flags & 1) && (enabled || (t->params->defs[i].flags & 0xF0))) {
                        if (t->sfoilSet == 1) {
                            t->loc[0][i] = func_80067488(t->cv->objId, t->params->defs[i].width * 0.0035f, (u8)(t->params->defs[i].life * 6.0f), t->params->defs[i].node, t->params->defs[i].sub, &ovl0_D_800fd104[(t->params->defs[i].flags & 0xF0) >> 4], 1);
                        } else {
                            t->loc[0][i] = func_80067488(t->cv->objId, t->params->defs[i].width * 0.0035f, (u8)(t->params->defs[i].life * 7.0f), t->params->defs[i].node, t->params->defs[i].sub, &ovl0_D_800fd114[(t->params->defs[i].flags & 0xF0) >> 4], 1);
                        }
                    }
                }
                t->state = 1;
                t->sfoil = t->sfoilSet;
            }
            break;
        case 1:
            if (t->sfoilTime != 0.0f) {
                t->sfoilTime -= arg1;
                if (t->sfoilTime <= 0.0f) {
                    t->sfoilSet = 0;
                    goto kill;
                }
            }
            if (t->sfoilSet != t->sfoil) {
            kill:
                for (i = 0; i < t->params->count; i++) {
                    if ((t->params->defs[i].flags & 1) && t->loc[0][i] != 0xFFFF) {
                        func_800675cc(t->loc[0][i]);
                        t->loc[0][i] = 0xFFFF;
                    }
                }
                t->sfoil = 0;
                t->state = 0;
            }
            break;
        case 2:
            break;
        }

        if (enabled) {
            u8 boost;
            switch (t->cv->craftType) {
            case 0:
                boost = ovl0_func_800a6eec(0) == 0;
                break;
            case 2:
                boost = t->cv->speed > 4.5f;
                break;
            case 3:
                boost = t->cv->speed > 3.6000001f;
                break;
            case 7:
                boost = t->cv->speed > 3.8999999f;
                break;
            case 8:
                boost = t->cv->speed > 4.8f;
                break;
            default:
                boost = 0;
                break;
            }
            if (boost) {
                if (!t->boostOn) {
                    for (i = 0; i < t->params->count; i++) {
                        if (t->params->defs[i].flags & 2) {
                            t->loc[1][i] = func_80067488(t->cv->objId, t->params->defs[i].width * 0.008f, (u8)(t->params->defs[i].life * 3.0f), t->params->defs[i].node, t->params->defs[i].sub, &ovl0_D_800fd100, 1);
                        }
                    }
                    t->boostOn = 1;
                }
            } else if (t->boostOn) {
                for (i = 0; i < t->params->count; i++) {
                    if ((t->params->defs[i].flags & 2) && t->loc[1][i] != 0xFFFF) {
                        func_800675cc(t->loc[1][i]);
                        t->loc[1][i] = 0xFFFF;
                    }
                }
                t->boostOn = 0;
            }
        }
    }
    ovl0_func_800f1d88(t->cv, arg1);
}
