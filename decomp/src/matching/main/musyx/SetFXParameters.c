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

extern void synthFXVolume(SND_VOICEID vid, u8 vol);
extern void synthFXPanning(SND_VOICEID vid, u8 pan);
extern void synthFXSurroundPanning(SND_VOICEID vid, u8 span);
extern void synthFXDoppler(SND_VOICEID vid, u16 doppler);

static __inline__ u8 clip127(u8 v) {
    if (v > 0x7f) {
        return 0x7f;
    }
    return v;
}

static __inline__ u16 clip3FFF(u32 v) {
    if (v > 0x3fff) {
        return 0x3fff;
    }
    return v;
}

void SetFXParameters(BfnSndEmitter *const em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 doppler) {
    SND_VOICEID vid = em->vid;

    if ((em->flags & 0x100000) != 0) {
        synthFXVolume(vid, clip127((em->fade * vol) * 127.f));
    } else {
        synthFXVolume(vid, clip127(vol * 127.f));
    }

    synthFXPanning(vid, clip127((xPan + 1.f) * 64.f));
    synthFXSurroundPanning(vid, clip127((1.f - zPan) * 64.f));
    synthFXDoppler(vid, clip3FFF(doppler * 8192.f));
}
