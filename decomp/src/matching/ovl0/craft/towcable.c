/* Merged Pure-C TU: ovl0/craft/towcable (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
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
    u8 modelInst[0x28];
    u8 modelMtx[0x8C];
    u8 active;
    u8 settled;
    u8 padF6[2];
} TowSegment;
typedef struct {
    u8 state;
    u8 head;
    u8 count;
    u8 hasAnchor;
    union {
        Vec3f hook;
        struct {
            Mat3x4 mat;
            Vec3f pos;
        } attach;
    } u;
    Vec3f end;
    f32 endFallSpeed;
    s32 serial;
} TowCable;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[3][4]; } Mat34;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
} ViewportCam;
typedef struct { s32 flags; F5_PTR_CELL(ViewportCam) cam; } Vp8;
typedef struct {
    Vec3f pos;
    u8 padC[0x30 - 0xC];
} Corner;

extern Vec3f k_towUp;
extern s32 g_HeightCache;
extern Vp8 g_Viewports;
extern s32 g_TowCableSerial;
extern s32 g_GameInfoFlags;
extern F5_PTR_CELL(TowSegment) g_TowCableSegments;
extern TowCable g_TowCable;

extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern TowSegment *heap_alloc(s32, s32);
extern void hob_model_load(void *, void *, u16, u32);
extern void * hob_model_find_simple(void *);
extern void * hob_inst_create_simple(void *, void *);
extern void Model_SetDrawFlags(void *, void *, s32, s32);
extern void heap_free(void *);
extern void hob_inst_destroy(void *);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern void hal_MtxMul(void *, void *, void *);
extern f32 vec3_length(void *);

static const char s_ro_tow_cable[] = "gnrc_stuff/tow_cable";
static const char s_ro_cable[] = "cable";

void TowCable_UpdateEnd(TowCable *cable) {
    TowSegment *tbl = F5_PTR_GET(g_TowCableSegments, TowSegment);
    if (tbl[cable->head].active != 0) {
        cable->end.x = tbl[cable->head].pos.x + tbl[cable->head].mat.m[2];
        cable->end.y = tbl[cable->head].pos.y + tbl[cable->head].mat.m[5];
        cable->end.z = tbl[cable->head].pos.z + tbl[cable->head].mat.m[8];
    } else {
        cable->end.x = cable->end.y = cable->end.z = 0.0f;
    }
}

static __inline__ void TowCable_SetSegmentScale(Mat3x4 *s, f32 w, f32 len) {
    hal_MtxSetScale(s, w, w, len);
}

static __inline__ void TowCable_SegmentMatrix(TowSegment *seg, Vec3f *d, f32 len, Vec3f *pos, Mat3x4 *m, Mat3x4 *s, Vec3f *r, Vec3f *u) {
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
    TowCable_SetSegmentScale(s, 0.00065f, len);
    hal_MtxMul(m, s, &seg->mat);
}

void TowCable_Update(Vec3f *hook, LegFrame *legs, f32 dt) {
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
        d.x = tc->u.hook.x - hook->x;
        d.y = tc->u.hook.y - hook->y;
        d.z = tc->u.hook.z - hook->z;
        len = vec3_length(&d);
        if (len != 0.0f) {
            d.x /= len;
            d.y /= len;
            d.z /= len;
            TowCable_SegmentMatrix(&F5_PTR_GET(g_TowCableSegments, TowSegment)[0], &d, len, hook, &m, &s, &r, &u);
            F5_PTR_GET(g_TowCableSegments, TowSegment)[0].pos = *hook;
            F5_PTR_GET(g_TowCableSegments, TowSegment)[0].fallSpeed = 0.0f;
            F5_PTR_GET(g_TowCableSegments, TowSegment)[0].settled = 0;
            F5_PTR_GET(g_TowCableSegments, TowSegment)[0].active = 1;
            tc->count = 1;
            tc->state = 2;
        }
        return;

    case TOWST_PAYOUT:
        if (tc->hasAnchor != 0) {
            tc->hasAnchor = 0;
        }
        d.x = F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head].pos.x - hook->x;
        d.y = F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head].pos.y - hook->y;
        d.z = F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head].pos.z - hook->z;
        len = vec3_length(&d);
        if (len != 0.0f) {
            F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head].active = 1;
            d.x /= len;
            d.y /= len;
            d.z /= len;
        }
        if (F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head].active != 0) {
            TowCable_SegmentMatrix(&F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head], &d, len, hook, &m, &s, &r, &u);
            if (len >= 0.33f) {
                tc->head = (tc->head + 1) % 60;
                if (tc->count < 60) {
                    tc->count++;
                }
                F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head].pos = *hook;
                F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head].fallSpeed = 0.0f;
                F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head].settled = 0;
                F5_PTR_GET(g_TowCableSegments, TowSegment)[tc->head].active = 0;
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
                if (F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].active != 0) {
                    f32 best = 1000.0f;
                    s32 j;
                    for (j = 0; j < 4; j++) {
                        d.x = legs[j].pos.x - F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.x;
                        d.y = legs[j].pos.y - F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.y;
                        d.z = legs[j].pos.z - F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.z;
                        len = vec3_length(&d);
                        if (len < best) {
                            best = len;
                            bd = d;
                        }
                    }
                    if (best > 0.17f) {
                        f32 f = step / best;
                        F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.x += bd.x * f;
                        F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.y += bd.y * f;
                        F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.z += bd.z * f;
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
            seg = F5_PTR(TowSegment, (s32)(idx * 0xF8) + (s32)F5_PTR_ADDR(F5_PTR_GET(g_TowCableSegments, TowSegment)));
            if (seg->active != 0) {
                f32 h;
                seg->pos.y += seg->fallSpeed * dt;
                seg->fallSpeed += dt * 0.22f;
                h = World_GetHeight(seg->pos.x, seg->pos.z, &g_HeightCache, 0);
                if (h < seg->pos.y) {
                    F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.y = h;
                    F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].settled = 1;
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
            if (F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].active != 0) {
                if (i != 0) {
                    s32 prev = (1 - i) + tc->head;
                    if (prev < 0) {
                        prev += 60;
                    }
                    d.x = F5_PTR_GET(g_TowCableSegments, TowSegment)[prev].pos.x - F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.x;
                    d.y = F5_PTR_GET(g_TowCableSegments, TowSegment)[prev].pos.y - F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.y;
                    d.z = F5_PTR_GET(g_TowCableSegments, TowSegment)[prev].pos.z - F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.z;
                } else {
                    d.x = tc->end.x - F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.x;
                    d.y = tc->end.y - F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.y;
                    d.z = tc->end.z - F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos.z;
                }
                unsettled |= (F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].settled == 0);
                len = hal_VecNormalize(&d);
                TowCable_SegmentMatrix(&F5_PTR_GET(g_TowCableSegments, TowSegment)[idx], &d, len, &F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].pos, &m, &s, &r, &u);
            }
        }
        if (unsettled == 0 && released) {
            tc->state = 0;
        }
    }
}

void TowCable_Draw(F5_PTR_CELL(void) *viewPtr) {
    TowCable *tc = &g_TowCable;
    s32 i;
    if (tc->state == 0) {
        return;
    }
    for (i = 0; i < tc->count; i++) {
        s32 idx = tc->head - i;
        if (idx < 0) {
            idx += 0x3C;
        }
        if (F5_PTR_GET(g_TowCableSegments, TowSegment)[idx].active != 0) {
            TowSegment *link = &F5_PTR_GET(g_TowCableSegments, TowSegment)[idx];
            Mat34 mat;
            Vec3 d;
            Vec3 p;
            f32 scale;
            d.x = link->pos.x - F5_PTR_GET(g_Viewports.cam, ViewportCam)->pos.x;
            d.y = link->pos.y - F5_PTR_GET(g_Viewports.cam, ViewportCam)->pos.y;
            d.z = link->pos.z - F5_PTR_GET(g_Viewports.cam, ViewportCam)->pos.z;
            scale = (vec3_length(&d) - 1.2f) * 6.2f;
            if (scale < 1.0f) {
                scale = 1.0f;
            } else if (scale > 15.0f) {
                scale = 15.0f;
            }
            p.x = link->pos.x + link->mat.m[6] * 0.165f;
            p.y = link->pos.y + link->mat.m[7] * 0.165f;
            p.z = link->pos.z + link->mat.m[8] * 0.165f;
            hal_MtxSetScale(&mat, scale, scale, 1.0f);
            hal_MtxMul(&link->mat, &mat, link->modelMtx);
            Model_Draw(F5_PTR_GET(*viewPtr, void), link->modelInst, &p, 0.33f);
        }
    }
}

s32 TowCable_CheckWrap(Vec3f *pos, u8 *state, Corner *corners, f32 max_dist, u8 *laps) {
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
    void *model;
    u32 i;
    F5_PTR_SET(g_TowCableSegments, TowSegment, heap_alloc(0x3A20, 0));
    hob_model_load(s_ro_tow_cable, 0, 0, 0);
    model = hob_model_find_simple(s_ro_cable);
    for (i = 0; i < 0x3C; i++) {
        hob_inst_create_simple(model, F5_PTR_GET(g_TowCableSegments, TowSegment)[i].modelInst);
    }
    if (!(g_GameInfoFlags & 1)) {
        Model_SetDrawFlags(F5_PTR_GET(g_TowCableSegments, TowSegment)[0].modelInst, 0, 0x30000000, 0);
    }
    g_TowCableSerial = 0;
}

void TowCable_Reset(void) {
    g_TowCable.state = 0;
}

void TowCable_Free(void) {
    u32 i;
    for (i = 0; i < 0x3C; i++) {
        hob_inst_destroy(&F5_PTR_GET(g_TowCableSegments, TowSegment)[i].modelInst);
    }
    heap_free(F5_PTR_GET(g_TowCableSegments, TowSegment));
}

s32 TowCable_GetSerial(void) {
    return g_TowCableSerial;
}

void TowCable_Attach(Mat3x4 *attachMat, Vec3f *anchorPos, u8 *wrapState) {
    TowCable *cs = &g_TowCable;

    if (anchorPos != NULL) {
        cs->u.attach.pos = *anchorPos;
        cs->hasAnchor = 1;
    } else {
        cs->hasAnchor = 0;
    }
    cs->state = 1;
    cs->u.attach.mat = *attachMat;
    cs->head = 0;
    cs->count = 0;
    wrapState[0] = 0;
    wrapState[1] = 0;
    cs->serial++;
}

void TowCable_Release(void) {
    g_TowCable.state = 4;
    TowCable_UpdateEnd(&g_TowCable);
    g_TowCable.endFallSpeed = 0.0f;
}

void TowCable_Wrap(void) {
    g_TowCable.state = 3;
    TowCable_UpdateEnd(&g_TowCable);
    g_TowCable.endFallSpeed = 0.0f;
}

void TowCable_CheckTarget(s32 serial) {
    if ((g_TowCable.state == 3) && (g_TowCable.serial == serial)) {
        g_TowCable.state = 4;
    }
}

s32 TowCable_IsIdle(void) {
    s32 idle;

    idle = 0;
    if ((g_TowCable.state == 0) || (g_TowCable.state == 4)) {
        idle = 1;
    }
    return idle;
}
