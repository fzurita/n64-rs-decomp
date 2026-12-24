#include "bfn_constants.h"
#include "musyx_types.h"
#include "types.h"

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

extern u8 startGroupNum;
extern u8 startListNumnum;
extern u8 runListNum;
extern F5_PTR_CELL(BfnSndEmitter) s3dEmitterRoot;

extern void CalcEmitter(BfnSndEmitter *em, f32 *vol, f32 *doppler, f32 *xPan, f32 *yPan, f32 *zPan);
extern void SetFXParameters(BfnSndEmitter *const em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 doppler);
extern void AddRunningEmitter(BfnSndEmitter *em, f32 vol);
extern u8 AddStartingEmitter(BfnSndEmitter *em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 pitch);
extern void StartContinousEmitters(void);
extern SND_VOICEID synthFXStart(SND_FXID fxid, u8 vol, u8 pan);
extern SND_VOICEID sndFXCheck(SND_VOICEID vid);
extern void synthSendKeyOff(SND_VOICEID vid);

static __inline__ void EmitterShutdown(BfnSndEmitter *em) {
    if (F5_PTR_GET(em->next, BfnSndEmitter) != NULL) {
        F5_PTR_SET(F5_PTR_GET(em->next, BfnSndEmitter)->prev, BfnSndEmitter, F5_PTR_GET(em->prev, BfnSndEmitter));
    }

    if (F5_PTR_GET(em->prev, BfnSndEmitter) != NULL) {
        F5_PTR_SET(F5_PTR_GET(em->prev, BfnSndEmitter)->next, BfnSndEmitter, F5_PTR_GET(em->next, BfnSndEmitter));
    } else {
        F5_PTR_SET(s3dEmitterRoot, BfnSndEmitter, F5_PTR_GET(em->next, BfnSndEmitter));
    }

    em->flags &= 0xFFFF;
    if (em->vid != -1) {
        synthSendKeyOff(em->vid);
    }
}

void s3dHandle(void) {
    BfnSndEmitter *em;
    BfnSndEmitter *nem;
    f32 vol;
    f32 xPan;
    f32 yPan;
    f32 zPan;
    f32 pitch;

    startGroupNum = 0;
    startListNumnum = 0;
    runListNum = 0;
    em = F5_PTR_GET(s3dEmitterRoot, BfnSndEmitter);
    for (; em != NULL; em = nem) {
        nem = F5_PTR_GET(em->next, BfnSndEmitter);
        if ((em->flags & 0x40000) != 0) {
            EmitterShutdown(em);
            continue;
        }
        if ((em->flags & 0x20001) != 0) {
            CalcEmitter(em, &vol, &pitch, &xPan, &yPan, &zPan);
        }

        if (!(em->flags & 0x80000)) {
            if (em->flags & 0x20000) {
                if (vol == 0.f && (em->flags & 0x4)) {
                    em->flags |= 0x80000;
                    em->flags &= ~0x20000;
                    goto found_emitter;
                }

                if (em->flags & 1) {
                    if (AddStartingEmitter(em, vol, xPan, yPan, zPan, pitch)) {
                        continue;
                    }
                } else {
                    if ((em->vid = synthFXStart(em->fxid, 127, 64)) == -1) {
                        if (!(em->flags & 2)) {
                            em->flags |= 0x40000;
                            em->flags &= ~0x20000;
                        } else {
                            continue;
                        }
                    }
                }
            } else if ((em->vid = sndFXCheck(em->vid)) == -1) {
                if (em->flags & 2) {
                    em->flags |= 0x20000;
                } else {
                    em->flags |= 0x40000;
                }
            }

        found_emitter:
            if (em->vid != -1) {
                if ((em->flags & 1) != 0) {
                    AddRunningEmitter(em, vol);
                }
                if ((vol == 0.f) && ((em->flags & 4) != 0)) {
                    em->flags |= 0x80000;
                    synthSendKeyOff(em->vid);
                    em->vid = INVALID_HANDLE_U32;
                } else {
                    SetFXParameters(em, vol, xPan, yPan, zPan, pitch);
                }
            }
            if ((em->flags & 0x100000) != 0) {
                em->fade += 0.3f;
                if (em->fade >= 1.f) {
                    em->flags &= ~0x100000;
                }
            }
        } else if (vol != 0.f) {
            em->flags &= ~0x80000;
            em->flags |= 0x20000;
        }
    }
    StartContinousEmitters();
}
