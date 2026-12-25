/* Merged Pure-C TU: ovl0/rs3d/camera_core_2 (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum TowCableState {
    TOWST_IDLE     = 0,
    TOWST_ATTACH   = 1,
    TOWST_PAYOUT   = 2,
    TOWST_WRAPPED  = 3,
    TOWST_RELEASED = 4
} TowCableState;

typedef enum TowWrapDir {
    TOWWRAP_NONE = 0,
    TOWWRAP_CW   = 1,
    TOWWRAP_CCW  = 2
} TowWrapDir;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[0x0C];
    f32 f18;
    u8 pad1C[0x08];
    f32 f24;
    u8 pad28[0x08];
    f32 f30;
    u8 pad34[0xF4 - 0x34];
    u8 active;
    u8 padF5[3];
} SlotF8;
typedef struct {
    u8 pad0;
    u8 idx;
    u8 pad2[0x3E];
    f32 x;
    f32 y;
    f32 z;
} Target9e660;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    Vec3f pos;
    u8 pad[0x24];
} LegFrame;
typedef struct {
    Vec3f pos;
    f32 fallSpeed;
    Mat3x4 mat;
    u8 pad40[0xF4 - 0x40];
    u8 active;
    u8 settled;
    u8 padF6[2];
} TowSegment;
typedef struct {
    u8 state;
    u8 head;
    u8 count;
    u8 hasAnchor;
    Vec3f hook;
    u8 pad10[0x30];
    Vec3f end;
    f32 endFallSpeed;
    s32 serial;
} TowCable;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[3][4]; } Mat34;
typedef struct {
    Vec3 pos;
    f32 padC;
    u8 mat10[0x18];
    Vec3 vel;
    u8 pad34[0xC];
    u8 sub40[0x28];
    u8 mat68[0x8C];
    u8 active;
    u8 padF5[3];
} LinkF8;
typedef struct { u8 active; u8 head; u8 count; } CableState;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
} ViewportCam;
typedef struct { s32 f0; ViewportCam *cam; } Vp8;
typedef struct {
    Vec3f pos;
    u8 padC[0x30 - 0xC];
} Corner;
typedef struct { u8 pad[0x40]; u8 modelInst[0xB8]; } TowElem;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    Mat3x4 mat;
    Vec3f pos;
    u8 pad40[0x10];
    s32 count;
} CamState;

extern Vec3f k_towUp;
extern s32 g_HeightCache;
extern Vp8 g_Viewports;
extern s32 g_TowCableSerial;
extern s32 g_GameInfoFlags;

extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 World_GetHeight(f32, f32, void *, s32);
extern void Model_Draw(s32, void *, Vec3 *, f32);
extern TowElem *heap_alloc(s32, s32);
extern void hob_model_load(const char *, s32, s32, s32);
extern s32 hob_model_find_simple(const char *);
extern void hob_inst_create_simple(s32, void *);
extern void Model_SetDrawFlags(void *, s32, s32, s32);
extern void heap_free(void *);
extern void hob_inst_destroy(void *);

static const char s_ro_tow_cable[] = "gnrc_stuff/tow_cable";
static const char s_ro_cable[] = "cable";

void TowCable_UpdateEnd(Target9e660 *arg0) {
    extern SlotF8 *g_TowCableSegments;

    SlotF8 *tbl = g_TowCableSegments;
    if (tbl[arg0->idx].active != 0) {
        arg0->x = tbl[arg0->idx].f0 + tbl[arg0->idx].f18;
        arg0->y = tbl[arg0->idx].f4 + tbl[arg0->idx].f24;
        arg0->z = tbl[arg0->idx].f8 + tbl[arg0->idx].f30;
    } else {
        arg0->x = arg0->y = arg0->z = 0.0f;
    }
}

static __inline__ void call_180f0(Mat3x4 *s, f32 w, f32 len) {
    extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);

    hal_MtxSetScale(s, w, w, len);
}

static __inline__ void TowCable_SegmentMatrix(TowSegment *seg, Vec3f *d, f32 len, Vec3f *pos, Mat3x4 *m, Mat3x4 *s, Vec3f *r, Vec3f *u) {
    extern void hal_MtxMul(Mat3x4 *, Mat3x4 *, Mat3x4 *);

    m->m[9] = pos->x;
    m->m[10] = pos->y;
    m->m[11] = pos->z;
    m->m[2] = d->x;
    m->m[5] = d->y;
    m->m[8] = d->z;
    hal_VecCross(r, &k_towUp, d);
    hal_VecNormalize(r);
    m->m[0] = r->x;
    m->m[3] = r->y;
    m->m[6] = r->z;
    hal_VecCross(u, d, r);
    m->m[1] = u->x;
    m->m[4] = u->y;
    m->m[7] = u->z;
    call_180f0(s, 0.00065f, len);
    hal_MtxMul(m, s, &seg->mat);
}

void TowCable_Update(Vec3f *hook, LegFrame *legs, f32 dt) {
    extern f32 vec3_length(Vec3f *);
    extern TowSegment *g_TowCableSegments;
    extern TowCable g_TowCable;

    Vec3f d;
    Vec3f bd;
    Mat3x4 m;
    Mat3x4 s;
    Vec3f r;
    Vec3f u;
    TowCable *tc = &g_TowCable;
    f32 len;
    s32 i;
    s32 idx;
    u8 released;
    u8 state = tc->state;

    switch (state) {
    case TOWST_ATTACH:
        if (tc->hasAnchor != 0) {
            tc->hasAnchor = 0;
        }
        d.x = tc->hook.x - hook->x;
        d.y = tc->hook.y - hook->y;
        d.z = tc->hook.z - hook->z;
        len = vec3_length(&d);
        if (len != 0.0f) {
            d.x /= len;
            d.y /= len;
            d.z /= len;
            TowCable_SegmentMatrix(&g_TowCableSegments[0], &d, len, hook, &m, &s, &r, &u);
            g_TowCableSegments[0].pos = *hook;
            g_TowCableSegments[0].fallSpeed = 0.0f;
            g_TowCableSegments[0].settled = 0;
            g_TowCableSegments[0].active = 1;
            tc->count = 1;
            tc->state = 2;
        }
        return;

    case TOWST_PAYOUT:
        if (tc->hasAnchor != 0) {
            tc->hasAnchor = 0;
        }
        d.x = g_TowCableSegments[tc->head].pos.x - hook->x;
        d.y = g_TowCableSegments[tc->head].pos.y - hook->y;
        d.z = g_TowCableSegments[tc->head].pos.z - hook->z;
        len = vec3_length(&d);
        if (len != 0.0f) {
            g_TowCableSegments[tc->head].active = 1;
            d.x /= len;
            d.y /= len;
            d.z /= len;
        }
        if (g_TowCableSegments[tc->head].active != 0) {
            TowCable_SegmentMatrix(&g_TowCableSegments[tc->head], &d, len, hook, &m, &s, &r, &u);
            if (len >= 0.33f) {
                tc->head = (tc->head + 1) % 60;
                if (tc->count < 60) {
                    tc->count++;
                }
                g_TowCableSegments[tc->head].pos = *hook;
                g_TowCableSegments[tc->head].fallSpeed = 0.0f;
                g_TowCableSegments[tc->head].settled = 0;
                g_TowCableSegments[tc->head].active = 0;
            }
        }
        /* fall through */

    case TOWST_WRAPPED:
        if (legs == NULL) {
            return;
        }
        {
            f32 step = dt * 0.42f;
            for (i = 2; i < tc->count; i++) {
                idx = tc->head - i;
                if (idx < 0) {
                    idx += 60;
                }
                if (g_TowCableSegments[idx].active != 0) {
                    f32 best = 1000.0f;
                    s32 j;
                    for (j = 0; j < 4; j++) {
                        d.x = legs[j].pos.x - g_TowCableSegments[idx].pos.x;
                        d.y = legs[j].pos.y - g_TowCableSegments[idx].pos.y;
                        d.z = legs[j].pos.z - g_TowCableSegments[idx].pos.z;
                        len = vec3_length(&d);
                        if (len < best) {
                            best = len;
                            bd = d;
                        }
                    }
                    if (best > 0.17f) {
                        f32 f = step / best;
                        g_TowCableSegments[idx].pos.x += bd.x * f;
                        g_TowCableSegments[idx].pos.y += bd.y * f;
                        g_TowCableSegments[idx].pos.z += bd.z * f;
                    }
                }
            }
        }
        i = 1;
        TowCable_UpdateEnd(tc);
        released = 0;
        break;

    case TOWST_RELEASED:
        for (i = 0; i < tc->count; i++) {
            TowSegment *seg;
            idx = tc->head - i;
            if (idx < 0) {
                idx += 60;
            }
            seg = (TowSegment *)((s32)(idx * 0xF8) + (s32)g_TowCableSegments);
            if (seg->active != 0) {
                f32 h;
                seg->pos.y += seg->fallSpeed * dt;
                seg->fallSpeed += dt * 0.22f;
                h = World_GetHeight(seg->pos.x, seg->pos.z, &g_HeightCache, 0);
                if (h < seg->pos.y) {
                    g_TowCableSegments[idx].pos.y = h;
                    g_TowCableSegments[idx].settled = 1;
                }
            }
        }
        tc->end.y += tc->endFallSpeed * dt;
        tc->endFallSpeed += dt * 0.22f;
        {
            f32 h = World_GetHeight(tc->end.x, tc->end.z, &g_HeightCache, 0);
            if (h < tc->end.y) {
                tc->end.y = h;
            }
        }
        i = 0;
        released = 1;
        break;

    default:
        return;
    }

    {
        s32 unsettled = 0;
        for (; i < tc->count; i++) {
            idx = tc->head - i;
            if (idx < 0) {
                idx += 60;
            }
            if (g_TowCableSegments[idx].active != 0) {
                if (i != 0) {
                    s32 prev = (1 - i) + tc->head;
                    if (prev < 0) {
                        prev += 60;
                    }
                    d.x = g_TowCableSegments[prev].pos.x - g_TowCableSegments[idx].pos.x;
                    d.y = g_TowCableSegments[prev].pos.y - g_TowCableSegments[idx].pos.y;
                    d.z = g_TowCableSegments[prev].pos.z - g_TowCableSegments[idx].pos.z;
                } else {
                    d.x = tc->end.x - g_TowCableSegments[idx].pos.x;
                    d.y = tc->end.y - g_TowCableSegments[idx].pos.y;
                    d.z = tc->end.z - g_TowCableSegments[idx].pos.z;
                }
                unsettled |= (g_TowCableSegments[idx].settled == 0);
                len = hal_VecNormalize(&d);
                TowCable_SegmentMatrix(&g_TowCableSegments[idx], &d, len, &g_TowCableSegments[idx].pos, &m, &s, &r, &u);
            }
        }
        if (unsettled == 0 && released) {
            tc->state = 0;
        }
    }
}

