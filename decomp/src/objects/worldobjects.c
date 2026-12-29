/* Merged Pure-C TU: main/text2/objects/worldobjects (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum {
    ACTORTYPE_RESERVED = 0x45
};

typedef enum WingmanKind {
    WINGMAN_X       = 0,
    WINGMAN_Y       = 1,
    WINGMAN_A       = 2,
    WINGMAN_V       = 3,
    WINGMAN_SPEEDER = 4,
    WINGMAN_FALCON  = 5,
    WINGMAN_TIE     = 6,
    WINGMAN_T16     = 7
} WingmanKind;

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
    F5_PTR_CELL(F5Ptr32) actors;
} LevelActorTable;
typedef struct {
    u8 pad00[0x23];
    u8 hiRes;
} GameInfo;
typedef struct {
    u16 type;
    u16 pad_0x02[2];
    u16 id;
#ifdef PC_PORT
    /* Level DAT DestroyableActor.side (+0x88) is stored and byte-swapped as a 32-bit s32:
     * on N64 BE its low halfword sits at +0x8A, whereas on little-endian PC hosts it sits at +0x88. */
    u8 pad_0x08[0x80];
    u16 side;
    u16 pad_0x8A;
#else
    u8 pad_0x08[0x82];
    u16 side;
#endif
} ActorVars;
typedef struct {
    u16 baseType;
    u8 pad_2[4];
    u16 objId;
} SpawnAltActor;
typedef struct {
    u8 pad_0[0xc];
    F5_PTR_CELL(SpawnAltActor) cloneParam;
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
#ifdef PC_PORT
    /* Level DAT ActorOutcome.setFlagTo is stored and byte-swapped as a 32-bit word:
     * on N64 BE its low byte sits at +3, whereas on little-endian PC hosts it sits at +0. */
    u8 setFlagTo;
    u8 pad_c[3];
#else
    u8 pad_c[3];
    u8 setFlagTo;
#endif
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
extern F5_PTR_CELL(LevelActorTable) g_TrigGrid;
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
extern u8 ovl0_TieFighter_Handler_ref[];
extern u8 ovl0_Atst_Handler_ref[];
extern u8 ovl0_Yacht_Handler_ref[];
extern u8 ovl0_Shuttle_Handler_ref[];
extern u8 ovl0_Trooper_Handler_ref[];
extern u8 g_ExpansionPakPresent;
extern u8 g_ScriptFlags[];
extern s32 g_GameCounters[];

extern void mem_fill_byte_fast(void *, s32, u32);
extern s32 sprintf(char *, const char *, ...);
extern u16 TexAnim_Load(const char *, const char *);
extern void TexAnim_Play(u16, f32, u16);
extern void hob_model_load(void *, void *, u16, u32);
extern u8 Model_Exists(const char *);
extern s32 level_config_get_flag(s32);
extern void Shadow_LoadMaterial(s32);
extern void Shield_LoadPalette(void);
extern void *AnimSystem_Load(const char *);
extern u16 actor_create(void *, ActorVars *, s32, s32);
extern s32 actor_send_msg(u16, u32, void *);
extern s32 Destroyable_Handler(void *, u16, void *);
extern s32 Shield_Handler(void *, u16, void *);
extern s32 actor_comm_tower_handler(void *, u16, void *);
extern s32 PowerGen_Handler(void *, u16, void *);
extern s32 NonDestructible_Handler(void *, u16, void *);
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

    for (n = 0; n < F5_PTR_GET(g_TrigGrid, LevelActorTable)->numActors; n++) {
        LevelActor *rec = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_TrigGrid, LevelActorTable)->actors, F5Ptr32), n, LevelActor);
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
        case ACTORTYPE_TIE_FIGHTER:
            prefix = "imp_stuff/";
            name = "tiefighter";
            break;
        case ACTORTYPE_TIE_INTERCEPTOR:
            prefix = "imp_stuff/";
            name = "tieinter";
            break;
        case ACTORTYPE_TIE_BOMBER:
            Shadow_LoadMaterial(0xD);
            prefix = "imp_stuff/";
            name = "tiebomber";
            break;
        case ACTORTYPE_TIE_D:
            prefix = "imp_stuff/";
            name = g_GameInfo.hiRes ? "tie_d" : "tie_dl";
            break;
        case ACTORTYPE_GUN_TURRET:
            prefix = "imp_stuff/";
            name = level_config_get_flag(4) ? "gun_turretl" : "gun_turret";
            break;
        case ACTORTYPE_PROBE_DROID:
            prefix = "imp_stuff/";
            name = "prbdroid";
            break;
        case ACTORTYPE_MISSILE_TURRET:
            prefix = "imp_stuff/";
            name = level_config_get_flag(4) ? "mis_turret" : "mis_turretl";
            break;
        case ACTORTYPE_DESTROYABLE:
            prefix = "gnrc_stuff/";
            name = "destbuild";
            break;
        case ACTORTYPE_RADAR_DISH:
            prefix = "gnrc_stuff/";
            name = "radardish";
            break;
        case ACTORTYPE_SHUTTLE:
            prefix = "imp_stuff/";
            name = "shuttle";
            break;
        case ACTORTYPE_TANK_DROID:
            prefix = "imp_stuff/";
            name = "tankdroid";
            break;
        case ACTORTYPE_REBEL_TRANSPORT:
            prefix = "reb_stuff/";
            name = "r_transp";
            break;
        case ACTORTYPE_CARGO:
            prefix = "imp_stuff/";
            name = "cargo01";
            break;
        case ACTORTYPE_ASSAULT_BOAT:
            prefix = "imp_stuff/";
            name = "assboat";
            break;
        case ACTORTYPE_SKIMMER:
            prefix = "imp_stuff/";
            name = "wskimmer";
            break;
        case ACTORTYPE_REBEL_COMBAT:
            prefix = "reb_stuff/";
            name = "r_combat";
            break;
        case ACTORTYPE_SHIELD:
            prefix = "gnrc_stuff/";
            name = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_TrigGrid, LevelActorTable)->actors, F5Ptr32), n, LevelActor)->modelH ? "shield_h" : "shield";
            whole = 0;
            break;
        case ACTORTYPE_DEVASTATOR:
            hob_model_load("imp_stuff/wrld_dvfx", tint, 0, 0);
            prefix = "imp_stuff/";
            name = "wrld_dvstr";
            break;
        case ACTORTYPE_STORMTROOPER:
            prefix = "imp_stuff/";
            name = "trooper";
            break;
        case ACTORTYPE_BLACK_TROOPER:
            prefix = "imp_stuff/";
            name = "bsoldier";
            break;
        case ACTORTYPE_REBEL_PILOT:
            prefix = "reb_stuff/";
            name = "r_pilot";
            break;
        case ACTORTYPE_CIVILIAN:
            prefix = "gnrc_stuff/";
            name = "civilian";
            break;
        case ACTORTYPE_REBEL_TURRET:
            prefix = "reb_stuff/";
            name = "r_turret";
            break;
        case ACTORTYPE_TWIN_TURRET:
            prefix = "imp_stuff/";
            name = "tal_turret";
            break;
        case ACTORTYPE_CLOUD_CAR:
            prefix = "gnrc_stuff/";
            name = "cloudcar";
            break;
        case ACTORTYPE_LANDING_PLATFORM:
            hob_model_load(level_config_get_flag(3) ? "imp_stuff/lplatformlo" : "imp_stuff/lplatform", tint, 1, 0x10000);
            continue;
        case ACTORTYPE_POWER_GENERATOR:
            prefix = "imp_stuff/";
            name = "pwrgen";
            break;
        case ACTORTYPE_TECH_ITEM:
            prefix = "gnrc_stuff/";
            name = "powerup";
            whole = 0;
            break;
        case ACTORTYPE_RAPTOR:
            prefix = "imp_stuff/";
            name = "raptor";
            break;
        case ACTORTYPE_HEAVY_SHUTTLE:
            prefix = "imp_stuff/";
            name = "hvyshut";
            break;
        case ACTORTYPE_BOSS_SHUTTLE:
            prefix = "imp_stuff/";
            name = "bosshut";
            break;
        case ACTORTYPE_ATAT:
            prefix = "imp_stuff/";
            name = g_GameInfo.hiRes ? "atat" : "atat_lo";
            if (g_CurrentLevelId == 6) {
                tint = &k_world_obj_level6_tint;
            }
            AnimSystem_Load("imp_stuff/atat_walk");
            AnimSystem_Load("imp_stuff/atat_die");
            break;
        case ACTORTYPE_ATST:
            prefix = "imp_stuff/";
            name = level_config_get_flag(1) ? "atst_hi" : "atst";
            if (g_CurrentLevelId == 6) {
                tint = &k_world_obj_level6_tint;
            }
            AnimSystem_Load("imp_stuff/atst_walk");
            AnimSystem_Load("imp_stuff/atst_start");
            AnimSystem_Load("imp_stuff/atst_stop");
            break;
        case ACTORTYPE_ATPT:
            prefix = "reb_stuff/";
            name = g_GameInfo.hiRes ? "atpt_i_hi" : "atpt_i";
            AnimSystem_Load("reb_stuff/atpt_walk");
            AnimSystem_Load("reb_stuff/atpt_start");
            AnimSystem_Load("reb_stuff/atpt_stop");
            break;
        case ACTORTYPE_MEGA_TURRET:
            prefix = "imp_stuff/";
            switch (g_CurrentLevelId) {
            case LEVEL_GERRARD_V:
                name = "g5turret";
                break;
            case LEVEL_BONUS_2:
                name = "dsturret";
                break;
            default:
                name = "megaturret";
                break;
            }
            break;
        case ACTORTYPE_TRAIN_ENGINE:
        case ACTORTYPE_TRAIN_DEFENSE:
        case ACTORTYPE_TRAIN_CONTAINER:
            g_ActorModelLoaded[ACTORTYPE_TRAIN_ENGINE] = g_ActorModelLoaded[ACTORTYPE_TRAIN_DEFENSE] = g_ActorModelLoaded[ACTORTYPE_TRAIN_CONTAINER] = 1;
            prefix = "imp_stuff/";
            name = "train";
            break;
        case ACTORTYPE_TRAIN_PILLAR:
            prefix = "imp_stuff/";
            name = "train_pil";
            break;
        case ACTORTYPE_REBEL_TRAIN_ENGINE:
        case ACTORTYPE_REBEL_TRAIN_CARGO:
            g_ActorModelLoaded[ACTORTYPE_REBEL_TRAIN_ENGINE] = g_ActorModelLoaded[ACTORTYPE_REBEL_TRAIN_CARGO] = 1;
            prefix = "reb_stuff/";
            name = "r_train";
            break;
        case ACTORTYPE_REBEL_TRAIN_PILLAR:
            prefix = "reb_stuff/";
            name = "r_tr_pil";
            break;
        case ACTORTYPE_RESERVED:
            break;
        case ACTORTYPE_WINGMAN: {
            s32 craft;
            g_ActorModelLoaded[type] = 0;
            switch (F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_TrigGrid, LevelActorTable)->actors, F5Ptr32), n, LevelActor)->wingmanKind) {
            case WINGMAN_X:
            default:
                name = "wmxwng";
                craft = 2;
                break;
            case WINGMAN_Y:
                name = "wmywng";
                craft = 3;
                break;
            case WINGMAN_A:
                name = "wmawng";
                craft = 0;
                break;
            case WINGMAN_V:
                name = "wmvwng";
                craft = 1;
                break;
            case WINGMAN_SPEEDER:
                name = "wmspdr";
                craft = 4;
                break;
            case WINGMAN_FALCON:
                name = "wmfalc";
                craft = 5;
                break;
            case WINGMAN_TIE:
                name = "tie";
                craft = 7;
                break;
            case WINGMAN_T16:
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
    case LEVEL_JADE_MOON:
    case LEVEL_CONSTRUCTION_YARDS:
    case LEVEL_KESSEL_2:
    case LEVEL_FEST:
    case LEVEL_SULLUST:
    case LEVEL_MOFF_SEERDON:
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
    { u32 da = (u32)name ^ (u32)g_CurrentLevelId; u32 db = da ^ F5_PTR_ADDR(F5_PTR_GET(g_TrigGrid, LevelActorTable)); da ^= db; }
    return 1;
}

