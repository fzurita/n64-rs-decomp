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

typedef struct BfnStartList {
    /* 0x00 */ F5_PTR_CELL(struct BfnStartList) next;
    /* 0x04 */ f32 vol;
    /* 0x08 */ f32 xPan;
    /* 0x0C */ f32 yPan;
    /* 0x10 */ f32 zPan;
    /* 0x14 */ f32 pitch;
    /* 0x18 */ F5_PTR_CELL(BfnSndEmitter) em;
} BfnStartList;

typedef struct BfnRunList {
    /* 0x00 */ F5_PTR_CELL(struct BfnRunList) next;
    /* 0x04 */ f32 vol;
    /* 0x08 */ F5_PTR_CELL(BfnSndEmitter) em;
} BfnRunList;

typedef struct BfnStartGroup {
    /* 0x00 */ u32 id;
    /* 0x04 */ F5_PTR_CELL(BfnStartList) list;
    /* 0x08 */ F5_PTR_CELL(BfnRunList) running;
} BfnStartGroup;

extern BfnStartGroup startGroup[32];
extern u8 startGroupNum;
extern SND_VOICEID synthFXStart(SND_FXID fxid, u8 vol, u8 pan);
extern void SetFXParameters(BfnSndEmitter *const em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 doppler);

void StartContinousEmitters(void) {
    long i;
    BfnStartList *sl;
    BfnSndEmitter *em;
    f32 dv;

    for (i = 0; i < startGroupNum; ++i) {
        for (sl = F5_PTR_GET(startGroup[i].list, BfnStartList); sl != NULL; sl = F5_PTR_GET(sl->next, BfnStartList)) {
            if (F5_PTR_GET(startGroup[i].running, BfnRunList) != NULL) {
                dv = sl->vol - F5_PTR_GET(startGroup[i].running, BfnRunList)->vol;
                if (dv <= 0.08f) {
                    continue;
                } else if (dv <= 0.15f) {
                    if (++F5_PTR_GET(sl->em, BfnSndEmitter)->VolLevelCnt < 20) {
                        continue;
                    }
                } else {
                    F5_PTR_GET(sl->em, BfnSndEmitter)->VolLevelCnt = 0;
                }
            }
            em = F5_PTR_GET(sl->em, BfnSndEmitter);

            if ((em->vid = synthFXStart(em->fxid, 127, 64)) == -1) {
                if (!(em->flags & 0x2)) {
                    em->flags |= 0x40000;
                    em->flags &= ~0x20000;
                }
            } else {
                em->fade = 0.f;
                em->flags |= 0x100000;
                SetFXParameters(em, sl->vol, sl->xPan, sl->yPan, sl->zPan, sl->pitch);
                em->flags &= ~0x20000;
                if (F5_PTR_GET(startGroup[i].running, BfnRunList) != NULL) {
                    F5_PTR_SET(startGroup[i].running, BfnRunList, F5_PTR_GET(F5_PTR_GET(startGroup[i].running, BfnRunList)->next, BfnRunList));
                }
            }
        }
    }
}