void TowCable_Draw(s32 *arg0) {
    extern void hal_MtxMul(void *, Mat34 *, void *);
    extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
    extern f32 vec3_length(Vec3 *);
    extern LinkF8 *g_TowCableSegments;
    extern CableState g_TowCable;

    CableState *tc = &g_TowCable;
    s32 i;
    if (tc->active == 0) {
        return;
    }
    for (i = 0; i < tc->count; i++) {
        s32 idx = tc->head - i;
        if (idx < 0) {
            idx += 0x3C;
        }
        if (g_TowCableSegments[idx].active != 0) {
            LinkF8 *link = &g_TowCableSegments[idx];
            Mat34 mat;
            Vec3 d;
            Vec3 p;
            f32 scale;
            d.x = link->pos.x - g_Viewports.cam->pos.x;
            d.y = link->pos.y - g_Viewports.cam->pos.y;
            d.z = link->pos.z - g_Viewports.cam->pos.z;
            scale = (vec3_length(&d) - 1.2f) * 6.2f;
            if (scale < 1.0f) {
                scale = 1.0f;
            } else if (scale > 15.0f) {
                scale = 15.0f;
            }
            p.x = link->pos.x + link->vel.x * 0.165f;
            p.y = link->pos.y + link->vel.y * 0.165f;
            p.z = link->pos.z + link->vel.z * 0.165f;
            hal_MtxSetScale(&mat, scale, scale, 1.0f);
            hal_MtxMul(link->mat10, &mat, link->mat68);
            Model_Draw(*arg0, link->sub40, &p, 0.33f);
        }
    }
}

