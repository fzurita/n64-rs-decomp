#include "musyx_types.h"
#include "bfn_constants.h"

typedef struct SYNTH_VOICE_RS {
    /* 0x000 */ u32 addr;
    /* 0x004 */ u32 curAddr;
    /* 0x008 */ u32 retAddr;
    /* 0x00C */ u32 retCurAddr;
    /* 0x010 */ u32 child;
    /* 0x014 */ u32 parent;
    /* 0x018 */ u32 vidList;
    /* 0x01C */ u32 trapEventAddr;
    /* 0x020 */ u32 trapEventCurAddr;
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x60 - 0x28];
    /* 0x060 */ u32 id;
    /* 0x064 */ u8 pad_64[0x9C - 0x64];
    /* 0x09C */ u32 wait;
    /* 0x0A0 */ u32 waitTime;
    /* 0x0A4 */ u32 curTime;
    /* 0x0A8 */ u8 pad_a8[0x1A0 - 0xA8];
} SYNTH_VOICE_RS;

extern u8 hwIsActive(u32 v);
extern u16 sndRand(void);
extern void sndConvertMs(u32 *time);
extern void sndConvertTicks(u32 *time, SYNTH_VOICE_RS *svoice);

u8 mcmdWait(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    u8 w;
    u32 ms;
    if ((ms = (u16)(cstep->para[1] >> 16))) {
        if ((u8)(cstep->para[0] >> 8) & 1) {
            if (svoice->cFlags & 8) {
                return 0;
            }
            svoice->cFlags |= 4;
        } else {
            svoice->cFlags &= ~4;
        }
        if ((u8)(cstep->para[0] >> 24) & 1) {
            if (!(svoice->cFlags & 0x20) && !hwIsActive(svoice->id & 0xFF)) {
                return 0;
            }
            svoice->cFlags |= 0x80000;
        } else {
            svoice->cFlags &= ~0x80000;
        }
        if ((u8)(cstep->para[0] >> 16) & 1) {
            ms = sndRand() % ms;
        }
        if (ms != INVALID_IDX_U16) {
            if ((w = ((u8)(cstep->para[1] >> 8) & 1) != 0)) {
                sndConvertMs(&ms);
            } else {
                sndConvertTicks(&ms, svoice);
            }
            if (w != 0) {
                svoice->wait = svoice->curTime + ms;
            } else {
                svoice->wait = svoice->waitTime + ms;
                if (!(svoice->wait > svoice->curTime)) {
                    svoice->waitTime = svoice->wait;
                    svoice->wait = 0;
                }
            }
        } else {
            svoice->wait = -1;
        }
        return svoice->wait != 0;
    }
    return 0;
}
