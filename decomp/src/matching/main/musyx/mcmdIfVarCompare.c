#include "musyx_types.h"
#include "bfn_constants.h"

extern s16 synthGlobalVariable[16];
extern s16 inpGetExCtrl(SYNTH_VOICE *svoice, u8 ctrl);

static __inline__ s16 _varGet_n64(SYNTH_VOICE *svoice, u8 ctrl, u8 index) {
    if (ctrl != 0) {
        return inpGetExCtrl(svoice, index);
    }
    index &= 0x1F;
    return index < 16 ? svoice->local_vars[index] : synthGlobalVariable[index - 16];
}

u8 mcmdIfVarCompare(SYNTH_VOICE *svoice, MSTEP *cstep, u8 cmp) {
    s16 a;
    s16 b;
    u8 result;
    a = _varGet_n64(svoice, cstep->para[0] >> 8, cstep->para[0] >> 16);
    b = _varGet_n64(svoice, cstep->para[0] >> 24, cstep->para[1]);
    switch (cmp) {
    case MAC_VAR_CMP_EQ:
        result = (a == b);
        break;
    case MAC_VAR_CMP_LT:
        result = (a < b);
        break;
    }
    if ((u8)(cstep->para[1] >> 8) != 0) {
        result = !result;
    }
    if ((u8)result != 0) {
        svoice->curAddr = (u32)((MSTEP *)svoice->addr + (u16)(cstep->para[1] >> 0x10));
    }
    return 0;
}
