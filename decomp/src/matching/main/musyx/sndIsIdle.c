#include "musyx_types.h"
#include "types.h"

extern u8 sndActive;
extern volatile u8 synthIdleWaitActive;
extern u8 msx_synthInfo_voiceNum;
extern u8 hwGlobalActivity(void);
extern u8 hwIsActive(u32 v);

bool sndIsIdle(void) {
    u8 res;
    s32 i;

    res = 0;
    if (sndActive != 0) {
        synthIdleWaitActive = 1;
        if (hwGlobalActivity() == 0) {
            for (i = 0; i < msx_synthInfo_voiceNum; i++) {
                res |= hwIsActive(i);
            }
        } else {
            res = 1;
        }
        synthIdleWaitActive = 0;
    }
    return res == 0;
}
