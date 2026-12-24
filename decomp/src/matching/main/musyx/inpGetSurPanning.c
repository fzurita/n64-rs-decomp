#include "musyx_types.h"
extern u16 _GetInputValue(SYNTH_VOICE *svoice, CTRL_DEST *dest);
u16 inpGetSurPanning(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpSurroundPanning);
}
