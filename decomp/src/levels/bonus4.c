/* Merged Pure-C TU: ovl0/levels/bonus4 (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern const char k_bonus4_music_box_settings[];
extern s32 g_bonus4_mission_ended;

extern u8 Script_SetFlag(s32, s32);
extern s32 Script_GetFlag(s32);
extern s32 Script_GetCounter(s32);
extern u8 Script_AddDeferredCall(void *, f32);
extern void Script_QueueBoxSong(const char *, s32);
extern void Script_PlayJingle(s32);
extern void Script_WinMission(void);
extern void Script_FailMission(void);
extern s32 Script_AddEvent(s32, u8, u8, u8, s32);
void Mission_Bonus4_Win(void);
void Mission_Bonus4_Fail(void);
void Mission_Bonus4_EnableTargets(void);

s32 Mission_Bonus4_Update(void) {
    if (g_bonus4_mission_ended == 0) {
        if (Script_GetCounter(1) == 0x25 && Script_GetCounter(2) == 0xF) {
            g_bonus4_mission_ended = 1;
            Script_QueueBoxSong(k_bonus4_music_box_settings, 0);
            Script_PlayJingle(0);
            Script_AddDeferredCall(Mission_Bonus4_Win, 5.5f);
        } else if (Script_GetCounter(1) == 0x25 && Script_GetFlag(4) == 1) {
            g_bonus4_mission_ended = 1;
            Script_QueueBoxSong(k_bonus4_music_box_settings, 0);
            Script_PlayJingle(1);
            Script_AddDeferredCall(Mission_Bonus4_Fail, 4.5f);
        }
        if (Script_GetFlag(3) == 0 && Script_GetCounter(3) > 0) {
            if (Script_GetCounter(3) == (0xF - Script_GetCounter(2))) {
                Script_SetFlag(3, 1);
            }
        }
    }
    return 0;
}

void Mission_Bonus4_Win(void) {
    Script_WinMission();
}

void Mission_Bonus4_Fail(void) {
    Script_FailMission();
}

s32 Mission_Bonus4_Init(void) {
    Script_AddEvent(F5_PTR_ADDR(&Mission_Bonus4_EnableTargets), 1, 1, 0, 0);
    g_bonus4_mission_ended = 0;
    return 0;
}

s32 Mission_Bonus4_Start(void) {
    return 0;
}

s32 Mission_Bonus4_End(void) {
    return 0;
}

void Mission_Bonus4_EnableTargets(void) {
    s32 i;
    for (i = 0xA; i < 0x19; i++) {
        Script_SetFlag(i, 1);
    }
}
