#include "musyx_types.h"
#include "bfn_constants.h"

extern SYNTHMasterFader_n64 msx_synthMasterFader[32];
extern void sndConvertMs(u32 *time);

void synthPauseVolume(u8 volume, u16 time, u8 vGroup) {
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
                msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
                msx_synthMasterFader[i].pauseTime = ltime;
                msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
            }
        }
        return;
    case SND_VOLGROUP_ALL_USER:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 2 || msx_synthMasterFader[i].type == 3) {
                msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
                msx_synthMasterFader[i].pauseTime = ltime;
                msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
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
                msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
                msx_synthMasterFader[i].pauseTime = ltime;
                msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
            }
        }
        return;
    default:
        msx_synthMasterFader[vGroup].pauseTarget = (u32)volume << 16;
        msx_synthMasterFader[vGroup].pauseTime = ltime;
        msx_synthMasterFader[vGroup].pauseDelta = (s32)(msx_synthMasterFader[vGroup].pauseTarget - msx_synthMasterFader[vGroup].pauseVol) / (s32)time;
        return;
    }
}
