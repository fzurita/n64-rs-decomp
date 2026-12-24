#include "musyx_types.h"

extern u8 msx_synthInfo_voiceNum;
extern HW_STREAM_VOICE_N64 msx_strm_voices[32];

void func_800851b0(void) {
    s32 i;
    for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
        msx_strm_voices[i].active = 0;
    }
}
