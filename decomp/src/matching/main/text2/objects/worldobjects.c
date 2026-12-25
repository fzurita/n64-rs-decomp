/* Merged Pure-C TU: main/text2/objects/worldobjects (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 baseType;
    u8 flags;
    u8 hiResOnly;
    u8 pad04[0x6C];
    s32 modelH;
    u8 pad74[0x18];
    u32 wingmanKind;
} LevelActor;
typedef struct {
    u32 numActors;
    LevelActor **actors;
} LevelActorTable;
typedef struct {
    u8 pad00[0x23];
    u8 hiRes;
} GameInfo;
typedef struct {
    u16 type;
    u16 pad_0x02[2];
    u16 id;
    u8 pad_0x08[0x82];
    u16 side;
} ActorVars;
typedef struct {
    u16 baseType;
    u8 pad_2[4];
    u16 objId;
} SpawnAltActor;
typedef struct {
    u8 pad_0[0xc];
    SpawnAltActor *cloneParam;
} SpawnAltParams;
typedef struct {
    u16 baseType;
    u8 pad_2;
    u8 hiResOnly;
    u8 pad_4[0x3c];
    s32 genStageFlag;
    u8 pad_44[0x28];
    s32 shieldRemoveWhenFar;
    u8 pad_70[0x18];
    s32 removeWhenFar;
} ActorStageInfo;
typedef struct {
    u16 baseType;
    u8 pad_2[0x32];
    s32 genValidateFlag;
    s32 genValidateCounter;
    s32 genCounterMin;
    u8 pad_40[0x20];
    s32 validateFlag;
    s32 validateCounter;
    s32 counterMin;
} ActorSpawnCond;
typedef struct {
    s32 modCount;
    s32 modDelta;
    s32 setFlag;
    u8 pad_c[3];
    u8 setFlagTo;
} ActorOutcome;
typedef struct {
    u16 baseType;
    u8 pad_2[0x26];
    s32 validateFlag;
    s32 validateCounter;
    s32 counterMin;
    u8 pad_34[4];
    ActorOutcome outcomes[3];
} ActorEventData;

extern s32 k_world_obj_level6_tint;
extern GameInfo g_GameInfo;
extern s32 g_CurrentLevelId;
extern LevelActorTable *g_TrigGrid;
extern u8 g_ActorModelLoaded[0x53];
extern u16 g_TrooperAnimIds[8];
extern u8 g_ScriptBytes[6];
extern u8 ovl0_Turret_Handler_ref[];
extern u8 ovl0_ProbeDroid_Handler_ref[];
extern u8 ovl0_Atat_Handler_ref[];
extern u8 ovl0_Atpt_Handler_ref[];
extern u8 ovl0_TankDroid_Handler_ref[];
extern u8 ovl0_Wingman_Handler_ref[];
extern u8 ovl0_RadarDish_Handler_ref[];
extern u8 ovl0_Convoy_Handler_ref[];
extern u8 ovl0_SoundBox_Handler_ref[];
extern u8 ovl0_ObjGen_Handler_ref[];
extern u8 ovl0_Train_Handler_ref[];
extern u8 ovl0_NonDestructible_Handler_ref[];
extern u8 ovl0_AttackCraft_Handler_ref[];
extern u8 ovl0_Vehicle_Handler_ref[];
extern u8 ovl0_Powerup_Handler_ref[];
extern u8 g_ExpansionPakPresent;
extern u8 g_ScriptFlags[];
extern s32 g_GameCounters[];

extern void *mem_fill_byte_fast(void *, s32, u32);
extern s32 sprintf(char *, const char *, ...);
extern u16 TexAnim_Load(const char *, const char *);
extern void TexAnim_Play(u16, f32, u16);
extern void *hob_model_load(const char *, const void *, u32, u32);
extern u8 Model_Exists(const char *);
extern s32 level_config_get_flag(s32);
extern void Shadow_LoadMaterial(s32);
extern void Shield_LoadPalette(void);
extern void *AnimSystem_Load(const char *);
extern u16 actor_create(void *, ActorVars *, s32, s32);
extern void actor_send_msg(u16, s32, f32 *);
extern void Destroyable_Handler(void);
extern void Shield_Handler(void);
extern void actor_comm_tower_handler(void);
extern void PowerGen_Handler(void);
extern void NonDestructible_Handler(void);
extern u16 Obj_CreateAlt(void *, void *, s32, s32);

s32 Actor_LoadModels(void) {
    char path[0x28];
    const void *tint = NULL;
    const char *name = NULL;
    const char *prefix;
    u32 n;

    mem_fill_byte_fast(g_ScriptBytes, 1, 6);
    mem_fill_byte_fast(g_ActorModelLoaded, 0, 0x53);
    mem_fill_byte_fast(g_TrooperAnimIds, 0xFF, 0x10);

    for (n = 0; n < g_TrigGrid->numActors; n++) {
        LevelActor *rec = g_TrigGrid->actors[n];
        u8 whole;
        u32 type;

        if (rec->hiResOnly != 0 && !g_GameInfo.hiRes) {
            continue;
        }
        tint = NULL;
        prefix = "";
        type = rec->baseType;
        whole = 1;
        if (g_ActorModelLoaded[type] != 0) {
            continue;
        }
        g_ActorModelLoaded[type] = 1;
        switch (type) {
        case 0x0C:
            prefix = "imp_stuff/";
            name = "tiefighter";
            break;
        case 0x12:
            prefix = "imp_stuff/";
            name = "tieinter";
            break;
        case 0x13:
            Shadow_LoadMaterial(0xD);
            prefix = "imp_stuff/";
            name = "tiebomber";
            break;
        case 0x29:
            prefix = "imp_stuff/";
            name = g_GameInfo.hiRes ? "tie_d" : "tie_dl";
            break;
        case 0x0D:
            prefix = "imp_stuff/";
            name = level_config_get_flag(4) ? "gun_turretl" : "gun_turret";
            break;
        case 0x0E:
            prefix = "imp_stuff/";
            name = "prbdroid";
            break;
        case 0x1E:
            prefix = "imp_stuff/";
            name = level_config_get_flag(4) ? "mis_turret" : "mis_turretl";
            break;
        case 0x14:
            prefix = "gnrc_stuff/";
            name = "destbuild";
            break;
        case 0x2A:
            prefix = "gnrc_stuff/";
            name = "radardish";
            break;
        case 0x24:
            prefix = "imp_stuff/";
            name = "shuttle";
            break;
        case 0x25:
            prefix = "imp_stuff/";
            name = "tankdroid";
            break;
        case 0x2B:
            prefix = "reb_stuff/";
            name = "r_transp";
            break;
        case 0x2D:
            prefix = "imp_stuff/";
            name = "cargo01";
            break;
        case 0x3E:
            prefix = "imp_stuff/";
            name = "assboat";
            break;
        case 0x40:
            prefix = "imp_stuff/";
            name = "wskimmer";
            break;
        case 0x2E:
            prefix = "reb_stuff/";
            name = "r_combat";
            break;
        case 0x32:
            prefix = "gnrc_stuff/";
            name = g_TrigGrid->actors[n]->modelH ? "shield_h" : "shield";
            whole = 0;
            break;
        case 0x37:
            hob_model_load("imp_stuff/wrld_dvfx", tint, 0, 0);
            prefix = "imp_stuff/";
            name = "wrld_dvstr";
            break;
        case 0x3B:
            prefix = "imp_stuff/";
            name = "trooper";
            break;
        case 0x50:
            prefix = "imp_stuff/";
            name = "bsoldier";
            break;
        case 0x3C:
            prefix = "reb_stuff/";
            name = "r_pilot";
            break;
        case 0x3D:
            prefix = "gnrc_stuff/";
            name = "civilian";
            break;
        case 0x41:
            prefix = "reb_stuff/";
            name = "r_turret";
            break;
        case 0x42:
            prefix = "imp_stuff/";
            name = "tal_turret";
            break;
        case 0x43:
            prefix = "gnrc_stuff/";
            name = "cloudcar";
            break;
        case 0x44:
            hob_model_load(level_config_get_flag(3) ? "imp_stuff/lplatformlo" : "imp_stuff/lplatform", tint, 1, 0x10000);
            continue;
        case 0x4A:
            prefix = "imp_stuff/";
            name = "pwrgen";
            break;
        case 0x4C:
            prefix = "gnrc_stuff/";
            name = "powerup";
            whole = 0;
            break;
        case 0x4D:
            prefix = "imp_stuff/";
            name = "raptor";
            break;
        case 0x2C:
            prefix = "imp_stuff/";
            name = "hvyshut";
            break;
        case 0x48:
            prefix = "imp_stuff/";
            name = "bosshut";
            break;
        case 0x0F:
            prefix = "imp_stuff/";
            name = g_GameInfo.hiRes ? "atat" : "atat_lo";
            if (g_CurrentLevelId == 6) {
                tint = &k_world_obj_level6_tint;
            }
            AnimSystem_Load("imp_stuff/atat_walk");
            AnimSystem_Load("imp_stuff/atat_die");
            break;
        case 0x1F:
            prefix = "imp_stuff/";
            name = level_config_get_flag(1) ? "atst_hi" : "atst";
            if (g_CurrentLevelId == 6) {
                tint = &k_world_obj_level6_tint;
            }
            AnimSystem_Load("imp_stuff/atst_walk");
            AnimSystem_Load("imp_stuff/atst_start");
            AnimSystem_Load("imp_stuff/atst_stop");
            break;
        case 0x47:
            prefix = "reb_stuff/";
            name = g_GameInfo.hiRes ? "atpt_i_hi" : "atpt_i";
            AnimSystem_Load("reb_stuff/atpt_walk");
            AnimSystem_Load("reb_stuff/atpt_start");
            AnimSystem_Load("reb_stuff/atpt_stop");
            break;
        case 0x28:
            prefix = "imp_stuff/";
            switch (g_CurrentLevelId) {
            case 4:
                name = "g5turret";
                break;
            case 0x11:
                name = "dsturret";
                break;
            default:
                name = "megaturret";
                break;
            }
            break;
        case 0x2F:
        case 0x30:
        case 0x31:
            g_ActorModelLoaded[0x2F] = g_ActorModelLoaded[0x30] = g_ActorModelLoaded[0x31] = 1;
            prefix = "imp_stuff/";
            name = "train";
            break;
        case 0x33:
            prefix = "imp_stuff/";
            name = "train_pil";
            break;
        case 0x34:
        case 0x35:
            g_ActorModelLoaded[0x34] = g_ActorModelLoaded[0x35] = 1;
            prefix = "reb_stuff/";
            name = "r_train";
            break;
        case 0x36:
            prefix = "reb_stuff/";
            name = "r_tr_pil";
            break;
        case 0x45:
            break;
        case 0x27: {
            s32 craft;
            g_ActorModelLoaded[type] = 0;
            switch (g_TrigGrid->actors[n]->wingmanKind) {
            case 0:
            default:
                name = "wmxwng";
                craft = 2;
                break;
            case 1:
                name = "wmywng";
                craft = 3;
                break;
            case 2:
                name = "wmawng";
                craft = 0;
                break;
            case 3:
                name = "wmvwng";
                craft = 1;
                break;
            case 4:
                name = "wmspdr";
                craft = 4;
                break;
            case 5:
                name = "wmfalc";
                craft = 5;
                break;
            case 6:
                name = "tie";
                craft = 7;
                break;
            case 7:
                name = "t16";
                craft = 6;
                break;
            }
            if (!Model_Exists(name)) {
                sprintf(path, "pl_crafts/%s", name);
                hob_model_load(path, tint, 1, 0);
            }
            Shadow_LoadMaterial(craft);
            continue;
        }
        default:
            name = NULL;
            break;
        }
        if (name != NULL) {
            sprintf(path, "%s%s", prefix, name);
            if (whole) {
                hob_model_load(path, tint, 1, 0);
            } else {
                hob_model_load(path, tint, 0, 0);
            }
        }
    }

    switch (g_CurrentLevelId) {
    case 5:
    case 6:
    case 9:
    case 11:
    case 13:
    case 14:
        hob_model_load("gnrc_stuff/lamps", tint, 1, 0x10000);
        break;
    default:
        break;
    }

    if (g_ActorModelLoaded[0x32] != 0 || g_CurrentLevelId == 0xF) {
        Shield_LoadPalette();
    }
    if (g_ActorModelLoaded[0x3B] != 0) {
        prefix = "imp_stuff/";
        if (g_GameInfo.hiRes) {
            sprintf(path, "%strp_anm_run", prefix);
            g_TrooperAnimIds[0] = TexAnim_Load("st_run", path);
            sprintf(path, "%strp_anm_sht", prefix);
            g_TrooperAnimIds[1] = TexAnim_Load("st_sht", path);
            TexAnim_Play(g_TrooperAnimIds[0], 12.0f, 0);
            TexAnim_Play(g_TrooperAnimIds[1], 12.0f, 0);
        } else {
            sprintf(path, "%strp_anm_run_lo", prefix);
            g_TrooperAnimIds[0] = TexAnim_Load("st_run", path);
            TexAnim_Play(g_TrooperAnimIds[0], 2.4f, 0);
            g_TrooperAnimIds[1] = 0xFFFFU;
        }
    }
    if (g_ActorModelLoaded[0x3C] != 0) {
        prefix = "reb_stuff/";
        if (g_GameInfo.hiRes) {
            sprintf(path, "%sr_pilot_anm", prefix);
            g_TrooperAnimIds[2] = TexAnim_Load("rp_run", path);
            TexAnim_Play(g_TrooperAnimIds[2], 12.0f, 0);
        } else {
            sprintf(path, "%sr_pilot_anm_lo", prefix);
            g_TrooperAnimIds[2] = TexAnim_Load("rp_run", path);
            TexAnim_Play(g_TrooperAnimIds[2], 2.4f, 0);
        }
    }
    if (g_ActorModelLoaded[0x3D] != 0) {
        prefix = "gnrc_stuff/";
        if (g_GameInfo.hiRes) {
            sprintf(path, "%sciv_anm_run", prefix);
            g_TrooperAnimIds[4] = TexAnim_Load("civ_run", path);
            TexAnim_Play(g_TrooperAnimIds[4], 12.0f, 0);
        } else {
            sprintf(path, "%sciv_anm_run_lo", prefix);
            g_TrooperAnimIds[4] = TexAnim_Load("civ_run", path);
            TexAnim_Play(g_TrooperAnimIds[4], 2.4f, 0);
        }
    }
    if (g_ActorModelLoaded[0x50] != 0) {
        prefix = "imp_stuff/";
        if (g_GameInfo.hiRes) {
            sprintf(path, "%sblk_anm_run", prefix);
            g_TrooperAnimIds[6] = TexAnim_Load("ibu_run", path);
            TexAnim_Play(g_TrooperAnimIds[6], 12.0f, 0);
        } else {
            sprintf(path, "%sblk_anm_run_lo", prefix);
            g_TrooperAnimIds[6] = TexAnim_Load("ibu_run", path);
            TexAnim_Play(g_TrooperAnimIds[6], 2.4f, 0);
        }
    }
    { u32 da = (u32)name ^ (u32)g_CurrentLevelId; u32 db = da ^ (u32)g_TrigGrid; da ^= db; }
    return 1;
}

u16 Actor_Spawn(ActorVars *vars) {
    extern u8 ovl0_TieFighter_Handler_ref[];
    extern u8 ovl0_Atst_Handler_ref[];
    extern u8 ovl0_Yacht_Handler_ref[];
    extern u8 ovl0_Shuttle_Handler_ref[];
    extern u8 ovl0_Trooper_Handler_ref[];

    u16 id;
    f32 dt;

    switch (vars->type) {
        case 0x14:
            id = actor_create(Destroyable_Handler, vars, (((3 - vars->side) << 6) | 1) & 0xFFC1, 0x28);
            break;
        case 0x0C:
        case 0x12:
        case 0x13:
        case 0x29:
        case 0x43:
            id = actor_create(ovl0_TieFighter_Handler_ref, vars, 2, 0x55);
            break;
        case 0x0D:
        case 0x1E:
        case 0x28:
        case 0x41:
        case 0x42:
            id = actor_create(ovl0_Turret_Handler_ref, vars, 2, 0x50);
            break;
        case 0x0E:
            id = actor_create(ovl0_ProbeDroid_Handler_ref, vars, 4, 0x55);
            break;
        case 0x0F:
            id = actor_create(ovl0_Atat_Handler_ref, vars, 2, 0x55);
            break;
        case 0x1F:
            id = actor_create(ovl0_Atst_Handler_ref, vars, 2, 0x55);
            break;
        case 0x47:
            id = actor_create(ovl0_Atpt_Handler_ref, vars, 2, 0x55);
            break;
        case 0x21:
            id = actor_create(ovl0_Yacht_Handler_ref, vars, 4, 0x55);
            break;
        case 0x24:
        case 0x2C:
        case 0x48:
        case 0x4D:
            id = actor_create(ovl0_Shuttle_Handler_ref, vars, 2, 0x55);
            break;
        case 0x25:
            id = actor_create(ovl0_TankDroid_Handler_ref, vars, 2, 0x55);
            break;
        case 0x3B:
        case 0x3C:
        case 0x3D:
        case 0x50:
            id = actor_create(ovl0_Trooper_Handler_ref, vars, 2, 0x55);
            break;
        case 0x27:
            id = actor_create(ovl0_Wingman_Handler_ref, vars, 2, 0x5A);
            break;
        case 0x2A:
            id = actor_create(ovl0_RadarDish_Handler_ref, vars, 2, 0x5A);
            break;
        case 0x2B:
        case 0x2D:
        case 0x2E:
            id = actor_create(ovl0_Convoy_Handler_ref, vars, 2, 0x5A);
            break;
        case 0x10:
            id = actor_create(ovl0_SoundBox_Handler_ref, vars, 1, 0x64);
            break;
        case 0x19:
            id = actor_create(ovl0_ObjGen_Handler_ref, vars, 1, 0x64);
            break;
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x34:
        case 0x35:
            id = actor_create(ovl0_Train_Handler_ref, vars, 2, 0x64);
            break;
        case 0x32:
            id = actor_create(Shield_Handler, vars, 4, 0x64);
            break;
        case 0x33:
        case 0x36:
        case 0x44:
        case 0x4B:
        case 0x4F:
            id = actor_create(ovl0_NonDestructible_Handler_ref, vars, 1, 0x28);
            break;
        case 0x3E:
            id = actor_create(ovl0_AttackCraft_Handler_ref, vars, 4, 0x55);
            break;
        case 0x40:
            id = actor_create(ovl0_AttackCraft_Handler_ref, vars, 4, 0x5A);
            break;
        case 0x37:
            id = actor_create(actor_comm_tower_handler, vars, 4, 0x55);
            break;
        case 0x46:
            id = actor_create(ovl0_Vehicle_Handler_ref, vars, 2, 0x28);
            break;
        case 0x4A:
            id = actor_create(PowerGen_Handler, vars, 4, 0x64);
            break;
        case 0x4C:
            id = actor_create(ovl0_Powerup_Handler_ref, vars, 1, 0x64);
            break;
        case 0x52:
        default:
            id = actor_create(NonDestructible_Handler, vars, 1, 0x28);
            break;
    }

    dt = 1.0f / 30.0f;
    if (id != 0xFFFF) {
        vars->id = id;
        actor_send_msg(id, 3, &dt);
    }
    return id;
}

u16 Actor_SpawnAlt(SpawnAltParams *arg0) {
    extern s32 ovl0_TieFighter_Handler_ref;
    extern s32 ovl0_Shuttle_Handler_ref;
    extern s32 ovl0_Yacht_Handler_ref;
    extern s32 ovl0_Atst_Handler_ref;
    extern s32 ovl0_Trooper_Handler_ref;

    f32 sp10;
    u16 id = 0xFFFF;
    switch (arg0->cloneParam->baseType) {
    case 0x0c:
    case 0x12:
    case 0x13:
    case 0x29:
    case 0x43:
        id = Obj_CreateAlt(&ovl0_TieFighter_Handler_ref, arg0, 0x22, 0x55);
        break;
    case 0x24:
    case 0x2c:
    case 0x48:
    case 0x4d:
        id = Obj_CreateAlt(&ovl0_Shuttle_Handler_ref, arg0, 0x22, 0x55);
        break;
    case 0x21:
        id = Obj_CreateAlt(&ovl0_Yacht_Handler_ref, arg0, 0x22, 0x55);
        break;
    case 0x1f:
        id = Obj_CreateAlt(&ovl0_Atst_Handler_ref, arg0, 0x22, 0x55);
        break;
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x50:
        id = Obj_CreateAlt(&ovl0_Trooper_Handler_ref, arg0, 0x22, 0x55);
        break;
    }
    sp10 = 1.0f / 30.0f;
    if (id != 0xFFFF) {
        arg0->cloneParam->objId = id;
        actor_send_msg(id, 3, &sp10);
    }
    return id;
}

s32 Actor_GetStageCount(ActorStageInfo *arg0) {
    if (g_ExpansionPakPresent == 0 && arg0->hiResOnly != 0) {
        return 0;
    }
    switch (arg0->baseType) {
    case 0x00:
    case 0x14:
    case 0x18:
    case 0x4c:
    case 0x52:
        return 1;
    case 0x0c:
    case 0x0d:
    case 0x0e:
    case 0x0f:
    case 0x12:
    case 0x13:
    case 0x1e:
    case 0x1f:
    case 0x21:
    case 0x24:
    case 0x25:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x31:
    case 0x34:
    case 0x35:
    case 0x37:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x4a:
    case 0x4d:
    case 0x50:
        return (arg0->removeWhenFar != 0) ? 1 : 2;
    case 0x33:
    case 0x36:
    case 0x44:
    case 0x4b:
    case 0x4f:
        return (arg0->shieldRemoveWhenFar != 0) ? 1 : 2;
    case 0x32:
        return (arg0->shieldRemoveWhenFar != 0) ? 1 : 2;
    case 0x19:
        return (arg0->genStageFlag != 0) ? 1 : 2;
    default:
        return 0;
    }
}

s32 level_obj_check_spawn_cond(ActorSpawnCond *arg0) {
    switch (arg0->baseType) {
    case 0x0c:
    case 0x0d:
    case 0x0e:
    case 0x0f:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x1e:
    case 0x1f:
    case 0x21:
    case 0x24:
    case 0x25:
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x4a:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4f:
    case 0x50:
    case 0x52:
        if (arg0->validateFlag != 0 && g_ScriptFlags[arg0->validateFlag - 1] == 0) {
            return 0;
        }
        if (arg0->validateCounter != 0 && g_GameCounters[arg0->validateCounter - 1] < arg0->counterMin) {
            return 0;
        }
        return 1;
    case 0x19:
        if (arg0->genValidateFlag != 0 && g_ScriptFlags[arg0->genValidateFlag - 1] == 0) {
            return 0;
        }
        if (arg0->genValidateCounter != 0 && g_GameCounters[arg0->genValidateCounter - 1] < arg0->genCounterMin) {
            return 0;
        }
        return 1;
    default:
        return 1;
    }
}

s32 Actor_ReturnTrue(void) {
    return 1;
}

void Actor_ApplyFlags(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg0 != 0) {
        g_ScriptFlags[arg0 - 1] = arg1;
    }
    if (arg2 != 0) {
        g_GameCounters[arg2 - 1] += arg3;
    }
    if (arg4 != 0) {
        g_GameCounters[arg4 - 1] += arg5;
    }
}

void Actor_ApplyEventResult(ActorEventData *arg0, u8 arg1) {
    ActorOutcome *act;
    switch (arg0->baseType) {
    case 0x18:
        act = &arg0->outcomes[0];
        if (arg0->validateFlag != 0 && g_ScriptFlags[arg0->validateFlag - 1] == 0) {
            return;
        }
        if (arg0->validateCounter != 0 && g_GameCounters[arg0->validateCounter - 1] < arg0->counterMin) {
            return;
        }
        break;
    case 0x19:
        act = &arg0->outcomes[1];
        break;
    default:
        return;
    }
    if (arg1 != 1) {
        act++;
    }
    if (act->modCount != 0) {
        g_GameCounters[act->modCount - 1] += act->modDelta;
    }
    if (act->setFlag != 0) {
        g_ScriptFlags[act->setFlag - 1] = act->setFlagTo;
    }
}
