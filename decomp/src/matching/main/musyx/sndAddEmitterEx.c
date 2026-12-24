#include "bfn_constants.h"
#include "musyx_types.h"
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct BfnSndEmitter {
    /* 0x00 */ F5_PTR_CELL(struct BfnSndEmitter) next;
    /* 0x04 */ F5_PTR_CELL(struct BfnSndEmitter) prev;
    /* 0x08 */ u32 flags;
    /* 0x0C */ SND_FVECTOR pos;
    /* 0x18 */ SND_FVECTOR dir;
    /* 0x24 */ f32 maxDis;
    /* 0x28 */ f32 maxVol;
    /* 0x2C */ f32 minVol;
    /* 0x30 */ f32 volPush;
    /* 0x34 */ SND_VOICEID vid;
    /* 0x38 */ u32 group;
    /* 0x3C */ SND_FXID fxid;
    /* 0x3E */ u16 VolLevelCnt;
    /* 0x40 */ f32 fade;
} BfnSndEmitter;

extern u8 sndActive;
extern BfnSndEmitter tmp_em;
extern F5_PTR_CELL(BfnSndEmitter) s3dEmitterRoot;

extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern void CalcEmitter(BfnSndEmitter *em, f32 *vol, f32 *doppler, f32 *xPan, f32 *yPan, f32 *zPan);
extern SND_VOICEID sndFXStart(SND_FXID fxid, u8 vol, u8 pan);
extern void SetFXParameters(BfnSndEmitter *const em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 doppler);

static __inline__ SND_VOICEID AddEmitter(BfnSndEmitter *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                                         f32 maxDis, f32 comp, u32 flags, u16 fxid, u32 groupid,
                                         u8 maxVol, u8 minVol) {
    BfnSndEmitter *em;
    f32 xPan;
    f32 yPan;
    f32 zPan;
    f32 cvol;
    f32 pitch;

    hwDisableIrq();
    em = em_buffer == NULL ? &tmp_em : em_buffer;

    em->flags = flags;
    em->pos = *pos;
    em->dir = *dir;
    em->maxDis = maxDis;
    em->fxid = fxid;
    em->maxVol = maxVol / 127.f;
    em->minVol = minVol / 127.f;
    em->volPush = comp;
    em->group = groupid;

    if (em_buffer == NULL) {
        CalcEmitter(em, &cvol, &pitch, &xPan, &yPan, &zPan);
        if (cvol == 0.f) {
            hwEnableIrq();
            return -1;
        } else {
            em->vid = sndFXStart(em->fxid, 127, 64);
            if (em->vid == -1) {
                hwEnableIrq();
                return -1;
            }
            SetFXParameters(em, cvol, xPan, yPan, zPan, pitch);
            hwEnableIrq();
            return em->vid;
        }
    } else {
        if (F5_PTR_SET(em->next, BfnSndEmitter, F5_PTR_GET(s3dEmitterRoot, BfnSndEmitter)) != NULL) {
            F5_PTR_SET(F5_PTR_GET(s3dEmitterRoot, BfnSndEmitter)->prev, BfnSndEmitter, em);
        }

        F5_PTR_SET(em->prev, BfnSndEmitter, NULL);
        F5_PTR_SET(s3dEmitterRoot, BfnSndEmitter, em);
        em->vid = -1;
        em->VolLevelCnt = 0;
        em->flags |= 0x30000;
    }

    hwEnableIrq();
    return -1;
}

SND_VOICEID sndAddEmitterEx(BfnSndEmitter *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                            f32 maxDis, f32 comp, u32 flags, SND_FXID fxid, u16 groupid, u8 maxVol, u8 minVol) {
    if (sndActive) {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol);
    }
    return -1;
}
