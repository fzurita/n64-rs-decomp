#include "musyx_types.h"

typedef u8 (*HW_STRM_CB_RS)(s16 *, u32, s16 *, u32, u32);

extern u8 msx_synthInfo_voiceNum;
extern HW_STREAM_VOICE_N64 msx_strm_voices[32];
extern u32 func_800818c0(s32);
extern void hwFlushStream(s16 *, u32);

void func_80084d80(void) {
    s32 i;
    u32 pos;

    for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
        if (msx_strm_voices[i].active == 1) {
            pos = func_800818c0(i);
            if (msx_strm_voices[i].lastPos != pos) {
                if (msx_strm_voices[i].lastPos < pos) {
                    if (((HW_STRM_CB_RS)(u32)msx_strm_voices[i].cb)(
                            (s16 *)msx_strm_voices[i].buf + msx_strm_voices[i].lastPos,
                            pos - msx_strm_voices[i].lastPos, NULL, 0,
                            msx_strm_voices[i].user) != 0) {
                        hwFlushStream((s16 *)msx_strm_voices[i].buf + msx_strm_voices[i].lastPos,
                                      pos - msx_strm_voices[i].lastPos);
                    }
                } else {
                    if (((HW_STRM_CB_RS)(u32)msx_strm_voices[i].cb)(
                            (s16 *)msx_strm_voices[i].buf + msx_strm_voices[i].lastPos,
                            msx_strm_voices[i].len - msx_strm_voices[i].lastPos,
                            (s16 *)msx_strm_voices[i].buf, pos,
                            msx_strm_voices[i].user) != 0) {
                        hwFlushStream((s16 *)msx_strm_voices[i].buf + msx_strm_voices[i].lastPos,
                                      msx_strm_voices[i].len - msx_strm_voices[i].lastPos);
                        hwFlushStream((s16 *)msx_strm_voices[i].buf, pos);
                    }
                }
            }
            msx_strm_voices[i].lastPos = pos;
        }
    }
}
