/* Merged Pure-C TU: ovl0/levels/constructionyards (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 ovl0_D_8009aa00;

extern s32 Script_SetFlag(s32, s32);
extern s32 Script_GetFlag(s32);
extern s32 Script_AddCounter(s32, s32);
extern s32 Script_GetCounter(s32);
extern void Script_SetBonusBit(s32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern void Script_QueueBoxSong();
void ovl0_func_800f603c(void);
void ovl0_func_800f606c(void);
void ovl0_func_800f6088(void);
void ovl0_func_800f60a4(void);

s32 Mission_ConstructionYards_Update(void) {
    extern void ovl0_func_800b95c4(s32);
    extern void Script_SayDelayed(s32, f32);

    if (Script_GetCounter(0x22) == 1) {
        Script_FailMission();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (Script_GetCounter(0x23) == 1) {
        Script_FailMission();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (Script_GetCounter(0x24) == 1) {
        Script_FailMission();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (Script_GetCounter(0x25) == 1) {
        Script_FailMission();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (Script_GetCounter(0x26) == 1) {
        Script_FailMission();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (Script_GetCounter(0x27) == 1) {
        Script_FailMission();
        ovl0_func_800b95c4(0x65);
        return 0;
    }
    if (Script_GetCounter(0x62) == 6 && Script_GetFlag(0x62) == 0) {
        Script_SetFlag(0x62, 1);
        Script_AddCounter(0x63, 1);
        Script_SayDelayed(0x64, 0.0f);
        Script_SetBonusBit(1);
    }
    if (Script_GetCounter(0x32) == 4 && Script_GetFlag(0x63) == 0) {
        Script_SetFlag(0x63, 1);
        Script_AddCounter(0x63, 1);
    }
    if (Script_GetFlag(0x28) == 1) {
        Script_SetBonusBit(2);
    }
    if (Script_GetFlag(0x7D) == 1 && Script_GetFlag(0x7C) == 1 && Script_GetFlag(0x79) == 1) {
        Script_SetBonusBit(3);
    }
    if (Script_GetCounter(0x63) == 2 && Script_GetFlag(0xB) == 0) {
        Script_SetFlag(0xB, 1);
        Script_WinMission();
    }
    return 0;
}

s32 ovl0_func_800f5f8c(void) {
    ovl0_func_800b95b8(15.0f);
    ovl0_func_800b90fc(&ovl0_func_800f603c, 0, 0, 0x14, 1);
    ovl0_func_800b90fc(&ovl0_func_800f606c, 0, 0, 0x15, 1);
    ovl0_func_800b90fc(&ovl0_func_800f6088, 0, 0, 0xD, 1);
    ovl0_func_800b90fc(&ovl0_func_800f60a4, 0x7F, 1, 0, 0);
    return 0;
}

s32 ovl0_func_800f602c(void) {
    return 0;
}

s32 ovl0_func_800f6034(void) {
    return 0;
}

void ovl0_func_800f603c(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x63, 1.0f);
    Script_SayDelayed(0x101, 1.600000023841858f);
}

void ovl0_func_800f606c(void) {
    extern void ovl0_func_800b95c4();

    ovl0_func_800b95c4(0x150);
}

void ovl0_func_800f6088(void) {
    extern void ovl0_func_800b95c4();

    ovl0_func_800b95c4(0x296);
}

void ovl0_func_800f60a4(void) {
    Script_QueueBoxSong(&ovl0_D_8009aa00, 0);
}