u16 Actor_Spawn(ActorVars *vars) {
    u16 id;
    f32 dt;

    switch (vars->type) {
        case ACTORTYPE_DESTROYABLE:
            id = actor_create(Destroyable_Handler, vars, (((3 - vars->side) << 6) | 1) & 0xFFC1, 0x28);
            break;
        case ACTORTYPE_TIE_FIGHTER:
        case ACTORTYPE_TIE_INTERCEPTOR:
        case ACTORTYPE_TIE_BOMBER:
        case ACTORTYPE_TIE_D:
        case ACTORTYPE_CLOUD_CAR:
            id = actor_create(ovl0_TieFighter_Handler_ref, vars, 2, 0x55);
            break;
        case ACTORTYPE_GUN_TURRET:
        case ACTORTYPE_MISSILE_TURRET:
        case ACTORTYPE_MEGA_TURRET:
        case ACTORTYPE_REBEL_TURRET:
        case ACTORTYPE_TWIN_TURRET:
            id = actor_create(ovl0_Turret_Handler_ref, vars, 2, 0x50);
            break;
        case ACTORTYPE_PROBE_DROID:
            id = actor_create(ovl0_ProbeDroid_Handler_ref, vars, 4, 0x55);
            break;
        case ACTORTYPE_ATAT:
            id = actor_create(ovl0_Atat_Handler_ref, vars, 2, 0x55);
            break;
        case ACTORTYPE_ATST:
            id = actor_create(ovl0_Atst_Handler_ref, vars, 2, 0x55);
            break;
        case ACTORTYPE_ATPT:
            id = actor_create(ovl0_Atpt_Handler_ref, vars, 2, 0x55);
            break;
        case ACTORTYPE_YACHT:
            id = actor_create(ovl0_Yacht_Handler_ref, vars, 4, 0x55);
            break;
        case ACTORTYPE_SHUTTLE:
        case ACTORTYPE_HEAVY_SHUTTLE:
        case ACTORTYPE_BOSS_SHUTTLE:
        case ACTORTYPE_RAPTOR:
            id = actor_create(ovl0_Shuttle_Handler_ref, vars, 2, 0x55);
            break;
        case ACTORTYPE_TANK_DROID:
            id = actor_create(ovl0_TankDroid_Handler_ref, vars, 2, 0x55);
            break;
        case ACTORTYPE_STORMTROOPER:
        case ACTORTYPE_REBEL_PILOT:
        case ACTORTYPE_CIVILIAN:
        case ACTORTYPE_BLACK_TROOPER:
            id = actor_create(ovl0_Trooper_Handler_ref, vars, 2, 0x55);
            break;
        case ACTORTYPE_WINGMAN:
            id = actor_create(ovl0_Wingman_Handler_ref, vars, 2, 0x5A);
            break;
        case ACTORTYPE_RADAR_DISH:
            id = actor_create(ovl0_RadarDish_Handler_ref, vars, 2, 0x5A);
            break;
        case ACTORTYPE_REBEL_TRANSPORT:
        case ACTORTYPE_CARGO:
        case ACTORTYPE_REBEL_COMBAT:
            id = actor_create(ovl0_Convoy_Handler_ref, vars, 2, 0x5A);
            break;
        case ACTORTYPE_MUSIC_SWITCH:
            id = actor_create(ovl0_SoundBox_Handler_ref, vars, 1, 0x64);
            break;
        case ACTORTYPE_OBJ_GENERATOR:
            id = actor_create(ovl0_ObjGen_Handler_ref, vars, 1, 0x64);
            break;
        case ACTORTYPE_TRAIN_ENGINE:
        case ACTORTYPE_TRAIN_DEFENSE:
        case ACTORTYPE_TRAIN_CONTAINER:
        case ACTORTYPE_REBEL_TRAIN_ENGINE:
        case ACTORTYPE_REBEL_TRAIN_CARGO:
            id = actor_create(ovl0_Train_Handler_ref, vars, 2, 0x64);
            break;
        case ACTORTYPE_SHIELD:
            id = actor_create(Shield_Handler, vars, 4, 0x64);
            break;
        case ACTORTYPE_TRAIN_PILLAR:
        case ACTORTYPE_REBEL_TRAIN_PILLAR:
        case ACTORTYPE_LANDING_PLATFORM:
        case ACTORTYPE_NON_DESTRUCTIBLE:
        case ACTORTYPE_TORPEDO_TARGET:
            id = actor_create(ovl0_NonDestructible_Handler_ref, vars, 1, 0x28);
            break;
        case ACTORTYPE_ASSAULT_BOAT:
            id = actor_create(ovl0_AttackCraft_Handler_ref, vars, 4, 0x55);
            break;
        case ACTORTYPE_SKIMMER:
            id = actor_create(ovl0_AttackCraft_Handler_ref, vars, 4, 0x5A);
            break;
        case ACTORTYPE_DEVASTATOR:
            id = actor_create(actor_comm_tower_handler, vars, 4, 0x55);
            break;
        case ACTORTYPE_VEHICLE:
            id = actor_create(ovl0_Vehicle_Handler_ref, vars, 2, 0x28);
            break;
        case ACTORTYPE_POWER_GENERATOR:
            id = actor_create(PowerGen_Handler, vars, 4, 0x64);
            break;
        case ACTORTYPE_TECH_ITEM:
            id = actor_create(ovl0_Powerup_Handler_ref, vars, 1, 0x64);
            break;
        case ACTORTYPE_END:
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

u16 Actor_SpawnAlt(SpawnAltParams *params) {
    f32 dt;
    u16 id = 0xFFFF;
    switch (F5_PTR_GET(params->cloneParam, SpawnAltActor)->baseType) {
    case ACTORTYPE_TIE_FIGHTER:
    case ACTORTYPE_TIE_INTERCEPTOR:
    case ACTORTYPE_TIE_BOMBER:
    case ACTORTYPE_TIE_D:
    case ACTORTYPE_CLOUD_CAR:
        id = Obj_CreateAlt(ovl0_TieFighter_Handler_ref, params, 0x22, 0x55);
        break;
    case ACTORTYPE_SHUTTLE:
    case ACTORTYPE_HEAVY_SHUTTLE:
    case ACTORTYPE_BOSS_SHUTTLE:
    case ACTORTYPE_RAPTOR:
        id = Obj_CreateAlt(ovl0_Shuttle_Handler_ref, params, 0x22, 0x55);
        break;
    case ACTORTYPE_YACHT:
        id = Obj_CreateAlt(ovl0_Yacht_Handler_ref, params, 0x22, 0x55);
        break;
    case ACTORTYPE_ATST:
        id = Obj_CreateAlt(ovl0_Atst_Handler_ref, params, 0x22, 0x55);
        break;
    case ACTORTYPE_STORMTROOPER:
    case ACTORTYPE_REBEL_PILOT:
    case ACTORTYPE_CIVILIAN:
    case ACTORTYPE_BLACK_TROOPER:
        id = Obj_CreateAlt(ovl0_Trooper_Handler_ref, params, 0x22, 0x55);
        break;
    }
    dt = 1.0f / 30.0f;
    if (id != 0xFFFF) {
        F5_PTR_GET(params->cloneParam, SpawnAltActor)->objId = id;
        actor_send_msg(id, 3, &dt);
    }
    return id;
}

s32 Actor_GetStageCount(ActorStageInfo *info, s32 difficulty) {
    if (g_ExpansionPakPresent == 0 && info->hiResOnly != 0) {
        return 0;
    }
    switch (info->baseType) {
    case ACTORTYPE_NONE:
    case ACTORTYPE_DESTROYABLE:
    case ACTORTYPE_TRIGGER:
    case ACTORTYPE_TECH_ITEM:
    case ACTORTYPE_END:
        return 1;
    case ACTORTYPE_TIE_FIGHTER:
    case ACTORTYPE_GUN_TURRET:
    case ACTORTYPE_PROBE_DROID:
    case ACTORTYPE_ATAT:
    case ACTORTYPE_TIE_INTERCEPTOR:
    case ACTORTYPE_TIE_BOMBER:
    case ACTORTYPE_MISSILE_TURRET:
    case ACTORTYPE_ATST:
    case ACTORTYPE_YACHT:
    case ACTORTYPE_SHUTTLE:
    case ACTORTYPE_TANK_DROID:
    case ACTORTYPE_WINGMAN:
    case ACTORTYPE_MEGA_TURRET:
    case ACTORTYPE_TIE_D:
    case ACTORTYPE_RADAR_DISH:
    case ACTORTYPE_REBEL_TRANSPORT:
    case ACTORTYPE_HEAVY_SHUTTLE:
    case ACTORTYPE_CARGO:
    case ACTORTYPE_REBEL_COMBAT:
    case ACTORTYPE_TRAIN_ENGINE:
    case ACTORTYPE_TRAIN_DEFENSE:
    case ACTORTYPE_TRAIN_CONTAINER:
    case ACTORTYPE_REBEL_TRAIN_ENGINE:
    case ACTORTYPE_REBEL_TRAIN_CARGO:
    case ACTORTYPE_DEVASTATOR:
    case ACTORTYPE_STORMTROOPER:
    case ACTORTYPE_REBEL_PILOT:
    case ACTORTYPE_CIVILIAN:
    case ACTORTYPE_ASSAULT_BOAT:
    case ACTORTYPE_SKIMMER:
    case ACTORTYPE_REBEL_TURRET:
    case ACTORTYPE_TWIN_TURRET:
    case ACTORTYPE_CLOUD_CAR:
    case ACTORTYPE_VEHICLE:
    case ACTORTYPE_ATPT:
    case ACTORTYPE_BOSS_SHUTTLE:
    case ACTORTYPE_POWER_GENERATOR:
    case ACTORTYPE_RAPTOR:
    case ACTORTYPE_BLACK_TROOPER:
        return (info->removeWhenFar != 0) ? 1 : 2;
    case ACTORTYPE_TRAIN_PILLAR:
    case ACTORTYPE_REBEL_TRAIN_PILLAR:
    case ACTORTYPE_LANDING_PLATFORM:
    case ACTORTYPE_NON_DESTRUCTIBLE:
    case ACTORTYPE_TORPEDO_TARGET:
        return (info->shieldRemoveWhenFar != 0) ? 1 : 2;
    case ACTORTYPE_SHIELD:
        return (info->shieldRemoveWhenFar != 0) ? 1 : 2;
    case ACTORTYPE_OBJ_GENERATOR:
        return (info->genStageFlag != 0) ? 1 : 2;
    default:
        return 0;
    }
}

s32 level_obj_check_spawn_cond(ActorSpawnCond *cond) {
    switch (cond->baseType) {
    case ACTORTYPE_TIE_FIGHTER:
    case ACTORTYPE_GUN_TURRET:
    case ACTORTYPE_PROBE_DROID:
    case ACTORTYPE_ATAT:
    case ACTORTYPE_TIE_INTERCEPTOR:
    case ACTORTYPE_TIE_BOMBER:
    case ACTORTYPE_DESTROYABLE:
    case ACTORTYPE_MISSILE_TURRET:
    case ACTORTYPE_ATST:
    case ACTORTYPE_YACHT:
    case ACTORTYPE_SHUTTLE:
    case ACTORTYPE_TANK_DROID:
    case ACTORTYPE_WINGMAN:
    case ACTORTYPE_MEGA_TURRET:
    case ACTORTYPE_TIE_D:
    case ACTORTYPE_RADAR_DISH:
    case ACTORTYPE_REBEL_TRANSPORT:
    case ACTORTYPE_HEAVY_SHUTTLE:
    case ACTORTYPE_CARGO:
    case ACTORTYPE_REBEL_COMBAT:
    case ACTORTYPE_TRAIN_ENGINE:
    case ACTORTYPE_TRAIN_DEFENSE:
    case ACTORTYPE_TRAIN_CONTAINER:
    case ACTORTYPE_SHIELD:
    case ACTORTYPE_TRAIN_PILLAR:
    case ACTORTYPE_REBEL_TRAIN_ENGINE:
    case ACTORTYPE_REBEL_TRAIN_CARGO:
    case ACTORTYPE_REBEL_TRAIN_PILLAR:
    case ACTORTYPE_DEVASTATOR:
    case ACTORTYPE_STORMTROOPER:
    case ACTORTYPE_REBEL_PILOT:
    case ACTORTYPE_CIVILIAN:
    case ACTORTYPE_ASSAULT_BOAT:
    case ACTORTYPE_SKIMMER:
    case ACTORTYPE_REBEL_TURRET:
    case ACTORTYPE_TWIN_TURRET:
    case ACTORTYPE_CLOUD_CAR:
    case ACTORTYPE_LANDING_PLATFORM:
    case ACTORTYPE_VEHICLE:
    case ACTORTYPE_ATPT:
    case ACTORTYPE_BOSS_SHUTTLE:
    case ACTORTYPE_POWER_GENERATOR:
    case ACTORTYPE_NON_DESTRUCTIBLE:
    case ACTORTYPE_TECH_ITEM:
    case ACTORTYPE_RAPTOR:
    case ACTORTYPE_TORPEDO_TARGET:
    case ACTORTYPE_BLACK_TROOPER:
    case ACTORTYPE_END:
        if (cond->validateFlag != 0 && g_ScriptFlags[cond->validateFlag - 1] == 0) {
            return 0;
        }
        if (cond->validateCounter != 0 && g_GameCounters[cond->validateCounter - 1] < cond->counterMin) {
            return 0;
        }
        return 1;
    case ACTORTYPE_OBJ_GENERATOR:
        if (cond->genValidateFlag != 0 && g_ScriptFlags[cond->genValidateFlag - 1] == 0) {
            return 0;
        }
        if (cond->genValidateCounter != 0 && g_GameCounters[cond->genValidateCounter - 1] < cond->genCounterMin) {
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

void Actor_ApplyFlags(s32 flagIdx, u8 flagVal, s32 counterA, s32 deltaA, s32 counterB, s32 deltaB) {
    if (flagIdx != 0) {
        g_ScriptFlags[flagIdx - 1] = flagVal;
    }
    if (counterA != 0) {
        g_GameCounters[counterA - 1] += deltaA;
    }
    if (counterB != 0) {
        g_GameCounters[counterB - 1] += deltaB;
    }
}

void Actor_ApplyEventResult(ActorEventData *event, u8 outcomeIdx) {
    ActorOutcome *act;
    switch (event->baseType) {
    case ACTORTYPE_TRIGGER:
        act = &event->outcomes[0];
        if (event->validateFlag != 0 && g_ScriptFlags[event->validateFlag - 1] == 0) {
            return;
        }
        if (event->validateCounter != 0 && g_GameCounters[event->validateCounter - 1] < event->counterMin) {
            return;
        }
        break;
    case ACTORTYPE_OBJ_GENERATOR:
        act = &event->outcomes[1];
        break;
    default:
        return;
    }
    if (outcomeIdx != 1) {
        act++;
    }
    if (act->modCount != 0) {
        g_GameCounters[act->modCount - 1] += act->modDelta;
    }
    if (act->setFlag != 0) {
        g_ScriptFlags[act->setFlag - 1] = act->setFlagTo;
    }
}