s32 TowCable_CheckWrap(Vec3f *pos, u8 *state, Corner *corners, f32 max_dist, u8 *laps) {
    extern f32 vec3_length(Vec3f *);

    Vec3f d;
    f32 best_dist = 1000.0f;
    u8 i;
    u8 best;

    for (i = 0; i < 4; i++) {
        f32 dist;
        d.x = corners[i].pos.x - pos->x;
        d.y = corners[i].pos.y - pos->y;
        d.z = corners[i].pos.z - pos->z;
        dist = vec3_length(&d);
        if (dist < best_dist) {
            best_dist = dist;
            best = i;
        }
    }

    if (best_dist > max_dist) {
        return 0;
    }
    if (best == state[1]) {
        return 1;
    }

    switch (state[0]) {
        case TOWWRAP_NONE:
            i = (state[1] == 3) ? 0 : (state[1] + 1);
            if (best == i) {
                state[1] = best;
                state[0] = TOWWRAP_CW;
                return 1;
            }
            i = (state[1] == 0) ? 3 : (state[1] - 1);
            if (best == i) {
                state[1] = best;
                state[0] = TOWWRAP_CCW;
                return 1;
            }
            return 0;
        case TOWWRAP_CW:
            i = (state[1] == 3) ? 0 : (state[1] + 1);
            if (best == i) {
                if (best == 0) {
                    (*laps)++;
                }
                state[1] = i;
                return 1;
            }
            return 0;
        case TOWWRAP_CCW:
            i = (state[1] == 0) ? 3 : (state[1] - 1);
            if (best == i) {
                if (best == 3) {
                    (*laps)++;
                }
                state[1] = i;
                return 1;
            }
            return 0;
    }
    return 0;
}

