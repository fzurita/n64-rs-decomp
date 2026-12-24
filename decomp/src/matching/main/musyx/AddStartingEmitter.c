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

typedef struct BfnSndListener {
    /* 0x00 */ F5_PTR_CELL(struct BfnSndListener) next;
    /* 0x04 */ F5_PTR_CELL(struct BfnSndListener) prev;
    /* 0x08 */ u32 flags;
    /* 0x0C */ SND_FVECTOR pos;
    /* 0x18 */ SND_FVECTOR dir;
    /* 0x24 */ SND_FVECTOR heading;
    /* 0x30 */ SND_FVECTOR right;
    /* 0x3C */ SND_FVECTOR up;
    /* 0x48 */ SND_FMATRIX mat;
    /* 0x78 */ f32 surroundDisFront;
    /* 0x7C */ f32 surroundDisBack;
    /* 0x80 */ f32 soundSpeed;
    /* 0x84 */ f32 vol;
} BfnSndListener;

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

typedef struct S3dStackVec {
    SND_FVECTOR v;
    u8 pad[0x34];
} S3dStackVec;

extern u8 sndActive;

extern BfnSndEmitter tmp_em;

extern BfnStartGroup startGroup[32];

extern u8 startGroupNum;

extern BfnStartList startListNum[32];

extern u8 startListNumnum;

extern BfnRunList runList[32];

extern u8 runListNum;

extern F5_PTR_CELL(BfnSndEmitter) s3dEmitterRoot;

extern F5_PTR_CELL(BfnSndListener) s3dListenerRoot;

extern void salApplyMatrix(SND_FMATRIX *mat, SND_FVECTOR *in, SND_FVECTOR *out);

extern void salInvertMatrix(SND_FMATRIX *out, SND_FMATRIX *in);

extern void vec3_cross(SND_FVECTOR *out, SND_FVECTOR *a, SND_FVECTOR *b);

extern void vec3_normalize(SND_FVECTOR *v);

extern void hwDisableIrq(void);

extern void hwEnableIrq(void);

extern void synthFXVolume(SND_VOICEID vid, u8 vol);

extern void synthFXPanning(SND_VOICEID vid, u8 pan);

extern void synthFXSurroundPanning(SND_VOICEID vid, u8 span);

extern void synthFXDoppler(SND_VOICEID vid, u16 doppler);

extern SND_VOICEID synthFXStart(SND_FXID fxid, u8 vol, u8 pan, u8 studio);

extern SND_VOICEID sndFXStartEx(SND_FXID fxid, u8 vol, u8 pan, u8 studio);

extern SND_VOICEID sndFXCheck(SND_VOICEID vid);

extern void synthSendKeyOff(SND_VOICEID vid);

void CalcEmitter(BfnSndEmitter *em, f32 *vol, f32 *doppler, f32 *xPan, f32 *yPan, f32 *zPan);

extern __inline__ u8 clip127(u8 v);

extern __inline__ u16 clip3FFF(u32 v);

void SetFXParameters(BfnSndEmitter *const em, f32 vol, f32 xPan, f32 zPan, f32 doppler);

void AddRunningEmitter(BfnSndEmitter *em, f32 vol);

void StartContinousEmitters(void);

extern __inline__ void EmitterShutdown(BfnSndEmitter *em);

void sndUpdateStreamFade(void);

extern __inline__ void MakeListenerMatrix(BfnSndListener *li);

bool sndAddListener(BfnSndListener *li, SND_FVECTOR *pos, SND_FVECTOR *dir, SND_FVECTOR *heading,
                    SND_FVECTOR *up, f32 front_sur, f32 back_sur, f32 soundSpeed, u32 flags, u8 vol);

bool sndUpdateListener(BfnSndListener *li, SND_FVECTOR *pos, SND_FVECTOR *dir, SND_FVECTOR *heading,
                       SND_FVECTOR *up, u8 vol);

bool sndRemoveListener(BfnSndListener *li);

bool sndCheckEmitter(BfnSndEmitter *em);

SND_VOICEID sndEmitterVoiceID(BfnSndEmitter *em);

extern __inline__ SND_VOICEID AddEmitter(BfnSndEmitter *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                                         f32 maxDis, f32 comp, u32 flags, u16 fxid, u32 groupid,
                                         u8 maxVol, u8 minVol);

SND_VOICEID sndAddEmitter(BfnSndEmitter *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                          f32 maxDis, f32 comp, u32 flags, SND_FXID fxid, u8 maxVol, u8 minVol);

SND_VOICEID sndAddEmitterEx(BfnSndEmitter *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                            f32 maxDis, f32 comp, u32 flags, SND_FXID fxid, u16 groupid, u8 maxVol, u8 minVol);

extern __inline__ bool _sndRemoveEmitter(BfnSndEmitter *em);

bool sndRemoveEmitter(BfnSndEmitter *em);

bool sndUpdateEmitter(BfnSndEmitter *em, SND_FVECTOR *pos, SND_FVECTOR *dir, u8 maxVol);

void streamKillAll(void);

void s3dInit(void);



bool AddStartingEmitter(BfnSndEmitter *em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 pitch) {
    long i;
    BfnStartList *sl;

    for (i = 0; i < startGroupNum; ++i) {
        if (em->group == startGroup[i].id) {
            break;
        }
    }

    if (i == startGroupNum) {
        if (startGroupNum == 32) {
            return 0;
        }

        F5_PTR_SET(startGroup[i].list, BfnStartList, NULL);
        F5_PTR_SET(startGroup[i].running, BfnRunList, NULL);
        startGroup[i].id = em->group;
        ++startGroupNum;
    }

    if (startListNumnum == 32) {
        return 0;
    }

    if ((sl = F5_PTR_GET(startGroup[i].list, BfnStartList)) != NULL) {
        for (; F5_PTR_GET(sl->next, BfnStartList) != NULL; sl = F5_PTR_GET(sl->next, BfnStartList)) {
            if (sl->vol < vol) {
                break;
            }
        }
        F5_PTR_SET(startListNum[startListNumnum].next, BfnStartList, F5_PTR_GET(sl->next, BfnStartList));
        F5_PTR_SET(sl->next, BfnStartList, &startListNum[startListNumnum]);
    } else {
        F5_PTR_SET(startListNum[startListNumnum].next, BfnStartList, F5_PTR_GET(startGroup[i].list, BfnStartList));
        F5_PTR_SET(startGroup[i].list, BfnStartList, &startListNum[startListNumnum]);
    }

    F5_PTR_SET(startListNum[startListNumnum].em, BfnSndEmitter, em);
    startListNum[startListNumnum].pitch = pitch;
    startListNum[startListNumnum].xPan = xPan;
    startListNum[startListNumnum].yPan = yPan;
    startListNum[startListNumnum].zPan = zPan;
    startListNum[startListNumnum++].vol = vol;

    return 1;
}
