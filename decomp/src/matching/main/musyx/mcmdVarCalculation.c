#include "musyx_types.h"
#include "bfn_constants.h"

extern s16 synthGlobalVariable[16];
extern s16 inpGetExCtrl(SYNTH_VOICE *svoice, u8 ctrl);
extern void inpSetExCtrl(SYNTH_VOICE *svoice, u8 ctrl, s16 val);

static __inline__ s16 _varGet_n64(SYNTH_VOICE *svoice, u8 ctrl, u8 index) {
    if (ctrl != 0) {
        return inpGetExCtrl(svoice, index);
    }
    index &= 0x1F;
    return index < 16 ? svoice->local_vars[index] : synthGlobalVariable[index - 16];
}

static __inline__ void _varSet_n64(SYNTH_VOICE *svoice, u8 ctrl, u8 index, s16 v) {
    if (ctrl != 0) {
        inpSetExCtrl(svoice, index, v);
        return;
    }
    index &= 0x1F;
    if (index < 16) {
        svoice->local_vars[index] = v;
        return;
    }
    synthGlobalVariable[index - 16] = v;
}

u8 mcmdVarCalculation(SYNTH_VOICE *svoice, MSTEP *cstep, u8 op) {
    s16 s1;
    s16 s2;
    s32 t;
    s1 = _varGet_n64(svoice, cstep->para[0] >> 24, cstep->para[1]);
    if (op == 4) {
        s2 = cstep->para[1] >> 8;
    } else {
        s2 = _varGet_n64(svoice, cstep->para[1] >> 8, cstep->para[1] >> 16);
    }
    switch (op) {
    case MAC_VAR_OP_ADD_IMM:
    case MAC_VAR_OP_ADD:
        t = (s1 + s2);
        break;
    case MAC_VAR_OP_SUB:
        t = (s1 - s2);
        break;
    case MAC_VAR_OP_MUL:
        t = (s1 * s2);
        break;
    case MAC_VAR_OP_DIV:
        t = s2 != 0 ? (s1 / s2) : 0;
        break;
    }
    _varSet_n64(svoice, cstep->para[0] >> 8, cstep->para[0] >> 16,
                (t < -0x8000 ? -0x8000 : t > 0x7FFF ? 0x7FFF : t));
    return 0;
}
