#include "musyx_types.h"

extern u8 D_80135358;
extern u32 D_80135274;
extern u16 D_8013527a;
extern u32 D_80135378;
extern u32 D_80135210[24];
extern void bzero(void *, s32);
extern void osWritebackDCache(void *, s32);
extern volatile u8 D_80135270;
extern void func_80024010(void *, s32);
extern u8 D_801351d0[];
extern s32 osRecvMesg(void *, void *, s32);
extern u8 D_80135278;

void func_8007e280(void *arg) {
    u8 *msg;
    s32 i;
    u8 done;

    D_8013527a = (D_80135358 != 0) ? 24 : 16;
    if (D_80135274 < 0x5623) {
        D_8013527a >>= 1;
    }
    D_80135210[0] = (u32)((void *(*)(u32, u32))D_80135378)(D_8013527a * 0x300, 0x80);
    for (i = 1; i < D_8013527a; ++i) {
        D_80135210[i] = D_80135210[i - 1] + 0x300;
    }
    bzero((void *)D_80135210[0], D_8013527a * 0x300);
    osWritebackDCache((void *)D_80135210[0], D_8013527a * 0x300);
    D_80135270 = 0;
    func_80024010((void *)D_80135210[0], 0x300);
    done = 0;
    while (!done) {
        osRecvMesg(D_801351d0, &msg, 1);
        if (D_80135278 == 0) {
            switch (*msg) {
            case 1:
                D_80135270 = (D_80135270 + 1) % D_8013527a;
                func_80024010((void *)D_80135210[D_80135270], 0x300);
                break;
            case 0xFF:
                done = 1;
                break;
            }
        }
    }
}
