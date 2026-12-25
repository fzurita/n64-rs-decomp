#ifndef RS_ENUMS_H
#define RS_ENUMS_H

/* Canonical Star Wars: Rogue Squadron (N64) enumerations and constants.
 * Pure enum/macro header (zero struct definitions) so any TU may include it
 * cleanly without typedef conflicts.
 */

typedef enum ObjMsg {
    MSG_CREATE       = 1,
    MSG_DESTROY      = 2,
    MSG_UPDATE       = 3,
    MSG_DRAW         = 4,
    MSG_HIT          = 5,
    MSG_CONTACT      = 6,
    MSG_FORWARD_HIT  = 7,
    MSG_CREATE_ALT   = 8,
    MSG_NOTE         = 9,
    MSG_MODIFY_SHOT  = 10,
    MSG_QUERY        = 0x0B,
    MSG_RESET        = 0x0C,
    MSG_DRAW_CHILD   = 0x0E,
    MSG_PIECE_LANDED = 0x0F
} ObjMsg;

typedef enum ActorNoteKind {
    NOTE_USER       = 0,
    NOTE_PATH_WAIT  = 1,
    NOTE_CLIP_SPEED = 2,
    NOTE_WALK       = 3,
    NOTE_WEAPON     = 4,
    NOTE_SPEED      = 5,
    NOTE_RELAY_HIT  = 6,
    NOTE_FOLLOW     = 7,
    NOTE_SIDE       = 8,
    NOTE_STOMP      = 9,
    NOTE_WRECK      = 10,
    NOTE_PLAYER_HIT = 0x0B,
    NOTE_HALT       = 0x0C,
    NOTE_GO_ON      = 0x0D,
    NOTE_KILL       = 0x0E,
    NOTE_CHILD_GONE = 0x0F,
    NOTE_FADE       = 0x10
} ActorNoteKind;

typedef enum ObjFlag {
    OBJF_SMALL_MEM = 0x0001,
    OBJF_EXT_MEM   = 0x0002,
    OBJF_NO_MEM    = 0x0004,
    OBJF_DELETED   = 0x0008,
    OBJF_AI_IGNORE = 0x0010,
    OBJF_CLONE     = 0x0020
} ObjFlag;

typedef enum ActorSide {
    SIDE_FRIEND = 0,
    SIDE_ENEMY  = 1
} ActorSide;

typedef enum ObjListId {
    OBJLIST_FRIEND_AIR      = 0x00,
    OBJLIST_PLAYER          = 0x01,
    OBJLIST_SHOTS_A         = 0x03,
    OBJLIST_SHOTS_B         = 0x04,
    OBJLIST_ENEMY_AIR       = 0x05,
    OBJLIST_ENEMY_BUILDING  = 0x06,
    OBJLIST_ENEMY_GROUND    = 0x07,
    OBJLIST_FRIEND_BUILDING = 0x08,
    OBJLIST_FRIEND_GROUND   = 0x09,
    OBJLIST_MISC            = 0x0A
} ObjListId;

