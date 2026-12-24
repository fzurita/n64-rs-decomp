#include "musyx_types.h"
#include "bfn_constants.h"

extern SYNTHMasterFader_n64 msx_synthMasterFader[32];
extern void sndConvertMs(u32 *time);

void synthVolume(u8 volume, u16 time, u8 vGroup, u8 seqMode, u32 seqId) {
    u32 i;
    u32 ltime;
    u8 type;
    if (time == 0) {
        ++time;
    }
    ltime = time;
    sndConvertMs(&ltime);
    switch (vGroup) {
    case SND_VOLGROUP_ALL_DEFAULT:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 0 || msx_synthMasterFader[i].type == 1) {
                msx_synthMasterFader[i].target = (u32)volume << 16;
                msx_synthMasterFader[i].time = ltime;
                msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
                msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
            }
        }
        return;
    case SND_VOLGROUP_ALL_USER:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 2 || msx_synthMasterFader[i].type == 3) {
                msx_synthMasterFader[i].target = (u32)volume << 16;
                msx_synthMasterFader[i].time = ltime;
                msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
                msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
            }
        }
        return;
    case SND_VOLGROUP_USER_MUSIC:
        type = 2;
        goto setup_type;
    case SND_VOLGROUP_USER_FX:
        type = 3;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_MUSIC:
        type = 0;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_FX:
        type = 1;
        goto setup_type;
    setup_type:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == type) {
                msx_synthMasterFader[i].target = (u32)volume << 16;
                msx_synthMasterFader[i].time = ltime;
                msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
                msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
            }
        }
        return;
    default:
        msx_synthMasterFader[vGroup].target = (u32)volume << 16;
        msx_synthMasterFader[vGroup].time = ltime;
        msx_synthMasterFader[vGroup].delta = (s32)(msx_synthMasterFader[vGroup].target - msx_synthMasterFader[vGroup].volume) / (s32)time;
        msx_synthMasterFader[vGroup].seqMode = seqMode;
        msx_synthMasterFader[vGroup].seqId = seqId;
        return;
    }
}