void TowCable_Create(void) {
    extern TowElem *g_TowCableSegments;

    s32 model;
    u32 i;
    g_TowCableSegments = heap_alloc(0x3A20, 0);
    hob_model_load(s_ro_tow_cable, 0, 0, 0);
    model = hob_model_find_simple(s_ro_cable);
    for (i = 0; i < 0x3C; i++) {
        hob_inst_create_simple(model, g_TowCableSegments[i].modelInst);
    }
    if (!(g_GameInfoFlags & 1)) {
        Model_SetDrawFlags(g_TowCableSegments[0].modelInst, 0, 0x30000000, 0);
    }
    g_TowCableSerial = 0;
}

void TowCable_Reset(void) {
    extern TowCable g_TowCable;

    g_TowCable.state = 0;
}

void TowCable_Free(void) {
    extern TowElem *g_TowCableSegments;

    u32 i;
    for (i = 0; i < 0x3C; i++) {
        hob_inst_destroy(&g_TowCableSegments[i].modelInst);
    }
    heap_free(g_TowCableSegments);
}

s32 TowCable_GetSerial(void) {
    return g_TowCableSerial;
}

void TowCable_Attach(Mat3x4 *arg0, Vec3f *arg1, u8 *arg2) {
    extern CamState g_TowCable;

    CamState *cs = &g_TowCable;

    if (arg1 != NULL) {
        cs->pos = *arg1;
        cs->f3 = 1;
    } else {
        cs->f3 = 0;
    }
    cs->f0 = 1;
    cs->mat = *arg0;
    cs->f1 = 0;
    cs->f2 = 0;
    arg2[0] = 0;
    arg2[1] = 0;
    cs->count++;
}

void TowCable_Release(void) {
    extern TowCable g_TowCable;

    g_TowCable.state = 4;
    TowCable_UpdateEnd(&g_TowCable);
    g_TowCable.endFallSpeed = 0.0f;
}

void TowCable_Wrap(void) {
    extern TowCable g_TowCable;

    g_TowCable.state = 3;
    TowCable_UpdateEnd(&g_TowCable);
    g_TowCable.endFallSpeed = 0.0f;
}

void TowCable_CheckTarget(s32 arg0) {
    extern TowCable g_TowCable;

    if ((g_TowCable.state == 3) && (g_TowCable.serial == arg0)) {
        g_TowCable.state = 4;
    }
}

s32 TowCable_IsIdle(void) {
    extern TowCable g_TowCable;

    s32 var_a0;

    var_a0 = 0;
    if ((g_TowCable.state == 0) || (g_TowCable.state == 4)) {
        var_a0 = 1;
    }
    return var_a0;
}