typedef enum ActorType {
    ACTORTYPE_NONE               = 0x00,
    ACTORTYPE_START              = 0x01,
    ACTORTYPE_CHECKPOINT         = 0x02,
    ACTORTYPE_TILE_AREA_4        = 0x04,
    ACTORTYPE_TILE_AREA_8        = 0x05,
    ACTORTYPE_TIE_FIGHTER        = 0x0C,
    ACTORTYPE_GUN_TURRET         = 0x0D,
    ACTORTYPE_PROBE_DROID        = 0x0E,
    ACTORTYPE_ATAT               = 0x0F,
    ACTORTYPE_MUSIC_SWITCH       = 0x10,
    ACTORTYPE_TIE_INTERCEPTOR    = 0x12,
    ACTORTYPE_TIE_BOMBER         = 0x13,
    ACTORTYPE_DESTROYABLE        = 0x14,
    ACTORTYPE_TRIGGER            = 0x18,
    ACTORTYPE_OBJ_GENERATOR      = 0x19,
    ACTORTYPE_MISSILE_TURRET     = 0x1E,
    ACTORTYPE_ATST               = 0x1F,
    ACTORTYPE_YACHT              = 0x21,
    ACTORTYPE_SHUTTLE            = 0x24,
    ACTORTYPE_TANK_DROID         = 0x25,
    ACTORTYPE_CUTSCENE_CAMERA    = 0x26,
    ACTORTYPE_WINGMAN            = 0x27,
    ACTORTYPE_MEGA_TURRET        = 0x28,
    ACTORTYPE_TIE_D              = 0x29,
    ACTORTYPE_RADAR_DISH         = 0x2A,
    ACTORTYPE_REBEL_TRANSPORT    = 0x2B,
    ACTORTYPE_HEAVY_SHUTTLE      = 0x2C,
    ACTORTYPE_CARGO              = 0x2D,
    ACTORTYPE_REBEL_COMBAT       = 0x2E,
    ACTORTYPE_TRAIN_ENGINE       = 0x2F,
    ACTORTYPE_TRAIN_DEFENSE      = 0x30,
    ACTORTYPE_TRAIN_CONTAINER    = 0x31,
    ACTORTYPE_SHIELD             = 0x32,
    ACTORTYPE_TRAIN_PILLAR       = 0x33,
    ACTORTYPE_REBEL_TRAIN_ENGINE = 0x34,
    ACTORTYPE_REBEL_TRAIN_CARGO  = 0x35,
    ACTORTYPE_REBEL_TRAIN_PILLAR = 0x36,
    ACTORTYPE_DEVASTATOR         = 0x37,
    ACTORTYPE_RADAR_MARKER       = 0x3A,
    ACTORTYPE_STORMTROOPER       = 0x3B,
    ACTORTYPE_REBEL_PILOT        = 0x3C,
    ACTORTYPE_CIVILIAN           = 0x3D,
    ACTORTYPE_ASSAULT_BOAT       = 0x3E,
    ACTORTYPE_SKIMMER            = 0x40,
    ACTORTYPE_REBEL_TURRET       = 0x41,
    ACTORTYPE_TWIN_TURRET        = 0x42,
    ACTORTYPE_CLOUD_CAR          = 0x43,
    ACTORTYPE_LANDING_PLATFORM   = 0x44,
    ACTORTYPE_VEHICLE            = 0x46,
    ACTORTYPE_ATPT               = 0x47,
    ACTORTYPE_BOSS_SHUTTLE       = 0x48,
    ACTORTYPE_POWER_GENERATOR    = 0x4A,
    ACTORTYPE_NON_DESTRUCTIBLE   = 0x4B,
    ACTORTYPE_TECH_ITEM          = 0x4C,
    ACTORTYPE_RAPTOR             = 0x4D,
    ACTORTYPE_TORPEDO_TARGET     = 0x4F,
    ACTORTYPE_BLACK_TROOPER      = 0x50,
    ACTORTYPE_END                = 0x52
} ActorType;

typedef enum ActorCategory {
    ACTORCAT_GEOMETRY = 0,
    ACTORCAT_POINT    = 2,
    ACTORCAT_PATH     = 3,
    ACTORCAT_BOX      = 6,
    ACTORCAT_SPHERE   = 7
} ActorCategory;

typedef enum PathChoiceType {
    PATHCHOICE_LAPS    = 1,
    PATHCHOICE_FLAG    = 2,
    PATHCHOICE_COUNTER = 3,
    PATHCHOICE_RANDOM  = 4,
    PATHCHOICE_ALWAYS  = 5,
    PATHCHOICE_END     = 6,
    PATHCHOICE_TURN    = 7
} PathChoiceType;

typedef enum PathEventType {
    PATHEV_NOTE     = 0x1A,
    PATHEV_SPEED    = 0x1B,
    PATHEV_VARIANCE = 0x1C,
    PATHEV_LEAVE    = 0x1D,
    PATHEV_TARGET   = 0x20,
    PATHEV_WAIT     = 0x22,
    PATHEV_PITCH    = 0x23,
    PATHEV_RECORD   = 0x4E
} PathEventType;

typedef enum LevelId {
    LEVEL_MOS_EISLEY         = 0,
    LEVEL_BARKHESH           = 1,
    LEVEL_NONNAH             = 2,
    LEVEL_CORELLIA           = 3,
    LEVEL_GERRARD_V          = 4,
    LEVEL_JADE_MOON          = 5,
    LEVEL_CONSTRUCTION_YARDS = 6,
    LEVEL_KILE_II            = 7,
    LEVEL_KESSEL_1           = 8,
    LEVEL_KESSEL_2           = 9,
    LEVEL_TALORAAN           = 10,
    LEVEL_FEST               = 11,
    LEVEL_CHANDRILA          = 12,
    LEVEL_SULLUST            = 13,
    LEVEL_MOFF_SEERDON       = 14,
    LEVEL_CALAMARI           = 15,
    LEVEL_BONUS_1            = 16,
    LEVEL_BONUS_2            = 17,
    LEVEL_BONUS_3            = 18,
    LEVEL_TEST               = 19
} LevelId;

