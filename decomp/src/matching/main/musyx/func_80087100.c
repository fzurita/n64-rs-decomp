#include "musyx_types.h"

extern u8 D_80095660;
extern u8 msx_synthInfo_voiceNum;
extern u8 msx_synthInfo_maxMusic;
extern u8 msx_synthInfo_maxSFX;
extern u8 synthIdleWaitActive;

extern s32 func_80080d38(s32 *, u8, u16, s32);
extern void func_80084908(void);
extern void func_80089a10(void);
extern void seqInit(void);
extern void func_80083cd0(s32);
extern void func_800851b0(void);
extern void func_80086aec(void);

s32 func_80087100(s32 frq, u8 voiceNum, u8 maxMusic, u8 maxSFX, u16 flags, s32 hwArg) {
    s32 ret;
    s32 tmp;

    D_80095660 = 0;
    if (voiceNum < 0x21U) {
        msx_synthInfo_voiceNum = voiceNum;
    } else {
        msx_synthInfo_voiceNum = 0x20;
    }
    msx_synthInfo_maxMusic = maxMusic;
    msx_synthInfo_maxSFX = maxSFX;
    ret = func_80080d38(&frq, msx_synthInfo_voiceNum, flags, hwArg);
    if (ret == 0) {
        tmp = frq;
        func_80084908();
        func_80089a10();
        seqInit();
        synthIdleWaitActive = 0;
        func_80083cd0(tmp);
        func_800851b0();
        func_80086aec();
        D_80095660 = 1;
    }
    return ret;
}
