/* Merged Pure-C TU: ovl0/levels/fest (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 g_fest_music_phase1_done;
extern s32 g_fest_music_phase2_state;
extern s32 g_fest_music_base_track;
extern s32 g_fest_music_cur_track;
extern f32 g_fest_music_combat_timer;
extern s32 g_fest_shuttle_extracted_first;
extern s32 g_fest_facility_destroyed_first;
extern s32 g_fest_primary_obj_done;
extern s32 g_fest_facility_cam_done;
extern s32 g_fest_intro_brief_said;
extern s32 g_fest_atpt_spotted_said;
extern s32 g_fest_atpt_rescued_said;
extern s32 g_fest_escort_cue_said;
extern s32 g_fest_atpt_followup_said;
extern s32 g_fest_atpt_proximity_bonus;
extern s32 g_fest_hud_slot0_enabled;
extern s32 g_fest_hud_slot1_enabled;
extern s32 g_fest_dialogue_cooldown;
extern s32 Script_AddEvent();
extern s32 Script_SetVar70406c(f32);
extern s32 Script_GetFlag(s32);
extern s32 Script_AddCounter(s32, s32);
extern void Script_SetBonusBit(s32);
extern f32 Script_GetTimer(s32);
extern f32 Script_SetTimer(s32, f32);
extern void Script_FailMission(void);
extern void Script_WinMission(void);
extern void Script_PlayCutscene(const char *);
extern f32 Script_DistanceToActor(const char *);
extern void Script_StopSpeech(void);
extern void Script_PlayJingle(s32);
extern void Script_QueueBoxSong(const char *, s32);
extern s32 Script_SetByte7041de();
void Mission_Fest_UpdateMusic(f32 arg0);
void Mission_Fest_OnConvoyAlert(void);
void Mission_Fest_OnAtptSquadCleared(void);
void Mission_Fest_OnFacilityAlert(void);

s32 Mission_Fest_Init(void) {
    extern s32 Script_SetFlag();
    extern s32 Script_SetByte7041c0();
    extern s32 Script_SetObjectiveBit();

    g_fest_shuttle_extracted_first = 0;
    g_fest_facility_destroyed_first = 0;
    g_fest_primary_obj_done = 0;
    g_fest_facility_cam_done = 0;
    g_fest_intro_brief_said = 0;
    g_fest_atpt_spotted_said = 0;
    g_fest_atpt_rescued_said = 0;
    g_fest_escort_cue_said = 0;
    g_fest_atpt_followup_said = 0;
    g_fest_atpt_proximity_bonus = 0;
    g_fest_hud_slot0_enabled = 0;
    g_fest_hud_slot1_enabled = 0;
    g_fest_dialogue_cooldown = 0;
    g_fest_music_phase1_done = 0;
    g_fest_music_phase2_state = 0;
    g_fest_music_base_track = 3;
    g_fest_music_cur_track = 3;
    g_fest_music_combat_timer = 0.0f;
    Script_SetObjectiveBit(1, 2);
    Script_SetByte7041c0(0, 0);
    Script_SetByte7041c0(1, 0);
    Script_SetFlag(0xC, 1);
    Script_SetVar70406c(7.5f);
    Script_AddEvent(&Mission_Fest_OnConvoyAlert, 0x37, 1, 0, 0);
    Script_AddEvent(&Mission_Fest_OnAtptSquadCleared, 0, 0, 0xB, 4);
    Script_AddEvent(&Mission_Fest_OnFacilityAlert, 0x5C, 1, 0, 0);
    return 0;
}

s32 Mission_Fest_Update(f32 arg0) {
    extern s32 Script_SetFlag(s32, s32);
    extern s32 Script_GetCounter(s32);
    extern s32 Script_SetByte7041c0(s32, u8);
    extern void Script_SetObjectiveBit(s32, s32);
    extern void Script_SayDelayed(s32, f32);

    if (Script_GetCounter(0x56) >= 3) {
        Script_FailMission();
        Script_SayDelayed(0x16B, 1.0f);
        return 0;
    }
    if (Script_GetCounter(0x57) == 1) {
        Script_FailMission();
        Script_SayDelayed(0x5D, 1.0f);
        Script_SayDelayed(0x55, 0.3f);
        return 0;
    }
    if (Script_GetFlag(0x16) == 1 && g_fest_primary_obj_done == 1 && g_fest_facility_destroyed_first == 1) {
        Script_WinMission();
        Script_PlayJingle(0);
        g_fest_music_phase2_state = 1;
        Script_SetBonusBit(1);
        Script_SetBonusBit(4);
        Script_SetObjectiveBit(0, 2);
        Script_PlayCutscene("HeavyLifterShuttleCamera");
        Script_SayDelayed(0x24A, 1.0f);
        return 0;
    }
    if (Script_GetFlag(0x7C) == 1 && g_fest_primary_obj_done == 1 && g_fest_shuttle_extracted_first == 1) {
        Script_WinMission();
        Script_SetObjectiveBit(0, 2);
        Script_SetBonusBit(2);
        Script_SayDelayed(0x21E, 1.0f);
        return 0;
    }
    if (Script_GetFlag(0x16) == 1 && Script_GetFlag(0x46) == 0) {
        Script_SetFlag(0x46, 1);
        Script_SetFlag(0x57, 1);
        Script_SetFlag(0x58, 1);
        Script_SetFlag(0x59, 1);
    }
    if (Script_GetFlag(0x3D) == 0) {
        Script_SetFlag(0x3E, 0);
    }
    if (Script_GetFlag(0x7B) == 1 && g_fest_hud_slot0_enabled == 0) {
        g_fest_hud_slot0_enabled = 1;
        Script_SetByte7041c0(0, 1);
    }
    if (Script_GetFlag(0x7D) == 1 && g_fest_hud_slot1_enabled == 0) {
        g_fest_hud_slot1_enabled = 1;
        Script_SetByte7041c0(1, 1);
    }
    if (Script_DistanceToActor("AT_PT_01") <= 16.0f || Script_DistanceToActor("AT_PT_02") <= 16.0f || Script_DistanceToActor("AT_PT_03") <= 16.0f) {
        if (g_fest_atpt_proximity_bonus == 0) {
            g_fest_atpt_proximity_bonus = 1;
            Script_SetBonusBit(1);
        }
    }
    if (g_fest_dialogue_cooldown == 1) {
        if (Script_GetTimer(7) >= 12.0f) {
            g_fest_dialogue_cooldown = 0;
        }
    }
    if (g_fest_dialogue_cooldown == 0) {
        if (Script_GetFlag(0x16) == 1 && g_fest_primary_obj_done == 0) {
            g_fest_primary_obj_done = 1;
            g_fest_shuttle_extracted_first = 1;
            g_fest_dialogue_cooldown = 1;
            Script_PlayJingle(0);
            g_fest_music_phase2_state = 1;
            Script_SetBonusBit(1);
            Script_SetBonusBit(4);
            Script_SetObjectiveBit(0, 2);
            Script_PlayCutscene("HeavyLifterShuttleCamera");
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x24A, 1.0f);
            Script_SayDelayed(0x16C, 0.3f);
            Script_SetFlag(0x74, 1);
            return 0;
        }
        if (Script_GetFlag(0x7C) == 1 && g_fest_primary_obj_done == 0) {
            g_fest_facility_destroyed_first = 1;
            g_fest_primary_obj_done = 1;
            g_fest_dialogue_cooldown = 1;
            Script_SetObjectiveBit(0, 2);
            Script_SetBonusBit(2);
            Script_SetTimer(7, 9.0f);
            Script_SayDelayed(0x21E, 1.0f);
            return 0;
        }
        if (Script_GetFlag(0x7D) == 1 && g_fest_facility_cam_done == 0) {
            g_fest_facility_cam_done = 1;
            g_fest_dialogue_cooldown = 1;
            Script_PlayJingle(3);
            Script_SetTimer(7, 9.0f);
            Script_PlayCutscene("FacilityCamera");
            Script_StopSpeech();
            Script_SayDelayed(0x21D, 1.0f);
            return 0;
        }
        if (g_fest_intro_brief_said == 0) {
            g_fest_intro_brief_said = 1;
            g_fest_dialogue_cooldown = 1;
            Script_SetTimer(7, 6.0f);
            Script_SayDelayed(0x108, 0.3f);
            Script_SayDelayed(0x42, 0.3f);
            Script_SayDelayed(0x9B, 0.3f);
            Script_SayDelayed(0x25D, 0.3f);
            Script_SayDelayed(0x2D, 0.3f);
            return 0;
        }
        if (Script_GetFlag(1) == 0 && Script_GetFlag(2) == 1 && g_fest_atpt_spotted_said == 0) {
            g_fest_atpt_spotted_said = 1;
            g_fest_dialogue_cooldown = 1;
            Script_SetBonusBit(1);
            Script_SetTimer(7, 3.0f);
            Script_SayDelayed(0x169, 1.0f);
            return 0;
        }
        if (Script_GetFlag(1) == 1 && g_fest_atpt_rescued_said == 0) {
            g_fest_atpt_rescued_said = 1;
            g_fest_dialogue_cooldown = 1;
            Script_SetBonusBit(3);
            Script_SetTimer(7, 8.0f);
            Script_SayDelayed(0x248, 0.5f);
            Script_AddCounter(0x2C, 2);
            return 0;
        }
        if (Script_GetCounter(0x2C) == 2 && g_fest_escort_cue_said == 0) {
            g_fest_escort_cue_said = 1;
            g_fest_dialogue_cooldown = 1;
            Script_SetTimer(7, 7.0f);
            Script_SayDelayed(0x16A, 0.0f);
            return 0;
        }
        if (g_fest_atpt_spotted_said == 1 && g_fest_atpt_followup_said == 0) {
            g_fest_atpt_followup_said = 1;
            g_fest_dialogue_cooldown = 1;
            Script_SetTimer(7, 0.0f);
            Script_SayDelayed(0x92, 7.0f);
            Script_SayDelayed(0x247, 1.0f);
            return 0;
        }
    }
    Mission_Fest_UpdateMusic(arg0);
    return 0;
}

void Mission_Fest_UpdateMusic(f32 arg0) {
    if (g_fest_music_phase1_done == 0 && Script_GetFlag(1) == 1) {
        if (Script_GetFlag(0x64) == 0 || Script_GetFlag(0x7D) == 1) {
            g_fest_music_base_track = 0;
            g_fest_music_phase1_done = 1;
            if (g_fest_music_cur_track != 2) {
                g_fest_music_cur_track = 0;
                Script_QueueBoxSong("MUSICRNG_LevelSettings", 0);
            }
        }
    }
    if (g_fest_music_phase2_state == 1) {
        g_fest_music_phase2_state = 2;
        g_fest_music_base_track = 1;
        if (g_fest_music_cur_track != 2) {
            g_fest_music_cur_track = 1;
            Script_QueueBoxSong("MUSICRNG_LevelSettings", 1);
        }
    }
    if (Script_GetFlag(0x7C) == 0 && Script_GetFlag(0x7D) == 1) {
        if (Script_GetFlag(0x6F) != 0) {
            if (g_fest_music_cur_track != 2) {
                g_fest_music_cur_track = 2;
                Script_QueueBoxSong("MUSICRNG_LevelSettings", 2);
            }
            g_fest_music_combat_timer = 6.0f;
            return;
        }
        if (g_fest_music_cur_track == 2) {
            g_fest_music_combat_timer -= arg0;
            if (g_fest_music_combat_timer <= 0.0f) {
                g_fest_music_cur_track = g_fest_music_base_track;
                Script_QueueBoxSong("MUSICRNG_LevelSettings", g_fest_music_base_track);
            }
        }
    } else if (g_fest_music_cur_track == 2) {
        g_fest_music_cur_track = g_fest_music_base_track;
        Script_QueueBoxSong("MUSICRNG_LevelSettings", g_fest_music_base_track);
    }
}

void Mission_Fest_OnConvoyAlert(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0xAD, 0.0f);
    Script_SayDelayed(0x11A, 0.0f);
}

void Mission_Fest_OnAtptSquadCleared(void) {
    extern s32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x1F8, 0.0f);
    Script_SayDelayed(0x11B, 0.0f);
}

void Mission_Fest_OnFacilityAlert(void) {
    extern f32 Script_SayDelayed(s32, f32);

    Script_SayDelayed(0x2F2, 2.0f);
}

s32 Mission_Fest_Start(void) {
    return 0;
}

s32 Mission_Fest_End(void) {
    extern s32 Script_GetCounter();

    s32 temp_s0;

    temp_s0 = Script_GetCounter(0x56);
    Script_SetByte7041de(7 - (temp_s0 + Script_GetCounter(0x58)));
    return 0;
}