typedef enum CraftId {
    CRAFT_XWING   = 0,
    CRAFT_YWING   = 1,
    CRAFT_AWING   = 2,
    CRAFT_VWING   = 3,
    CRAFT_SPEEDER = 4,
    CRAFT_FALCON  = 5,
    CRAFT_TIE     = 6,
    CRAFT_T16     = 7,
    CRAFT_NABOO   = 8
} CraftId;

typedef enum LoopMode {
    LOOPMODE_PLAY        = 0,
    LOOPMODE_DEATH       = 1,
    LOOPMODE_ENDING_WIN  = 3,
    LOOPMODE_ENDING_LOSE = 4,
    LOOPMODE_PAUSED      = 5,
    LOOPMODE_QUIT_FADE   = 6,
    LOOPMODE_CUTSCENE    = 7
} LoopMode;

typedef enum MissionResult {
    MISSION_RESULT_FAILED_RETRY = 0,
    MISSION_RESULT_SUCCESS      = 1,
    MISSION_RESULT_RESTART      = 2,
    MISSION_RESULT_GAME_OVER    = 3,
    MISSION_RESULT_QUIT         = 4,
    MISSION_RESULT_QUIT_DEMO    = 5,
    MISSION_RESULT_FRONTEND     = 6
} MissionResult;

typedef enum ShotType {
    SHOT_LASER         = 0,
    SHOT_LASER_HOMING  = 1,
    SHOT_LASER_GREEN   = 2,
    SHOT_LASER_ATST    = 3,
    SHOT_LASER_TIE     = 4,
    SHOT_LASER_ATAT    = 5,
    SHOT_LASER_TROOPER = 6,
    SHOT_NONE          = 7,
    SHOT_BOMB          = 8,
    SHOT_AI_BOMB       = 9,
    SHOT_MISSILE       = 10,
    SHOT_AI_MISSILE    = 11,
    SHOT_ION           = 12,
    SHOT_TORPEDO       = 13,
    SHOT_CLUSTER       = 14
} ShotType;

typedef enum ShotModify {
    SHOTMOD_TARGET       = 0,
    SHOTMOD_DAMAGE       = 1,
    SHOTMOD_RANGE        = 2,
    SHOTMOD_MAX_SPEED    = 3,
    SHOTMOD_HOME_DELAY   = 4,
    SHOTMOD_CLUSTER_PART = 5,
    SHOTMOD_RADIUS       = 6
} ShotModify;

typedef enum ShotClass {
    SHOTCLASS_LASER   = 0x1000,
    SHOTCLASS_ION     = 0x1001,
    SHOTCLASS_MISSILE = 0x1002,
    SHOTCLASS_TORPEDO = 0x1003,
    SHOTCLASS_CLUSTER = 0x1004,
    SHOTCLASS_BOMB    = 0x1005
} ShotClass;

typedef enum SecondaryType {
    SECONDARY_CHARGED        = 1,
    SECONDARY_MISSILE        = 2,
    SECONDARY_HOMING_MISSILE = 3,
    SECONDARY_BOMB           = 4,
    SECONDARY_TORPEDO        = 5,
    SECONDARY_TOW_CABLE      = 6,
    SECONDARY_CLUSTER        = 7,
    SECONDARY_HOMING_TORPEDO = 8,
    SECONDARY_HOMING_CLUSTER = 9,
    SECONDARY_NONE           = 0xFF
} SecondaryType;

typedef enum SecondaryLockState {
    SECLOCK_IDLE     = 0,
    SECLOCK_ARMING   = 1,
    SECLOCK_READY    = 2,
    SECLOCK_COOLDOWN = 3,
    SECLOCK_WAIT     = 4
} SecondaryLockState;

typedef enum SecondaryChargeState {
    SECCHARGE_IDLE     = 0,
    SECCHARGE_CHARGING = 1,
    SECCHARGE_WAIT     = 2
} SecondaryChargeState;

typedef enum AiMoveMode {
    AIMOVE_NONE     = 0,
    AIMOVE_PATH     = 1,
    AIMOVE_ROAM     = 2,
    AIMOVE_ROAM_BOX = 3,
    AIMOVE_CHASE    = 4
} AiMoveMode;

typedef enum AiTargetClass {
    AITARGET_PLAYER        = 0,
    AITARGET_GROUND        = 1,
    AITARGET_AIR           = 2,
    AITARGET_BUILDING      = 3,
    AITARGET_ANY           = 4,
    AITARGET_MARKED        = 5,
    AITARGET_NONE          = 6,
    AITARGET_IDLE_PLAYER   = 7,
    AITARGET_IDLE_GROUND   = 8,
    AITARGET_IDLE_AIR      = 9,
    AITARGET_IDLE_BUILDING = 10
} AiTargetClass;

typedef enum CraftAction {
    ACT_PAUSE            = 0,
    ACT_NEXT_VIEW        = 1,
    ACT_REAR_VIEW        = 2,
    ACT_LOOK             = 3,
    ACT_VIEW_SLOT_5      = 4,
    ACT_VIEW_SLOT_1      = 5,
    ACT_VIEW_SLOT_2      = 6,
    ACT_MENU_UP          = 7,
    ACT_MENU_DOWN        = 8,
    ACT_BRAKE            = 9,
    ACT_AIRBRAKE_L       = 10,
    ACT_AIRBRAKE_R       = 11,
    ACT_BOOST            = 0x0C,
    ACT_FIRE             = 0x0D,
    ACT_SECONDARY        = 0x0E,
    ACT_FIRE_MODE        = 0x0F,
    ACT_VIEW             = 0x10,
    ACT_SPECIAL          = 0x11,
    ACT_LOOK_YAW_PLUS    = 0x16,
    ACT_LOOK_YAW_MINUS   = 0x17,
    ACT_LOOK_PITCH_MINUS = 0x18,
    ACT_LOOK_PITCH_PLUS  = 0x19,
    ACT_VIEW_LEFT        = 0x1A,
    ACT_VIEW_RIGHT       = 0x1B,
    ACT_VIEW_FRONT       = 0x1C,
    ACT_VIEW_SLOT_9      = 0x1D,
    ACT_VIEW_SLOT_11     = 0x1E,
    ACT_VIEW_SLOT_10     = 0x1F,
    ACT_VIEW_SLOT_12     = 0x20,
    ACT_VIEW_TOGGLE      = 0x21
} CraftAction;

typedef enum CraftStatusFlag {
    CRAFTST_PLAYER        = 0x001,
    CRAFTST_OUT_OF_BOUNDS = 0x002,
    CRAFTST_DYING         = 0x008,
    CRAFTST_CRASHED       = 0x010,
    CRAFTST_EXPLODED      = 0x020,
    CRAFTST_INVULN        = 0x040,
    CRAFTST_NO_SHADOW     = 0x080,
    CRAFTST_HIDDEN        = 0x100,
    CRAFTST_FLIPPING      = 0x200
} CraftStatusFlag;

typedef enum LoopFlag {
    LOOP_PAUSED          = 0x001,
    LOOP_CUTSCENE_CAM    = 0x004,
    LOOP_FIXED_CAMERA    = 0x008,
    LOOP_EXIT            = 0x040,
    LOOP_DISPLAYS_OFF    = 0x080,
    LOOP_NO_HUD          = 0x100,
    LOOP_LEVEL10         = 0x200,
    LOOP_FIRE_ON_RELEASE = 0x400
} LoopFlag;

typedef enum PlayerCtrlFlag {
    CTRLF_ALT_MODE         = 0x0000001,
    CTRLF_AUTO_PITCH       = 0x0000002,
    CTRLF_AUTO_LEVEL       = 0x0000004,
    CTRLF_INVERT_PITCH     = 0x0000008,
    CTRLF_DISPLAYS         = 0x0000010,
    CTRLF_COCKPIT          = 0x0000020,
    CTRLF_NO_FREE_CAMERA   = 0x0000040,
    CTRLF_LINEAR_STICK     = 0x0000080,
    CTRLF_CROSSHAIRS       = 0x0000100,
    CTRLF_LOOK_CENTRE      = 0x0000200,
    CTRLF_ADV_BLASTERS     = 0x0000400,
    CTRLF_ADV_MISSILES     = 0x0000800,
    CTRLF_SEEKER_MISSILES  = 0x0001000,
    CTRLF_ADV_TORPEDOES    = 0x0002000,
    CTRLF_SEEKER_TORPEDOES = 0x0004000,
    CTRLF_SEEKER_CLUSTER   = 0x0008000,
    CTRLF_ADV_BOMBS        = 0x0010000,
    CTRLF_ADV_SHIELD       = 0x0020000,
    CTRLF_FALCON           = 0x0040000,
    CTRLF_TIE              = 0x0080000,
    CTRLF_ALL_CRAFT        = 0x0100000,
    CTRLF_LEVEL_16         = 0x0200000,
    CTRLF_LEVEL_17         = 0x0400000,
    CTRLF_LEVEL_18         = 0x0800000,
    CTRLF_NO_CRASH         = 0x1000000,
    CTRLF_ROLL_BUTTON      = 0x2000000,
    CTRLF_SHOW_POSITION    = 0x8000000,
    CTRLF_SHOW_AREAS       = 0x10000000
} PlayerCtrlFlag;

#define RS_NODE_NIL 0xFFFF

#endif /* RS_ENUMS_H */
