/* Merged Pure-C TU: ovl1/ui/title_frontend (88 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

enum TitleLoopState {
    TITLE_STATE_MENU              = 0,
    TITLE_STATE_SCREEN_OUT        = 1,
    TITLE_STATE_STAR_WIPE         = 2,
    TITLE_STATE_FADE_GAME         = 3,
    TITLE_STATE_CONTROLLER        = 4,
    TITLE_STATE_BIOGRAPHY         = 5,
    TITLE_STATE_SAVE_SLOTS        = 6,
    TITLE_STATE_NEW_PILOT         = 7,
    TITLE_STATE_NEW_PILOT_CONFIRM = 8,
    TITLE_STATE_SLOT_CANCEL       = 9,
    TITLE_STATE_SLOT_EXIT         = 10,
    TITLE_STATE_ERASE_CONFIRM     = 11,
    TITLE_STATE_ERASE_CARD        = 12,
    TITLE_STATE_PASSCODE          = 13,
    TITLE_STATE_PASSCODE_EXIT     = 14,
    TITLE_STATE_HIGHSCORE         = 15,
    TITLE_STATE_RESET_CONFIRM     = 16,
    TITLE_STATE_VOLUME_SLIDER     = 17
};

enum MenuPageId {
    MENUPAGE_TITLE            = 0,
    MENUPAGE_SAVE_SLOTS       = 1,
    MENUPAGE_OPTIONS          = 2,
    MENUPAGE_GAME_OPTIONS     = 3,
    MENUPAGE_HIGHSCORES       = 4,
    MENUPAGE_CONTROLLER       = 5,
    MENUPAGE_AUDIO            = 6,
    MENUPAGE_PASSCODE         = 7,
    MENUPAGE_BIOGRAPHY        = 8,
    MENUPAGE_LANGUAGE         = 9,
    MENUPAGE_ERASE_HIGHSCORES = 10,
    MENUPAGE_BONUS            = 11,
    MENUPAGE_CONCERT_HALL     = 12,
    MENUPAGE_CUTSCENES        = 13
};

enum MenuItemType {
    MENUITEM_NONE              = 0,
    MENUITEM_SUBMENU           = 1,
    MENUITEM_START_GAME        = 2,
    MENUITEM_SELECT_SLOT       = 3,
    MENUITEM_OPTION_TOGGLE     = 5,
    MENUITEM_BIO_BACK          = 6,
    MENUITEM_BIO_PREV          = 7,
    MENUITEM_BIO_NEXT          = 8,
    MENUITEM_ERASE_SLOT        = 9,
    MENUITEM_CONFIRM_NEW_PILOT = 11,
    MENUITEM_CANCEL_NEW_PILOT  = 12,
    MENUITEM_RESET_GAME_OPTS   = 14,
    MENUITEM_RESET_AUDIO_OPTS  = 15,
    MENUITEM_CONFIRM_RESET     = 16,
    MENUITEM_CANCEL_RESET      = 17,
    MENUITEM_PASSCODE_SUBMIT   = 18,
    MENUITEM_PASSCODE_BACK     = 19,
    MENUITEM_PASSCODE_FIELD    = 20,
    MENUITEM_VOL_MUSIC         = 21,
    MENUITEM_VOL_SFX           = 22,
    MENUITEM_VOL_SPEECH        = 23,
    MENUITEM_LANGUAGE          = 24,
    MENUITEM_BACK              = 25,
    MENUITEM_BONUS_ENDING      = 26,
    MENUITEM_ERASE_HIGHSCORES  = 27,
    MENUITEM_JUKEBOX_PREV      = 28,
    MENUITEM_JUKEBOX_NEXT      = 29,
    MENUITEM_JUKEBOX_PLAY      = 30
};

enum OptionsResetKind {
    RESET_KIND_GAME_OPTIONS  = 0,
    RESET_KIND_AUDIO_OPTIONS = 1
};

enum BioStage {
    BIO_STAGE_LOAD        = 0,
    BIO_STAGE_WAIT_STREAM = 1,
    BIO_STAGE_FADE_IN     = 2,
    BIO_STAGE_ACTIVE      = 3,
    BIO_STAGE_FADE_OUT    = 4
};

enum NewPilotStage {
    NEWPILOT_STAGE_FADE_OUT  = 0,
    NEWPILOT_STAGE_WAIT_CARD = 1,
    NEWPILOT_STAGE_ENTRY     = 2
};

enum EraseCancelStage {
    ERASE_CANCEL_IDLE      = 0,
    ERASE_CANCEL_FADE_OUT  = 1,
    ERASE_CANCEL_WAIT_CARD = 2,
    ERASE_CANCEL_DONE      = 3
};

enum EraseCardStage {
    ERASE_CARD_FADE_OUT  = 0,
    ERASE_CARD_WAIT_LOAD = 1
};

enum ResetConfirmStage {
    RESET_STAGE_FADE_OUT = 0,
    RESET_STAGE_FADE_IN  = 1,
    RESET_STAGE_PROMPT   = 2,
    RESET_STAGE_DISMISS  = 3,
    RESET_STAGE_RESTORE  = 4
};

enum VolumeSliderStage {
    VOL_STAGE_INIT     = 0,
    VOL_STAGE_FADE_IN  = 1,
    VOL_STAGE_ADJUST   = 2,
    VOL_STAGE_FADE_OUT = 3
};

enum SaveSlotBgState {
    SLOT_BG_STREAMING = 0,
    SLOT_BG_FADE_OUT  = 1,
    SLOT_BG_FADE_IN   = 2,
    SLOT_BG_READY     = 3,
    SLOT_BG_QUEUED    = 4
};

enum StarWipeDir {
    WIPE_DIR_LEFT_TO_RIGHT = 0,
    WIPE_DIR_RIGHT_TO_LEFT = 1,
    WIPE_DIR_TOP_TO_BOTTOM = 2,
    WIPE_DIR_BOTTOM_TO_TOP = 3
};

enum StarWipeStrip {
    WIPE_STRIP_LEADING  = 0,
    WIPE_STRIP_TRAILING = 1,
    WIPE_STRIP_SOLID    = 2
};

enum TitleConfirmState {
    CONFIRM_STATE_FADE_OUT = 0,
    CONFIRM_STATE_FADE_IN  = 1,
    CONFIRM_STATE_INPUT    = 2
};

enum HighScorePhase {
    HS_PHASE_BUILD    = 0,
    HS_PHASE_FADE_IN  = 1,
    HS_PHASE_HOLD     = 2,
    HS_PHASE_FADE_OUT = 3
};

enum TallyLoopState {
    TALLY_STATE_FADE_BANNER = 0,
    TALLY_STATE_WAIT_BANNER = 1,
    TALLY_STATE_FADE_STATS  = 2,
    TALLY_STATE_SHOW_STATS  = 3,
    TALLY_STATE_EXIT_WIPE   = 5
};

enum MedalTier {
    MEDAL_TIER_NONE   = 0,
    MEDAL_TIER_BRONZE = 1,
    MEDAL_TIER_SILVER = 2,
    MEDAL_TIER_GOLD   = 3
};

enum TallyCriteriaRow {
    TALLY_CRIT_TIME       = 0,
    TALLY_CRIT_KILLS      = 1,
    TALLY_CRIT_ACCURACY   = 2,
    TALLY_CRIT_FRIENDLIES = 3,
    TALLY_CRIT_BONUSES    = 4
};

enum CreditsRunState {
    CREDITS_RUN_ACTIVE    = 0,
    CREDITS_RUN_FADE_OUT  = 1,
    CREDITS_RUN_WAIT_FADE = 2
};

enum CreditsPageState {
    CREDITS_PAGE_LOAD     = 0,
    CREDITS_PAGE_FADE_IN  = 1,
    CREDITS_PAGE_HOLD     = 2,
    CREDITS_PAGE_FADE_OUT = 3,
    CREDITS_PAGE_SCROLL   = 4
};

enum IntroLegalState {
    INTRO_STATE_FADE_IN  = 0,
    INTRO_STATE_HOLD     = 1,
    INTRO_STATE_FADE_OUT = 2
};

enum JukeboxLoopState {
    JUKEBOX_STATE_FADE_IN     = 0,
    JUKEBOX_STATE_ACTIVE      = 1,
    JUKEBOX_STATE_SWITCH_MENU = 2,
    JUKEBOX_STATE_FADE_OUT    = 3
};

enum JukeboxSongState {
    JUKEBOX_SONG_IDLE       = 0,
    JUKEBOX_SONG_LOADING    = 1,
    JUKEBOX_SONG_FADING_OUT = 2
};

enum EndingShowcaseState {
    SHOWCASE_STATE_FADE_IN  = 0,
    SHOWCASE_STATE_DISPLAY  = 1,
    SHOWCASE_STATE_FADE_OUT = 2
};

enum PasscodeResult {
    PASSCODE_RESULT_INVALID = 0,
    PASSCODE_RESULT_VALID   = 1
};

typedef struct Color4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct Node {
    F5_PTR_CELL(struct Node) next;
    F5_PTR_CELL(struct Node) prev;
} Node;
typedef struct HalView {
    F5_PTR_CELL(void) root;
    F5_PTR_CELL(void) lights;
    F5_PTR_CELL(void) bitmaps;
    F5_PTR_CELL(void) backBitmaps;
    s32 width, height, originX, originY;
    f32 fov, nearZ, farZ;
    s32 viewMtx;
} HalView;
typedef struct FontLayer {
    u8 pad00[0x08];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) mats;
    s32 positions;
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    Color4 color;
} FontLayer;
typedef struct Backdrop {
    u8 pad00[0x30];
    u16 shadowW;
    u16 shadowH;
} Backdrop;
typedef struct SaveSlot {
    F5_PTR_CELL(Backdrop) picture;
    s16 x;
    s16 y;
    f32 posScale;
    F5_PTR_CELL(void) savedGame;
    char name[4];
    u8 active;
    u8 isSpecial;
    u8 isLoaded;
    u8 pad17;
    f32 fade;
    f32 scale;
    u8 reqId;
    char bgName[0x20];
    u8 state;
    u8 pad42[2];
    f32 rot;
} SaveSlot;
typedef struct MenuOff {
    s16 x;
    s16 y;
} MenuOff;
typedef struct MenuPage {
    F5_PTR_CELL(char) title;
    u8 pageId;
    u8 backPage;
    u8 pad06[2];
    F5_PTR_CELL(char) items[8];
    u8 itemType[8];
    MenuOff offset[8];
    s16 titleOffX;
    s16 titleOffY;
    f32 scale[8];
    s32 itemParam[8];
    u8 selected;
    u8 count;
    s16 baseY;
    u16 activeMask;
    u8 pad9A[2];
    f32 shadow;
    f32 phase;
    u8 padA4[0x54];
} MenuPage;
typedef struct OptDef {
    u16 offText;
    u16 onText;
    u8 global;
    u8 pad05;
    u16 bit;
    u16 page;
    u8 pad0A;
    u8 slotMode;
} OptDef;
typedef struct GalleryEntry {
    u16 textId;
    u8 pad02[2];
    F5_PTR_CELL(char) picture;
    u16 width;
    u16 height;
    u16 x;
    u16 y;
    s16 titleOffX;
    u16 bioTextId;
    u16 firstLineTextId;
    u16 lineCount;
    u16 speech[6];
} GalleryEntry;
typedef struct GameInfo {
    u8 pad00[0x05];
    u8 controlScheme;
    u8 language;
    u8 pad07[0x05];
    u32 playerCtrlFlags[1];
    u32 flags;
    u32 pad14;
    u32 progress;
    u32 pad1C;
    u8 volume[4];
    u8 rank;
} GameInfo;
typedef struct WheelObj {
    u8 pad00[0x14EC];
    f32 speed;
    u8 pad14F0[4];
    f32 time;
} WheelObj;
typedef struct StarMesh {
    u8 pad00[0x04];
    Node node;
    u8 pad0C[0x14];
    f32 local[12];
} StarMesh;
typedef struct StarObj {
    u8 pad00[0x14];
    F5_PTR_CELL(StarMesh) mesh;
} StarObj;
typedef struct HighScoreState {
    u8 phase;
} HighScoreState;
typedef struct {
    u8 pad0[0x24];
    f32 scaleX;
    f32 scaleY;
    Color4 color;
} FontLayerScaleColor;
typedef struct {
    u8 pad0[8];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) mats;
    s32 positions;
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} Sprite;
typedef struct {
    u8 pad0[0x18];
    u32 progressFlags;
} GameInfoProgress;
typedef struct {
    u8 pad0[4];
    u8 active;
    u8 lastLevel;
} SaveData;
typedef struct {
    char s[4];
} Name4;
typedef struct {
    s32 picture;
    u8 pad04[8];
    F5_PTR_CELL(SaveData) data;
    char name[4];
    u8 active;
    u8 pad15[3];
    f32 fade;
    f32 scale;
    u8 pad20[0x28];
} SaveSlotState;
typedef struct Layer {
    u8 pad00[0x14];
    u32 flags;
    u8 pad18[0x17];
    u8 alpha;
} Layer;
typedef struct BgSlot {
    F5_PTR_CELL(void) bd;
    u8 pad04[0x11];
    u8 isSpecial;
    u8 ready;
    u8 pad17;
    f32 fade;
    f32 scale;
    u8 reqId;
    char name[0x20];
    u8 state;
    u8 pad42[6];
} BgSlot;
typedef struct SaveCard {
    u8 pad00[0x0C];
    s32 savedGame;
    char name[4];
    u8 active;
    u8 pad15[0x33];
} SaveCard;
typedef struct SaveMenu {
    u8 pad00[0x08];
    F5_PTR_CELL(char) s0;
    F5_PTR_CELL(void) s1;
    F5_PTR_CELL(char) s2;
    F5_PTR_CELL(char) s3;
} SaveMenu;
typedef struct SaveCardLayer {
    u8 pad00[0x18];
    f32 x;
    f32 y;
    u8 pad20[0x04];
    f32 sx;
    f32 sy;
} SaveCardLayer;
typedef struct SaveCardLayout {
    F5_PTR_CELL(void) bd;
    s16 x;
    s16 y;
    f32 scale;
    u8 pad0C[0x3C];
} SaveCardLayout;
typedef struct {
    s32 root, lights, bitmaps, backBitmaps;
    s32 width, height, originX, originY;
    f32 fov, nearZ, farZ;
    s32 viewMtx;
} HalViewInit;
typedef struct {
    s32 pad[3];
    s32 flags;
} SubNode;
typedef struct {
    f32 m[12];
} HalMatrix;
typedef struct HalMtxNode {
    F5_PTR_CELL(struct HalMtxNode) next;
    F5_PTR_CELL(struct HalMtxNode) prev;
    u8 pad08[0x14];
    HalMatrix mtx;
} HalMtxNode;
typedef struct {
    F5_PTR_CELL(HalMtxNode) root;
} HalViewMtx;
typedef struct Mtx {
    f32 m[12];
} Mtx;
typedef struct ObjNode {
    F5_PTR_CELL(struct ObjNode) next;
    F5_PTR_CELL(struct ObjNode) prev;
    u8 pad08[0x14];
    Mtx mtx;
} ObjNode;
typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct ListNode {
    F5_PTR_CELL(struct ListNode) next;
    F5_PTR_CELL(struct ListNode) prev;
} ListNode;
typedef struct View {
    F5_PTR_CELL(ListNode) root;
    F5_PTR_CELL(void) light;
} View;
typedef struct ModelInst {
    u8 pad00[0xC];
    ListNode node;
    u8 pad14[0x14];
    u8 mtx[0x30];
} ModelInst;
typedef struct LightDef {
    u8 pad00[0x70];
    Vec3 dir;
} LightDef;
typedef struct {
    u8 pad0[0xC];
    Node node;
    u8 pad14[0x14];
    s32 mtx[16];
} ModelInstMtx;
typedef struct {
    u8 pad0[4];
    s16 x;
    s16 y;
    f32 posScale;
    u8 pad0C[9];
    u8 active;
    u8 pad16[2];
    f32 fade;
    f32 scale;
    u8 pad20[0x24];
    f32 rot;
} SaveSlotScroll;
typedef struct MenuPageLayout {
    F5_PTR_CELL(char) title;
    u8 pageId;
    u8 backPage;
    u8 pad06[2];
    F5_PTR_CELL(char) items[8];
    u8 itemType[8];
    MenuOff offset[8];
    s16 titleOffX;
    s16 titleOffY;
    f32 scale[8];
    s32 itemParam[8];
    u8 selected;
    u8 count;
    s16 baseY;
    u16 activeMask;
    u8 pad9A[2];
    f32 scrollY;
    u8 padA0[4];
    s32 fadeTimer;
    u8 padA8[4];
    s32 hintText;
    u8 padB0[0x40];
    f32 titleX;
    f32 titleY;
} MenuPageLayout;
typedef struct FontLayerPos {
    u8 pad00[0x18];
    f32 x;
    f32 y;
} FontLayerPos;
typedef struct GalleryEntryTitle {
    u16 textId;
    u8 pad02[0xE];
    s16 titleOffX;
    u8 pad12[0x12];
} GalleryEntryTitle;
typedef struct CodeEntry {
    F5_PTR_CELL(char) name;
    u32 cheatFlag;
} CodeEntry;
typedef struct {
    u16 offText;
    u16 onText;
    u8 kind;
    u8 subKind;
    u16 bit;
    u16 value;
    u8 auxA;
    u8 auxB;
} OptDefFind;
typedef struct {
    u8 pad0[0xC];
    u32 flags[4];
    u8 pad1C[7];
    u8 expansionPak;
} GameInfoFlags;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) text[8];
    u8 type[8];
    u8 pad30[0x44];
    u32 idx[8];
} Menu;
typedef struct FontLayerMenu {
    u8 pad00[0x14];
    u32 flags;
    f32 x;
    f32 y;
    u8 pad20[0xC];
    u8 rgba[4];
} FontLayerMenu;
typedef struct MenuUpdateState {
    u32 pad00;
    u8 screen;
    u8 pad05[0x23];
    u8 kind[0x6C];
    u8 selected;
    u8 count;
    u8 pad96[2];
    u16 mask;
    u16 pad9A;
    f32 shadow;
    f32 phase;
    u8 padA4[0xC];
    f32 itemX[16];
    f32 titleX;
} MenuUpdateState;
typedef struct 
{
  u8 pad0[8];
  F5_PTR_CELL(void) text[8];
  u8 type[8];
  struct 
  {
    s16 x;
    s16 y;
  } pos[8];
  u8 pad50[4];
  f32 scale[8];
  u8 pad74[0x20];
  u8 sel;
  u8 count;
  s16 baseY;
  u16 mask;
  u8 pad9A[2];
  s32 confirmResult;
  u8 padA0[0x10];
  f32 posX[8];
  f32 posY[8];
} MenuConfirmState;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) text[8];
    u8 type[8];
    struct { s16 x; s16 y; } pos[8];
    u8 pad50[4];
    f32 scale[8];
    u8 pad74[0x20];
    u8 sel;
    u8 count;
    s16 baseY;
    u16 mask;
    u8 pad9A[2];
    s32 confirmResult;
    u8 padA0[0x10];
    f32 posX[8];
    f32 posY[8];
    u8 padF0[8];
} MenuSetupState;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) text[8];
    u8 type0;
    u8 type1;
    u8 type2;
    u8 type3;
    u8 type4;
    u8 pad2D[3];
    struct { s16 x; s16 y; } pos[8];
    u8 pad50[4];
    f32 scale[8];
    u8 pad74[0x20];
    u8 sel;
    u8 count;
    s16 baseY;
    u8 pad98[4];
    s32 confirmResult;
    u8 padA0[0x10];
    f32 posX[8];
    f32 posY[8];
} MenuDiffState;
typedef struct OptDefState {
    u16 offText;
    u16 onText;
    u8 kind;
    u8 pad05;
    u16 bit;
    u32 param;
} OptDefState;
typedef struct SaveGlobal {
    u8 pad00[0x0C];
#ifdef PC_PORT
    /* On N64 big-endian, byte +7 is the low byte of u32 mask[1]; on little-endian
     * PC hosts, the low byte of u32 mask[1] sits at byte +4. */
    union { u32 mask[2]; struct { u8 pad[4]; u8 b; u8 pad2[3]; } s; } u;
#else
    union { u32 mask[2]; struct { u8 pad[7]; u8 b; } s; } u;
#endif
} SaveGlobal;
typedef struct OptMenu {
    u8 pad00[0x08];
    F5_PTR_CELL(void) items[8];
    u8 types[8];
    u8 pad30[0x44];
    s32 ids[8];
    u8 pad94;
    u8 count;
    s16 yBase;
} OptMenu;
typedef struct TileBuf {
    u8 pad00[0x8];
    u16 w;
    u16 h;
    F5_PTR_CELL(u16) tiles;
} TileBuf;
typedef struct ImgObj {
    u8 pad00[0xC];
    F5_PTR_CELL(TileBuf) buf;
    u8 pad10[0x4];
    F5_PTR_CELL(u16) aux;
} ImgObj;
typedef struct WipeState {
    f32 pos;
    F5_PTR_CELL(ImgObj) imgA;
    F5_PTR_CELL(ImgObj) imgB;
    u8 dir;
    u8 pad0D[3];
    s32 lastCol;
} WipeState;
typedef struct {
    s32 flags;
    s32 offsets;
    s32 matFlags;
    s16 idx[4];
    s16 pad14;
    s16 v0;
    s16 pad18;
    s16 v1;
    s16 pad1C;
    s16 v2;
    s16 pad20;
    s16 v3;
    Color4 c[4];
} QuadPrim;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(void) nodeObj;
    u8 pad18[8];
    s32 mtx[12];
    u8 objHdr[0xC];
    s32 objFlags;
    s32 pad60;
    s32 numVerts;
    u8 pad68[8];
    F5_PTR_CELL(void) meshPtr;
    F5_PTR_CELL(void) vertsPtr;
    u8 pad78[0x34];
    u8 meshHdr[8];
    F5_PTR_CELL(void) primsPtr;
    s32 numPrims;
    QuadPrim prims[48];
    u8 verts[0x900];
} StarField;
typedef struct TileSurf {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
} TileSurf;
typedef struct StarBackdrop {
    u8 pad00[0xC];
    F5_PTR_CELL(TileSurf) surf;
} StarBackdrop;
typedef struct TitleQuad {
    u8 pad00[8];
    u32 material;
    u8 pad0C[8];
    u16 uv[4][2];
    u8 rgba[4][4];
} TitleQuad;
typedef struct StarfieldMesh {
    u16 numTiles;
    u8 pad02[0x62];
    u32 numVerts;
    u8 pad68[0x50];
    u32 numPolys;
    TitleQuad tiles[48];
    Vec3 verts[192];
} StarfieldMesh;
typedef struct Star {
    f32 time;
    F5_PTR_CELL(StarBackdrop) shown;
    F5_PTR_CELL(StarBackdrop) next;
    u8 mode;
    u8 pad0D[3];
    s32 lastCol;
    F5_PTR_CELL(StarfieldMesh) mesh;
} Star;
typedef Color4 Rgba;
typedef struct CtrlDef {
    f32 x0, y0;
    f32 x1, y1;
    f32 x2, y2;
} CtrlDef;
typedef struct Quad34 {
    u32 flags;
    u32 offsets;
    u32 matFlags;
    u16 idx[4];
    u8 pad14[0x10];
    Rgba c0;
    Rgba c1;
    Rgba c2;
    Rgba c3;
} Quad34;
typedef struct CtrlBtn {
    u8 pad00[0x20];
    f32 anchorX, anchorY;
    f32 labelOffX, labelOffY;
    f32 targetX, targetY;
    u8 pad38[0x10];
    F5_PTR_CELL(void) nodeObj;
    u8 pad4C[8];
    u8 mtx[0x30];
    u8 objHdr[0xC];
    u32 objFlags;
    u8 pad94[4];
    u32 numVerts;
    u8 pad9C[8];
    F5_PTR_CELL(void) meshPtr;
    F5_PTR_CELL(Vec3) vertsPtr;
    u8 padAC[0x34];
    u8 meshHdr[8];
    F5_PTR_CELL(void) primsPtr;
    u32 numPrims;
    Quad34 q[2];
    Vec3 boxVerts[4];
    Vec3 lineVerts[4];
} CtrlBtn;
typedef struct {
    char text[0x30];
    f32 x;
    f32 y;
    u8 pad38[0x180];
} KeyEntry;
typedef struct {
    u16 btnBit;
    u16 idx;
    s32 key;
} KeyMap;
typedef struct {
    s16 x;
    s16 y;
} Pos16;
typedef struct {
    u8 pad0[8];
    u16 count;
    u8 pad0A[2];
    F5_PTR_CELL(u16) mats;
    F5_PTR_CELL(Pos16) pos;
    u8 pad14[4];
    f32 x;
    f32 y;
} FontSprite;
typedef struct CtrlBtnQuadAlpha {
    u8 pad00[0x27];
    u8 a0;
    u8 pad28[3];
    u8 a1;
    u8 pad2C[3];
    u8 a2;
    u8 pad30[3];
    u8 a3;
} CtrlBtnQuadAlpha;
typedef struct CtrlBtnFade {
    u8 pad00[0x38];
    ListNode node;
    u8 pad40[0x50];
    u32 flags;
    u8 pad94[0x5C];
    CtrlBtnQuadAlpha q0;
    CtrlBtnQuadAlpha q1;
    u8 pad158[0x60];
} CtrlBtnFade;
typedef struct Quad38 {
    u32 flags;
    u32 offsets;
    u32 matTex;
    u16 idx[4];
    u8 pad14[4];
    u16 u0;
    u16 v0;
    u16 u1;
    u16 v1;
    u16 u2;
    u16 v2;
    Rgba c0;
    Rgba c1;
    Rgba c2;
    Rgba c3;
    s16 glyphIdx;
    u16 pad36;
} Quad38;
typedef struct PasscodeWheelObj {
    u8 pad00[0x10];
    F5_PTR_CELL(void) nodeAObj;
    u8 pad14[0x8];
    u8 mtxA[0x40];
    F5_PTR_CELL(void) nodeBObj;
    u8 pad60[0x8];
    u8 mtxB[0x30];
    u8 objAHdr[0xC];
    u32 objAFlags;
    u8 padA8[4];
    u32 objANumVerts;
    u32 objANumNorms;
    u8 padB4[4];
    F5_PTR_CELL(void) objAMeshPtr;
    F5_PTR_CELL(void) objAVertsPtr;
    F5_PTR_CELL(void) objANormsPtr;
    u8 padC4[0x30];
    u8 objBHdr[0xC];
    u32 objBFlags;
    u8 pad104[4];
    u32 objBNumVerts;
    u32 objBNumNorms;
    u8 pad110[4];
    F5_PTR_CELL(void) objBMeshPtr;
    F5_PTR_CELL(void) objBVertsPtr;
    F5_PTR_CELL(void) objBNormsPtr;
    u8 pad120[0x30];
    u8 meshAHdr[8];
    F5_PTR_CELL(void) meshAPrimsPtr;
    u32 meshANumPrims;
    u8 meshBHdr[8];
    F5_PTR_CELL(void) meshBPrimsPtr;
    u32 meshBNumPrims;
    Quad38 qA[29];
    Quad38 qB[29];
    u8 verts[0x570];
    u8 norms[0x174];
} PasscodeWheelObj;
typedef struct RingObj {
    u8 pad00[0xA4];
    u32 flags;
    u8 padA8[0xD78];
    Vec3 verts[116];
    Vec3 norms[29];
} RingObj;
typedef struct {
    u8 pad0[0xC];
    f32 x;
    f32 y;
    f32 z;
    u8 pad18[0xC];
    f32 r;
    f32 g;
    f32 b;
    f32 range;
} HalLight;
typedef struct {
    F5_PTR_CELL(Node) root;
    F5_PTR_CELL(HalLight) lights;
} WheelHalView;
typedef struct {
    u8 pad0[0x27];
    u8 a0;
    u8 pad28[3];
    u8 a1;
    u8 pad2C[3];
    u8 a2;
    u8 pad30[3];
    u8 a3;
    u8 pad34[4];
} WheelQuad;
typedef struct {
    Node node0;
    u8 pad08[0x14];
    HalMatrix mtx0;
    Node node1;
    u8 pad54[0x14];
    HalMatrix mtx1;
    u8 pad98[0xC];
    u32 flagsA4;
    u8 padA8[0x58];
    u32 flags100;
    u8 pad104[0x6C];
    WheelQuad quads[2][29];
    u8 padE20[0x6CC];
    f32 vel;
    f32 angle;
    f32 pulseT;
    f32 posY;
    f32 tiltX;
    u8 sel;
} PasscodeWheelState;
typedef struct {
    u8 pad0[0x18];
    f32 x;
    f32 y;
    u8 pad20[0xF];
    u8 alpha;
} FontLayerAlpha;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(char) text[8];
    u8 type[8];
    struct { s16 x; s16 y; } pos[8];
    u8 pad50[4];
    f32 scale[8];
    u8 pad74[0x20];
    u8 sel;
    u8 count;
    s16 baseY;
    u16 mask;
    u8 pad9A[2];
    s32 confirmResult;
    u8 padA0[4];
    f32 msgFade;
    u8 padA8[4];
    F5_PTR_CELL(char) msg;
    f32 posX[8];
    f32 posY[8];
} MenuConfirmPrompt;
typedef struct {
    s32 picture;
    u8 pad04[8];
    F5_PTR_CELL(void) data;
    char name[4];
    u8 active;
    u8 pad15[3];
    f32 fade;
    f32 scale;
    u8 pad20[0x28];
} SaveSlotConfirm;
typedef struct HighScoreRecord {
    u8 name[3];
    u8 mission;
    union {
        u16 all;
        u8 b[2];
    } score;
    u16 pad06;
} HighScoreRecord;
typedef struct HighScoreScreenState {
    u8 phase;
    s8 first;
    s8 dir;
    u8 pad03;
    f32 time;
    f32 posX[20];
    f32 posY[20];
} HighScoreScreenState;
typedef struct RgbaBytes {
    u8 c[4];
} RgbaBytes;
typedef struct FontLayerFull {
    u8 pad00[0x14];
    u32 flags;
    f32 x;
    f32 y;
    u8 pad20[4];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayerFull;
typedef struct SaveStruct {
    u8 pad00[0x24];
    u8 rank;
} SaveStruct;
typedef struct {
    u8 pad0[0x18];
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} TallySprite;
typedef struct {
    F5_PTR_CELL(void) root;
    s32 lights;
    F5_PTR_CELL(void) bitmaps;
    F5_PTR_CELL(void) backBitmaps;
} TallyHalView;
typedef struct {
    s32 a[4];
} Songs4;
typedef struct {
    s32 pad[2];
    F5_PTR_CELL(SubNode) node;
} NodeMid;
typedef struct {
    u8 pad[0x10];
    F5_PTR_CELL(NodeMid) mid;
} NodeOuter;
typedef struct {
    u8 pad0[0x18];
    Vec3 dir;
    f32 r, g, b;
    u8 pad30[0x28];
} MedalHalLight;
typedef struct {
    F5_PTR_CELL(HalMtxNode) root;
    F5_PTR_CELL(MedalHalLight) lights;
} MedalHalView;
typedef struct {
    u8 pad0[0x28];
    HalMatrix mtx;
} MedalModelInst;
typedef struct {
    u8 pad0[0x24];
    f32 light0X, light0Y, light0Z;
    u8 pad30[0x4C];
    f32 light1X, light1Y, light1Z;
} TitleLightPair;
typedef struct MedalLayer {
    u8 pad00[0x14];
    u32 flags;
    u8 pad18[0x14];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} MedalLayer;
typedef struct {
    u8 pad0[0x14];
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    Color4 color;
} ResultSprite;
typedef struct {
    u8 pad0[6];
    u8 lang;
} GameInfoLang;
typedef struct {
    f32 v[4];
} F32Arr4;
typedef struct {
    s16 a[3];
} Tabs3;
typedef struct {
    u16 a[4];
} Ids4;
typedef struct {
    u32 time;
    u16 kills;
    u8 accuracy;
    u8 friendlies;
    u8 bonuses;
} MedalReq;
typedef struct {
    u32 time;
    u32 shotsFired;
    u32 shotsHit;
    u16 kills;
    u8 friendlies;
    u8 bonuses;
} MedalStats;
typedef struct {
    s8 lives;
    u8 rank;
    u8 pad02[0xA];
    u8 medals[0x14];
} ProfileData;
typedef struct {
    u8 pad0[0x14];
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} MedalBarSprite;
typedef struct {
    F5_PTR_CELL(void) root;
    s32 lights;
    F5_PTR_CELL(void) bitmaps;
    s32 backBitmaps;
} ResultHalView;
typedef struct {
    F5_PTR_CELL(u8) ptr;
    s32 scriptCur;
    f32 timer;
    f32 alpha;
    u32 mask;
    u8 state;
    u8 mode;
    u8 pad16[0x4A];
    u8 endFlag;
} CreditsCtx;
typedef struct FontLayerCredits {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(s16) positions;
    u8 pad14[8];
    f32 y;
    u8 pad20[8];
    f32 scaleY;
} FontLayerCredits;
typedef struct Credits {
    F5_PTR_CELL(u8) text;
    F5_PTR_CELL(u8) script;
    f32 hold;
    u8 pad0C[9];
    u8 scrolls;
    u8 pad16[0x4A];
    u8 isLast;
} Credits;
typedef struct LayerScale {
    u8 pad00[0x24];
    f32 scaleX;
    f32 scaleY;
} LayerScale;
typedef struct CreditsScrollState {
    F5_PTR_CELL(u8) text;
    u8 pad04[0xC];
    u32 mask;
    u8 pad14;
    u8 active;
    u8 pad16[2];
    F5_PTR_CELL(u8) leftBuf;
    F5_PTR_CELL(u8) rightBuf;
    F5_PTR_CELL(u8) centerBufs[14];
    f32 scroll;
    f32 speed;
} CreditsScrollState;
typedef struct S16Vec {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} S16Vec;
typedef struct UvPair {
    u16 u;
    u16 v;
} UvPair;
typedef struct PolyHdr {
    u32 flags;
    u32 layout;
} PolyHdr;
typedef struct PolyList {
    u8 pad00[8];
    F5_PTR_CELL(PolyHdr) polys;
    s32 count;
} PolyList;
typedef struct MeshObj {
    u8 pad00[0x20];
    F5_PTR_CELL(PolyList) polyList;
    F5_PTR_CELL(S16Vec) verts;
    F5_PTR_CELL(S16Vec) norms;
} MeshObj;
typedef struct {
    F5_PTR_CELL(Node) root;
    s32 lights;
    F5_PTR_CELL(void) bitmaps;
    s32 backBitmaps;
} IntroHalView;
typedef struct ScaleTab14 {
    f32 v[14];
} ScaleTab14;
typedef struct YTab14 {
    u16 v[14];
} YTab14;
typedef struct GlobalCfg {
    u8 pad00[0x23];
    u8 expansionPak;
} GlobalCfg;
typedef struct HalNode {
    F5_PTR_CELL(struct HalNode) next;
    F5_PTR_CELL(struct HalNode) prev;
} HalNode;
typedef struct {
    F5_PTR_CELL(HalNode) root;
    F5_PTR_CELL(void) lights;
    F5_PTR_CELL(void) bitmaps;
    F5_PTR_CELL(void) backBitmaps;
} JukeboxHalView;
typedef struct {
    s16 x;
    s16 y;
} MenuPos;
typedef struct {
    u32 titlePtr;
    u8 screen;
    u8 back;
    u8 pad06[2];
    F5_PTR_CELL(char) items[8];
    u8 kind[8];
    MenuPos pos[8];
    u8 pad50[4];
    f32 scale[8];
    s32 value[8];
    u8 selected;
    u8 count;
    s16 baseY;
    u16 mask;
    u8 pad9A[2];
    f32 shadow;
    f32 phase;
    u8 padA4[0x0C];
    f32 layerX[8];
    f32 layerY[8];
} JukeboxMenu;
typedef struct {
    F5_PTR_CELL(u8) name;
    s32 song;
} SongEntry;
typedef struct {
    u16 song;
    u16 group;
} SongGroup;
typedef struct {
    u8 pad00[0x14];
    s32 group;
    s32 song;
    s32 threadId;
} AudioMsg;
typedef struct {
    u8 pad00[0x10];
    u32 flags;
    u32 pad14;
    u32 progressFlags;
} GameInfoJukebox;
typedef struct {
    u8 pad0[0xC];
    Node node;
    u8 pad14[0x14];
    HalMatrix mtx;
} EndingModelInst;
typedef struct {
    s16 kind;
    s16 count;
} GlowObj;
typedef struct {
    u8 state;
    u8 idx;
    u8 pad02[2];
    f32 timer;
    f32 alpha;
    f32 rot;
    F5_PTR_CELL(EndingModelInst) inst;
    F5_PTR_CELL(GlowObj) glow;
    u8 anim[8];
} EndingRec;
typedef struct {
    F5_PTR_CELL(void) path;
    F5_PTR_CELL(char) name;
    f32 scale;
    f32 y;
} EndingModel;
typedef struct {
    F5_PTR_CELL(Node) root;
} EndingHalView;
typedef struct {
    F5_PTR_CELL(EndingHalView) view;
    F5_PTR_CELL(s32) ptrs[4];
    u8 pad14[4];
    Vec3 camPos;
    u8 pad24[0x24];
    F5_PTR_CELL(void) obj;
} EndingDraw;
typedef struct EndingNode {
    F5_PTR_CELL(struct EndingNode) next;
    F5_PTR_CELL(struct EndingNode) prev;
    F5_PTR_CELL(void) parent;
    F5_PTR_CELL(void) child;
    F5_PTR_CELL(void) obj;
    s32 nodeFlags;
    s32 pad18;
    HalMatrix local;
} EndingNode;
typedef struct {
    F5_PTR_CELL(void) source;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    s32 flags;
    F5_PTR_CELL(void) lights;
    s32 numNormals;
    s32 numVerts;
    s32 pad1C;
    s32 prims;
} EndingObj;
typedef struct StarCfg {
    u16 durMs;
    u16 delayMs0;
    u8 pad04[0x0E];
    u8 level0;
    u8 pad13[0x07];
    u8 tapCount;
    u8 mixLevel;
    u8 coeffsOn;
    u8 pad1D;
    u16 coeff0;
    u16 coeff1;
    u16 coeff2;
    u16 coeff3;
} StarCfg;
typedef struct {
    u8 pad[5];
    u8 ctrlType;
    u8 lang;
} GameInfoCtrlLang;
typedef struct SaveSlotFadeRec {
    u8 pad00[0x1C];
    f32 scale;
    u8 pad20[0x28];
} SaveSlotFadeRec;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) text[8];
    u8 pad28[8];
    struct { s16 x; s16 y; } pos[8];
    u8 pad50[4];
    f32 scale[8];
    u8 pad74[0x21];
    u8 count;
    s16 baseY;
    u8 pad98[0x18];
    f32 posX[8];
    f32 posY[8];
} MenuSimpleLayout;
typedef struct 
{
  u8 pad0[0x14];
  u16 firstLineTextId;
  u16 lineCount;
  u8 pad18[0xC];
} BiographyDef;
typedef struct {
    u8 pad0[8];
    s16 cols;
    s16 rows;
    s32 mats;
    s32 positions;
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} FadeSprite;
typedef struct {
    u8 pad0[0xC];
    s32 mats;
} TexObj;
typedef struct BarLayer {
    u8 pad00[0x1C];
    f32 y;
    u8 pad20[0x04];
    f32 scaleX;
    u8 pad28[0x07];
    u8 alpha;
} BarLayer;
typedef struct SliderWidget {
    BarLayer layers[2];
    u8 shadow[0x14];
    s8 flag74;
    u8 pad75[3];
} SliderWidget;
typedef struct JukeboxLoadReq {
    u8 pad00[0x14];
    s32 groupId;
    s32 songId;
    s32 replyQueue;
} JukeboxLoadReq;
typedef struct {
    s32 scriptStart;
    s32 scriptCur;
    u8 pad08[0xC];
    s8 state;
    s8 mode;
    u8 pad16[0x4A];
    s8 endFlag;
} CreditsAllocObj;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(void) lineBufA;
    F5_PTR_CELL(void) lineBufB;
    F5_PTR_CELL(void) arr[14];
    s32 scrollIdx;
    f32 scrollSpeed;
} CreditsScrollBufs;
typedef struct {
    u8 pad[0x18];
    F5_PTR_CELL(void) lineBufA;
    F5_PTR_CELL(void) lineBufB;
    F5_PTR_CELL(void) arr[14];
} CreditsFreeBufs;
typedef struct Shuttle {
    u8 state;
    s8 modelIdx;
    u8 pad02[2];
    s32 phase;
    s32 timer;
    s32 aux;
    s32 inst;
    u8 pad14[0x3C];
} Shuttle;
typedef struct EndingShuttleDef {
    s32 path;
    u8 pad04[0x0C];
} EndingShuttleDef;

extern u8 g_GameVolume[];
extern s32 g_GameThreadId;
extern u16 g_TitleVolumeSpeech[];
extern f32 g_TitleSlotFade;
extern f32 g_TitleEraseFade;
extern u8 g_TitleSlotMenuSet;
extern u8 g_TitlePilotErased;
extern u8 g_TitleSlotFromErase;
extern u8 g_TitleEraseStage;
extern u16 g_TitleVolumeSpeechIds[];
extern u8 g_TitleKeepBackdrop;
extern u8 g_TitleBiographyTurning;
extern u8 g_TitleSpeechMuted;
extern char g_TitleMenuText[];
extern f32 g_TitleFrontendTimer;
extern s8 g_TitleBiographyPage;
extern s8 g_TitleMenuLastItem;
extern F5_PTR_CELL(Backdrop) g_TitlePanelBackdrop;
extern u8 g_TitleCardTextsSet;
extern s8 g_TitleCardTurn;
extern f32 g_TitleCardScroll;
extern f32 g_TitleCardSpeed;
extern f32 g_TitleCardTextFade;
extern f32 g_TitleLettersIn;
extern F5_PTR_CELL(Node) g_TitleLogoNodes;
extern F5_PTR_CELL(WheelObj) g_TitleWheelText;
extern f32 g_TitleHsFade;
extern f32 g_TitleHsFadeSpeed;
extern u16 g_TitleRefMat;
extern u8 g_SpeechVolume;
extern s32 g_RenderFrameCount;
extern F5_PTR_CELL(void) g_TitleHelmetInst;
extern u8 g_HighestLevel;
extern u8 g_language;
extern u32 g_GameProgressFlags;
extern char k_str_title_empty[];
extern u16 g_TitleLanguageText[];
extern char g_TitleEraseTitleText[];
extern MenuPageLayout g_TitleMenuLayout;
extern u8 g_JukeboxSelectedIndex;
extern u8 g_TitleDarkGold[4];
extern MenuSetupState g_TitleMenuCopy;
extern CtrlDef g_TitleControlGeom[14];
extern F5_PTR_CELL(u16) g_TitleControlSchemes[];
extern u16 g_TitleControlOrder[];
extern u16 g_TitleControlTextIds[];
extern KeyMap g_TitleControlButtonIds[14];
extern u16 g_TitleControlLabelTiles[];
extern Pos16 g_TitleControlLabelPos[];
extern Rgba g_TitleBlue;
extern HalLight g_TitleLetterLight;
extern u8 g_TitleConfirmState;
extern u8 g_TitleConfirmCount;
extern f32 g_TitleConfirmFade;
extern u8 g_TitleHsCursorColour[4];
extern char g_TitleHsLineBuf[];
extern u8 g_GameInputLocked;
extern F5_PTR_CELL(Backdrop) g_TitleMedalShadowBackdrop;
extern Color4 g_TitleAmber;
extern s32 g_TitleGreen;
extern s32 g_TitleRed;
extern u16 g_TallyResultText[];
extern u16 g_TallyUnusedCounterA;
extern u16 g_TallyUnusedCounterB;
extern f32 g_TallyUnusedTimer;
extern ProfileData g_GameState;
extern u8 g_SelectedSaveSlot;
extern u8 g_CreditsDone;
extern u16 g_TitleProjCache[64];
extern Vec3 g_TitleProjNorms[64];
extern u8 g_ExpansionPakPresent;
extern u8 g_TitleIntroRed[];
extern F5_PTR_CELL(char) g_TitleIntroLegalLines[2][14];
extern s32 g_JukeboxTaskId;
extern SongGroup g_JukeboxSongGroups[0x5E];
extern u8 g_EndingSongIndex;
extern s32 k_str_ending_imp_shuttle;
extern EndingDraw g_EndingDraw;
extern EndingObj g_EndingObj;
extern s32 g_EndingDrawLists[4];
extern StarCfg g_TitleReverb;
extern StarCfg g_EndingReverb;
extern StarCfg g_CreditsReverb;
extern HighScoreScreenState g_TitleHighScoreState;
extern s32 g_CreditsScriptText;
extern EndingNode g_EndingNode;
extern EndingModel g_EndingShuttleDefs[];
extern GameInfo g_GameInfo;
extern SongEntry g_JukeboxSongs[];
extern F5_PTR_CELL(FontLayer) g_TallyResultLayer;
extern F5_PTR_CELL(Backdrop) g_TitleBackdrop;
extern GalleryEntry g_TitleBiographyDefs[];
extern Color4 g_TitleBlack;
extern s8 g_TitleCardSel;
extern F5_PTR_CELL(void) g_TitleControllerInst;
extern F5_PTR_CELL(void) g_TitleFrontendPool;
extern F5_PTR_CELL(void) g_TitleFrontendPool2;
extern Color4 g_TitleGold;
extern F5_PTR_CELL(Backdrop) g_TitleHsCursor;
extern F5_PTR_CELL(void) g_TitleHsHiddenPool;
extern F5_PTR_CELL(void) g_TitleInfoGlow;
extern Color4 g_TitleLightBlue;
extern F5_PTR_CELL(Backdrop) g_TitleLogoBackdrop;
extern FontLayer g_TitleLogoShadowLayer;
extern F5_PTR_CELL(MedalModelInst) g_TitleMedalInst;
extern F5_PTR_CELL(SubNode) g_TitleMedalLayerObj[3];
extern MedalHalLight g_TitleMedalLights[2];
extern F5_PTR_CELL(FontLayer) g_TitleMedalShadow2Layer;
extern F5_PTR_CELL(FontLayer) g_TitleMedalShadowLayer;
extern OptDef g_TitleMenuOptionDefs[];
extern Color4 g_TitlePale;
extern MedalHalLight g_TitleRebelLights[2];
extern F5_PTR_CELL(ModelInst) g_TitleRebelLogoInsts[];
extern F5_PTR_CELL(F5Ptr32) g_TitleRebelRefFaceNode;
extern SaveSlot g_TitleSaveSlots[3];
extern F5_PTR_CELL(Backdrop) g_TitleSheetBackdrop;
extern F5_PTR_CELL(Backdrop) g_TitleSkywalkerHead;
extern F5_PTR_CELL(SliderWidget) g_TitleSlider;
extern u32 g_TitleSongSeq;
extern F5_PTR_CELL(void) g_TitleSpeechQueue;
extern HalView g_TitleView;
extern F5_PTR_CELL(u8) g_TitleWheelLetters;
extern Color4 g_TitleWhite;

extern char *strcpy(char *, const char *);
extern void present_barrier_and_frame_record_drain(void);
extern f32 float_fmod_wrap(f32, f32);
extern s32 TextRes_LoadGame(char *);
extern void string_table_free(void);
extern u8 ui_layer_list_is_visible(void *, FontLayer *);
extern f32 math_ease_in_out_quad(f32);
extern void *sound_get_song_data(s32);
extern void save_slot_load(u8);
extern void save_highscore_reset_defaults(void);
extern void audio_options_apply(void);
extern void save_slot_new_game(char *, u8);
extern void *save_highscores_get_ptr(void);
extern void game_options_reset_defaults(void);
extern void audio_options_reset_defaults(void);
extern u32 pad_read_buttons(u8);
extern void FontGlow_Start(void *, s32, u8);
extern u8 FontGlow_Update(void *, f32);
extern void FontGlow_StartErase(void *);
extern u8 FontGlow_IsIdle(void *);
extern void sndSilence(void);
extern u8 sndIsIdle(void);
extern Backdrop *Backdrop_CreateSub(Backdrop *, u16, u16, s32, s16, s16);
extern u8 jpeg_stream_is_done(u8 *);
extern u8 Fade_IsActive(void);
extern Backdrop *backdrop_page_alloc(s16, s16, s16, s32);
extern void backdrop_shadow_create(void *, Backdrop *, f32, u8);
extern void backdrop_shadow_update(void *, void *, Backdrop *, f32);
extern void *SpeechQueue_Create(u16 *, f32, s8);
extern f32 frame_timer_step_dt(void);
extern u8 Frontend_IsLowMemory(void);
extern u8 save_slots_valid_mask_get(void);
extern s8 save_active_slot_idx_get(void);
extern SaveData *save_slot_get_ptr(u8);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern s32 Model_InitSystem(u8);
extern u32 hal_SetDefaultRenderMode(s32);
extern u8 hal_IsRenderReady(s32);
extern void TexAnim_Init(s32);
extern void hob_model_init(void);
extern void *LayerPool_Create(s32);
extern u8 Speech_Init(s32, u8);
extern void Font_Load(void *, s32, s32, s32);
extern void terrain_tex_cache_init(s32);
extern void *FontGlow_Create(u16, u8, u8, s16, s16, u8, f32);
extern void Font_AddLayersToPool(u32, u8);
extern void Font_SetLineOffsetFn(void *);
extern void backdrop_gradient_tex_init(f32);
extern void jpeg_stream_start(u8);
extern SubNode **hob_inst_find_tag_by_name(void *, void *);
extern void hob_mesh_replace_material(SubNode *, u16, u16);
extern void Glow_MapCanopy(void *, void *, Vec3 *);
extern double fabs(double);
extern void *memcpy(void *, const void *, u32);
extern u8 Frontend_GetLastBiography(u8);
extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern F5_RET_ABI(u16, s32) Font_GetAlphaMaterial(s32, u8);
extern s16 Font_GetCharWidth(s32, u8);
extern void save_slot_delete(u8);
extern u8 sndSeqGetValid(s32);
extern void medal_info_load(void);
extern void save_highscore_submit(u8);
extern char *Cheat_GetUnlockMessage(u8);
extern void * save_slot_save(u8);
extern void Cheat_NoteUnlock(u8);
extern void eeprom_async_task_start(u8);
extern void eeprom_async_task_stop(void);
extern u8 medal_eval_level_tier(u8, MedalStats *);
extern u8 medal_calc_rank_from_levels(u8 *);
extern MedalReq *medal_load_tier_threshold(u8, u8);
extern u8 medal_eval_criteria_mask(MedalReq *, MedalStats *);
extern u8 medal_calc_accuracy_pct(MedalStats *);
extern void Medals_UpdateCheatUnlocks(void *);
extern s16 Font_GetHeight(s32);
extern s16 Font_GetLineAdvance(s32);
extern void hal_MtxTransformPoint(void *, Vec3 *, Vec3 *);
extern void hal_MtxRotateVector(void *, Vec3 *, Vec3 *);
extern s32 attract_state_word_set_a(s32);
extern s32 color_rgb_bytes_store(s32, s32, s32);
extern s32 dl_append_rect_arg_b_set(s32);
extern s32 dl_append_rect_arg_a_set(s32);
extern void Rand_Seed(s32);
extern void *queue_sync_acquire_gate(s32);
extern void Audio_FreeSong(s32);
extern void sndSeqStop(s32);
extern u8 sndPopGroup(void);
extern void actor_list_init(void);
extern void actor_pool_init(void);
extern void particles_init(void);
extern void ObjLists_Create(void);
extern void heap_free(void *);
extern s32 node_pending_pair_clear(EndingObj *);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void Glow_Draw(void *, void *, f32);
extern GlowObj *Glow_Create(EndingModelInst *);
extern void hob_inst_destroy(EndingModelInst *);
extern void matrix_scatter_copy_orthonormalize(Vec3 *, HalMatrix *);
extern s32 Sfx_AttachCraftGlows(void *, EndingModelInst *);
extern void model_flares_submit(void *, EndingModelInst *, EndingDraw *);
extern void Sfx_AnimateGlows(void *, void *, f32);
extern void Bridge_ApplyTransform(void *, void *, void *, void *, f32);
extern void sndAddStudioInput(void *);
extern u8 Cheat_Apply(s32, s32, u8 *);
extern void * Fade_CreateLayer(s16, s16);
extern void ui_layer_shadow_create(void *, void *, void *, u16, s32, f32, u8);
extern void ui_layer_shadow_update(void *, void *, BarLayer *, f32);
extern void fb_reinit_then_dc0_lock_sequence(void);
extern s32 engine_task_alloc(u16, u32, u8, void *);
extern s32 engine_task_start(s32);
extern s32 engine_task_destroy(s32);
extern void *drive_sync_wait_result(s32);
extern s32 Audio_PushGroup(s32);
extern void Backdrop_CopyTileIds(void *, void *, u16);
extern void *Backdrop_GetLayer(void *);
extern void Backdrop_SetPosition(void *, s16, s16);
extern void Fade_Begin(void *, void *, f32);
extern void Fade_End(void *, void *);
extern u8 Fade_Update(void *, void *, f32);
extern f32 Font_CentreLayer(u16, u16, f32);
extern void Font_ClearTabStops(u32);
extern void *Font_GetLayer(u32, u16);
extern void Font_SetLayerAlpha(u16, u16, u8);
extern void Font_SetLayerColour(u32, u16, void *);
extern void Font_SetLayoutMode(u8, u16, s16);
extern void Font_SetTabStops(u32, void *, u8);
extern void *Font_SetText(u16, const void *, u16, s16, s16);
extern u16 Glow_LoadTexture(void *);
extern u32 Input_GetMenuKeys(u32);
extern void *LayerPool_BuildDrawList(void *);
extern void LayerPool_SetPriority(void *, s32, u8);
extern void LayerPool_SetVisible(void *, void *, s8);
extern void Model_SetDrawFlags(void *, void *, s32, s32);
extern s16 Rand_Next(void);
extern void Scroller_RequestStop(void *);
extern u8 SpeechQueue_Update(void *, f32);
extern s32 attract_state_word_set_b(s32);
extern Backdrop *backdrop_jpeg_create(char *, s32, s16, s16, s32, s32);
extern Backdrop *backdrop_load_tiled(void *, u16, u16, u8);
extern void c_memcpy(void *, void *, u32);
extern s32 dc0_retry_wait(void);
extern s32 dl_frame_seal(void);
extern u8 dl_segment_begin(void *);
extern s32 drive_completion_release(s32, s32, void *, s32);
extern s32 frame_counter_reset(void);
extern s32 frame_post_seal_gc(void);
extern void hal_MtxIdentity(void *);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern f32 hal_VecNormalize(Vec3 *);
extern void *heap_alloc(u32, u16);
extern void *hob_inst_create(void *);
extern void *hob_inst_find_node_by_name(void *, void *, s32 *);
extern void hob_model_load(void *, void *, u16, u32);
extern u8 jpeg_stream_request(void *, void *);
extern void jpeg_stream_stop(void);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void *name_table_entry_walk(void *, const void *);
extern void pad_button_states_clear(u32, s32);
extern void pad_button_states_update(void);
extern s32 pad_records_pump(void);
extern s32 ring_cursor_zeroer(void);
extern void rot_matrix_angle_fill(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void save_medals_unpack(void *, void *);
extern void save_options_commit(void);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern s32 sndFXStart(s32, s32, s32);
extern void sndRemoveStudioInput(void);
extern u32 sndSeqPlay(u16, u16, void *, void *);
extern void sndSeqVolume(u8, u16, u32, u8);
extern void sndVolume(s32, s32, s32);
extern s32 sound_load_song_data(s32, s32);
extern s32 speech_shutdown(void);
extern int sprintf(char *, const char *, ...);
extern s32 string_compare_strlen_bound(const void *, const void *);
extern char *string_table_get(s32);
extern s32 strlen(const char *);
extern void ui_layer_list_insert_sorted(void *, void *, u8);
extern void vec3_add_inplace(void *, f32, f32, f32);
void Title_UpdateTransition(u8 *menuState, f32 alpha);
void Title_CreateLogo(void);
void SaveSlots_Load(void);
void SaveSlots_Clear(void);
void SaveSlots_Refresh(u8 slot, char *newName, f32 dt);
void SaveSlots_UpdateScroll(void *menu, f32 dt);
u8 SaveSlots_GetSlotIndex(SaveMenu *m);
void SaveSlots_Update(f32 scrollPos);
void Title_FormatMedals(u8 *medals);
void Title_InitGoldMedals(void);
void ui_screen_controller_model_update(F5Ptr32 *head, f32 alpha, f32 timer, f32 spinPhase);
void Title_UpdateLogoFade(void *unused0, f32 alpha, f32 unused2);
MenuPageLayout *DeviceText(u8 page, u8 padIdx, u8 flags);
u8 Menu_FindItem(u8 padIdx, Menu *menu, u8 page, u8 outIdx, u8 slotMode);
void Menu_Update(MenuUpdateState *m, f32 dt, f32 b, u8 c, u8 d);
void Menu_UpdatePending(MenuConfirmPrompt *menu, f32 dt);
void Menu_SetupConfirm(MenuConfirmState *menu, unsigned short itemType, u8 defaultYes);
MenuSetupState *Menu_Setup(MenuSetupState *menu);
void Menu_SetupDifficulty(MenuDiffState *menu);
void Menu_SetItemStates(OptMenu *m, u8 slot);
s32 Star_Update(WipeState *st, f32 dt);
void Starfield_BuildMesh(Star *s);
CtrlBtn *ui_screen_controller_items_init(void);
void ControlDiagram_SetLabels(KeyEntry *entries, u8 preset);
void ui_screen_controller_fade_nodes(F5Ptr32 *head, CtrlBtnFade *btns, f32 t);
PasscodeWheelObj *ui_passcode_wheel_init(void);
void ui_passcode_glyph_update(RingObj *obj, u8 idx, f32 scale);
u8 ui_passcode_wheel_update(WheelHalView *view, PasscodeWheelState *w, u8 pad, f32 alpha, f32 dt, u8 active, u16 menuId, u8 pulse);
u16 Title_StepConfirm(u8 reset, u16 retVal, f32 dt, MenuConfirmPrompt *menu, f32 fade, u8 pad);
void Passcode_Screen(HighScoreRecord *table, HighScoreScreenState *h_state, u8 player, f32 dt, f32 fade, u8 keys);
void Slider_SetStyle(u8 isCredits, f32 alpha);
void Medal_LoadModel(void *unused0);
void Medal_Update(MedalHalView *view, f32 alpha, f32 t, f32 phase);
void craft_cfg_init_default(void *unused0, u8 medalTier);
void Medal_SetShadow(u8 isRebel);
void Tally_ShowResult(u8 mode);
u8 Tally_BuildText(MedalStats *stats, u8 level, u8 mode);
void Credits_InitState(void);
void credits_update(CreditsCtx *ctx, f32 fade, f32 dt);
u32 credits_layout_page(Credits *c);
u8 credits_scroll_step(CreditsScrollState *c, f32 dt);
void Frontend_ProjectPoint(MeshObj *obj, void *mtx, Vec3 *cam, f32 scale);
void Intro_InitState(void);
void Intro_InitView(void);
void Ending_LoadLevel(void);
void actor_mission_obj_update_special(EndingHalView *view, EndingRec *rec, f32 fade, f32 dt);
void Title_Shutdown(s32 shutdownSpeech);
void Title_StartMusic(void);
void Tally_StartMusic(void);
void Ending_StartMusic(void);
void Credits_InitView(void);
void Frontend_FormatTitle(char *outBuf);
void SaveSlots_SetColours(f32 alpha, u8 updateCards, u8 updateText, u8 includeSelected, u8 skipUnselected);
void option_Get(void *unused0);
void TitleText_LoadModel(void);
void Menu_Reset(MenuConfirmPrompt *menu);
void Menu_ShowItems(MenuSimpleLayout *menu, u32 itemMask, u8 clearAlpha);
void *Star_Alloc(void);
void Star_Init(Star *star, s32 unused, StarBackdrop *shown, StarBackdrop *next);
void ui_passcode_wheel_config(PasscodeWheelState *wheel, f32 posY, f32 tiltX);
void Passcode_Submit(char *code);
s16 Title_GetTextWidth(s32 lineIdx);
void *Passcode_Reset(void);
void ui_screen_options_slider_create(void *pool, u8 layerOrder);
FadeSprite *ui_screen_options_slider_alloc(void *bd, s16 x, s16 y);
void ui_screen_options_slider_update(void *pool, f32 alpha, f32 y, u8 value);
void Tally_SetFontAlpha(f32 alpha, f32 unused1);
CreditsAllocObj *Credits_Alloc(void);
void credits_scroll_buffers_alloc(CreditsScrollBufs *bufs);
void Credits_Free(CreditsFreeBufs *bufs);
void Medal_UpdateFade(f32 alpha, u8 isRebel);
void Title_SetFontAlpha(f32 alpha);
void Menu_SetPending(MenuConfirmPrompt *menu, char *msg);
void SaveSlots_Select(u8 slot, char *bgName);
Shuttle *Ending_CreateShuttle(void);
void ui_jukebox_task_start(u8 priority);
void ui_jukebox_task_stop(void);
void ui_jukebox_song_loader_thread(s32 *threadId);

void Title_MainRun(u8 a, u8 b) {
    char name[0x40];
    Color4 savedRgba;
    Color4 rgba;
    u8 clr1;
    u8 clr2;

    u8 slotOpened = 0;
    u8 leaveToMenu = 0;
    u8 bgDone;
    u8 slotVis;
    u8 quit = 0;
    u8 carTitleSet;
    u8 slotUsed = 1;
    u8 bgIndex;
    u8 nameLen = 0;
    u8 eraseStage = 0;
    u8 infoStage = 0;
    u8 infoKey = 0;
    u8 nextScreen = 0;
    u8 newStage = 2;
    u8 codeLen = 0;
    u8 lastMusicVol = 0;
    u8 lastSpeechVol = 0;
    u8 resetKind = 0;
    u8 optStage = 0;
    u8 volStage = 0;
    u8 volIdx = 0;
    u8 optItem = 0;

    f32 prevMenuT;
    f32 logoFade;
    f32 eraseFade;
    f32 volFade;
    f32 lb8;
    f32 carPos;
    f32 carVel;
    f32 passFade;
    f32 slotFade;
    f32 infoFade;
    f32 langTimer;
    f32 bgFade;
    f32 menuT;
    f32 optFade;
    f32 dt;
    f32 t;

    StarObj *star;
    MenuPage *menuCopy = NULL;
    void *ctrlBtns;
    HighScoreState *passState = NULL;
    MenuPage *menu;
    u32 state;
    u32 i;
    FontLayer *layer;

    Title_InitGoldMedals();
    Title_StartMusic();
    option_Get(&g_TitleView);
    SaveSlots_Clear();
    F5_PTR_SET(g_TitleWheelText, WheelObj, ui_passcode_wheel_init());
    logoFade = 0.0f;
    prevMenuT = 0.0f;
    eraseFade = 0.0f;
    optFade = 0.0f;
    volFade = 0.0f;
    passFade = 0.0f;
    slotFade = 0.0f;
    infoFade = 0.0f;
    ui_screen_options_slider_create(F5_PTR_GET(g_TitleFrontendPool, void), 0xF);
    star = Star_Alloc();
    ctrlBtns = ui_screen_controller_items_init();
    bgIndex = Rand_Next() % 7;
    F5_PTR_SET(g_TitleSheetBackdrop, Backdrop, backdrop_page_alloc(2, 0x40, 0x20, 0));
    F5_PTR_SET(g_TitlePanelBackdrop, Backdrop, Backdrop_CreateSub(F5_PTR_GET(g_TitleSheetBackdrop, Backdrop), 0xC0, 0xA0, 0, 0, 0));
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), Backdrop_GetLayer(F5_PTR_GET(g_TitlePanelBackdrop, Backdrop)), 0x14);
    backdrop_shadow_create(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitlePanelBackdrop, Backdrop), 8.0f, 0x14);
    for (i = 0; i < 3; i++) {
        FontLayer *l;
        F5_PTR_SET(g_TitleSaveSlots[i].picture, Backdrop, Backdrop_CreateSub(F5_PTR_GET(g_TitleSheetBackdrop, Backdrop), 0x100, 0xA0, 0, 0x100, 0xA0));
        backdrop_shadow_create(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitleSaveSlots[i].picture, Backdrop), 12.0f, 0x14);
        l = Backdrop_GetLayer(F5_PTR_GET(g_TitleSaveSlots[i].picture, Backdrop));
        l->flags |= 0x20;
        ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), l, 0x14);
    }
    F5_PTR_SET(g_TitleHsCursor, Backdrop, backdrop_load_tiled("hilite", 0x80, 0x20, 1));
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), Backdrop_GetLayer(F5_PTR_GET(g_TitleHsCursor, Backdrop)), 0x2D);
    strcpy(name, "title");
    if (b != 0) {
        sprintf(name, "back%d", bgIndex + 1);
    }
    F5_PTR_SET(g_TitleBackdrop, Backdrop, backdrop_jpeg_create(name, 2, 0x40, 0x20, 0, g_GameThreadId));
    Backdrop_SetPosition(F5_PTR_GET(g_TitleBackdrop, Backdrop), -0x100, -0xE0);
    Title_CreateLogo();
    if (b != 0xB) {
        g_TitleSongSeq = sndSeqPlay(1, 1, sound_get_song_data(1), NULL);
    }
    state = 0;
    menu = DeviceText(0, a, b);
    menuT = 0.0f;
    carPos = 0.0f;
    carVel = 0.0f;
    g_TitleCardScroll = 0.0f;
    g_TitleCardSpeed = 0.0f;
    g_TitleCardSel = 0;
    g_TitleCardTurn = 0;
    g_TitleFrontendTimer = 0.0f;
    carTitleSet = 0;
    g_TitleCardTextFade = 1.0f;
    g_TitleHsFade = 0.0f;
    g_TitleHsFadeSpeed = 0.0f;
    langTimer = 30.0f;
    dt = 0.0f;
    lb8 = 23.2717f;
    g_TitleKeepBackdrop = 0;
    g_TitleBiographyTurning = 0;
    g_TitleSpeechMuted = 0;
    g_TitleLettersIn = 0.0f;
    bgFade = 0.0f;
    bgDone = 0;
    slotVis = 0;
    if (b & 4) {
        passState = Passcode_Reset();
        g_TitleHsFade = 0.0f;
        g_TitleHsFadeSpeed = 1.0f;
        Menu_Reset(menu);
        DeviceText(4, a, b);
        Menu_Update(menu, dt, 0.0f, 1, 1);
        menu->backPage = 1;
        state = 0xF;
    }
    if (b & 8) {
        Menu_Reset(menu);
        DeviceText(9, a, b);
        Menu_Update(menu, dt, 0.0f, 1, 1);
        state = 0;
    }
    for (;;) {
        dt = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        g_TitleFrontendTimer += dt * 30.0f;
        Rand_Next();
        if (bgDone == 0) {
            bgFade += dt * 3.0f;
            if (bgFade > 1.0f) {
                bgFade = 1.0f;
            }
            layer = Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop));
            layer->flags |= 2;
            layer->color.r = (u8)(u32)(bgFade * 255.0f);
            layer->color.g = (u8)(u32)(bgFade * 255.0f);
            layer->color.b = (u8)(u32)(bgFade * 255.0f);
            layer->color.a = 0xFF;
            if (bgFade == 1.0f) {
                bgDone = 1;
            }
        }
        F5_PTR_SET(g_TitleLogoNodes, Node, NULL);
        F5_PTR_SET(g_TitleView.root, void, NULL);
        F5_PTR_SET(g_TitleView.lights, void, NULL);
        F5_PTR_SET(g_TitleView.bitmaps, void, NULL);
        dc0_retry_wait();
        ring_cursor_zeroer();
        F5_PTR_SET(g_TitleView.backBitmaps, void, Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop)));
        dl_segment_begin(&g_TitleView);
        frame_counter_reset();
        F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);

        switch (state) {
        case TITLE_STATE_MENU:
            if (menu->pageId == 0) {
                lb8 -= dt;
                if (lb8 < 0.0f) {
                    b |= 2;
                    g_GameInfo.flags |= 0x20;
                    goto L_switch_screen;
                }
                if (pad_read_buttons(a) != 0) {
                    lb8 = 23.2717f;
                }
            }
            if (b & 1) {
                langTimer -= dt;
                if (langTimer < 0.0f) {
                    g_GameInfo.language = 0;
                    goto L_cancel;
                }
            }
        L_menu_nav:
            prevMenuT = menuT;
            menuT += dt;
            if (menuT > 1.0f) {
                u8 oldSel = menu->selected;
                menuT = 1.0f;
                if ((Input_GetMenuKeys(a) & 0xC00300) && menu->itemType[menu->selected] == 5) {
                    goto L_toggle_opt;
                }
                if (Input_GetMenuKeys(a) & 0x500500) {
                    do {
                        menu->selected++;
                        if (menu->selected == menu->count) {
                            menu->selected = 0;
                        }
                    } while ((g_TitleSpeechMuted != 0 && menu->itemType[menu->selected] == 5 &&
                              g_TitleMenuOptionDefs[menu->itemParam[menu->selected]].global != 0 &&
                              g_TitleMenuOptionDefs[menu->itemParam[menu->selected]].bit == 4) ||
                             !((menu->activeMask & (1 << menu->selected)) &&
                               menu->itemType[menu->selected] != 0 &&
                               menu->itemType[menu->selected] != 0xD));
                }
                if (Input_GetMenuKeys(a) & 0xA00A00) {
                    do {
                        menu->selected--;
                        if (menu->selected == 0xFF) {
                            menu->selected = menu->count - 1;
                        }
                    } while ((g_TitleSpeechMuted != 0 && menu->itemType[menu->selected] == 5 &&
                              g_TitleMenuOptionDefs[menu->itemParam[menu->selected]].global != 0 &&
                              g_TitleMenuOptionDefs[menu->itemParam[menu->selected]].bit == 4) ||
                             !((menu->activeMask & (1 << menu->selected)) &&
                               menu->itemType[menu->selected] != 0 &&
                               menu->itemType[menu->selected] != 0xD));
                }
                if (menu->selected != oldSel) {
                    sndFXStart(0x16, 0x7F, 0x40);
                    menu->shadow = 0.0f;
                    menu->phase = 0.5f;
                }
                if (b & 8) {
                    pad_button_states_clear(a, 0x4000);
                }
                if ((Input_GetMenuKeys(a) & 0x4000) && menu->backPage != menu->pageId) {
                L_cancel:
                    sndFXStart(0x6C, 0x64, 0x40);
                    save_options_commit();
                    if (menu->pageId == 7) {
                        passFade = 1.0f;
                        state = 0xE;
                        goto L_frame_end;
                    }
                L_back_screen:
                    nextScreen = menu->backPage;
                    goto L_switch_screen;
                }
                if (Input_GetMenuKeys(a) & 0x9000) {
                    switch (menu->itemType[menu->selected]) {
                    case MENUITEM_BACK:
                        sndFXStart(0x6C, 0x64, 0x40);
                        nextScreen = menu->backPage;
                        save_options_commit();
                        goto L_switch_screen;
                    case MENUITEM_BIO_BACK:
                    case MENUITEM_BIO_PREV:
                    case MENUITEM_BIO_NEXT:
                        infoKey = menu->itemType[menu->selected];
                        break;
                    case MENUITEM_SUBMENU:
                        sndFXStart(0x17, 0x6E, 0x40);
                        nextScreen = menu->itemParam[menu->selected];
                        if (nextScreen == 8) {
                            g_TitleMenuLastItem = -1;
                            g_TitleBiographyPage = 0;
                        }
                    L_switch_screen:
                        if (g_TitleKeepBackdrop == 0) {
                            bgIndex = (bgIndex + (Rand_Next() & 3) + 1) % 7;
                        }
                        sprintf(name, "back%d", bgIndex + 1);
                        if (nextScreen == 0) {
                            strcpy(name, "title");
                        }
                        if (b & 2) {
                            strcpy(name, "black");
                        }
                        if (g_TitleKeepBackdrop == 0) {
                            jpeg_stream_request(F5_PTR_GET(g_TitleSheetBackdrop, Backdrop), name);
                        }
                        state = 1;
                        break;
                    case MENUITEM_BONUS_ENDING:
                    L_ending:
                        sndFXStart(0x17, 0x5F, 0x40);
                        b |= 2;
                        g_GameInfo.flags |= 0x200;
                        goto L_switch_screen;
                    case MENUITEM_SELECT_SLOT:
                        if (F5_PTR_GET(g_TitleSaveSlots[g_TitleCardSel].savedGame, void) == NULL) {
                            sndFXStart(0x7A, 0x3C, 0x40);
                            nameLen = 0;
                            g_TitleSlotFade = 1.0f;
                            newStage = 0;
                            ui_passcode_wheel_config(F5_PTR_GET(g_TitleWheelText, WheelObj), 0.65f, -14.0f);
                            Menu_SetPending(menu, string_table_get(0xBF));
                            g_TitleLettersIn = 0.0f;
                            state = 7;
                        } else {
                            sndFXStart(0x17, 0x5F, 0x40);
                            save_slot_load(g_TitleCardSel);
                            slotUsed = 1;
                        L_slot_out:
                            slotFade = 1.0f;
                            slotOpened = 1;
                            state = 0xA;
                        }
                        break;
                    case MENUITEM_START_GAME:
                    L_fade_game:
                        if (!(Fade_IsActive() & 0xFF)) {
                            Fade_Begin(F5_PTR_GET(g_TitleFrontendPool2, void), &g_TitleView, 16.0f);
                            sndSeqVolume(0, 0x190, g_TitleSongSeq, 1);
                            state = 3;
                        }
                        break;
                    case MENUITEM_OPTION_TOGGLE:
                    L_toggle_opt: {
                        u16 row = (u16)menu->itemParam[menu->selected];
                        if (g_TitleMenuOptionDefs[row].global == 1) {
                            g_GameInfo.flags ^= 1 << g_TitleMenuOptionDefs[row].bit;
                        } else {
                            g_GameInfo.playerCtrlFlags[a] ^= 1 << g_TitleMenuOptionDefs[row].bit;
                        }
                        sndFXStart(0x69, 0x64, 0x40);
                        Menu_SetItemStates(menu, a);
                        menu->shadow = 4.99f;
                        audio_options_apply();
                        break;
                    }
                    case MENUITEM_CONFIRM_NEW_PILOT:
                        sndFXStart(0x17, 0x5F, 0x40);
                        save_slot_new_game(F5_PTR_GET(menu->items[0], char), g_TitleCardSel);
                        slotUsed = 0;
                        goto L_slot_out;
                    case MENUITEM_CANCEL_NEW_PILOT:
                        sndFXStart(0x18, 0x64, 0x40);
                        strcpy(g_TitleSaveSlots[g_TitleCardSel].name, "---");
                        g_TitleSlotMenuSet = 0;
                        eraseStage = 1;
                        eraseFade = 0.0f;
                        state = 9;
                        break;
                    case MENUITEM_ERASE_SLOT:
                        if (F5_PTR_GET(g_TitleSaveSlots[g_TitleCardSel].savedGame, void) != NULL) {
                            sndFXStart(0x69, 0x64, 0x40);
                            Menu_SetPending(menu, string_table_get(0xBD));
                            Title_StepConfirm(1, state, dt, menu, menuT, a);
                            state = 0xB;
                        } else {
                            sndFXStart(0x18, 0x64, 0x40);
                        }
                        break;
                    case MENUITEM_RESET_GAME_OPTS:
                        sndFXStart(0x17, 0x6E, 0x40);
                        optFade = 0.0f;
                        resetKind = 0;
                        optStage = 0;
                        optItem = menu->selected;
                        layer = Font_GetLayer(5, optItem);
                        savedRgba = layer->color;
                        state = 0x10;
                        break;
                    case MENUITEM_RESET_AUDIO_OPTS:
                        sndFXStart(0x17, 0x6E, 0x40);
                        optFade = 0.0f;
                        resetKind = 1;
                        optStage = 0;
                        optItem = menu->selected;
                        layer = Font_GetLayer(5, optItem);
                        savedRgba = layer->color;
                        state = 0x10;
                        break;
                    case MENUITEM_PASSCODE_SUBMIT:
                        Passcode_Submit(F5_PTR_GET(menu->items[0], char));
                        strcpy(F5_PTR_GET(menu->items[0], char), "--------");
                        Menu_ShowItems(menu, 1, 0);
                        codeLen = 0;
                        if (g_GameInfo.progress & 0x20) {
                            goto L_ending;
                        }
                        if (g_GameInfo.progress & 0x200000) {
                            sndFXStart(0x17, 0x5F, 0x40);
                            b |= 2;
                            goto L_switch_screen;
                        }
                        if (g_GameInfo.progress & 0x02000000) {
                            sndFXStart(0x17, 0x5F, 0x40);
                            b |= 2;
                            goto L_switch_screen;
                        }
                        break;
                    case MENUITEM_VOL_MUSIC:
                        sndFXStart(0x69, 0x64, 0x40);
                        volIdx = 0;
                        volStage = 0;
                        state = 0x11;
                        break;
                    case MENUITEM_VOL_SFX:
                        sndFXStart(0x69, 0x64, 0x40);
                        volIdx = 1;
                        volStage = 0;
                        state = 0x11;
                        break;
                    case MENUITEM_VOL_SPEECH:
                        sndFXStart(0x69, 0x64, 0x40);
                        volIdx = 2;
                        volStage = 0;
                        state = 0x11;
                        break;
                    case MENUITEM_LANGUAGE:
                        sndFXStart(0x17, 0x6E, 0x40);
                        string_table_free();
                        g_GameInfo.language = menu->itemParam[menu->selected];
                        TextRes_LoadGame("front_TXT");
                        if (g_GameInfo.language != 0) {
                            g_GameInfo.flags &= ~0x10;
                        }
                        goto L_back_screen;
                    case MENUITEM_CONFIRM_RESET:
                        switch (resetKind) {
                        case RESET_KIND_GAME_OPTIONS: {
                            u8 keep = g_GameInfo.flags & 0x80;
                            game_options_reset_defaults();
                            save_options_commit();
                            if (keep != 0) {
                                g_GameInfo.flags |= 0x80;
                            }
                            audio_options_apply();
                            break;
                        }
                        case RESET_KIND_AUDIO_OPTIONS:
                            audio_options_reset_defaults();
                            save_options_commit();
                            audio_options_apply();
                            break;
                        }
                        sndFXStart(0x17, 0x5F, 0x40);
                        optStage = 3;
                        break;
                    case MENUITEM_CANCEL_RESET:
                        sndFXStart(0x18, 0x64, 0x40);
                        optStage = 3;
                        break;
                    case MENUITEM_PASSCODE_BACK:
                        sndFXStart(0x6C, 0x64, 0x40);
                        passFade = 1.0f;
                        state = 0xE;
                        break;
                    case MENUITEM_ERASE_HIGHSCORES:
                        sndFXStart(0x17, 0x5F, 0x40);
                        save_highscore_reset_defaults();
                        nextScreen = menu->backPage;
                        goto L_switch_screen;
                    }
                }
            }
            Menu_Update(menu, dt, menuT, menuT != prevMenuT, 1);
            break;

        case TITLE_STATE_SCREEN_OUT:
            if (menuT > 0.0f) {
                menuT -= dt;
                if (menuT < 0.0f) {
                    menuT = 0.0f;
                }
                Menu_Update(menu, dt, menuT, 1, 1);
                break;
            }
            if ((jpeg_stream_is_done(&clr1) & 0xFF) || g_TitleKeepBackdrop != 0) {
                Star_Init(star, Rand_Next() & 3, F5_PTR_GET(g_TitleBackdrop, Backdrop), F5_PTR_GET(g_TitleSheetBackdrop, Backdrop));
                if (b & 2) {
                    sndSeqVolume(0, 0x1F4, g_TitleSongSeq, 1);
                }
                state = 2;
            }
            break;

        case TITLE_STATE_STAR_WIPE:
            if ((Star_Update(star, dt) & 0xFF) || g_TitleKeepBackdrop != 0) {
                if (b & 2) {
                    quit = 1;
                } else {
                    g_TitleKeepBackdrop = 0;
                    switch (nextScreen) {
                    case MENUPAGE_TITLE:
                        lb8 = 23.2717f;
                        state = 0;
                        break;
                    case MENUPAGE_CONTROLLER:
                        carVel = 0.0f;
                        carPos = carVel;
                        logoFade = carPos;
                        ControlDiagram_SetLabels(ctrlBtns, g_GameInfo.controlScheme);
                        state = 4;
                        break;
                    case MENUPAGE_BIOGRAPHY:
                        leaveToMenu = 0;
                        infoStage = 0;
                        state = 5;
                        break;
                    case MENUPAGE_SAVE_SLOTS:
                        SaveSlots_Load();
                        g_TitleCardScroll = 0.0f;
                        state = 6;
                        break;
                    case MENUPAGE_PASSCODE:
                        sndFXStart(0x7A, 0x3C, 0x40);
                        ui_passcode_wheel_config(F5_PTR_GET(g_TitleWheelText, WheelObj), 0.14f, -2.7f);
                        passFade = 0.0f;
                        codeLen = 0;
                        state = 0xD;
                        break;
                    case MENUPAGE_HIGHSCORES:
                        passState = Passcode_Reset();
                        g_TitleHsFade = 0.0f;
                        g_TitleHsFadeSpeed = 1.0f;
                        state = 0xF;
                        break;
                    default:
                        state = 0;
                        break;
                    }
                    Menu_Reset(menu);
                    DeviceText(nextScreen, a, b);
                    menuT = 0.0f;
                }
            }
            break;

        case TITLE_STATE_FADE_GAME:
            menuT -= dt;
            if (menuT < 0.0f) {
                menuT = 0.0f;
                if (Fade_Update(F5_PTR_GET(g_TitleFrontendPool2, void), &g_TitleView, dt) & 0xFF) {
                    quit = 1;
                }
            }
            Menu_Update(menu, dt, menuT, 1, 1);
            break;

        case TITLE_STATE_CONTROLLER:
            if (carVel != 0.0f) {
                carPos += carVel * dt;
                if (carPos <= 0.0f) {
                    carVel = 0.0f;
                    carPos = 0.0f;
                } else if (carPos >= 1.0f) {
                    carVel = 0.0f;
                    carPos = 0.0f;
                }
                if (carTitleSet == 0) {
                    if ((carPos > 0.5f && carVel > 0.0f) || (carPos < 0.5f && carVel < 0.0f)) {
                        Frontend_FormatTitle(g_TitleMenuText);
                        F5_PTR_SET(menu->title, char, g_TitleMenuText);
                        Font_SetText(5, F5_PTR_GET(menu->title, char), 9, menu->titleOffX - 0x100,
                                      (s16)(-0x48 - (s32)(menu->count * 0x24) / 2 + menu->baseY + menu->titleOffY));
                        menu->shadow = 0.0f;
                        ControlDiagram_SetLabels(ctrlBtns, g_GameInfo.controlScheme);
                        carTitleSet = 1;
                    }
                }
            }
            if (carVel == 0.0f) {
                if (Input_GetMenuKeys(a) & 0x800200) {
                    g_GameInfo.controlScheme = (g_GameInfo.controlScheme == 0) ? 3 : g_GameInfo.controlScheme - 1;
                    sndFXStart(0x7A, 0x41, 0x40);
                    carPos = 1.0f;
                    carVel = -1.0f;
                    carTitleSet = 0;
                }
                if (Input_GetMenuKeys(a) & 0x400100) {
                    g_GameInfo.controlScheme = (g_GameInfo.controlScheme == 3) ? 0 : g_GameInfo.controlScheme + 1;
                    sndFXStart(0x7A, 0x41, 0x40);
                    carVel = 1.0f;
                    carTitleSet = 0;
                }
            }
            goto L_menu_nav;

        case TITLE_STATE_BIOGRAPHY:
            layer = Backdrop_GetLayer(F5_PTR_GET(g_TitlePanelBackdrop, Backdrop));
            backdrop_shadow_update(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitlePanelBackdrop, Backdrop), 0.0f);
            FontGlow_Update(F5_PTR_GET(g_TitleInfoGlow, void), dt);
            switch (infoStage) {
            case BIO_STAGE_LOAD:
                layer = Backdrop_GetLayer(F5_PTR_GET(g_TitlePanelBackdrop, Backdrop));
                layer->cols = g_TitleBiographyDefs[g_TitleBiographyPage].width / 64;
                layer->rows = g_TitleBiographyDefs[g_TitleBiographyPage].height / 32;
                F5_PTR_GET(g_TitlePanelBackdrop, Backdrop)->shadowW = g_TitleBiographyDefs[g_TitleBiographyPage].width;
                F5_PTR_GET(g_TitlePanelBackdrop, Backdrop)->shadowH = g_TitleBiographyDefs[g_TitleBiographyPage].height;
                Backdrop_CopyTileIds(F5_PTR_GET(g_TitlePanelBackdrop, Backdrop), F5_PTR_GET(g_TitleSheetBackdrop, Backdrop), 0);
                infoStage = 1;
                jpeg_stream_request(F5_PTR_GET(g_TitlePanelBackdrop, Backdrop), F5_PTR_GET(g_TitleBiographyDefs[g_TitleBiographyPage].picture, char));
                Backdrop_SetPosition(F5_PTR_GET(g_TitlePanelBackdrop, Backdrop), (s16)(g_TitleBiographyDefs[g_TitleBiographyPage].x + (u16)-0x100),
                                   (s16)(g_TitleBiographyDefs[g_TitleBiographyPage].y + (u16)-0xE0));
                sndSeqVolume(0x3C, 0x1F4, g_TitleSongSeq, 0);
                break;
            case BIO_STAGE_WAIT_STREAM:
                if (jpeg_stream_is_done(&clr2) & 0xFF) {
                    F5_PTR_SET(g_TitleSpeechQueue, void, SpeechQueue_Create(g_TitleBiographyDefs[g_TitleBiographyPage].speech, 0.7f, 0x7D));
                    Font_SetLayoutMode(0xD, 0, 0x1A1);
                    FontGlow_Start(F5_PTR_GET(g_TitleInfoGlow, void), (s32)F5_PTR_ADDR(string_table_get(g_TitleBiographyDefs[g_TitleBiographyPage].bioTextId)), 8);
                    Font_SetLayoutMode(2, 0x200, 0);
                    LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), layer, 1);
                    layer->flags |= 3;
                    layer->color.a = 0;
                    infoFade = 0.0f;
                    infoStage = 2;
                }
                break;
            case BIO_STAGE_FADE_IN:
                infoFade += dt;
                if (infoFade > 1.0f) {
                    infoFade = 1.0f;
                }
                layer->color.a = (u8)(u32)(infoFade * 255.0f);
                if (infoFade == 1.0f) {
                    layer->flags &= ~3;
                    infoKey = 0;
                    infoStage = 3;
                }
                break;
            case BIO_STAGE_ACTIVE:
                if (Input_GetMenuKeys(a) & 0x4000) {
                    infoKey = 6;
                }
                switch (infoKey) {
                case MENUITEM_BIO_BACK:
                    leaveToMenu = 1;
                    infoKey = 0;
                    g_TitleBiographyTurning = 0;
                    sndFXStart(0x6C, 0x64, 0x40);
                    goto L_info_erase;
                case MENUITEM_BIO_NEXT:
                    g_TitleKeepBackdrop = 1;
                    g_TitleBiographyTurning = 1;
                    g_TitleMenuLastItem = 2;
                    g_TitleBiographyPage++;
                    sndFXStart(0x17, 0x6E, 0x40);
                    goto L_info_erase;
                case MENUITEM_BIO_PREV:
                    g_TitleKeepBackdrop = 1;
                    g_TitleBiographyTurning = 1;
                    g_TitleMenuLastItem = 0;
                    g_TitleBiographyPage--;
                    sndFXStart(0x17, 0x6E, 0x40);
                L_info_erase:
                    FontGlow_StartErase(F5_PTR_GET(g_TitleInfoGlow, void));
                    layer->flags |= 3;
                    if (F5_PTR_GET(g_TitleSpeechQueue, void) != NULL) {
                        Scroller_RequestStop(F5_PTR_GET(g_TitleSpeechQueue, void));
                    }
                    infoFade = 0.0f;
                    infoStage = 4;
                    infoKey = 0;
                    break;
                }
                pad_button_states_clear(a, 0x4000);
                goto L_menu_nav;
            case BIO_STAGE_FADE_OUT:
                infoFade += dt;
                if (infoFade > 1.0f) {
                    infoFade = 1.0f;
                }
                layer->color.a = (u8)(u32)((1.0f - infoFade) * 255.0f);
                if (infoFade == 1.0f && (FontGlow_IsIdle(F5_PTR_GET(g_TitleInfoGlow, void)) & 0xFF)) {
                    LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), layer, 0);
                    if (leaveToMenu != 0) {
                        nextScreen = menu->backPage;
                    }
                    goto L_switch_screen;
                }
                break;
            }
            break;

        case TITLE_STATE_SAVE_SLOTS:
            SaveSlots_UpdateScroll(menu, dt);
            if (g_TitleCardSpeed == 0.0f) {
                if (Input_GetMenuKeys(a) & 0x400100) {
                    sndFXStart(0x16, 0x7F, 0x40);
                    g_TitleCardScroll = 1.0f - dt;
                    g_TitleCardSpeed = -1.0f;
                    g_TitleCardTurn--;
                    if (g_TitleCardTurn < 0) {
                        g_TitleCardTurn = 2;
                    }
                    g_TitleCardTextsSet = 0;
                }
                if (Input_GetMenuKeys(a) & 0x800200) {
                    sndFXStart(0x16, 0x7F, 0x40);
                    g_TitleCardSpeed = 1.0f;
                    g_TitleCardTurn++;
                    if (g_TitleCardTurn == 3) {
                        g_TitleCardTurn = 0;
                    }
                    g_TitleCardTextsSet = 0;
                }
            }
            SaveSlots_Update(math_ease_in_out_quad(float_fmod_wrap(g_TitleCardScroll, 1.0f)) / 3.0f + (f32)g_TitleCardTurn / 3.0f);
            pad_button_states_clear(a, 0xC00300);
            if (g_TitleCardScroll != 0.0f && g_TitleCardScroll != 1.0f) {
                pad_button_states_clear(a, 0x9000);
                pad_button_states_clear(a, 0xF00);
                pad_button_states_clear(a, 0xF00000);
            }
            if (g_TitleSaveSlots[0].isLoaded == 0 || g_TitleSaveSlots[1].isLoaded == 0 || g_TitleSaveSlots[2].isLoaded == 0) {
                pad_button_states_clear(a, 0x4000);
                goto L_menu_nav;
            }
            if (Input_GetMenuKeys(a) & 0x4000) {
                sndFXStart(0x6C, 0x64, 0x40);
                slotFade = 1.0f;
                slotOpened = 0;
                state = 0xA;
                break;
            }
            goto L_menu_nav;

        case TITLE_STATE_NEW_PILOT: {
            u8 letter;
            if (g_TitleSlotFade > 0.0f) {
                g_TitleSlotFade -= dt;
                if (g_TitleSlotFade < 0.0f) {
                    g_TitleSlotFade = 0.0f;
                }
            }
            t = (g_TitleSlotFade < 0.5f) ? 0.5f : g_TitleSlotFade;
            SaveSlots_SetColours((t - 0.5f) * 2.0f, 1, 1, 0, 0);
            layer = Backdrop_GetLayer(F5_PTR_GET(g_TitleSaveSlots[g_TitleCardSel].picture, Backdrop));
            switch (newStage) {
            case NEWPILOT_STAGE_FADE_OUT:
                layer->flags |= 1;
                layer->color.a = (u8)(u32)(g_TitleSlotFade * 255.0f);
                if (g_TitleSlotFade == 0.0f) {
                    LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), layer, 0);
                    SaveSlots_Select(g_TitleCardSel, "level0");
                    newStage = 1;
                }
                break;
            case NEWPILOT_STAGE_WAIT_CARD:
                if (g_TitleSaveSlots[g_TitleCardSel].isLoaded != 0 &&
                    g_TitleSaveSlots[g_TitleCardSel].fade == 1.0f) {
                    newStage = 2;
                }
                break;
            case NEWPILOT_STAGE_ENTRY:
                if (nameLen == 3) {
                    Menu_SetupConfirm(menu, 0, 1);
                    Menu_Update(menu, dt, menuT, 0, 1);
                    Menu_SetPending(menu, string_table_get(0xBC));
                    state = 8;
                }
                break;
            }
            if (g_TitleSlotFade <= 0.0f) {
                g_TitleLettersIn += dt;
                if (g_TitleLettersIn > 1.0f) {
                    g_TitleLettersIn = 1.0f;
                }
                letter = ui_passcode_wheel_update(&g_TitleView, F5_PTR_GET(g_TitleWheelText, WheelObj), a, math_ease_in_out_quad(g_TitleLettersIn), dt, 1, state, 1);
                if (F5_PTR_GET(g_TitleWheelText, WheelObj)->speed == 0.0f) {
                    if (Input_GetMenuKeys(a) & 0x9000) {
                        if (nameLen < 3) {
                            F5_PTR_GET(menu->items[0], char)[nameLen++] = F5_PTR_GET(g_TitleWheelLetters, u8)[letter];
                            sndFXStart(0x30, 0x50, 0x40);
                            Menu_ShowItems(menu, 1, 0);
                        } else {
                            sndFXStart(0x18, 0x64, 0x40);
                        }
                    }
                    if (Input_GetMenuKeys(a) & 0x4000) {
                        if (nameLen > 0) {
                            sndFXStart(0x7B, 0x7F, 0x40);
                            F5_PTR_GET(menu->items[0], char)[--nameLen] = '-';
                            Menu_ShowItems(menu, 1, 0);
                        } else {
                            sndFXStart(0x18, 0x64, 0x40);
                        }
                    }
                }
            }
            break;
        }

        case TITLE_STATE_NEW_PILOT_CONFIRM:
            if (g_TitleSlotFade < 1.0f) {
                g_TitleSlotFade += dt;
                if (g_TitleSlotFade > 1.0f) {
                    g_TitleSlotFade = 1.0f;
                }
                ui_passcode_wheel_update(&g_TitleView, F5_PTR_GET(g_TitleWheelText, WheelObj), a, math_ease_in_out_quad(1.0f - g_TitleSlotFade), dt, 0, state, 0);
                SaveSlots_SetColours(g_TitleSlotFade, 0, 1, 0, 0);
            } else {
                goto L_menu_nav;
            }
            break;

        case TITLE_STATE_SLOT_CANCEL:
            layer = Backdrop_GetLayer(F5_PTR_GET(g_TitleSaveSlots[g_TitleCardSel].picture, Backdrop));
            switch (eraseStage) {
            case ERASE_CANCEL_FADE_OUT:
                eraseFade += dt * 2.0f;
                if (eraseFade > 1.0f) {
                    eraseFade = 1.0f;
                    SaveSlots_Select(g_TitleCardSel, "empty");
                    eraseStage = 2;
                }
                break;
            case ERASE_CANCEL_WAIT_CARD:
                if (g_TitleSaveSlots[g_TitleCardSel].isLoaded != 0 &&
                    g_TitleSaveSlots[g_TitleCardSel].fade == 1.0f) {
                    eraseStage = 3;
                }
                break;
            }
            if (g_TitleSlotFade > 0.0f) {
                u16 j;
                g_TitleSlotFade -= dt;
                if (g_TitleSlotFade < 0.0f) {
                    g_TitleSlotFade = 0.0f;
                }
                t = (g_TitleSlotFade > 0.5f) ? (1.0f - g_TitleSlotFade) : g_TitleSlotFade;
                t = 1.0f - t * 2.0f;
                for (j = (g_TitleSlotFromErase != 0) ? 2 : 0; j < 5; j++) {
                    Font_SetLayerAlpha(5, j, (u8)(u32)(t * 254.0f));
                }
                SaveSlots_SetColours(1.0f - g_TitleSlotFade, 1, 0, 0, 0);
                layer = Font_GetLayer(5, menu->selected);
                Font_SetLayerAlpha(5, 8, (u8)(u32)(menuT * 85.0f * ((f32)layer->color.a / 255.0f)));
                if (g_TitleSlotFade < 0.5f && g_TitleSlotMenuSet == 0) {
                    Menu_SetupDifficulty(menu);
                    Menu_Update(menu, dt, menuT, 0, 1);
                    g_TitleSlotMenuSet = 1;
                }
            }
            if (g_TitleSlotFade == 0.0f && (eraseStage == 0 || eraseStage == 3)) {
                g_TitleSlotFromErase = 0;
                eraseStage = 0;
                state = (g_TitlePilotErased != 0) ? 0xC : 6;
                g_TitlePilotErased = 0;
            }
            break;

        case TITLE_STATE_SLOT_EXIT:
            slotFade -= dt * 3.0f;
            if (slotFade < 0.0f) {
                slotFade = 0.0f;
            }
            SaveSlots_SetColours(slotFade, 1, 0, 1, slotUsed == 0);
            if (slotFade == 0.0f) {
                if (slotOpened == 0) {
                    menu->backPage = 0;
                    goto L_back_screen;
                }
                goto L_fade_game;
            }
            break;

        case TITLE_STATE_ERASE_CONFIRM: {
            u16 r = Title_StepConfirm(0, state, dt, menu, menuT, a);
            if (r == 0xFFFF) {
                goto L_menu_nav;
            }
            state = r;
            break;
        }

        case TITLE_STATE_ERASE_CARD:
            switch (g_TitleEraseStage) {
            case ERASE_CARD_FADE_OUT:
                g_TitleEraseFade += dt * 2.0;
                if (g_TitleEraseFade > 1.0f) {
                    g_TitleEraseFade = 1.0f;
                }
                layer = Backdrop_GetLayer(F5_PTR_GET(g_TitleSaveSlots[g_TitleCardSel].picture, Backdrop));
                layer->flags |= 1;
                layer->color.a = (u8)(u32)((1.0f - g_TitleEraseFade) * 255.0f);
                if (g_TitleEraseFade == 1.0f) {
                    SaveSlots_Select(g_TitleCardSel, "empty");
                    g_TitleEraseStage = 1;
                }
                break;
            case ERASE_CARD_WAIT_LOAD:
                if (g_TitleSaveSlots[g_TitleCardSel].isLoaded != 0 &&
                    g_TitleSaveSlots[g_TitleCardSel].fade == 1.0f) {
                    state = 6;
                }
                break;
            }
            break;

        case TITLE_STATE_PASSCODE:
            passFade += dt;
            if (passFade > 1.0f) {
                passFade = 1.0f;
            }
            if (menu->selected == 0) {
                u8 letter = ui_passcode_wheel_update(&g_TitleView, F5_PTR_GET(g_TitleWheelText, WheelObj), a, math_ease_in_out_quad(passFade), dt, 1, state, 1);
                if (F5_PTR_GET(g_TitleWheelText, WheelObj)->speed == 0.0f) {
                    if (Input_GetMenuKeys(a) & 0x9000) {
                        if (codeLen < 8) {
                            F5_PTR_GET(menu->items[0], char)[codeLen++] = F5_PTR_GET(g_TitleWheelLetters, u8)[letter];
                            sndFXStart(0x30, 0x50, 0x40);
                            Menu_ShowItems(menu, 1, 0);
                        } else {
                            sndFXStart(0x18, 0x64, 0x40);
                        }
                    }
                    if (Input_GetMenuKeys(a) & 0x4000) {
                        if (codeLen > 0) {
                            sndFXStart(0x7B, 0x7F, 0x40);
                            F5_PTR_GET(menu->items[0], char)[--codeLen] = '-';
                            Menu_ShowItems(menu, 1, 0);
                        } else {
                            sndFXStart(0x18, 0x64, 0x40);
                        }
                    }
                }
                pad_button_states_clear(a, 0xC04300);
            } else {
                pad_button_states_clear(a, 0xC00300);
                ui_passcode_wheel_update(&g_TitleView, F5_PTR_GET(g_TitleWheelText, WheelObj), a, math_ease_in_out_quad(passFade), dt, 0, state, 0);
                F5_PTR_GET(g_TitleWheelText, WheelObj)->time = 0.0f;
            }
            goto L_menu_nav;

        case TITLE_STATE_PASSCODE_EXIT:
            passFade -= dt;
            if (passFade < 0.0f) {
                passFade = 0.0f;
            }
            ui_passcode_wheel_update(&g_TitleView, F5_PTR_GET(g_TitleWheelText, WheelObj), a, math_ease_in_out_quad(passFade), dt, 0, state, 0);
            if (passFade == 0.0f) {
                nextScreen = menu->backPage;
                goto L_switch_screen;
            }
            break;

        case TITLE_STATE_HIGHSCORE:
            g_TitleHsFade += g_TitleHsFadeSpeed * dt;
            if (g_TitleHsFade > 1.0f) {
                g_TitleHsFade = 1.0f;
            }
            if (g_TitleHsFade < 0.0f) {
                g_TitleHsFade = 0.0f;
            }
            Passcode_Screen(save_highscores_get_ptr(), passState, a, dt, g_TitleHsFade, menuT == 1.0f);
            if (passState->phase != 2) {
                break;
            }
            if (menuT == 1.0f && (Input_GetMenuKeys(a) & 0xD000) && g_TitleHsFade == 1.0f) {
                g_TitleHsFadeSpeed = -1.0f;
                sndFXStart(0x6C, 0x64, 0x40);
            }
            if (g_TitleHsFade == 0.0f && g_TitleHsFadeSpeed < 0.0f) {
                LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), Backdrop_GetLayer(F5_PTR_GET(g_TitleHsCursor, Backdrop)), 0);
                nextScreen = menu->backPage;
                goto L_switch_screen;
            }
            pad_button_states_clear(a, 0xD000);
            if (g_TitleHsFadeSpeed < 0.0f) {
                menuT = g_TitleHsFade;
            }
            goto L_menu_nav;

        case TITLE_STATE_RESET_CONFIRM:
            switch (optStage) {
            case RESET_STAGE_FADE_OUT:
                optFade += dt;
                if (optFade > 1.0f) {
                    optFade = 1.0f;
                }
                Menu_Update(menu, dt, 1.0f - optFade, 1, 0);
                rgba.r = (u8)(u32)((f32)savedRgba.r * (1.0f - optFade) + (f32)g_TitleGold.r * optFade);
                rgba.g = (u8)(u32)((f32)savedRgba.g * (1.0f - optFade) + (f32)g_TitleGold.g * optFade);
                rgba.b = (u8)(u32)((f32)savedRgba.b * (1.0f - optFade) + (f32)g_TitleGold.b * optFade);
                rgba.a = (u8)(u32)((f32)savedRgba.a * (1.0f - optFade) + (f32)g_TitleGold.a * optFade);
                Font_SetLayerColour(5, optItem, &rgba);
                Font_SetLayerAlpha(5, optItem, rgba.a);
                Font_SetLayerAlpha(5, 0xA, 0x55);
                Font_SetLayerAlpha(5, 9, 0xFE);
                if (optFade == 1.0f) {
                    menuCopy = Menu_Setup(menu);
                    menu->activeMask |= (u16)(1 << optItem);
                    menu->itemType[optItem] = 0;
                    optStage = 1;
                }
                break;
            case RESET_STAGE_FADE_IN:
                optFade -= dt;
                if (optFade < 0.0f) {
                    optFade = 0.0f;
                }
                Menu_Update(menu, dt, 1.0f - optFade, 1, 0);
                Font_SetLayerAlpha(5, optItem, 0xFE);
                Font_SetLayerAlpha(5, 0xA, 0x55);
                Font_SetLayerAlpha(5, 9, 0xFE);
                if (optFade == 0.0f) {
                    optFade = 0.0f;
                    optStage = 2;
                }
                break;
            case RESET_STAGE_PROMPT:
                goto L_menu_nav;
            case RESET_STAGE_DISMISS:
                optFade += dt;
                if (optFade > 1.0f) {
                    optFade = 1.0f;
                }
                Menu_Update(menu, dt, 1.0f - optFade, 1, 0);
                Font_SetLayerAlpha(5, optItem, 0xFE);
                Font_SetLayerAlpha(5, 0xA, 0x55);
                Font_SetLayerAlpha(5, 9, 0xFE);
                if (optFade == 1.0f) {
                    c_memcpy(menu, menuCopy, 0xF8);
                    Menu_ShowItems(menu, menu->activeMask, 0);
                    Menu_SetItemStates(menu, a);
                    optFade = 0.0f;
                    optStage = 4;
                }
                break;
            case RESET_STAGE_RESTORE:
                optFade += dt;
                if (optFade > 1.0f) {
                    optFade = 1.0f;
                }
                Menu_Update(menu, dt, optFade, 1, 0);
                Font_SetLayerAlpha(5, optItem, 0xFE);
                Font_SetLayerAlpha(5, 0xA, 0x55);
                Font_SetLayerAlpha(5, 9, 0xFE);
                if (optFade == 1.0f) {
                    menu->phase = 0.0f;
                    state = 0;
                }
                break;
            }
            break;

        case TITLE_STATE_VOLUME_SLIDER: {
            u8 *vol = g_GameVolume;
            f32 yF = (f32)((menu->selected * 0x24 - (menu->count * 0x24) / 2) + menu->baseY + menu->offset[menu->selected].y + 7);
            switch (volStage) {
            case VOL_STAGE_INIT:
                volFade = 0.0f;
                lastMusicVol = g_GameInfo.volume[1];
                lastSpeechVol = g_GameInfo.volume[2];
                Font_SetText(8, string_table_get(0xCD), 1, -0x155, (s16)(yF + 2.0f));
                Font_SetText(8, string_table_get(0xCE), 2, -0xA8, (s16)(yF + 2.0f));
                Font_SetLayerColour(8, 1, &g_TitlePale);
                Font_CentreLayer(8, 1, 1.0f);
                Font_SetLayerColour(8, 2, &g_TitlePale);
                Font_CentreLayer(8, 2, 1.0f);
                volStage = 1;
                /* fallthrough */
            case VOL_STAGE_FADE_IN:
                volFade += dt * 3.0f;
                if (volFade > 1.0f) {
                    volFade = 1.0f;
                }
                ui_screen_options_slider_update(F5_PTR_GET(g_TitleFrontendPool, void), volFade, yF, vol[volIdx]);
                Font_SetLayerAlpha(5, menu->selected, (u8)(u32)((1.0f - volFade * 0.75f) * 254.0f));
                Font_SetLayerAlpha(8, 1, (u8)(u32)(volFade * 254.0f));
                Font_SetLayerAlpha(8, 2, (u8)(u32)(volFade * 254.0f));
                if (volFade == 1.0f) {
                    volStage = 2;
                }
                break;
            case VOL_STAGE_ADJUST:
                if (lastMusicVol != vol[1] && !(pad_read_buttons(a) & 0xC00300)) {
                    sndFXStart((Rand_Next() & 1) ? 0x19 : 0xA, 0x7F, 0x40);
                    lastMusicVol = vol[1];
                }
                if (lastSpeechVol != vol[2] && !(pad_read_buttons(a) & 0xC00300) && F5_PTR_GET(g_TitleSpeechQueue, void) == NULL) {
                    g_TitleVolumeSpeech[0] = g_TitleVolumeSpeechIds[Rand_Next() & 3];
                    F5_PTR_SET(g_TitleSpeechQueue, void, SpeechQueue_Create(g_TitleVolumeSpeech, 0.7f, 0x7F));
                    lastSpeechVol = vol[2];
                }
                if (pad_read_buttons(a) & 0x800200) {
                    if (vol[volIdx] != 0) {
                        vol[volIdx]--;
                        audio_options_apply();
                    }
                }
                if (pad_read_buttons(a) & 0x400100) {
                    if (vol[volIdx] < 0x80) {
                        vol[volIdx]++;
                        audio_options_apply();
                    }
                }
                ui_screen_options_slider_update(F5_PTR_GET(g_TitleFrontendPool, void), volFade, yF, vol[volIdx]);
                g_TitleSpeechMuted = (vol[2] == 0);
                Menu_SetItemStates(menu, a);
                if (Input_GetMenuKeys(a) & 0xD000) {
                    sndFXStart(0x17, 0x6E, 0x40);
                    volFade = 0.0f;
                    volStage = 3;
                }
                break;
            case VOL_STAGE_FADE_OUT:
                volFade += dt * 3.0f;
                if (volFade > 1.0f) {
                    volFade = 1.0f;
                }
                ui_screen_options_slider_update(F5_PTR_GET(g_TitleFrontendPool, void), 1.0f - volFade, yF, vol[volIdx]);
                Font_SetLayerAlpha(5, menu->selected, (u8)(u32)((1.0f - (1.0f - volFade) * 0.75f) * 254.0f));
                Font_SetLayerAlpha(8, 1, (u8)(u32)((1.0f - volFade) * 254.0f));
                Font_SetLayerAlpha(8, 2, (u8)(u32)((1.0f - volFade) * 254.0f));
                if (volFade == 1.0f) {
                    state = 0;
                }
                break;
            }
            pad_button_states_clear(a, 0xD000);
            pad_button_states_clear(a, 0xC00300);
            pad_button_states_clear(a, 0x300C00);
            goto L_menu_nav;
        }
        }

    L_frame_end:
        SaveSlots_Refresh(0, NULL, dt);
        Title_UpdateLogoFade(&g_TitleView, 1.0f, g_TitleFrontendTimer);
        Slider_SetStyle(0, 1.0f);
        Menu_UpdatePending(menu, dt);
        layer = Backdrop_GetLayer(F5_PTR_GET(g_TitleSaveSlots[g_TitleCardSel].picture, Backdrop));
        if (ui_layer_list_is_visible(F5_PTR_GET(g_TitleFrontendPool, void), layer) & 0xFF) {
            Title_SetFontAlpha(((f32)layer->color.a / 255.0f) * g_TitleCardTextFade);
            slotVis = 1;
        } else if (slotVis != 0) {
            Title_SetFontAlpha(0.0f);
            slotVis = 0;
        }
        {
            u16 j;
            for (j = 0; j < 3; j++) {
                backdrop_shadow_update(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitleSaveSlots[j].picture, Backdrop), -2.0f);
            }
        }
        if (F5_PTR_GET(g_TitleSpeechQueue, void) != NULL) {
            if ((SpeechQueue_Update(F5_PTR_GET(g_TitleSpeechQueue, void), dt) & 0xFF) == 1) {
                sndSeqVolume(0x78, 0x1F4, g_TitleSongSeq, 0);
                F5_PTR_SET(g_TitleSpeechQueue, void, NULL);
            }
        }
        if (state == 2) {
            StarMesh *mesh = F5_PTR_GET(star->mesh, StarMesh);
            void *p = mesh->local;
            hal_MtxSetScale(p, 0.35664f, 0.14275f, 1.0f);
            vec3_add_inplace(p, -0.00168f, -0.00081f, 2.41421f);
            do {
                p = &mesh->node;
                F5_PTR_SET(mesh->node.next, Node, F5_PTR_GET(g_TitleView.root, void));
                if (F5_PTR_GET(mesh->node.next, Node) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(mesh->node.next, Node)->prev, Node, p);
                }
                F5_PTR_SET(((Node *)p)->prev, Node, NULL);
                F5_PTR_SET(g_TitleView.root, void, p);
            } while (0);
        }
        if (!(b & 2) || lb8 < 0.0f) {
            layer = Backdrop_GetLayer(F5_PTR_GET(g_TitleLogoBackdrop, Backdrop));
            layer->color.a = (u8)(u32)(menuT * 255.0f);
            LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), layer, menu->pageId == 0);
            g_TitleLogoShadowLayer.color.a = (u8)(u32)(menuT * 128.0f);
            LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), &g_TitleLogoShadowLayer, menu->pageId == 0);
            layer = Backdrop_GetLayer(F5_PTR_GET(g_TitleSkywalkerHead, Backdrop));
            layer->color.a = (u8)(u32)(menuT * 255.0f);
            LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), layer, menu->pageId == 0);
            Title_UpdateTransition(menu, menuT);
        }
        if (state == 4) {
            logoFade += dt;
            if (logoFade > 1.0f) {
                logoFade = 1.0f;
            }
        } else {
            logoFade -= dt;
            if (logoFade < 0.0f) {
                logoFade = 0.0f;
            }
        }
        t = carPos;
        if (t > 0.5f) {
            t = 1.0f - t;
        }
        if (logoFade > 0.025f) {
            ui_screen_controller_model_update(&g_TitleView, logoFade, g_TitleFrontendTimer, carPos);
            ui_screen_controller_fade_nodes(&g_TitleView, ctrlBtns, logoFade * (1.0f - t * 2.0f));
        } else {
            Font_SetLayerAlpha(8, 0, 0);
        }
        if (quit == 1) {
            break;
        }
        F5_PTR_SET(g_TitleView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleFrontendPool2, void)));
        F5_PTR_SET(g_TitleView.backBitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleFrontendPool, void)));
        dl_segment_begin(&g_TitleView);
        if (F5_PTR_GET(g_TitleLogoNodes, Node) != NULL) {
            frame_counter_reset();
            F5_PTR_SET(g_TitleView.bitmaps, void, NULL);
            F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);
            F5_PTR_SET(g_TitleView.root, void, F5_PTR_GET(g_TitleLogoNodes, Node));
            dl_segment_begin(&g_TitleView);
        }
        frame_counter_reset();
        F5_PTR_SET(g_TitleView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleHsHiddenPool, void)));
        F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);
        F5_PTR_SET(g_TitleView.root, void, NULL);
        dl_segment_begin(&g_TitleView);
        dl_frame_seal();
        frame_post_seal_gc();
    }
    Title_Shutdown(1);
    present_barrier_and_frame_record_drain();
    Fade_End(F5_PTR_GET(g_TitleFrontendPool2, void), &g_TitleView);
    sndSilence();
    while (!(sndIsIdle() & 0xFF)) {
    }
    sndRemoveStudioInput();
}

static const char s_glyph_rank_star[] = "\x05";
static const char s_glyph_rank_star_ntsc[] = "\x06";

void Title_UpdateTransition(u8 *menuState, f32 alpha) {
    u8 isPal = Frontend_IsLowMemory();

    if (menuState[4] == 0) {
        FontLayerScaleColor *l1;
        FontLayerScaleColor *l2;
        Font_SetText(8, isPal ? (char *)s_glyph_rank_star : (char *)s_glyph_rank_star_ntsc, 1, isPal ? -0x41 : -0x4B, isPal ? -0xBE : -0xC1);
        Font_SetText(8, (char *)s_glyph_rank_star, 2, -0x46, -0x93);
        l1 = Font_GetLayer(8, 1);
        l2 = Font_GetLayer(8, 2);
        l1->color = g_TitleBlack;
        l2->color = g_TitlePale;
        Font_CentreLayer(8, 1, isPal ? 0.75f : 0.6f);
        Font_CentreLayer(8, 2, 0.6f);
        l1->scaleY = 0.625f;
        l2->scaleY = 0.55f;
        Font_SetLayerAlpha(8, 1, (u8)(u32)(alpha * 254.0f));
        Font_SetLayerAlpha(8, 2, (u8)(u32)(alpha * 254.0f));
        l1->scaleX *= 0.8f;
        l2->scaleX *= 0.8f;
    }
}

static const char s_bg_logo[] = "logo";
static const char s_fmt_head_rank[] = "the_head%d";

void Title_CreateLogo(void) {
    char buf[16];
    Sprite *s;
    u16 x, y;
    s32 rank;

    F5_PTR_SET(g_TitleLogoBackdrop, Backdrop, backdrop_load_tiled((char *)s_bg_logo, 0x40, 0x20, 0));
    s = Backdrop_GetLayer(F5_PTR_GET(g_TitleLogoBackdrop, Backdrop));
    s->flags |= 3;
    s->scaleY = 1.075f;
    s->scaleX = 1.075f;
    Backdrop_SetPosition(F5_PTR_GET(g_TitleLogoBackdrop, Backdrop), -0xD0, -0xC5);
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), s, 0x23);
    c_memcpy(&g_TitleLogoShadowLayer, s, 0x30);
    g_TitleLogoShadowLayer.x = s->x + 5.0f;
    g_TitleLogoShadowLayer.y = s->y + 5.0f;
    g_TitleLogoShadowLayer.color.r = 0;
    g_TitleLogoShadowLayer.color.g = 0;
    g_TitleLogoShadowLayer.color.b = 0;
    g_TitleLogoShadowLayer.color.a = 0;
    F5_PTR_SET(g_TitleLogoShadowLayer.mats, u16, (u16 *)heap_alloc(s->cols * (s->rows << 1), 0));
    c_memcpy(F5_PTR_GET(g_TitleLogoShadowLayer.mats, u16), F5_PTR_GET(s->mats, u16), s->cols * (s->rows << 1));
    for (y = 0; y < s->rows - 1; y++) {
        for (x = 0; x < s->cols - 1; x++) {
            F5_PTR_GET(g_TitleLogoShadowLayer.mats, u16)[y * s->cols + x] = 0xFFFF;
        }
    }
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), &g_TitleLogoShadowLayer, 0x25);
    rank = (g_GameInfo.progress >> 7) & 1;
    if (g_GameInfo.progress & 0x100) rank = 2;
    if (g_GameInfo.progress & 0x200) rank = 3;
    if (g_GameInfo.progress & 0x400) rank = 4;
    if (g_GameInfo.progress & 0x800) rank = 5;
    if (g_GameInfo.progress & 0x1000) rank = 6;
    if (g_GameInfo.progress & 0x2000) rank = 7;
    if (g_GameInfo.progress & 0x4000) rank = 8;
    if (g_GameInfo.progress & 0x8000) rank = 9;
    if (g_GameInfo.progress & 0x10000) rank = 10;
    if (g_GameInfo.progress & 0x20000) rank = 11;
    if (g_GameInfo.progress & 0x40000) rank = 12;
    sprintf(buf, (char *)s_fmt_head_rank, rank);
    F5_PTR_SET(g_TitleSkywalkerHead, Backdrop, backdrop_load_tiled(buf, 0x20, 0x20, 0));
    s = Backdrop_GetLayer(F5_PTR_GET(g_TitleSkywalkerHead, Backdrop));
    s->flags |= 3;
    Backdrop_SetPosition(F5_PTR_GET(g_TitleSkywalkerHead, Backdrop), 0x83, -0x86);
    s->scaleX = 0.8f;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), s, 0x22);
}

static const char s_fmt_level_bg[] = "level%d";

void SaveSlots_Load(void) {
    char buf[0x20];
    u8 info[0x18];
    u8 mask;
    u32 i;

    mask = save_slots_valid_mask_get();
    g_TitleCardSel = save_active_slot_idx_get();
    g_TitleCardTurn = (3 - g_TitleCardSel) % 3;
    for (i = 0; i < 3; i++) {
        void *arg;
        if ((mask >> i) & 1) {
            u8 val;
            F5_PTR_SET(g_TitleSaveSlots[i].savedGame, void, save_slot_get_ptr(i));
            val = ((SaveData *)F5_PTR_GET(g_TitleSaveSlots[i].savedGame, void))->lastLevel;
            if (val > 15) {
                val = 15;
            }
            sprintf(buf, (char *)s_fmt_level_bg, val);
            name_table_entry_walk(g_TitleSaveSlots[i].name, F5_PTR_GET(g_TitleSaveSlots[i].savedGame, void));
            if (strlen(g_TitleSaveSlots[i].name) != 3) {
                *(Name4 *)g_TitleSaveSlots[i].name = *(const Name4 *)"---";
            }
            g_TitleSaveSlots[i].active = ((SaveData *)F5_PTR_GET(g_TitleSaveSlots[i].savedGame, void))->active;
            save_medals_unpack(F5_PTR_GET(g_TitleSaveSlots[i].savedGame, void), info);
            arg = info;
        } else {
            F5_PTR_SET(g_TitleSaveSlots[i].savedGame, void, NULL);
            g_TitleSaveSlots[i].active = 0;
            *(Name4 *)g_TitleSaveSlots[i].name = *(const Name4 *)"---";
            sprintf(buf, "empty");
            arg = NULL;
        }
        Title_FormatMedals(arg);
        Backdrop_CopyTileIds(F5_PTR_GET(g_TitleSaveSlots[i].picture, Backdrop), F5_PTR_GET(g_TitleSheetBackdrop, Backdrop), i * 20);
        SaveSlots_Select(i, buf);
        g_TitleSaveSlots[i].fade = 0.0f;
        g_TitleSaveSlots[i].scale = 1.0f;
    }
    SaveSlots_Update((f32)g_TitleCardTurn / 3.0f);
}

void SaveSlots_Clear(void) {
    s32 idx;
    s32 slotIdx;
    SaveSlot *slot;

    slotIdx = 0;
    do {
        idx = slotIdx & 0xFF;
        slotIdx += 1;
        slot = &g_TitleSaveSlots[idx];
        F5_PTR_SET(slot->picture, Backdrop, NULL);
        slot->x = 0;
        slot->y = 0;
        slot->posScale = 1.0f;
        F5_PTR_SET(slot->savedGame, void, NULL);
        slot->active = 0;
        slot->isLoaded = 0;
        slot->fade = 0.0f;
        slot->reqId = 0;
        slot->bgName[0] = 0;
        slot->state = 3;
        slot->scale = 1.0f;
        slot->isSpecial = 1;
        slot->rot = 0.0f;
    } while ((u32) (slotIdx & 0xFF) < 3U);
}

void SaveSlots_Refresh(u8 slot, char *newName, f32 dt) {
    u8 doneId;
    u8 finished;
    u8 i;
    u8 j;

    if (newName != NULL) {
        name_table_entry_walk(g_TitleSaveSlots[slot].bgName, newName);
        g_TitleSaveSlots[slot].state = 4;
        return;
    }

    finished = 0;
    for (i = 0; i < 3; i++) {
        if (g_TitleSaveSlots[i].state == 0) {
            finished = jpeg_stream_is_done(&doneId);
            break;
        }
    }

    for (j = 0; j < 3; j++) {
        i = (g_TitleCardSel + j) % 3;
        switch (g_TitleSaveSlots[i].state) {
        case SLOT_BG_QUEUED:
            if (g_TitleSaveSlots[i].fade > 0.0f) {
                g_TitleSaveSlots[i].fade -= dt;
            }
            if (g_TitleSaveSlots[i].fade <= 0.0f) {
                g_TitleSaveSlots[i].fade = 0.0f;
                g_TitleSaveSlots[i].reqId = jpeg_stream_request(F5_PTR_GET(g_TitleSaveSlots[i].picture, Backdrop), g_TitleSaveSlots[i].bgName);
                g_TitleSaveSlots[i].isLoaded = 0;
                g_TitleSaveSlots[i].state = 0;
            }
            break;
        case SLOT_BG_STREAMING:
            if (finished == 1) {
                u8 k;
                for (k = 0; k < 3; k++) {
                    if (g_TitleSaveSlots[k].reqId == doneId) {
                        g_TitleSaveSlots[k].isLoaded = 1;
                        g_TitleSaveSlots[k].state = 2;
                        g_TitleSaveSlots[k].isSpecial = (string_compare_strlen_bound(g_TitleSaveSlots[k].bgName, "empty") == 0);
                        break;
                    }
                }
            }
            break;
        case SLOT_BG_FADE_OUT:
            g_TitleSaveSlots[i].fade -= dt;
            if (g_TitleSaveSlots[i].fade < 0.0f) {
                g_TitleSaveSlots[i].fade = 0.0f;
                g_TitleSaveSlots[i].state = 3;
            }
            break;
        case SLOT_BG_FADE_IN:
            g_TitleSaveSlots[i].fade += dt;
            if (g_TitleSaveSlots[i].fade > 1.0f) {
                g_TitleSaveSlots[i].fade = 1.0f;
                g_TitleSaveSlots[i].state = 3;
            }
            break;
        case SLOT_BG_READY:
            break;
        }
    }

    for (i = 0; i < 3; i++) {
        Layer *l = Backdrop_GetLayer(F5_PTR_GET(g_TitleSaveSlots[i].picture, Backdrop));
        f32 a;
        u8 alpha;

        l->flags &= ~3;
        a = g_TitleSaveSlots[i].fade * g_TitleSaveSlots[i].scale;
        if (a > 0.0f && a < 1.0f) {
            l->flags |= 3;
        }
        alpha = (u8)(a * 255.0f);
        l->alpha = alpha;
        LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), l, alpha != 0);
    }
}

void SaveSlots_UpdateScroll(void *menu, f32 dt) {
    f32 t = 1.0f;
    u8 i;

    if (g_TitleCardSpeed != 0.0f) {
        g_TitleCardScroll += (g_TitleCardSpeed * dt) / 1.2717f;
        if (g_TitleCardScroll <= 0.0f || g_TitleCardScroll >= 1.0f) {
            g_TitleCardSpeed = 0.0f;
            g_TitleCardScroll = 0.0f;
        }
        t = math_ease_in_out_quad((g_TitleCardScroll > 0.5f)
            ? (1.0f - ((1.0f - g_TitleCardScroll) * 2.0f))
            : (1.0f - (g_TitleCardScroll * 2.0f)));
        for (i = 0; i < 4; i++) {
            Font_SetLayerAlpha(5, i, (u8)(t * 254.0f));
        }
        if ((g_TitleCardScroll > 0.5f && g_TitleCardSpeed > 0.0f) ||
            (g_TitleCardScroll < 0.5f && g_TitleCardSpeed < 0.0f)) {
            if (!g_TitleCardTextsSet) {
                g_TitleCardSel = SaveSlots_GetSlotIndex(menu);
                Menu_ShowItems(menu, 0xF, 0);
                g_TitleCardTextsSet = 1;
            }
        }
    }
    g_TitleCardTextFade = t;
}

u8 SaveSlots_GetSlotIndex(SaveMenu *m) {
    s32 medalsBuf[6];
    s8 idx;

    idx = (3 - g_TitleCardTurn) % 3;
    F5_PTR_SET(m->s0, char, g_TitleSaveSlots[idx].name);
    F5_PTR_SET(m->s1, void, string_table_get(g_TitleSaveSlots[idx].active + 0xA6));
    F5_PTR_SET(m->s2, char, g_TitleSaveSlots[(idx + 1) % 3].name);
    F5_PTR_SET(m->s3, char, g_TitleSaveSlots[(idx + 2) % 3].name);
    if (F5_PTR_GET(g_TitleSaveSlots[idx].savedGame, void) != NULL) {
        save_medals_unpack(F5_PTR_GET(g_TitleSaveSlots[idx].savedGame, void), medalsBuf);
        Title_FormatMedals((u8 *)medalsBuf);
    } else {
        Title_FormatMedals(NULL);
    }
    return idx;
}

void SaveSlots_Update(f32 scrollPos) {
    u32 i;
    SaveCardLayout *c;

    if (g_TitleCardSpeed > 0.0f) {
        scrollPos -= 0.33333334f;
    }
    for (i = 0; i < 3; i++) {
        SaveCardLayer *l;
        f32 ang;

        c = (SaveCardLayout *)&g_TitleSaveSlots[i];
        l = Backdrop_GetLayer(F5_PTR_GET(c->bd, void));
        ang = 2.0f * (scrollPos + 0.5f) * 3.1415927f;
        c->x = (s16)((__sinf(ang + ((f32)i * 2.0944057f)) * 180.0f) - 128.0f);
        c->y = (s16)((__cosf(ang + ((f32)i * 2.0944057f)) * 140.0f) - 20.0f);
        c->scale = ((__cosf((2.0f * scrollPos * 3.1415927f) + ((f32)i * 2.0944057f)) * 0.37f) + 1.0f) - 0.37f;
        l->x = (f32)c->x + (((1.0f - ((c->scale * 512.0f) / 640.0f)) * 0.5f) * 256.0f);
        l->y = (f32)c->y + (((1.0f - c->scale) * 0.5f) * 160.0f);
        l->sx = (c->scale * 512.0f) / 640.0f;
        l->sy = c->scale;
    }
}

static const char s_fmt_medal_counts[] = "~%d\n\n~~~~~~~~~%d\n\n~~~~~~~~%d";
static const char s_glyph_medal_icons[] = "\x04\n\n\n\x03\n\n\n\x02";

void Title_FormatMedals(u8 *medals) {
    char buf[64];
    u8 counts[4];
    u8 i;

    counts[3] = 0;
    counts[2] = 0;
    counts[1] = 0;
    counts[0] = 0;
    if (medals != NULL) {
        for (i = 0; i < 19; i++) {
            counts[medals[i]]++;
        }
    }
    sprintf(buf, (char *)s_fmt_medal_counts, counts[3], counts[2], counts[1]);
    Font_SetText(8, (char *)s_glyph_medal_icons, 1, -0x74, -0x7F);
    Font_SetText(8, buf, 2, -0x7C, -0x7F);
    Font_SetText(8, buf, 3, -0x7B, -0x7D);
    LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(8, 1)), 0xF);
    LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(8, 2)), 0xA);
    LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(8, 3)), 0xC);
    Font_SetLayerColour(8, 1, &g_TitlePale);
    Font_SetLayerColour(8, 2, &g_TitlePale);
    Font_SetLayerColour(8, 3, &g_TitleBlack);
    Font_CentreLayer(8, 1, 1.0f);
    Font_CentreLayer(8, 2, 1.2f);
    Font_CentreLayer(8, 3, 1.2f);
    Title_SetFontAlpha(0.0f);
}

static const char s_tex_gold_ref[] = "frontend/gold_TM";

void Title_InitGoldMedals(void) {
    g_TitleView.width = 0x200;
    g_TitleView.height = 0x1C0;
    g_TitleView.originX = 0x100;
    F5_PTR_SET(g_TitleView.lights, void, NULL);
    F5_PTR_SET(g_TitleView.bitmaps, void, NULL);
    F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);
    g_TitleView.originY = 0xE0;
    g_TitleView.fov = 45.0f;
    g_TitleView.nearZ = 0.1171875f;
    g_TitleView.farZ = 93.75f;
    Model_InitSystem(0);
    hal_SetDefaultRenderMode(0);
    hal_IsRenderReady(0);
    hal_MtxIdentity(&g_TitleView.viewMtx);
    F5_PTR_SET(g_TitleFrontendPool, void, LayerPool_Create(0x40));
    F5_PTR_SET(g_TitleFrontendPool2, void, LayerPool_Create(8));
    F5_PTR_SET(g_TitleHsHiddenPool, void, LayerPool_Create(8));
    g_RenderFrameCount = 0;
    TexAnim_Init(4);
    g_TitleRefMat = Glow_LoadTexture((char *)s_tex_gold_ref);
    terrain_tex_cache_init(1);
    Font_Load(F5_PTR_GET(g_TitleFrontendPool, void), 5, 0xD, 0x20);
    Font_Load(F5_PTR_GET(g_TitleFrontendPool, void), 8, 0x11, 0x400);
    Font_Load(F5_PTR_GET(g_TitleHsHiddenPool, void), 0xB, 8, 0x200);
    Font_AddLayersToPool(0xB, 0x14);
    Font_SetLayerColour(5, 8, &g_TitleBlack);
    Font_SetLayerColour(5, 0xA, &g_TitleBlack);
    Font_SetLayerColour(5, 0xC, &g_TitleBlack);
    Font_AddLayersToPool(8, 0x14);
    Font_AddLayersToPool(5, 0x14);
    LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(5, 8)), 0x19);
    LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(5, 0xA)), 0x19);
    LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(5, 0xC)), 0x19);
    Font_SetLineOffsetFn(&Title_GetTextWidth);
    F5_PTR_SET(g_TitleInfoGlow, void, FontGlow_Create(8, 0x28, 0xE, -0xC8, -0x80, 0xB4, 1.35f));
    Font_SetLayerColour(8, 0xE, &g_TitlePale);
    Font_SetLayoutMode(2, 0x200, 0);
    hob_model_init();
    Speech_Init(0, g_SpeechVolume);
    F5_PTR_SET(g_TitleSpeechQueue, void, NULL);
    backdrop_gradient_tex_init(150.0f);
    jpeg_stream_start(5);
}

static const char s_model_controller_path[] = "frontend/controller/controller";
static const char s_model_controller_name[] = "controller";
static const char s_model_rebel_logo_path[] = "gnrc_stuff/r_logo_ref";
static const char s_model_rebel_logo_name[] = "r_logo_ref";
static const char s_tag_wnd_a[] = "wnd_a";

void RebelLogo_Load(u8 multiLogo, u8 attachRef) {
    u8 i;
    F5_PTR_CELL(SubNode) *node;

    hob_model_load((char *)s_model_rebel_logo_path, 0, 0, 0);
    for (i = 0; i < (multiLogo ? 3 : 1); i++) {
        F5_PTR_SET(g_TitleRebelLogoInsts[i], ModelInst, hob_inst_create((char *)s_model_rebel_logo_name));
        Model_SetDrawFlags(F5_PTR_GET(g_TitleRebelLogoInsts[i], ModelInst), 0, 0x460008, 0);
        if (multiLogo != 0) {
            Model_SetDrawFlags(F5_PTR_GET(g_TitleRebelLogoInsts[i], ModelInst), 0, 0x200000, 0);
        }
    }
    if (attachRef != 0) {
        node = hob_inst_find_tag_by_name(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst), (char *)s_tag_wnd_a);
        F5_PTR_GET(*node, SubNode)->flags &= ~8;
        F5_PTR_GET(*node, SubNode)->flags |= 0x01000000;
        {
            SubNode *faceNode = F5_PTR_GET(*node, SubNode);
            F5_PTR_SET(g_TitleRebelRefFaceNode, F5Ptr32, (F5Ptr32 *)node);
            hob_mesh_replace_material(faceNode, 0xFFFF, g_TitleRefMat);
        }
    } else {
        F5_PTR_SET(g_TitleRebelRefFaceNode, F5Ptr32, NULL);
    }
}

static const char s_model_helmet_path[] = "frontend/helmet/helmet";
static const char s_model_helmet_name[] = "helmet";
static const char s_node_layer_0[] = "layer_0";
static const char s_fmt_layer_idx[] = "layer_%d";

void TitleText_Draw(HalViewMtx *view, f32 alpha) {
    char name[16];
    HalMatrix mtx;
    u8 i;

    dl_segment_begin(view);
    frame_counter_reset();
    F5_PTR_SET(view->root, HalMtxNode, NULL);
    if (alpha > 0.05f) {
        hal_MtxSetScale(&mtx, alpha * 0.12f, alpha * 0.11f, alpha * 0.12f);
        sincos_rotate_buffer_scaled(&mtx, (__sinf(g_TitleFrontendTimer / 45.0f) * 2.0f) + 2.5f);
        rot_matrix_angle_neg_call(&mtx, __sinf(g_TitleFrontendTimer / 35.0f) * 4.5f);
        vec3_add_inplace(&mtx, 0.0f, 0.1f, 2.41421008f);
        for (i = 0; i < 2; i++) {
            HalMtxNode *node;
            sprintf(name, (char *)s_fmt_layer_idx, 1 - i);
            node = hob_inst_find_node_by_name(F5_PTR_GET(g_TitleHelmetInst, void), name, 0);
            node->mtx = mtx;
            do {
                F5_PTR_SET(node->next, HalMtxNode, F5_PTR_GET(view->root, HalMtxNode));
                if (F5_PTR_GET(node->next, HalMtxNode) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(node->next, HalMtxNode)->prev, HalMtxNode, node);
                }
                F5_PTR_SET(node->prev, HalMtxNode, NULL);
                F5_PTR_SET(view->root, HalMtxNode, node);
            } while (0);
        }
        dl_segment_begin(view);
        frame_counter_reset();
        F5_PTR_SET(view->root, HalMtxNode, NULL);
        for (i = 0; i < 2; i++) {
            HalMtxNode *node;
            sprintf(name, (char *)s_fmt_layer_idx, 3 - i);
            node = hob_inst_find_node_by_name(F5_PTR_GET(g_TitleHelmetInst, void), name, 0);
            node->mtx = mtx;
            do {
                F5_PTR_SET(node->next, HalMtxNode, F5_PTR_GET(view->root, HalMtxNode));
                if (F5_PTR_GET(node->next, HalMtxNode) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(node->next, HalMtxNode)->prev, HalMtxNode, node);
                }
                F5_PTR_SET(node->prev, HalMtxNode, NULL);
                F5_PTR_SET(view->root, HalMtxNode, node);
            } while (0);
        }
    }
}

void ui_screen_controller_model_update(F5Ptr32 *head, f32 alpha, f32 timer, f32 spinPhase) {
    char buf[0x10];
    Mtx mtx;
    u8 i;

    if (alpha > 0.05f) {
        f32 sc = alpha * 0.75f;
        f32 s;
        hal_MtxSetScale(&mtx, sc, sc, sc);
        s = math_ease_in_out_quad(spinPhase);
        if (s > 0.5f) {
            s = 1.0f - s;
        }
        s = 1.0f - (s / 1.4f);
        matrix_scale_mul(&mtx, s, s, s);
        sincos_rotate_buffer_scaled(&mtx, (__sinf(timer / 29.0f) * 3.5f) + 90.0f);
        rot_matrix_angle_neg_call(&mtx, __sinf(timer / 37.0f) * 3.5f);
        rot_matrix_angle_fill(&mtx, math_ease_in_out_quad(alpha) * 360.0f);
        rot_matrix_angle_fill(&mtx, math_ease_in_out_quad(spinPhase) * 360.0f);
        vec3_add_inplace(&mtx, 0.0f, 0.5f, 15.0f);
        for (i = 0; i < 5; i++) {
            ObjNode *obj;
            sprintf(buf, (char *)s_fmt_layer_idx, 4 - i);
            obj = hob_inst_find_node_by_name(F5_PTR_GET(g_TitleControllerInst, void), buf, 0);
            obj->mtx = mtx;
            F5_PTR_SET(obj->next, ObjNode, F5_PTR_LOAD(head, ObjNode));
            if (F5_PTR_GET(obj->next, ObjNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(obj->next, ObjNode)->prev, ObjNode, obj);
            }
            do { F5_PTR_SET(obj->prev, ObjNode, NULL); } while (0);
            F5_PTR_STORE(head, ObjNode, obj);
        }
    }
}

void Tally_UpdateFlash(View *view, f32 fade, f32 t) {
    Vec3 pos;

    if (fade > 0.05f) {
        f32 a = t / 45.0f;
        f32 sc;

        g_TitleRebelLights[1].dir.x = __sinf(a);
        g_TitleRebelLights[1].dir.y = __cosf(a);
        g_TitleRebelLights[1].dir.z = 0.0f;
        hal_VecNormalize(&g_TitleRebelLights[1].dir);

        pos.x = __cosf(((t * 1.1f) * 3.1415927f) / 180.0f) * 0.4f;
        pos.y = __sinf(((t * 1.3f) * 3.1415927f) / 180.0f) * 0.4f;
        pos.z = (__sinf((t * 3.1415927f) / 180.0f) * 0.1f) + 8.0f;
        Glow_MapCanopy(F5_PTR_LOAD(F5_PTR_GET(g_TitleRebelRefFaceNode, F5Ptr32), SubNode), F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->mtx, &pos);

        sc = (fade * 1.65f) * 1.075f;
        hal_MtxSetScale(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->mtx, sc, sc, sc);
        sincos_rotate_buffer_scaled(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->mtx, ((__sinf(t / 39.0f) * 2.5f) + 180.0f) + (__sinf(t / 67.0f) * 1.2f));
        rot_matrix_angle_neg_call(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->mtx, (__sinf(t / 47.0f) * 2.5f) + (__sinf(t / 53.0f) * 1.1f));
        rot_matrix_angle_fill(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->mtx, (math_ease_in_out_quad(fade) * 360.0f) + 180.0f);
        vec3_add_inplace(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->mtx, 0.0f, -0.099999994f, 15.0f);
        F5_PTR_SET(view->light, void, g_TitleRebelLights);
        Model_SetDrawFlags(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst), 0, 0x20, 0x100000);

        if (F5_PTR_SET(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->node.next, ListNode, F5_PTR_GET(view->root, ListNode)) != NULL) {
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->node.next, ListNode)->prev, ListNode, &F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->node);
        }
        F5_PTR_SET(F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->node.prev, ListNode, NULL);
        F5_PTR_SET(view->root, ListNode, &F5_PTR_GET(g_TitleRebelLogoInsts[0], ModelInst)->node);
    }
}

void Title_UpdateLogoFade(void *unused0, f32 alpha, f32 unused2) {
    u8 i;

    if (alpha > 0.05f) {
        for (i = 0; i < 3; i++) {
            SaveSlotScroll *s = (SaveSlotScroll *)&g_TitleSaveSlots[i];
            if (s->active != 0) {
                f32 sc = alpha * 0.4f * s->posScale * s->fade * s->scale;
                if (sc > 0.005f) {
                    f32 tx = ((f32)s->x + 128.0f) * 0.0352f;
                    f32 ty = (((f32)s->y + 160.0f) * 0.02842f) - 2.3f;
                    ModelInstMtx *inst = (ModelInstMtx *)F5_PTR_GET(g_TitleRebelLogoInsts[i], ModelInst);
                    void *mtx = inst->mtx;
                    Node *n;
                    f32 ang;

                    hal_MtxSetScale(mtx, sc, sc, sc);
                    sincos_rotate_buffer_scaled(mtx, 180.0f);
                    s->rot += (s->posScale * 0.5f) + 2.0f;
                    ang = float_fmod_wrap(s->rot, 180.0f) - 90.0f;
                    s->rot += math_ease_in_out_quad((f32)(fabs((f64)ang) / 90.0)) * 3.5f;
                    rot_matrix_angle_neg_call(mtx, ang);
                    rot_matrix_angle_fill(mtx, 180.0f);
                    vec3_add_inplace(mtx, tx, ty, 15.0f);
                    n = &inst->node;
                    F5_PTR_SET(n->next, Node, F5_PTR_GET(g_TitleLogoNodes, Node));
                    if (F5_PTR_GET(g_TitleLogoNodes, Node) != NULL) {
                        F5_PTR_SET(F5_PTR_GET(g_TitleLogoNodes, Node)->prev, Node, n);
                    }
                    F5_PTR_SET(n->prev, Node, NULL);
                    F5_PTR_SET(g_TitleLogoNodes, Node, n);
                }
            }
        }
    }
}

MenuPageLayout *DeviceText(u8 page, u8 padIdx, u8 flags) {
    u8 i;

    g_TitleMenuLayout.backPage = page;
    g_TitleMenuLayout.pageId = page;
    g_TitleMenuLayout.baseY = 0x28;
    g_TitleMenuLayout.fadeTimer = 0;
    g_TitleMenuLayout.hintText = 0;
    for (i = 0; i < 8; i++) {
        g_TitleMenuLayout.offset[i].x = 0;
        g_TitleMenuLayout.offset[i].y = 0;
        g_TitleMenuLayout.scale[i] = 1.0f;
    }
    g_TitleMenuLayout.titleOffY = 0;
    g_TitleMenuLayout.titleOffX = 0;
    g_TitleMenuLayout.selected = 0;
    i = 0;

    switch (page) {
    case MENUPAGE_TITLE:
        F5_PTR_SET(g_TitleMenuLayout.title, char, k_str_title_empty);
        g_TitleMenuLayout.baseY = 0xA5;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB6));
        g_TitleMenuLayout.itemType[i] = 1;
        g_TitleMenuLayout.itemParam[i] = 1;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB7));
        g_TitleMenuLayout.itemType[i] = 1;
        g_TitleMenuLayout.itemParam[i] = 2;
        i++;
        g_TitleMenuLayout.offset[0].x = -0x9C;
        g_TitleMenuLayout.offset[1].x = -0x8F;
        break;
    case MENUPAGE_SAVE_SLOTS:
        F5_PTR_SET(g_TitleMenuLayout.title, char, string_table_get(0xBC));
        g_TitleMenuLayout.baseY = -0x23;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
        g_TitleMenuLayout.itemType[i] = 3;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
        g_TitleMenuLayout.itemType[i] = 0;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
        g_TitleMenuLayout.itemType[i] = 0;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
        g_TitleMenuLayout.itemType[i] = 0;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xBD));
        g_TitleMenuLayout.itemType[i] = 9;
        i++;
        SaveSlots_GetSlotIndex(&g_TitleMenuLayout);
        g_TitleMenuLayout.offset[2].x = -0x46;
        g_TitleMenuLayout.offset[3].x = 0x46;
        g_TitleMenuLayout.offset[0].y = 0x8C;
        g_TitleMenuLayout.offset[1].y = 0x87;
        g_TitleMenuLayout.offset[2].y = 0xBB;
        g_TitleMenuLayout.offset[3].y = 0x97;
        g_TitleMenuLayout.offset[4].y = 0x9F;
        g_TitleMenuLayout.scale[0] = 0.9f;
        g_TitleMenuLayout.scale[1] = 0.6f;
        g_TitleMenuLayout.scale[2] = 0.6f;
        g_TitleMenuLayout.scale[3] = 0.6f;
        break;
    case MENUPAGE_OPTIONS:
        g_TitleMenuLayout.backPage = 0;
        F5_PTR_SET(g_TitleMenuLayout.title, char, string_table_get(0xB7));
        if (g_GameProgressFlags & 0x180000) {
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC0));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 8;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC1));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 4;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xF1));
            g_TitleMenuLayout.itemType[i] = 0x1A;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC3));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 7;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC4));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 3;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC5));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 6;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC6));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 5;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
            g_TitleMenuLayout.itemType[i] = 0x19;
            i++;
            g_TitleMenuLayout.baseY = 0x14;
            g_TitleMenuLayout.titleOffY = 0xA;
            g_TitleMenuLayout.offset[7].y = 0x14;
            g_TitleMenuLayout.offset[6].y = 0x14;
            g_TitleMenuLayout.offset[5].y = 0x14;
            g_TitleMenuLayout.offset[4].y = 0x14;
        } else {
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC0));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 8;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC1));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 4;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC3));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 7;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC4));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 3;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC5));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 6;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC6));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 5;
            i++;
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
            g_TitleMenuLayout.itemType[i] = 0x19;
            i++;
            g_TitleMenuLayout.baseY = 0x1E;
            g_TitleMenuLayout.titleOffY = 0xA;
            g_TitleMenuLayout.offset[7].y = -0xA;
            g_TitleMenuLayout.offset[6].y = -0xA;
            g_TitleMenuLayout.offset[5].y = -0xA;
            g_TitleMenuLayout.offset[4].y = -0xA;
        }
        break;
    case MENUPAGE_GAME_OPTIONS:
        g_TitleMenuLayout.backPage = 2;
        F5_PTR_SET(g_TitleMenuLayout.title, char, string_table_get(0xC4));
        i = Menu_FindItem(padIdx, &g_TitleMenuLayout, 3, i, 0);
        sprintf(g_TitleMenuText, "%s: %s", string_table_get(0xC8), string_table_get(g_TitleLanguageText[g_language]));
        if (Frontend_IsLowMemory()) {
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC8));
            g_TitleMenuLayout.itemType[i] = 1;
            g_TitleMenuLayout.itemParam[i] = 9;
            i++;
        } else {
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
            i++;
        }
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC9));
        g_TitleMenuLayout.itemType[i] = 0xE;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
        g_TitleMenuLayout.itemType[i] = 0x19;
        i++;
        break;
    case MENUPAGE_HIGHSCORES:
        g_TitleMenuLayout.backPage = 2;
        F5_PTR_SET(g_TitleMenuLayout.title, char, string_table_get(0xC1));
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
        g_TitleMenuLayout.itemType[i] = 0x19;
        i++;
        g_TitleMenuLayout.baseY = -0x5A;
        g_TitleMenuLayout.offset[0].y = 0xFA;
        break;
    case MENUPAGE_BIOGRAPHY:
        g_TitleMenuLayout.backPage = 2;
        F5_PTR_SET(g_TitleMenuLayout.title, char, string_table_get(g_TitleBiographyDefs[g_TitleBiographyPage].textId));
        g_TitleMenuLayout.baseY = -0x28;
        if (g_TitleBiographyPage > 0) {
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, "<<<");
            g_TitleMenuLayout.itemType[i] = 7;
            i++;
        } else {
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
            g_TitleMenuLayout.itemType[i] = 0;
            i++;
        }
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
        g_TitleMenuLayout.itemType[i] = 6;
        i++;
        if (g_TitleBiographyPage < Frontend_GetLastBiography(g_HighestLevel)) {
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, ">>>");
            g_TitleMenuLayout.itemType[i] = 8;
            i++;
        } else {
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
            g_TitleMenuLayout.itemType[i] = 0;
            i++;
        }
        g_TitleMenuLayout.offset[0].x = -0x80;
        g_TitleMenuLayout.offset[2].x = 0x80;
        g_TitleMenuLayout.offset[0].y = 0x10B;
        g_TitleMenuLayout.offset[1].y = 0xE7;
        g_TitleMenuLayout.offset[2].y = 0xC3;
        g_TitleMenuLayout.titleOffX = g_TitleBiographyDefs[g_TitleBiographyPage].titleOffX + 0x80;
        g_TitleMenuLayout.titleOffY = -0xA;
        g_TitleMenuLayout.selected = (g_TitleMenuLastItem != -1 && strlen(F5_PTR_GET(g_TitleMenuLayout.items[g_TitleMenuLastItem], char)) != 0) ? g_TitleMenuLastItem : 1;
        break;
    case MENUPAGE_CONTROLLER:
        g_TitleMenuLayout.backPage = 2;
        Frontend_FormatTitle(g_TitleMenuText);
        F5_PTR_SET(g_TitleMenuLayout.title, char, g_TitleMenuText);
        g_TitleMenuLayout.baseY = -0x5A;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
        g_TitleMenuLayout.itemType[i] = 0x19;
        i++;
        g_TitleMenuLayout.offset[0].y = 0x109;
        break;
    case MENUPAGE_AUDIO:
        g_TitleMenuLayout.backPage = 2;
        F5_PTR_SET(g_TitleMenuLayout.title, char, string_table_get(0xC5));
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xCA));
        g_TitleMenuLayout.itemType[i] = 0x15;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xCB));
        g_TitleMenuLayout.itemType[i] = 0x16;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xCC));
        g_TitleMenuLayout.itemType[i] = 0x17;
        i++;
        i = Menu_FindItem(padIdx, &g_TitleMenuLayout, 6, i, 0);
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xC9));
        g_TitleMenuLayout.itemType[i] = 0xF;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
        g_TitleMenuLayout.itemType[i] = 0x19;
        i++;
        break;
    case MENUPAGE_PASSCODE:
        g_TitleMenuLayout.backPage = 2;
        F5_PTR_SET(g_TitleMenuLayout.title, char, string_table_get(0xC3));
        g_TitleMenuLayout.baseY = -0x19;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, "12345678");
        g_TitleMenuLayout.itemType[i] = 0x14;
        i++;
        memcpy(F5_PTR_GET(g_TitleMenuLayout.items[0], char), "--------", 9);
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, k_str_title_empty);
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xCF));
        g_TitleMenuLayout.itemType[i] = 0x12;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
        g_TitleMenuLayout.itemType[i] = 0x13;
        i++;
        g_TitleMenuLayout.offset[2].y = 0x8E;
        g_TitleMenuLayout.offset[3].x = -4;
        g_TitleMenuLayout.offset[3].y = 0xA5;
        g_TitleMenuLayout.scale[0] = 1.4f;
        break;
    case MENUPAGE_LANGUAGE:
        g_TitleMenuLayout.backPage = 3;
        F5_PTR_SET(g_TitleMenuLayout.title, char, string_table_get(0xC8));
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0x8E));
        g_TitleMenuLayout.itemType[i] = 0x18;
        g_TitleMenuLayout.itemParam[i] = 0;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0x8F));
        g_TitleMenuLayout.itemType[i] = 0x18;
        g_TitleMenuLayout.itemParam[i] = 1;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0x90));
        g_TitleMenuLayout.itemType[i] = 0x18;
        g_TitleMenuLayout.itemParam[i] = 2;
        i++;
        if (!(flags & 8)) {
            F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
            g_TitleMenuLayout.itemType[i] = 0x19;
            i++;
        }
        break;
    case MENUPAGE_BONUS:
        F5_PTR_SET(g_TitleMenuLayout.title, char, string_table_get(0xF1));
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xF2));
        g_TitleMenuLayout.itemType[i] = 1;
        g_TitleMenuLayout.itemParam[i] = 0xC;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xF3));
        g_TitleMenuLayout.itemType[i] = 1;
        g_TitleMenuLayout.itemParam[i] = 0xD;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
        g_TitleMenuLayout.itemType[i] = 0x19;
        i++;
        g_TitleMenuLayout.scale[0] = 0.9f;
        g_TitleMenuLayout.scale[1] = 0.9f;
        g_TitleMenuLayout.scale[2] = 0.9f;
        break;
    case MENUPAGE_CONCERT_HALL:
        F5_PTR_SET(g_TitleMenuLayout.title, char, k_str_title_empty);
        g_TitleMenuLayout.backPage = 0xB;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, "<<<");
        g_TitleMenuLayout.itemType[i] = 0x1C;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, "MAY THE FORCE BE WITH YOU!!!!");
        g_TitleMenuLayout.itemType[i] = 0x1E;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, ">>>");
        g_TitleMenuLayout.itemType[i] = 0x1D;
        i++;
        name_table_entry_walk(F5_PTR_GET(g_TitleMenuLayout.items[1], char), F5_PTR_GET(g_JukeboxSongs[g_JukeboxSelectedIndex].name, u8));
        g_TitleMenuLayout.offset[0].x = -0xC8;
        g_TitleMenuLayout.offset[0].y = 0x7D;
        g_TitleMenuLayout.offset[1].y = 0x59;
        g_TitleMenuLayout.offset[2].x = 0xC8;
        g_TitleMenuLayout.offset[2].y = 0x35;
        g_TitleMenuLayout.selected = 2;
        g_TitleMenuLayout.scale[0] = 0.9f;
        g_TitleMenuLayout.scale[1] = 0.9f;
        g_TitleMenuLayout.scale[2] = 0.9f;
        break;
    case MENUPAGE_CUTSCENES:
        F5_PTR_SET(g_TitleMenuLayout.title, char, k_str_title_empty);
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xB8));
        g_TitleMenuLayout.itemType[i] = 1;
        g_TitleMenuLayout.itemParam[i] = 0xB;
        i++;
        break;
    case MENUPAGE_ERASE_HIGHSCORES:
        g_TitleMenuLayout.backPage = 4;
        sprintf(g_TitleEraseTitleText, "%s %s", string_table_get(0xBE), string_table_get(0xC1));
        F5_PTR_SET(g_TitleMenuLayout.title, char, g_TitleEraseTitleText);
        g_TitleMenuLayout.baseY = 0x55;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xD2));
        g_TitleMenuLayout.itemType[i] = 0x1B;
        i++;
        F5_PTR_SET(g_TitleMenuLayout.items[i], char, string_table_get(0xD3));
        g_TitleMenuLayout.itemType[i] = 1;
        g_TitleMenuLayout.itemParam[i] = 4;
        i++;
        g_TitleMenuLayout.offset[0].x = -0x66;
        g_TitleMenuLayout.offset[1].x = 0x66;
        g_TitleMenuLayout.offset[0].y = 0;
        g_TitleMenuLayout.offset[1].y = -0x24;
        g_TitleMenuLayout.selected = 1;
        break;
    }

    g_TitleMenuLayout.count = i;
    g_TitleMenuLayout.activeMask = 0;
    for (i = 0; i < g_TitleMenuLayout.count; i++) {
        if (strlen(F5_PTR_GET(g_TitleMenuLayout.items[i], char)) != 0) {
            g_TitleMenuLayout.activeMask |= 1 << i;
        }
    }
    while (!((g_TitleMenuLayout.activeMask >> g_TitleMenuLayout.selected) & 1) || g_TitleMenuLayout.itemType[g_TitleMenuLayout.selected] == 0) {
        g_TitleMenuLayout.selected++;
    }
    for (i = 0; i < g_TitleMenuLayout.count; i++) {
        if ((g_TitleMenuLayout.activeMask >> i) & 1) {
            g_TitleMenuLayout.offset[i].y += (g_TitleMenuLayout.itemType[i] == 0x19) ? 0x12 : 0;
        }
    }
    Menu_ShowItems(&g_TitleMenuLayout, (1 << g_TitleMenuLayout.count) - 1, 1);
    Font_SetText(5, F5_PTR_GET(g_TitleMenuLayout.title, char), 9, g_TitleMenuLayout.titleOffX - 0x100, (s16)(g_TitleMenuLayout.baseY - 0x48) - g_TitleMenuLayout.count * 0x12 + g_TitleMenuLayout.titleOffY);
    Font_SetLayerColour(5, 9, &g_TitleGold);
    {
        FontLayerPos *l = Font_GetLayer(5, 9);
        g_TitleMenuLayout.titleX = l->x;
        g_TitleMenuLayout.titleY = l->y;
    }
    g_TitleMenuLayout.scrollY = 0.0f;
    Font_SetText(5, F5_PTR_GET(g_TitleMenuLayout.items[0], char), 8, (s16)((f32)g_TitleMenuLayout.offset[0].x + -256.0f), (s16)((f32)(g_TitleMenuLayout.baseY - g_TitleMenuLayout.count * 0x12) + g_TitleMenuLayout.scrollY + (f32)g_TitleMenuLayout.offset[0].y));
    Font_SetLayerAlpha(5, 8, 0);
    Font_SetText(5, F5_PTR_GET(g_TitleMenuLayout.title, char), 10, g_TitleMenuLayout.titleOffX - 0x100, (s16)(g_TitleMenuLayout.baseY - 0x48) - g_TitleMenuLayout.count * 0x12 + g_TitleMenuLayout.titleOffY);
    Font_SetLayerAlpha(5, 10, 0);
    return &g_TitleMenuLayout;
}

u8 Menu_FindItem(u8 padIdx, Menu *menu, u8 page, u8 outIdx, u8 slotMode) {
    u32 i;
    u8 out = outIdx;

    for (i = 0; i < 7; i++) {
        if (((g_TitleMenuOptionDefs[i].bit != 0) || (g_TitleMenuOptionDefs[i].global == 0) || (g_GameInfo.volume[3] != 0))
            && (g_TitleMenuOptionDefs[i].page == page) && (slotMode == g_TitleMenuOptionDefs[i].slotMode)) {
            u16 id;
            if (g_TitleMenuOptionDefs[i].global == 0) {
                if (g_GameInfo.playerCtrlFlags[padIdx] & (1 << g_TitleMenuOptionDefs[i].bit)) {
                    id = g_TitleMenuOptionDefs[i].onText;
                } else {
                    id = g_TitleMenuOptionDefs[i].offText;
                }
            } else {
                if (g_GameInfo.flags & (1 << g_TitleMenuOptionDefs[i].bit)) {
                    id = g_TitleMenuOptionDefs[i].onText;
                } else {
                    id = g_TitleMenuOptionDefs[i].offText;
                }
            }
            F5_PTR_SET(menu->text[out], void, string_table_get(id));
            menu->type[out] = 5;
            menu->idx[out] = i;
            out++;
        }
    }
    return out;
}

void Menu_Update(MenuUpdateState *m, f32 dt, f32 b, u8 c, u8 d) {
    u8 pulse[4];
    s16 r, g, bl;
    u8 flip;
    f32 slide;
    u8 alpha;
    u16 i;
    FontLayerMenu *l;

    m->phase += 2.0f * dt;
    r = (s16)(s32)((f32)g_TitleGold.r + b * __sinf(m->phase * 3.1415927f + 3.1415927f) * 20.0f - 20.0f);
    g = (s16)(s32)((f32)g_TitleGold.g + b * __sinf(m->phase * 3.1415927f + 3.1415927f) * 55.0f - 55.0f);
    bl = (s16)(s32)((f32)g_TitleGold.b + b * __sinf(m->phase * 3.1415927f + 3.1415927f) * 10.0f);
    r = (r < 0) ? 0 : ((r > 255) ? 255 : r);
    g = (g < 0) ? 0 : ((g > 255) ? 255 : g);
    bl = (bl < 0) ? 0 : ((bl > 255) ? 255 : bl);
    pulse[0] = r;
    pulse[1] = g;
    pulse[2] = bl;

    flip = 0;
    slide = 250.0f;
    alpha = (u8)(u32)(math_ease_in_out_quad(b) * 254.0f);

    if (d == 1) {
        f32 s;
        l = Font_GetLayer(5, 9);
        s = math_ease_in_out_quad(1.0f - b);
        l->x = m->titleX + (flip ? -s : s) * slide;
        flip ^= 1;
        slide += 50.0f;
        if (m->screen == 8) {
            f32 v;
            FontLayerMenu *bl2;
            v = (1.0f - math_ease_in_out_quad((g_TitleBiographyTurning != 0) ? 1.0f : b) / 1.75f) * 255.0f;
            bl2 = Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop));
            bl2->flags |= 2;
            bl2->rgba[0] = (u8)(u32)v;
            bl2->rgba[1] = (u8)(u32)v;
            bl2->rgba[2] = (u8)(u32)v;
            bl2->rgba[3] = 0xFF;
        }
    }

    for (i = 0; i < m->count; i++) {
        if ((m->mask >> i) & 1) {
            u8 *col = g_TitleDarkGold;
            if (i == m->selected) {
                col = pulse;
            }
            if (m->kind[i] == 0) {
                col = (u8 *)&g_TitleGold;
            }
            if (m->screen == 1 && m->selected == 0 && i == 1) {
                col = pulse;
            }
            Font_SetLayerColour(5, i, col);
            if (c == 1) {
                Font_SetLayerAlpha(5, i, alpha);
                if (d == 1) {
                    f32 s;
                    l = Font_GetLayer(5, i);
                    s = math_ease_in_out_quad(1.0f - b);
                    l->x = m->itemX[i] + (flip ? -s : s) * slide;
                    flip ^= 1;
                    slide += 50.0f;
                }
            }
        }
    }

    if (m->shadow < 5.0f || b < 1.0f) {
        FontLayerMenu *dst;
        FontLayerMenu *src;
        f32 off;

        m->shadow += dt * 14.0f;
        if (m->shadow >= 5.0f) {
            m->shadow = 5.0f;
        }
        dst = Font_GetLayer(5, 10);
        src = Font_GetLayer(5, 9);
        c_memcpy(dst, src, sizeof(FontLayerMenu));
        do { do { if (((u32)dst << 1) & 1U) dst = (FontLayerMenu *)0; } while (0); } while (0);
        off = b * 5.0f;
        dst->x = src->x + off;
        dst->y = src->y + off;
        memcpy(dst->rgba, &g_TitleBlack, 4);

        dst = Font_GetLayer(5, 8);
        src = Font_GetLayer(5, m->selected);
        c_memcpy(dst, src, sizeof(FontLayerMenu));
        dst->x = src->x + m->shadow;
        dst->y = src->y + m->shadow;
        memcpy(dst->rgba, &g_TitleBlack, 4);
    }

    Font_SetLayerAlpha(5, 8, (u8)(u32)(b * 85.0f * ((f32)((FontLayerMenu *)Font_GetLayer(5, m->selected))->rgba[3] / 255.0f)));
    Font_SetLayerAlpha(5, 10, (u8)(u32)(b * 85.0f));
    Font_SetLayerAlpha(5, 9, alpha);
}

void Menu_UpdatePending(MenuConfirmPrompt *menu, f32 dt) {
    f32 curFade;
    f32 nextFade;
    f32 alpha9f;
    f32 alpha10f;
    f32 alpha11f;
    f32 alpha12f;
    s32 alpha9;
    s32 alpha10;
    s32 alpha11;
    s32 alpha12;
    FontLayerPos *layerStart;
    FontLayerPos *layerDone;

    if ((F5_PTR_GET(menu->msg, char) != NULL) && (menu->msgFade == 0.0f)) {
        layerStart = Font_GetLayer(5, 9);
        Font_SetText(5, F5_PTR_GET(menu->msg, char), 0xB, -0x100, (s32) (s16) (s32) layerStart->y);
        Font_SetText(5, F5_PTR_GET(menu->msg, char), 0xC, -0xFB, (s32) (s16) (s32) (layerStart->y + 5.0f));
        Font_CentreLayer(5, 0xB, 1.0f);
        Font_SetLayerColour(5, 0xB, &g_TitleGold);
        menu->msgFade = 1.0f;
    }
    curFade = menu->msgFade;
    if (curFade > 0.0f) {
        nextFade = curFade - dt;
        menu->msgFade = nextFade;
        if (nextFade < 0.0f) {
            menu->msgFade = 0.0f;
        }
        alpha9f = menu->msgFade * 254.0f;
        alpha9 = (u32) alpha9f;
        Font_SetLayerAlpha(5, 9, alpha9 & 0xFF);
        alpha10f = menu->msgFade * 85.0f;
        alpha10 = (u32) alpha10f;
        Font_SetLayerAlpha(5, 0xA, alpha10 & 0xFF);
        alpha11f = (1.0f - menu->msgFade) * 254.0f;
        alpha11 = (u32) alpha11f;
        Font_SetLayerAlpha(5, 0xB, alpha11 & 0xFF);
        alpha12f = (1.0f - menu->msgFade) * 85.0f;
        alpha12 = (u32) alpha12f;
        Font_SetLayerAlpha(5, 0xC, alpha12 & 0xFF);
        if (menu->msgFade == 0.0f) {
            layerDone = Font_GetLayer(5, 9);
            Font_SetText(5, F5_PTR_GET(menu->msg, char), 9, -0x100, (s32) (s16) (s32) layerDone->y);
            Font_SetText(5, F5_PTR_GET(menu->msg, char), 0xA, -0xFB, (s32) (s16) (s32) (layerDone->y + 5.0f));
            Font_SetLayerAlpha(5, 9, 0xFE);
            Font_SetLayerAlpha(5, 0xA, 0x55);
            Font_SetLayerAlpha(5, 0xB, 0);
            Font_SetLayerAlpha(5, 0xC, 0);
            F5_PTR_SET(menu->msg, char, NULL);
        }
    }
}

void Menu_SetupConfirm(MenuConfirmState *menu, unsigned short itemType, u8 defaultYes)
{

  u32 i;
  F5_PTR_SET(menu->text[2], void, string_table_get(0xD0));
  F5_PTR_SET(menu->text[3], void, string_table_get(0xD2));
  F5_PTR_SET(menu->text[4], void, string_table_get(0xD3));
  menu->type[3] = 0xB;
  menu->type[4] = 0xC;
  menu->pos[3].x = -0x34;
  menu->pos[4].x = 0x34;
  menu->pos[2].y = 0x98;
  menu->pos[3].y = 0xA2;
  menu->type[0] = itemType;
  menu->type[2] = 0;
  menu->pos[2].x = 0;
  menu->pos[4].y = 0x7E;
  menu->scale[2] = 1.0f;
  menu->scale[3] = 0.8f;
  menu->scale[4] = 0.8f;
  menu->sel = (defaultYes) ? (3) : (4);
  menu->mask |= 0x1C;
  for (i = 0; i < menu->count; i++)
  {
    if (0x1C & ((u8) (1 << i)))
    {
      FontLayerPos *l;
      Font_SetText(5, F5_PTR_GET(menu->text[i], void), i, menu->pos[i].x - 0x100, menu->pos[i].y + (menu->baseY + (((s32) (i * 0x24)) - (menu->count * 0x12))));
      Font_CentreLayer(5, i, menu->scale[i]);
      l = Font_GetLayer(5, i);
      menu->posX[i] = l->x;
      menu->posY[i] = l->y;
    }
  }

  menu->confirmResult = 0;
}

MenuSetupState *Menu_Setup(MenuSetupState *menu) {
    u32 i;
    u32 m;

    c_memcpy(&g_TitleMenuCopy, menu, 0xF8);
    F5_PTR_SET(menu->text[0], void, string_table_get(0xD0));
    F5_PTR_SET(menu->text[1], void, string_table_get(0xD2));
    F5_PTR_SET(menu->text[2], void, string_table_get(0xD3));
    menu->type[1] = 0x10;
    menu->type[2] = 0x11;
    menu->pos[1].x = -0x34;
    menu->pos[2].x = 0x34;
    menu->pos[0].y = 0x25;
    menu->pos[1].y = 0x2F;
    menu->pos[2].y = 0xB;
    menu->sel = 2;
    menu->type[0] = 0;
    menu->pos[0].x = 0;
    menu->mask = 7;
    menu->scale[0] = 1.1f;
    menu->scale[1] = 0.9f;
    menu->scale[2] = 0.9f;
    m = 7;
    for (i = 0; i < menu->count; i++) {
        if (m & (1 << i)) {
            FontLayerPos *l;
            Font_SetText(5, F5_PTR_GET(menu->text[i], void), i, menu->pos[i].x - 0x100, menu->pos[i].y + (menu->baseY + ((s32)(i * 0x24) - (menu->count * 0x12))));
            Font_CentreLayer(5, i, menu->scale[i]);
            Font_SetLayerAlpha(5, i, 0);
            l = Font_GetLayer(5, i);
            menu->posX[i] = l->x;
            menu->posY[i] = l->y;
        }
    }
    menu->confirmResult = 0;
    return &g_TitleMenuCopy;
}

void Menu_SetupDifficulty(MenuDiffState *menu) {
    u32 i;

    F5_PTR_SET(menu->text[4], void, string_table_get(0xBD));
    SaveSlots_GetSlotIndex(menu);
    menu->type0 = 3;
    menu->type4 = 9;
    menu->pos[2].x = -0x46;
    menu->pos[3].x = 0x46;
    menu->pos[2].y = 0xBB;
    menu->pos[3].y = 0x97;
    menu->type2 = 0;
    menu->type3 = 0;
    menu->pos[4].x = 0;
    menu->pos[4].y = 0x9F;
    menu->sel = 0;
    menu->scale[2] = 0.6f;
    menu->scale[3] = 0.6f;
    menu->scale[4] = 1.0f;
    for (i = 0; i < menu->count; i++) {
        if ((u8)(1 << i) & 0x1F) {
            FontLayerPos *l;
            Font_SetText(5, F5_PTR_GET(menu->text[i], void), i, menu->pos[i].x - 0x100, menu->pos[i].y + (menu->baseY + ((s32)(i * 0x24) - (menu->count * 0x12))));
            Font_CentreLayer(5, i, menu->scale[i]);
            l = Font_GetLayer(5, i);
            menu->posX[i] = l->x;
            menu->posY[i] = l->y;
        }
    }
    menu->confirmResult = 0;
}

void Menu_SetItemStates(OptMenu *m, u8 slot) {
    u32 i;

    for (i = 0; i < 8; i++) {
        if (m->types[i] == 5) {
            s32 id = m->ids[i];
            u32 on;
            void *str;
            if (g_TitleMenuOptionDefs[id].global == 1) {
                u16 bit = g_TitleMenuOptionDefs[id].bit;
                on = ((SaveGlobal *)&g_GameInfo)->u.s.b & (1 << bit);
                if (bit == 4 && g_TitleSpeechMuted != 0) on = 1;
                if ((u8)on) {
                    str = string_table_get(g_TitleMenuOptionDefs[id].onText);
                } else {
                    str = string_table_get(g_TitleMenuOptionDefs[id].offText);
                }
            } else {
                on = g_GameInfo.playerCtrlFlags[slot] & (1 << g_TitleMenuOptionDefs[id].bit);
                if (on) {
                    str = string_table_get(g_TitleMenuOptionDefs[id].onText);
                } else {
                    str = string_table_get(g_TitleMenuOptionDefs[id].offText);
                }
            }
            F5_PTR_SET(m->items[i], void, str);
            Font_SetText(5, F5_PTR_GET(m->items[i], void), (u16)i, -0x100, (s16)(m->yBase + (i * 0x24 - m->count * 0x12)));
        }
    }
}

s32 Star_Update(WipeState *st, f32 dt) {
    s32 w = F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->buf, TileBuf)->w;
    u8 done = 0;
    s32 col;
    u16 row;

    Starfield_BuildMesh(st);
    st->pos += dt * 10.5f;

    switch (st->dir) {
    case WIPE_DIR_LEFT_TO_RIGHT:
        col = (s32)st->pos - 2;
        if (col != st->lastCol && col >= 0 && col < w) {
            for (row = 0; row < F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->buf, TileBuf)->h; row++) {
                s32 idx = (row * w) + col;
                u16 swapTile;
                swapTile = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->buf, TileBuf)->tiles, u16)[idx];
                F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->buf, TileBuf)->tiles, u16)[idx] = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(st->imgB, ImgObj)->buf, TileBuf)->tiles, u16)[idx];
                F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(st->imgB, ImgObj)->buf, TileBuf)->tiles, u16)[idx] = swapTile;
                swapTile = F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->aux, u16)[idx];
                F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->aux, u16)[idx] = F5_PTR_GET(F5_PTR_GET(st->imgB, ImgObj)->aux, u16)[idx];
                F5_PTR_GET(F5_PTR_GET(st->imgB, ImgObj)->aux, u16)[idx] = swapTile;
            }
            st->lastCol = col;
        }
        if (col >= (s32)F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->buf, TileBuf)->w) {
            done = 1;
        }
        break;

    case WIPE_DIR_RIGHT_TO_LEFT:
        { s32 w1 = w + 1; col = w1 - (s32)st->pos; }
        if (col != st->lastCol && col >= 0 && col < w) {
            for (row = 0; row < F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->buf, TileBuf)->h; row++) {
                s32 idx = (row * w) + col;
                u16 swapTile;
                swapTile = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->buf, TileBuf)->tiles, u16)[idx];
                F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->buf, TileBuf)->tiles, u16)[idx] = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(st->imgB, ImgObj)->buf, TileBuf)->tiles, u16)[idx];
                F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(st->imgB, ImgObj)->buf, TileBuf)->tiles, u16)[idx] = swapTile;
                swapTile = F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->aux, u16)[idx];
                F5_PTR_GET(F5_PTR_GET(st->imgA, ImgObj)->aux, u16)[idx] = F5_PTR_GET(F5_PTR_GET(st->imgB, ImgObj)->aux, u16)[idx];
                F5_PTR_GET(F5_PTR_GET(st->imgB, ImgObj)->aux, u16)[idx] = swapTile;
            }
            st->lastCol = col;
        }
        if (col < 0) {
            done = 1;
        }
        break;
    }
    return done;
}

StarField *Starfield_Create(void) {
    StarField *sf;
    u32 i;

    sf = (StarField *)heap_alloc(0x137C, 0);
    mem_fill_byte_fast(sf, 0, 0x137C);
    hal_MtxIdentity(sf->mtx);
    F5_PTR_SET(sf->nodeObj, void, sf->objHdr);
    F5_PTR_SET(sf->meshPtr, void, sf->meshHdr);
    F5_PTR_SET(sf->vertsPtr, void, sf->verts);
    sf->numVerts = 0xC0;
    F5_PTR_SET(sf->primsPtr, void, sf->prims);
    sf->objFlags = 0x08260001;
    sf->numPrims = 0x30;
    for (i = 0; i < 48; i++) {
        QuadPrim *q = &sf->prims[i];
        q->flags = 0x9E;
        q->offsets = 0x0D0C9005;
        q->matFlags = 0xFFFF0000;
        q->idx[0] = i * 4;
        q->idx[1] = i * 4 + 1;
        q->idx[2] = i * 4 + 3;
        q->idx[3] = i * 4 + 2;
        q->v1 = 0;
        q->v0 = 0;
        q->v3 = 0x1000;
        q->v2 = 0x1000;
        q->c[0] = q->c[1] = q->c[2] = q->c[3] = g_TitleWhite;
    }
    return sf;
}

void Starfield_BuildMesh(Star *s) {
    s32 startCol = 0;
    s32 step = 0;
    u32 numTiles = 0;
    StarfieldMesh *m = F5_PTR_GET(s->mesh, StarfieldMesh);
    TileSurf *shown = F5_PTR_GET(F5_PTR_GET(s->shown, StarBackdrop)->surf, TileSurf);
    TileSurf *next = F5_PTR_GET(F5_PTR_GET(s->next, StarBackdrop)->surf, TileSurf);
    f32 x0 = 0.0f;
    f32 y0 = 0.0f;
    u8 mode = s->mode;
    u32 i;
    s32 k;

    switch (mode) {
    case WIPE_DIR_LEFT_TO_RIGHT:
        y0 = -(f32)shown->rows / 2.0f;
        x0 = -(f32)shown->cols / 2.0f + s->time - 1.0f;
        step = 1;
        numTiles = shown->rows * 3;
        startCol = (s32)s->time;
        startCol--;
        break;
    case WIPE_DIR_RIGHT_TO_LEFT:
        y0 = -(f32)shown->rows / 2.0f;
        x0 = (f32)shown->cols / 2.0f - s->time;
        step = -1;
        numTiles = shown->rows * 3;
        startCol = (s32)s->time;
        startCol = shown->cols - startCol;
        break;
    case WIPE_DIR_TOP_TO_BOTTOM:
    case WIPE_DIR_BOTTOM_TO_TOP:
        break;
    }

    m->numTiles = numTiles;
    m->numVerts = numTiles * 4;
    m->numPolys = numTiles;

    k = 0;
    for (i = 0; i < numTiles; k += 4, i++) {
        TitleQuad *tile = &m->tiles[i];
        u32 col = (u32)startCol + ((i % 3 == 1) ? (u32)step : 0);
        u32 cols = shown->cols;
        u32 ccol = col;
        s32 jj, ii;
        s32 xi;
        f32 f;
        do { if (((u32)col << 1) & 1U) col = 0; } while (0);
        if (ccol >= cols) {
            ccol = cols - 1;
        }
        do { do { if (((u32)ccol << 1) & 1U) ccol = 0; } while (0); } while (0);
        col = ccol + (i / 3) * cols;
        tile->material = (u32)F5_PTR_GET(next->tiles, u16)[col] << 16;

        for (jj = 0; jj < 2; jj++) {
            do { do { do { do { do { if (((u32)jj << 1) & 1U) jj = 0; } while (0); } while (0); } while (0); } while (0); } while (0);
            for (ii = 0; ii < 2; ii++) {
                m->verts[k + ii + jj * 2].x = x0 + (f32)ii;
                m->verts[k + ii + jj * 2].y = y0 + (f32)jj;
                m->verts[k + ii + jj * 2].z = 0.0f;
            }
        }

        if (x0 < 0.0f) {
            xi = (s32)x0;
        } else {
            xi = (s32)(x0 + 1.0f);
        }
        f = x0 - (f32)xi + 1.0f;

        switch (s->mode) {
        case WIPE_DIR_LEFT_TO_RIGHT: {
            u16 u = (u16)(u32)(f * 4096.0f);
            u8 c = (u8)(u32)(f * 255.0f);
            switch (i % 3) {
            case WIPE_STRIP_SOLID:
                m->verts[k].x = (f32)(xi - 1);
                m->verts[k + 2].x = (f32)(xi - 1);
                m->verts[k + 1].x -= 1.0f;
                m->verts[k + 3].x -= 1.0f;
                tile->uv[0][0] = 0;
                tile->uv[1][0] = u;
                tile->uv[2][0] = u;
                tile->uv[3][0] = 0;
                tile->rgba[3][3] = 0xFF;
                tile->rgba[2][3] = 0xFF;
                tile->rgba[1][3] = 0xFF;
                tile->rgba[0][3] = 0xFF;
                break;
            case WIPE_STRIP_LEADING:
                m->verts[k + 1].x = (f32)xi;
                m->verts[k + 3].x = (f32)xi;
                tile->uv[0][0] = u;
                tile->uv[1][0] = 0x1000;
                tile->uv[2][0] = 0x1000;
                tile->uv[3][0] = u;
                tile->rgba[0][3] = 0xFF;
                tile->rgba[1][3] = c;
                tile->rgba[2][3] = c;
                tile->rgba[3][3] = 0xFF;
                break;
            case WIPE_STRIP_TRAILING:
                m->verts[k].x = (f32)xi;
                m->verts[k + 2].x = (f32)xi;
                tile->uv[0][0] = 0;
                tile->uv[1][0] = u;
                tile->uv[2][0] = u;
                tile->uv[3][0] = 0;
                tile->rgba[0][3] = c;
                tile->rgba[1][3] = 0;
                tile->rgba[2][3] = 0;
                tile->rgba[3][3] = c;
                break;
            }
            break;
        }
        case WIPE_DIR_RIGHT_TO_LEFT: {
            u16 u = (u16)(u32)((1.0f - f) * 4096.0f);
            u8 c = (u8)(u32)((1.0f - f) * 255.0f);
            switch (i % 3) {
            case WIPE_STRIP_SOLID:
                m->verts[k + 1].x = (f32)(xi + 1);
                m->verts[k + 3].x = (f32)(xi + 1);
                m->verts[k].x += 1.0f;
                m->verts[k + 2].x += 1.0f;
                tile->uv[0][0] = 0x1000 - u;
                tile->uv[1][0] = 0x1000;
                tile->uv[2][0] = 0x1000;
                tile->uv[3][0] = 0x1000 - u;
                tile->rgba[3][3] = 0xFF;
                tile->rgba[2][3] = 0xFF;
                tile->rgba[1][3] = 0xFF;
                tile->rgba[0][3] = 0xFF;
                break;
            case WIPE_STRIP_LEADING:
                m->verts[k].x = (f32)xi;
                m->verts[k + 2].x = (f32)xi;
                tile->uv[0][0] = 0;
                tile->uv[1][0] = 0x1000 - u;
                tile->uv[2][0] = 0x1000 - u;
                tile->uv[3][0] = 0;
                tile->rgba[0][3] = c;
                tile->rgba[1][3] = 0xFF;
                tile->rgba[2][3] = 0xFF;
                tile->rgba[3][3] = c;
                break;
            case WIPE_STRIP_TRAILING:
                m->verts[k + 1].x = (f32)xi;
                m->verts[k + 3].x = (f32)xi;
                tile->uv[0][0] = 0x1000 - u;
                tile->uv[1][0] = 0x1000;
                tile->uv[2][0] = 0x1000;
                tile->uv[3][0] = 0x1000 - u;
                tile->rgba[0][3] = 0;
                tile->rgba[1][3] = c;
                tile->rgba[2][3] = c;
                tile->rgba[3][3] = 0;
                break;
            }
            break;
        }
        }

        if (i % 3 == 2) {
            x0 += 0.0f;
            y0 += 1.0f;
        }
    }
}

CtrlBtn *ui_screen_controller_items_init(void) {
    Vec3 perp;
    Vec3 dir;
    Vec3 zAxis;
    Vec3 p0;
    Vec3 p1;
    CtrlBtn *btns;
    u32 i;
    u32 j;

    btns = heap_alloc(0x1810, 0);
    mem_fill_byte_fast(btns, 0, 0x1810);

    for (i = 0; i < 14; i++) {
        Vec3 *box;
        Vec3 *line;

        hal_MtxIdentity(btns[i].mtx);
        F5_PTR_SET(btns[i].nodeObj, void, btns[i].objHdr);
        F5_PTR_SET(btns[i].meshPtr, void, btns[i].meshHdr);
        F5_PTR_SET(btns[i].vertsPtr, Vec3, btns[i].boxVerts);
        btns[i].numVerts = 8;
        btns[i].objFlags = 0x60009;
        F5_PTR_SET(btns[i].primsPtr, void, btns[i].q);
        btns[i].numPrims = 2;
        box = btns[i].boxVerts;

        btns[i].targetX = g_TitleControlGeom[i].x0;
        btns[i].targetY = (g_TitleControlGeom[i].y0 - 224.0f) + 64.0f;
        btns[i].labelOffX = g_TitleControlGeom[i].x1;
        btns[i].labelOffY = g_TitleControlGeom[i].y1;
        btns[i].anchorX = g_TitleControlGeom[i].x2;
        btns[i].anchorY = g_TitleControlGeom[i].y2;

        p0.x = btns[i].anchorX;
        p0.y = btns[i].anchorY;
        p0.z = 0.0f;
        p1.x = (btns[i].targetX / 64.0f) + btns[i].labelOffX;
        p1.y = (btns[i].targetY / 32.0f) + btns[i].labelOffY;
        p1.z = 0.0f;

        dir.x = p1.x - p0.x;
        dir.y = p1.y - p0.y;
        dir.z = p1.z - p0.z;
        dir.x *= 0.35664f;
        dir.y *= 0.14275f;
        hal_VecNormalize(&dir);

        zAxis.x = 0.0f;
        zAxis.y = 0.0f;
        zAxis.z = 1.0f;
        hal_VecCross(&perp, &dir, &zAxis);

        perp.x *= 0.005f;
        perp.y *= 0.005f;
        perp.z *= 0.005f;
        perp.x *= 2.803948f;
        perp.y *= 7.0052543f;

        line = btns[i].lineVerts;
        line[0].x = p0.x - perp.x;
        line[0].y = p0.y - perp.y;
        line[1].x = p0.x + perp.x;
        line[1].y = p0.y + perp.y;
        line[2].x = p1.x - perp.x;
        line[2].y = p1.y - perp.y;
        line[3].x = p1.x + perp.x;
        line[3].y = p1.y + perp.y;

        box[0].x = btns[i].anchorX - 0.04f;
        box[0].y = btns[i].anchorY - 0.08f;
        box[1].x = btns[i].anchorX + 0.04f;
        box[1].y = btns[i].anchorY - 0.08f;
        box[2].x = btns[i].anchorX - 0.04f;
        box[2].y = btns[i].anchorY + 0.08f;
        box[3].x = btns[i].anchorX + 0.04f;
        box[3].y = btns[i].anchorY + 0.08f;

        hal_MtxSetScale(btns[i].mtx, 0.35664f, 0.14275f, 1.0f);
        vec3_add_inplace(btns[i].mtx, 0.0f, 0.083333336f, 2.41421f);

        for (j = 0; j < 2; j++) {
            Quad34 *q = &btns[i].q[j];
            q->flags = 0x9E;
            q->offsets = 0x0D0C9005;
            q->matFlags = 0;
            q->flags &= ~0x14;
            q->matFlags = 0;
            q->idx[0] = j * 4;
            q->idx[1] = j * 4 + 1;
            q->idx[2] = j * 4 + 3;
            q->idx[3] = j * 4 + 2;
            q->c0 = q->c1 = q->c2 = q->c3 = g_TitlePale;
        }
    }

    return btns;
}

void ControlDiagram_SetLabels(KeyEntry *entries, u8 preset) {
    u32 seen[14];
    u16 *table = F5_PTR_GET(g_TitleControlSchemes[preset], u16);
    u16 *p;
    KeyMap *map;
    u32 i;
    u32 j;
    u16 total;
    FontSprite *first;

    for (i = 0; i < 14; i++) {
        seen[i] = 0;
        entries[i].text[0] = 0;
    }
    Font_SetLayoutMode(1, 0, 0);
    map = g_TitleControlButtonIds;
    p = g_TitleControlOrder;
    while (1) {
        u16 action = *p++;
        u16 key;
        u16 slot;

        if (action == 0xFFFF) {
            break;
        }
        slot = 0xFFFF;
        key = table[action];
        for (j = 0; j < 14; j++) {
            if (map[j].key == key) {
                slot = map[j].idx;
                break;
            }
        }
        if (!((1 << action) & seen[slot])) {
            s32 len = strlen(entries[slot].text);
            if (len != 0) {
                entries[slot].text[len++] = '/';
            }
            {
                u16 *lbl = g_TitleControlTextIds;
                u32 id = lbl[action];
                if (((u32)len << 1) & 1U) { lbl = NULL; }
                name_table_entry_walk(&entries[slot].text[len], string_table_get(id));
            }
            seen[slot] |= (1 << action);
            if ((0xE00 >> action) & 1) {
                seen[slot] |= 0xE00;
            }
        }
    }
    for (i = 0; i < 14; i++) {
        Font_SetText(8, entries[i].text, i, (s16)entries[i].x, (s16)(entries[i].y + 16.0f));
        Font_SetLayerColour(8, i, &g_TitlePale);
        Font_SetLayerAlpha(8, i, 0);
        Font_CentreLayer(8, i, 1.0f);
    }
    total = 0;
    first = Font_GetLayer(8, 0);
    for (i = 0; i < 14; i++) {
        FontSprite *sp = Font_GetLayer(8, i);
        c_memcpy(&g_TitleControlLabelTiles[total], F5_PTR_GET(sp->mats, u16), sp->count * 2);
        c_memcpy(&g_TitleControlLabelPos[total], F5_PTR_GET(sp->pos, Pos16), sp->count * 4);
        if (i != 0) {
            f32 dx = sp->x - first->x;
            f32 dy = sp->y - first->y;
                for (j = 0; j < sp->count; j++) {
                g_TitleControlLabelPos[total + j].x = (s16)(g_TitleControlLabelPos[total + j].x + dx);
                g_TitleControlLabelPos[total + j].y = (s16)(g_TitleControlLabelPos[total + j].y + dy);
            }
        }
        total += sp->count;
    }
    F5_PTR_SET(first->mats, u16, g_TitleControlLabelTiles);
    F5_PTR_SET(first->pos, Pos16, (void *)g_TitleControlLabelPos);
    first->count = total;
    Font_SetLayoutMode(2, 0x200, 0);
}

void ui_screen_controller_fade_nodes(F5Ptr32 *head, CtrlBtnFade *btns, f32 t) {
    u32 i;

    if (t > 0.05f && t < 1.0f) {
        u8 alphaB = (u8)((math_ease_in_out_quad(t) * 0.35f) * 255.0f);
        u8 alphaA = (u8)((math_ease_in_out_quad(t) * 0.65f) * 255.0f);
        for (i = 0; i < 14; i++) {
            CtrlBtnQuadAlpha *q = &btns[i].q1;
            q->a0 = q->a1 = q->a2 = q->a3 = alphaB;
            q = &btns[i].q0;
            q->a0 = q->a1 = q->a2 = q->a3 = alphaA;
            if ((g_RenderFrameCount + i) & 1) {
                btns[i].flags |= 0x20;
            }
        }
    }
    if (t > 0.05f) {
        for (i = 0; i < 14; i++) {
            ListNode *n = &btns[i].node;
            F5_PTR_SET(n->next, ListNode, F5_PTR_LOAD(head, ListNode));
            if (F5_PTR_GET(n->next, ListNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(n->next, ListNode)->prev, ListNode, n);
            }
            do { F5_PTR_SET(n->prev, ListNode, NULL); } while (0);
            F5_PTR_STORE(head, ListNode, n);
        }
    }
    Font_SetLayerAlpha(8, 0, (u8)(t * 254.0f));
}

PasscodeWheelObj *ui_passcode_wheel_init(void) {
    PasscodeWheelObj *obj;
    s32 i;

    obj = heap_alloc(0x1504, 0);
    mem_fill_byte_fast(obj, 0, 0x1504);
    hal_MtxIdentity(obj->mtxA);
    hal_MtxIdentity(obj->mtxB);

    F5_PTR_SET(obj->nodeAObj, void, obj->objAHdr);
    F5_PTR_SET(obj->nodeBObj, void, obj->objBHdr);
    F5_PTR_SET(obj->objAMeshPtr, void, obj->meshAHdr);
    F5_PTR_SET(obj->objAVertsPtr, void, obj->verts);
    obj->objANumVerts = 0x74;
    F5_PTR_SET(obj->objANormsPtr, void, obj->norms);
    obj->objANumNorms = 0x1D;
    obj->objAFlags = 0x06C6000B;
    F5_PTR_SET(obj->objBMeshPtr, void, obj->meshBHdr);
    F5_PTR_SET(obj->objBVertsPtr, void, obj->verts);
    obj->objBNumVerts = 0x74;
    F5_PTR_SET(obj->objBNormsPtr, void, obj->norms);
    obj->objBNumNorms = 0x1D;
    obj->objBFlags = 0x06D6000B;
    F5_PTR_SET(obj->meshAPrimsPtr, void, obj->qA);
    obj->meshANumPrims = 0x1D;
    F5_PTR_SET(obj->meshBPrimsPtr, void, obj->qB);
    obj->meshBNumPrims = 0x1D;

    for (i = 0; i < 29; i++) {
        Quad38 *qa = &obj->qA[i];
        Quad38 *qb = &obj->qB[i];
        u32 tex;

        qa->flags = 0x5E;
        qa->offsets = 0x0E0C9345;
        qa->matTex = 0;
        qb->flags = 0x5E;
        qb->offsets = 0x0E0C9345;
        qb->matTex = 0;

        tex = Font_GetAlphaMaterial(5, F5_PTR_GET(g_TitleWheelLetters, u8)[i]) << 16;
        qa->matTex = tex;
        qb->matTex = tex;

        qa->idx[0] = i * 4;
        qa->idx[1] = i * 4 + 2;
        qa->idx[2] = i * 4 + 3;
        qa->idx[3] = i * 4 + 1;

        qb->idx[0] = i * 4;
        qb->idx[1] = i * 4 + 1;
        qb->idx[2] = i * 4 + 3;
        qb->idx[3] = i * 4 + 2;

        qb->glyphIdx = i;
        qa->glyphIdx = i;

        qa->u2 = 0x1000;
        qa->v1 = 0x1000;
        qa->u1 = 0x1000;
        qa->v0 = 0x1000;
        qb->u0 = 0x1000;
        qb->v1 = 0x1000;
        qb->u1 = 0x1000;
        qb->v2 = 0x1000;

        qa->c0 = qa->c3 = g_TitleLightBlue;
        qa->c1 = qa->c2 = g_TitleBlue;
        qb->c0 = qb->c1 = qb->c2 = qb->c3 = g_TitleBlack;

        ui_passcode_glyph_update(obj, (u8)i, 1.0f);
    }

    ui_passcode_wheel_config(obj, 0.65f, -14.0f);
    return obj;
}

void ui_passcode_glyph_update(RingObj *obj, u8 idx, f32 scale) {
    Vec3 fwd;
    Vec3 up;
    Vec3 right;
    f32 angle;
    f32 w;
    f32 cx;
    f32 sz;
    s32 i;
    s32 j;
    s32 vi;

    angle = ((f32)idx * 6.2831855f) / 29.0f - 0.108330786f;
    w = (f32)Font_GetCharWidth(5, F5_PTR_GET(g_TitleWheelLetters, u8)[idx]);
    cx = 2.0f * __cosf(angle);
    sz = 2.0f * __sinf(angle);

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fwd.x = cx;
    fwd.y = 0.0f;
    fwd.z = sz;
    hal_VecNormalize(&fwd);
    hal_VecCross(&right, &fwd, &up);
    w /= 80.0f;
    right.x *= w;
    right.y *= w;
    right.z *= w;

    vi = idx * 4;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 2; i++) {
            f32 rx = right.x;
            f32 rz;
            if (i == 0) {
                rx = -rx;
            }
            obj->verts[vi].x = cx + (rx * scale);
            do { obj->verts[vi].y = (((f32)j + -0.5f) * 0.5f) * scale; } while (0);
            rz = right.z;
            if (i == 0) {
                rz = -rz;
            }
            obj->verts[vi].z = sz + (rz * scale);
            do { vi += 1; } while (0);
        }
    }

    obj->norms[idx].x = -cx;
    obj->norms[idx].y = 0.0f;
    obj->norms[idx].z = -sz;
    hal_VecNormalize(&obj->norms[idx]);
    obj->flags |= 0x40;
}

u8 ui_passcode_wheel_update(WheelHalView *view, PasscodeWheelState *w, u8 pad, f32 alpha, f32 dt, u8 active, u16 menuId, u8 pulse) {
    u8 idx;
    f32 sc;

    if ((active != 0) && (pad_read_buttons(pad) & 0x400100)) {
        w->vel += 7.5f;
        if (w->vel > 150.0f) {
            w->vel = 150.0f;
        }
    } else if ((active != 0) && (pad_read_buttons(pad) & 0x800200)) {
        w->vel -= 7.5f;
        if (w->vel < -150.0f) {
            w->vel = -150.0f;
        }
    } else if (w->vel != 0.0f) {
        f32 snap;
        if (w->vel < 0.0f) {
            w->vel = (f32)(w->vel + ((fabs(w->vel) * 5.0) / 25.0));
            if (w->vel > -20.0f) {
                w->vel = -20.0f;
            }
        } else if (w->vel > 0.0f) {
            w->vel = (f32)(w->vel - ((fabs(w->vel) * 5.0) / 25.0));
            if (w->vel < 20.0f) {
                w->vel = 20.0f;
            }
        }
        snap = (w->angle - float_fmod_wrap(w->angle, 12.413794f)) + 10.0f;
        if (fabs(w->vel) < 25.0) {
            if ((w->angle < snap) ? ((snap - w->angle) < 0.5f) : ((w->angle - snap) < 0.5f)) {
                w->angle = snap;
                w->vel = 0.0f;
            }
        }
    }
    w->angle += dt * w->vel;
    if (w->angle < 0.0f) {
        w->angle += 360.0f;
    }
    if (w->angle >= 360.0f) {
        w->angle -= 360.0f;
    }
    if (alpha > 0.05f) {
        f32 t = (g_TitleFrontendTimer / 30.0f) * 3.2f;
        hal_MtxSetScale(&w->mtx0, 0.34f, 0.34f, 0.34f);
        rot_matrix_angle_neg_call(&w->mtx0, w->angle + ((1.0f - alpha) * 69.69f));
        sincos_rotate_buffer_scaled(&w->mtx0, w->tiltX);
        vec3_add_inplace(&w->mtx0, 0.0f, w->posY, 2.41421f - ((1.0f - alpha) * 0.8172f));
        c_memcpy(&w->mtx1, &w->mtx0, 0x30);
        w->flagsA4 &= ~0x60;
        w->flags100 &= ~0x60;
        F5_PTR_SET(view->lights, HalLight, &g_TitleLetterLight);
        g_TitleLetterLight.x = 0.0f;
        g_TitleLetterLight.y = w->posY;
        g_TitleLetterLight.z = 0.41421008f;
        g_TitleLetterLight.r = (__sinf(t) * 0.35f) + 1.1f;
        g_TitleLetterLight.g = (__sinf(t) * 0.3f) + 1.1f;
        g_TitleLetterLight.b = (__sinf(t) * 0.25f) + 1.1f;
        g_TitleLetterLight.range = (__sinf((g_TitleFrontendTimer / 30.0f) * 7.2f) * 7.5f) + 20.0f;
        w->flagsA4 |= 0x20;
        if (alpha < 1.0f) {
            s32 i;
            for (i = 0; i < 29; i++) {
                WheelQuad *q = &w->quads[0][i];
                u8 a = (u8)(u32)(alpha * 255.0f);
                q->a3 = a;
                q->a2 = a;
                q->a1 = a;
                q->a0 = a;
                q = &w->quads[1][i];
                a = (u8)(u32)(alpha * 255.0f);
                q->a3 = a;
                q->a2 = a;
                q->a1 = a;
                q->a0 = a;
            }
            w->flagsA4 |= 0x20;
            w->flags100 |= 0x20;
        }
        do {
            Node *n = &w->node1;
            if (F5_PTR_SET(w->node1.next, Node, F5_PTR_GET(view->root, Node)) != NULL) {
                F5_PTR_SET(F5_PTR_GET(w->node1.next, Node)->prev, Node, n);
            }
            F5_PTR_SET(w->node1.prev, Node, NULL);
            F5_PTR_SET(view->root, Node, n);
        } while (0);
        if (((u16)menuId == 0xD) || ((u16)menuId == 0xE)) {
            TitleText_Draw(view, alpha);
        }
        F5_PTR_SET(w->node0.next, Node, F5_PTR_GET(view->root, Node));
        if (F5_PTR_GET(w->node0.next, Node) != NULL) {
            F5_PTR_SET(F5_PTR_GET(w->node0.next, Node)->prev, Node, &w->node0);
        }
        F5_PTR_SET(w->node0.prev, Node, NULL);
        F5_PTR_SET(view->root, Node, &w->node0);
    } else {
        w->sel = 0xFF;
        w->pulseT = 0.0f;
    }
    idx = (u8)(u32)(((float_fmod_wrap(w->angle + 270.0f + 0.04027778f, 360.0f) / 360.0f) * 29.0f) + 0.75f);
    if (idx >= 29) {
        idx -= 29;
    }
    if (idx != w->sel) {
        if (w->sel != 0xFF) {
            ui_passcode_glyph_update(w, w->sel, 1.0f);
            sndFXStart(0x79, 0x6E, 0x40);
        }
        w->sel = idx;
        w->pulseT = 0.0f;
    }
    if (pulse) {
        sc = (((__sinf(w->pulseT * 6.2f) * 0.2f) + 0.1f) * alpha) + 1.0f;
    } else {
        sc = 1.0f;
    }
    ui_passcode_glyph_update(w, idx, sc);
    w->pulseT += dt;
    return idx;
}

u16 Title_StepConfirm(u8 reset, u16 retVal, f32 dt, MenuConfirmPrompt *menu, f32 fade, u8 pad) {
    u8 i;

    if (reset == 1) {
        g_TitleConfirmCount = 0;
        g_TitleConfirmState = 0;
        g_TitleConfirmFade = 0.0f;
        return 0;
    }
    switch (g_TitleConfirmState) {
    case CONFIRM_STATE_FADE_OUT: {
        f32 inv;
        u8 isFirst;
        g_TitleConfirmFade += 2.0f * dt;
        if (g_TitleConfirmFade > 1.0f) {
            g_TitleConfirmFade = 1.0f;
        }
        inv = 1.0f - g_TitleConfirmFade;
        isFirst = (g_TitleConfirmCount == 0);
        for (i = 2; i < 5; i++) {
            Font_SetLayerAlpha(5, i, (u8)(u32)(inv * 254.0f));
        }
        if (isFirst) {
            for (i = 0; i < 3; i++) {
                if (i != g_TitleCardSel) {
                    g_TitleSaveSlots[i].scale = inv;
                }
            }
        }
        Font_SetLayerAlpha(5, 8, (u8)(u32)(fade * 85.0f * ((f32)((FontLayerAlpha *)Font_GetLayer(5, menu->sel))->alpha / 255.0f)));
        if (g_TitleConfirmFade == 1.0f) {
            Menu_SetupConfirm(menu, 0xD, 0);
            if (g_TitleConfirmCount != 0) {
                u32 j;
                F5_PTR_SET(menu->text[2], char, string_table_get(0xD1));
                menu->scale[2] = 1.2f;
                for (j = 0; j < menu->count; j++) {
                    if ((u8)(1 << j) & 4) {
                        FontLayerAlpha *fl;
                        Font_SetText(5, F5_PTR_GET(menu->text[j], char), j, menu->pos[j].x - 0x100, (s16)(menu->pos[j].y + (menu->baseY + ((j * 0x24) - (menu->count * 0x12)))));
                        Font_CentreLayer(5, j, menu->scale[j]);
                        fl = Font_GetLayer(5, j);
                        menu->posX[j] = fl->x;
                        menu->posY[j] = fl->y;
                    }
                }
            }
            Menu_Update(menu, dt, fade, 0, 0);
            g_TitleConfirmState = 1;
        }
        break;
    }
    case CONFIRM_STATE_FADE_IN: {
        f32 inv;
        g_TitleConfirmFade -= 2.0f * dt;
        if (g_TitleConfirmFade < 0.0f) {
            g_TitleConfirmFade = 0.0f;
            g_TitleConfirmState = 2;
        }
        inv = 1.0f - g_TitleConfirmFade;
        for (i = 2; i < 5; i++) {
            Font_SetLayerAlpha(5, i, (u8)(u32)(inv * 254.0f));
        }
        Font_SetLayerAlpha(5, 8, (u8)(u32)(fade * 85.0f * ((f32)((FontLayerAlpha *)Font_GetLayer(5, menu->sel))->alpha / 255.0f)));
        break;
    }
    case CONFIRM_STATE_INPUT:
        if (Input_GetMenuKeys(pad) & 0x9000) {
            if (menu->sel == 3) {
                if (g_TitleConfirmCount == 0) {
                    sndFXStart(0x69, 0x64, 0x40);
                    g_TitleConfirmState = 0;
                    g_TitleConfirmCount++;
                } else {
                    sndFXStart(0x17, 0x5F, 0x40);
                    save_slot_delete(g_TitleCardSel);
                    F5_PTR_SET(g_TitleSaveSlots[g_TitleCardSel].savedGame, void, NULL);
                    g_TitleSaveSlots[g_TitleCardSel].active = 0;
                    g_TitleEraseFade = 0.0f;
                    g_TitleEraseStage = 0;
                    g_TitlePilotErased = 1;
                    *(Name4 *)g_TitleSaveSlots[g_TitleCardSel].name = *(const Name4 *)"---";
                    goto done_del;
                }
            } else {
                sndFXStart(0x18, 0x64, 0x40);
            done_del:
                g_TitleSlotMenuSet = 0;
                g_TitleSlotFromErase = 1;
                g_TitleSlotFade = 1.0f;
                {
                    char *s = string_table_get(0xBC);
                    if (menu->msgFade == 0.0f) {
                        F5_PTR_SET(menu->msg, char, s);
                    }
                }
                retVal = 9;
            }
        } else {
            pad_button_states_clear(pad, 0xD000);
            retVal = 0xFFFF;
        }
        break;
    }
    return retVal;
}

void Passcode_Screen(HighScoreRecord *table, HighScoreScreenState *h_state, u8 player, f32 dt, f32 fade, u8 keys) {
    char line2[0x80];
    char cols[3][0x30];
    u16 tabs1[6] = { 45, 90, 320, 360, 400, 0 };
    u16 tabs2[4] = { 317, 357, 397, 0 };
    u8 rgb[4];
    char name[4];
    f32 amp;
    s8 k;

    amp = 0.0f;
    switch (h_state->phase) {
    case HS_PHASE_BUILD: {
        s8 i;
        s8 row;
        Font_SetTabStops(0xB, tabs1, 5);
        Font_SetTabStops(5, tabs1, 5);
        Font_SetLayoutMode(1, 0, 0);
        line2[0] = 0;
        g_TitleHsLineBuf[0] = 0;
        cols[2][0] = 0;
        cols[1][0] = 0;
        cols[0][0] = 0;
        row = 0;
        for (i = h_state->first; i < h_state->first + 5; i++, row++) {
#ifdef PC_PORT
            /* On N64 BE, score.b[1] is the low byte of u16 score.all (bits 0..7);
             * on little-endian PC hosts, read score.all & 0x1F directly. */
            u8 grade = (u8)(((table[i].score.all & 0x1F) + ((table[i].score.all >> 5) & 0x1F) * 2 + ((table[i].score.all >> 10) & 0x1F) * 4) >> 2);
#else
            u8 grade = (u8)(((table[i].score.b[1] & 0x1F) + ((table[i].score.all >> 5) & 0x1F) * 2 + ((table[i].score.all >> 10) & 0x1F) * 4) >> 2);
#endif
            if (grade >= 0x10) {
                grade = 0xF;
            }
            sprintf(g_TitleHsLineBuf + strlen(g_TitleHsLineBuf), "\t\t%s\t\t\t\n\t\t%s",
                    string_table_get(table[i].mission), string_table_get(grade + 0xA6) + 1);
            g_TitleHsLineBuf[strlen(g_TitleHsLineBuf) - 1] = 0;
            sprintf(g_TitleHsLineBuf + strlen(g_TitleHsLineBuf), "\n\n");
            sprintf(line2 + strlen(line2), "%d%s\n\n\n", i + 1,
                    (i == 0) ? string_table_get(0xD5) :
                    (i == 1) ? string_table_get(0xD6) :
                    (i == 2) ? string_table_get(0xD7) :
                               string_table_get(0xD8));
            sprintf(cols[0] + strlen(cols[0]), "%d\n\n\n", (table[i].score.all >> 10) & 0x1F);
            sprintf(cols[1] + strlen(cols[1]), "%d\n\n\n", (table[i].score.all >> 5) & 0x1F);
            sprintf(cols[2] + strlen(cols[2]), "%d\n\n\n", table[i].score.all & 0x1F);
            name[0] = table[i].name[0];
            name[1] = table[i].name[1];
            name[2] = table[i].name[2];
            name[3] = 0;
            Font_SetText(5, name, row + 2, -0xB4, row * 0x33 - 0x6E);
        }
        Font_SetText(0xB, g_TitleHsLineBuf, 1, -0xDC, -0x6E);
        Font_SetText(0xB, line2, 2, -0xD1, -0x66);
        Font_SetLayoutMode(2, 0x200, 0);
        for (k = 0; k < 3; k++) {
            Font_SetText(0xB, cols[k], k + 3, tabs2[k] - 0x1C5 + (k == 2), -0x66);
        }
        Font_SetLayoutMode(1, 0, 0);
        for (row = 0; row < 5; row++) {
            Font_CentreLayer(5, row + 2, 0.71f);
            Font_SetLayerColour(5, row + 2, &g_TitleGold);
        }
        for (k = 1; k <= 5; k++) {
            Font_SetLayerColour(0xB, k, &g_TitlePale);
            Font_CentreLayer(0xB, k, 1.0f);
        }
        Font_SetTabStops(8, tabs2, 7);
        Font_SetText(8, "\t\x04\t\x03\t\x02\n\n\n\t\x04\t\x03\t\x02\n\n\n\t\x04\t\x03\t\x02\n\n\n\t\x04\t\x03\t\x02\n\n\n\t\x04\t\x03\t\x02", 1, -0xC4, -0x5E);
        LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(8, 1)), 0x19);
        Font_SetLayerColour(8, 1, &g_TitleWhite);
        Font_CentreLayer(8, 1, 1.0f);
        Font_SetLayoutMode(2, 0x200, 0);
        Font_ClearTabStops(0xB);
        Font_ClearTabStops(8);
        Font_ClearTabStops(5);
        for (k = 0; k < 5; k++) {
            FontLayerFull *l = Font_GetLayer(0xB, k + 1);
            h_state->posX[k] = l->x;
            h_state->posY[k] = l->y;
            l = Font_GetLayer(5, k + 2);
            h_state->posX[k + 5] = l->x;
            h_state->posY[k + 5] = l->y;
            if (k < 1) {
                l = Font_GetLayer(8, k + 1);
                h_state->posX[k + 10] = l->x;
                h_state->posY[k + 10] = l->y;
            }
        }
        h_state->phase = 1;
    }
    case HS_PHASE_FADE_IN:
        h_state->time += dt * 1.2717f;
        if (h_state->time > 1.0f) {
            h_state->time = 1.0f;
        }
        amp = h_state->time * 254.0f;
        if (h_state->time == 1.0f) {
            h_state->time = 0.0f;
            h_state->phase = 2;
        }
        break;
    case HS_PHASE_HOLD: {
        s8 dir = 1;
        h_state->time += dt;
        amp = 254.0f;
        if (keys != 0) {
            if (Input_GetMenuKeys(player) & 0xA00A00) {
                h_state->time = 10.0f;
                dir = -1;
            }
            if (Input_GetMenuKeys(player) & 0x500500) {
                h_state->time = 10.0f;
            }
        }
        if (h_state->time >= 10.0f) {
            sndFXStart(0x7A, 0x3C, 0x40);
            h_state->dir = dir;
            h_state->time = 0.0f;
            h_state->phase = 3;
        }
        break;
    }
    case HS_PHASE_FADE_OUT:
        h_state->time += dt * 1.2717f;
        if (h_state->time > 1.0f) {
            h_state->time = 1.0f;
        }
        amp = (1.0f - h_state->time) * 254.0f;
        if (h_state->time == 1.0f) {
            h_state->first += h_state->dir * 5;
            if (h_state->first >= 10) {
                h_state->first = 0;
            }
            if (h_state->first < 0) {
                h_state->first = 5;
            }
            h_state->time = 0.0f;
            h_state->phase = 0;
        }
        break;
    }

    for (k = 0; k < 8; k++) {
        LayerPool_SetVisible(F5_PTR_GET(g_TitleHsHiddenPool, void), Font_GetLayer(0xB, k), 0);
    }

    for (k = 0; k < 5; k++) {
        f32 off = math_ease_in_out_quad(1.0f - (amp * fade) / 254.0f) * 350.0f;
        FontLayerFull *l;
        if (h_state->phase == 3) {
            off = -off;
        }
        Font_SetLayerAlpha(0xB, k + 1, 0xFF);
        l = Font_GetLayer(0xB, k + 1);
        l->y = h_state->posY[k] + ((k < 2) ? -1 : 1) * off;
        Font_SetLayerAlpha(5, k + 2, 0xFE);
        l = Font_GetLayer(5, k + 2);
        l->y = h_state->posY[k + 5] + off;
        if (k < 1) {
            Font_SetLayerAlpha(8, k + 1, 0xFE);
            l = Font_GetLayer(8, k + 1);
            l->y = h_state->posY[k + 10] + off;
        }
    }

    for (k = 0; k < 5; k++) {
        f32 t = math_ease_in_out_quad(__sinf(g_TitleFrontendTimer / 10.0f + ((f32)(4 - k) * 3.1415927f) / 3.0f) * 0.5f + 0.5f);
        f32 u = 1.0f - t;
        rgb[0] = (u8)((f32)g_TitleDarkGold[0] * t + u * 255.0f);
        rgb[1] = (u8)((f32)g_TitleDarkGold[1] * t + u * 255.0f);
        rgb[2] = (u8)((f32)g_TitleDarkGold[2] * t + u * 255.0f);
        Font_SetLayerColour(5, k + 2, rgb);
    }

    if (g_GameInfo.rank != 0) {
        FontLayerFull *l = Backdrop_GetLayer(F5_PTR_GET(g_TitleHsCursor, Backdrop));
        s32 row = g_GameInfo.rank - 1;
        if (row >= h_state->first && row < h_state->first + 5) {
            l->flags |= 3;
            memcpy(l->rgba, g_TitleHsCursorColour, 4);
            l->scaleX = 3.9f;
            l->scaleY = 2.55f;
            l->x = -64.0f * l->scaleX;
            l->y = -16.0f * l->scaleY - 93.0f + (f32)(g_GameInfo.rank - h_state->first - 1) * 51.0f;
            l->rgba[3] = (u8)((__sinf(g_TitleFrontendTimer / 5.5f) * 15.0f + 75.0f) * amp / 254.0f * fade);
            LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), l, l->rgba[3] != 0);
        } else {
            LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), l, 0);
        }
    }
}

void Slider_SetStyle(u8 isCredits, f32 alpha) {
    u8 a;
    u8 b;
    f32 scale;
    f32 xpos;
    FontLayer *layer;

    a = isCredits ? 9 : 8;
    b = isCredits ? 14 : 16;
    scale = isCredits ? 0.48f : 1.0f;
    xpos = isCredits ? 212.0f : 160.0f;

    if (g_GameInputLocked != 0) {
        layer = Font_GetLayer(a, b);
        Font_SetLayoutMode(2, 0x200, 0);
        Font_SetText(a, string_table_get(0xD4), b, (s16)(s32)(xpos + -256.0f), 0xBE);
        Font_SetLayerColour(a, b, &g_TitleGold);
        Font_CentreLayer(a, b, scale);
        if (isCredits != 0) {
            layer->scaleY *= 1.2f;
        }
        Font_SetLayerAlpha(a, b, (u8)(u32)(alpha * 254.0f));
    } else {
        Font_SetLayerAlpha(a, b, 0);
    }
}

static const Songs4 s_tally_result_songs = {{0x35, 0x36, 0x36, 0x37}};

void Title_Run(u8 pad, MedalStats *stats, u8 level, u8 mode) {
    char buf[16];
    Songs4 songs;
    u8 done;
    f32 fadeOut;
    f32 songDelay;
    f32 waitT;
    f32 alpha1;
    f32 alpha2;
    f32 alpha3;
    f32 dt;
    f32 spinDir;
    u8 speechDone;
    u8 songDone;
    u32 state;
    s32 medal;

    done = 0;
    songs = s_tally_result_songs;
    alpha1 = 0.0f;
    Title_InitGoldMedals();
    Tally_StartMusic();
    Medal_LoadModel(&g_TitleView);
    sprintf(buf, "back%d", (s16)(Rand_Next() % 7) + 1);
    F5_PTR_SET(g_TitleBackdrop, Backdrop, backdrop_jpeg_create(buf, 2, 0x40, 0x20, 0, g_GameThreadId));
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool2, void), Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop)), 0xA);
    LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool2, void), Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop)), 1);
    Backdrop_SetPosition(F5_PTR_GET(g_TitleBackdrop, Backdrop), -0x100, -0xE0);
    Tally_ShowResult(mode);
    medal_info_load();
    medal = Tally_BuildText(stats, level, mode);
    craft_cfg_init_default(F5_PTR_GET(g_TitleMedalInst, MedalModelInst), medal);
    spinDir = 1.0f;
    Medal_SetShadow(medal == 0);
    Tally_SetFontAlpha(0.0f, 0.0f);
    g_TitleSongSeq = sndSeqPlay(0x1D, (u16)songs.a[mode], sound_get_song_data(songs.a[mode]), 0);
    g_TitleFrontendTimer = 0.0f;
    alpha2 = 0.0f;
    speechDone = 0;
    fadeOut = 0.0f;
    songDelay = 1.0f;
    alpha3 = 0.0f;
    waitT = 0.0f;
    songDone = 0;
    state = 0;
    do {
        void *savedRoot;
        dt = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        g_TitleFrontendTimer += dt * 30.0f;
        Rand_Next();
        dc0_retry_wait();
        ring_cursor_zeroer();
        F5_PTR_SET(g_TitleView.root, void, NULL);
        switch (state) {
        case TALLY_STATE_FADE_BANNER:
            if (alpha1 == 1.0f) {
                alpha3 += dt;
                if (alpha3 > 1.0f) {
                    alpha3 = 1.0f;
                }
                F5_PTR_GET(g_TallyResultLayer, FontLayer)->color.a = (u8)(u32)(alpha3 * 255.0f);
                if (alpha3 == 1.0f) {
                    state = 1;
                }
            }
            break;
        case TALLY_STATE_WAIT_BANNER:
            if (Input_GetMenuKeys(pad) & 0x9000) {
                state = 2;
            } else if (songDone) {
                state = 2;
            }
            break;
        case TALLY_STATE_FADE_STATS:
            alpha2 += dt;
            if (alpha2 > 1.0f) {
                alpha2 = 1.0f;
            }
            Tally_SetFontAlpha(alpha2, dt);
            F5_PTR_GET(g_TallyResultLayer, FontLayer)->color.a = (u8)(u32)((1.0f - alpha2) * 255.0f);
            if (alpha2 == 1.0f) {
                LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TallyResultLayer, FontLayer), 0);
                state = 3;
            }
            break;
        case TALLY_STATE_SHOW_STATS:
            waitT += dt;
            if (!speechDone && (waitT > 1.5f) && (mode == 0)) {
                speechDone = 1;
            }
            if (Input_GetMenuKeys(pad) & 0x9000) {
                if (F5_PTR_GET(g_TitleSpeechQueue, void) != 0) {
                    Scroller_RequestStop(F5_PTR_GET(g_TitleSpeechQueue, void));
                }
                sndFXStart(0x43, 0x6E, 0x40);
                sndSeqVolume(0, 0x6D6, g_TitleSongSeq, 1);
                state = 5;
                attract_state_word_set_b(8);
            }
            Tally_SetFontAlpha(alpha2, dt);
            break;
        case TALLY_STATE_EXIT_WIPE:
            fadeOut += dt * 0.5f;
            if (fadeOut > 1.0f) {
                fadeOut = 1.0f;
                done = 1;
            }
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleX = (math_ease_in_out_quad(fadeOut) * 3.2f * 512.0f) / 640.0f;
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleY = math_ease_in_out_quad(fadeOut) * 3.2f;
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->x = F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleX * -128.0f;
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->y = F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleY * -128.0f;
            LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer), 1);
            break;
        }
        if (!sndSeqGetValid(g_TitleSongSeq)) {
            songDelay -= dt;
            if (songDelay < 0.0f) {
                g_TitleSongSeq = sndSeqPlay(0xC, 0x1C, sound_get_song_data(0x1C), 0);
                songDone = 1;
            }
        }
        if ((F5_PTR_GET(g_TitleSpeechQueue, void) != 0) && (SpeechQueue_Update(F5_PTR_GET(g_TitleSpeechQueue, void), dt) == 1)) {
            sndSeqVolume(0x78, 0x1F4, g_TitleSongSeq, 0);
            F5_PTR_SET(g_TitleSpeechQueue, void, NULL);
        }
        if (spinDir > 0.0f) {
            alpha1 += dt * 0.5f;
            if (alpha1 > 1.0f) {
                alpha1 = 1.0f;
            }
        } else {
            alpha1 -= dt;
            if (alpha1 < 0.0f) {
                alpha1 = 0.0f;
            }
        }
        if (medal != 0) {
            f32 sc = math_ease_in_out_quad(alpha1);
            Medal_Update((MedalHalView *)&g_TitleView, sc, g_TitleFrontendTimer, 0.0f);
            Medal_UpdateFade(sc, 0);
        } else {
            f32 sc = math_ease_in_out_quad(alpha1);
            Tally_UpdateFlash((View *)&g_TitleView, sc, g_TitleFrontendTimer);
            Medal_UpdateFade(sc, 1);
        }
        savedRoot = F5_PTR_GET(g_TitleView.root, void);
        F5_PTR_SET(g_TitleView.root, void, NULL);
        F5_PTR_SET(g_TitleView.backBitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleFrontendPool2, void)));
        F5_PTR_SET(g_TitleView.bitmaps, void, NULL);
        dl_segment_begin(&g_TitleView);
        frame_counter_reset();
        F5_PTR_SET(g_TitleView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleFrontendPool, void)));
        F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);
        F5_PTR_SET(g_TitleView.root, void, savedRoot);
        dl_segment_begin(&g_TitleView);
        dl_frame_seal();
        frame_post_seal_gc();
    } while (done != 1);
    present_barrier_and_frame_record_drain();
    jpeg_stream_stop();
    speech_shutdown();
    sndSilence();
    while (!sndIsIdle()) {
    }
}

static const char s_model_medal_path[] = "frontend/medal/medal";
static const char s_model_medal_name[] = "medal";

void Medal_LoadModel(void *unused0) {
    char buf[16];
    u8 i;

    hob_model_load((char *)s_model_medal_path, 0, 0, 0);
    F5_PTR_SET(g_TitleMedalInst, MedalModelInst, hob_inst_create((char *)s_model_medal_name));
    Model_SetDrawFlags(F5_PTR_GET(g_TitleMedalInst, MedalModelInst), 0, 0x01060000, 0);
    for (i = 0; i < 3; i++) {
        sprintf(buf, (char *)s_fmt_layer_idx, i);
        F5_PTR_SET(g_TitleMedalLayerObj[i], SubNode, F5_PTR_GET(F5_PTR_GET(((NodeOuter *)hob_inst_find_node_by_name(F5_PTR_GET(g_TitleMedalInst, MedalModelInst), buf, 0))->mid, NodeMid)->node, SubNode));
        F5_PTR_GET(g_TitleMedalLayerObj[i], SubNode)->flags &= ~8;
        hob_mesh_replace_material(F5_PTR_GET(g_TitleMedalLayerObj[i], SubNode), 0xFFFF, g_TitleRefMat);
    }
    RebelLogo_Load(0, 1);
}

void Medal_Update(MedalHalView *view, f32 alpha, f32 t, f32 phase) {
    char name[16];
    Vec3 pos;
    HalMatrix mtx;
    f32 s;
    u8 i;

    if (alpha > 0.05f) {
        g_TitleMedalLights[0].dir.z = 0.5f;
        g_TitleMedalLights[1].dir.x = __sinf(t / 45.0f);
        g_TitleMedalLights[1].dir.y = __cosf(t / 45.0f);
        g_TitleMedalLights[1].dir.z = 0.5f;
        hal_VecNormalize(&g_TitleMedalLights[0].dir);
        hal_VecNormalize(&g_TitleMedalLights[1].dir);
        F5_PTR_SET(view->lights, MedalHalLight, g_TitleMedalLights);
        Model_SetDrawFlags(F5_PTR_GET(g_TitleMedalInst, MedalModelInst), 0, 0x20, 0x100000);
        pos.x = __cosf((t * 1.1f * 3.1415927f) / 180.0f) * 0.9f;
        pos.y = __sinf((t * 1.3f * 3.1415927f) / 180.0f) * 0.8f;
        pos.z = (__sinf((t * 3.1415927f) / 180.0f) * 0.5f) + 6.0f;
        Frontend_ProjectPoint((MeshObj *)F5_PTR_GET(g_TitleMedalLayerObj[0], SubNode), &F5_PTR_GET(g_TitleMedalInst, MedalModelInst)->mtx, &pos, 0.5f);
        Frontend_ProjectPoint((MeshObj *)F5_PTR_GET(g_TitleMedalLayerObj[1], SubNode), &F5_PTR_GET(g_TitleMedalInst, MedalModelInst)->mtx, &pos, 2.5f);
        Frontend_ProjectPoint((MeshObj *)F5_PTR_GET(g_TitleMedalLayerObj[2], SubNode), &F5_PTR_GET(g_TitleMedalInst, MedalModelInst)->mtx, &pos, 1.0f);
        hal_MtxSetScale(&mtx, alpha * 1.54f, alpha * 1.54f, alpha * 1.54f);
        s = math_ease_in_out_quad(phase);
        if (s > 0.5f) {
            s = 1.0f - s;
        }
        s = 1.0f - (s / 1.4f);
        matrix_scale_mul(&mtx, s, s, s);
        sincos_rotate_buffer_scaled(&mtx, (__sinf(t / 29.0f) * 2.5f) + 180.0f);
        rot_matrix_angle_neg_call(&mtx, __sinf(t / 37.0f) * 2.5f);
        rot_matrix_angle_fill(&mtx, (math_ease_in_out_quad(alpha) * 360.0f) + 180.0f);
        rot_matrix_angle_fill(&mtx, math_ease_in_out_quad(phase) * 360.0f);
        vec3_add_inplace(&mtx, 0.0f, 0.0f, 15.0f);
        for (i = 0; i < 3; i++) {
            HalMtxNode *node;
            sprintf(name, (char *)s_fmt_layer_idx, 2 - i);
            node = hob_inst_find_node_by_name(F5_PTR_GET(g_TitleMedalInst, MedalModelInst), name, 0);
            node->mtx = mtx;
            do {
            F5_PTR_SET(node->next, HalMtxNode, F5_PTR_GET(view->root, HalMtxNode));
            if (F5_PTR_GET(node->next, HalMtxNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(node->next, HalMtxNode)->prev, HalMtxNode, node);
            }
            F5_PTR_SET(node->prev, HalMtxNode, NULL);
            F5_PTR_SET(view->root, HalMtxNode, node);
            } while (0);
        }
    }
}

void craft_cfg_init_default(void *unused0, u8 medalTier) {
    switch (medalTier) {
    case MEDAL_TIER_NONE:
        g_TitleRebelLights[0].r = 0.20769233f;
        g_TitleRebelLights[0].g = 0.2f;
        g_TitleRebelLights[0].b = 0.1923077f;
        g_TitleRebelLights[1].r = 1.4f;
        g_TitleRebelLights[1].g = 1.344f;
        g_TitleRebelLights[1].b = 1.316f;
        break;
    case MEDAL_TIER_BRONZE:
        g_TitleMedalLights[0].r = 0.1f;
        g_TitleMedalLights[0].g = 0.078f;
        g_TitleMedalLights[0].b = 0.078f;
        g_TitleMedalLights[1].r = 1.17f;
        g_TitleMedalLights[1].g = 0.7f;
        g_TitleMedalLights[1].b = 0.49f;
        break;
    case MEDAL_TIER_SILVER:
        g_TitleMedalLights[0].r = 0.1f;
        g_TitleMedalLights[0].g = 0.1f;
        g_TitleMedalLights[0].b = 0.1f;
        g_TitleMedalLights[1].r = 1.4f;
        g_TitleMedalLights[1].g = 1.4f;
        g_TitleMedalLights[1].b = 1.4f;
        break;
    case MEDAL_TIER_GOLD:
        g_TitleMedalLights[0].r = 0.0f;
        g_TitleMedalLights[0].g = 0.0f;
        g_TitleMedalLights[0].b = 0.0f;
        g_TitleMedalLights[1].b = 0.0f;
        g_TitleMedalLights[1].r = 1.7f;
        g_TitleMedalLights[1].g = 1.19f;
        break;
    }
}

static const char s_bg_rebel_shadow[] = "rebel_sh";
static const char s_bg_medal_shadow[] = "medal_sh";

void Medal_SetShadow(u8 isRebel) {
    F5_PTR_SET(g_TitleMedalShadowBackdrop, Backdrop, backdrop_load_tiled(isRebel ? (char *)s_bg_rebel_shadow : (char *)s_bg_medal_shadow, 0x40, 0x40, 1));
    F5_PTR_SET(g_TitleMedalShadowLayer, FontLayer, Backdrop_GetLayer(F5_PTR_GET(g_TitleMedalShadowBackdrop, Backdrop)));
    F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->flags |= 0x08C00003;
    F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->color.r = 0xA;
    F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->color.g = 0;
    F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->color.b = 0;
    F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->color.a = isRebel ? 0xFF : 0xC8;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool2, void), F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer), 0xF);

    F5_PTR_SET(g_TitleMedalShadow2Layer, FontLayer, Backdrop_GetLayer(backdrop_load_tiled((char *)s_bg_medal_shadow, 0x40, 0x40, 1)));
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->flags |= 0x02400003;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.r = 0;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.g = 0;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.b = 0;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.a = 0xFF;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer), 0xF);
}

static const char s_bg_tally_complete[] = "ty_complete";
static const char s_bg_tally_failed[] = "ty_failed";
static const char s_bg_tally_gameover[] = "ty_over";

void Tally_ShowResult(u8 mode) {
    char buf[32];
    const char *names[4] = {s_bg_tally_complete, s_bg_tally_failed, s_bg_tally_failed, s_bg_tally_gameover};
    f32 scales[4] = {1.0f, 1.0f, 1.0f, 1.0f};

    name_table_entry_walk(buf, names[mode]);
    if (mode != 3) {
        if (g_GameInfo.language == 1) {
            sprintf(buf, "%s_d", names[mode]);
        }
        if (g_GameInfo.language == 2) {
            sprintf(buf, "%s_f", names[mode]);
        }
    }
    F5_PTR_SET(g_TallyResultLayer, FontLayer, Backdrop_GetLayer(backdrop_load_tiled(buf, 0x40, 0x40, 1)));
    F5_PTR_GET(g_TallyResultLayer, FontLayer)->flags |= 0x06C00003;
    F5_PTR_GET(g_TallyResultLayer, FontLayer)->color = g_TitleAmber;
    F5_PTR_GET(g_TallyResultLayer, FontLayer)->color.a = 0;
    F5_PTR_GET(g_TallyResultLayer, FontLayer)->scaleX = (scales[mode] * 512.0f) / 640.0f;
    F5_PTR_GET(g_TallyResultLayer, FontLayer)->scaleY = scales[mode];
    F5_PTR_GET(g_TallyResultLayer, FontLayer)->x = F5_PTR_GET(g_TallyResultLayer, FontLayer)->scaleX * -224.0f;
    F5_PTR_GET(g_TallyResultLayer, FontLayer)->y = F5_PTR_GET(g_TallyResultLayer, FontLayer)->scaleY * -96.0f;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TallyResultLayer, FontLayer), 0xF);
    LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TallyResultLayer, FontLayer), 1);
}

static const Tabs3 s_tally_col_tabs = {{0x00a0, 0x00dc, 0x00e6}};
static const Ids4 s_tally_medal_str_ids = {{0x0077, 0x0077, 0x0076, 0x0075}};
static const char s_fmt_tally_two_cols[] = "\n\n\t%s\t\t%s";
static const char s_fmt_tally_left_col[] = "\n\n\t%s";
static const char s_fmt_tally_right_col[] = "\n\n\t\t\t%s";
static const char s_str_newline[] = "\n";

u8 Tally_BuildText(MedalStats *stats, u8 level, u8 mode) {
    char textA[0x100];
    char textB[0x100];
    Tabs3 tabs;
    u8 newBest;
    u8 oldRank;
    u8 grade;
    MedalReq *req;
    u8 pct;
    u8 met;
    u8 rank;
    char *unlockMsg;
    u16 i;

    newBest = 0;
    tabs = s_tally_col_tabs;
    oldRank = g_GameState.rank;
    if (mode != 0) {
        stats->time = 0;
    } else {
        u8 earned = medal_eval_level_tier(level, stats);
        if (earned > g_GameState.medals[level]) {
            g_GameState.medals[level] = earned;
            save_highscore_submit(level);
            newBest = 1;
        }
        Cheat_NoteUnlock(level);
    }
    grade = (g_GameState.medals[level] == 3) ? 3 : (g_GameState.medals[level] + 1);
    req = medal_load_tier_threshold(level, grade);
    met = medal_eval_criteria_mask(req, stats);
    pct = medal_calc_accuracy_pct(stats);
    rank = medal_calc_rank_from_levels(g_GameState.medals);
    unlockMsg = (mode == 0) ? Cheat_GetUnlockMessage(level) : NULL;
    g_GameState.rank = rank;
    eeprom_async_task_stop();
    Medals_UpdateCheatUnlocks(g_GameState.medals);
    save_slot_save(g_SelectedSaveSlot);
    eeprom_async_task_start(4);

    Font_SetText(8, string_table_get(g_TallyResultText[mode]), 0xE, -0x100, -0x64);
    Font_SetText(8, string_table_get(g_TallyResultText[mode]), 0xF, -0xFF, -0x62);
    Font_SetText(5, string_table_get(level), 0, -0x100, -0x8C);
    Font_SetText(5, string_table_get(level), 1, -0xFF, -0x8A);
    if ((g_GameState.lives <= 0) || (mode == 0)) {
        textA[0] = 0;
    } else {
        sprintf(textA, (g_GameState.lives != 1) ? string_table_get(0xE6) : string_table_get(0xE7), g_GameState.lives);
    }
    if (unlockMsg != NULL) {
        name_table_entry_walk(textA, unlockMsg);
    }
    Font_SetText(8, textA, 2, -0x100, -0x48);
    Font_SetText(8, textA, 3, -0xFF, -0x46);
    sprintf(textA, string_table_get(0xD9), string_table_get(grade + 0x6B));
    Font_SetText(8, textA, 4, -0x94, (level != 0x10) ? -0x32 : -0x16);
    Font_SetText(8, textA, 5, -0x93, (level != 0x10) ? -0x30 : -0x14);
    Font_SetTabStops(8, tabs.a, 3);
    Font_SetLayoutMode(1, 0, 0);
    Font_SetText(8, (level == 0x10) ? string_table_get(0xDB) : string_table_get(0xDA), 6, -0x8A, -0xF);
    Font_SetText(8, (level == 0x10) ? string_table_get(0xDB) : string_table_get(0xDA), 7, -0x89, -0xD);

    if (level == 0x10) {
        Ids4 ids = s_tally_medal_str_ids;
        textB[0] = 0;
        textA[0] = 0;
        if (g_GameState.medals[level] == 0) {
            sprintf(textB, (char *)s_fmt_tally_two_cols, string_table_get(ids.a[0]), string_table_get(ids.a[0]));
        } else if (g_GameState.medals[level] != 3) {
            sprintf(textA, (char *)s_fmt_tally_left_col, string_table_get(ids.a[g_GameState.medals[level]]));
            sprintf(textB, (char *)s_fmt_tally_right_col, string_table_get(ids.a[grade]));
        } else {
            sprintf(textA, (char *)s_fmt_tally_two_cols, string_table_get(ids.a[3]), string_table_get(ids.a[3]));
        }
    } else {
        u16 lenB = 0;
        u16 lenA = 0;
        textB[0] = 0;
        textA[0] = 0;
        for (i = 0; i < 5; i++) {
            char *out = ((met >> i) & 1) ? &textA[lenA] : &textB[lenB];
            switch (i) {
            case TALLY_CRIT_TIME:
                sprintf(out, string_table_get(0xDC), stats->time / 60, stats->time % 60);
                sprintf(&textA[strlen(textA)], string_table_get(0xE1), req->time / 60, req->time % 60);
                break;
            case TALLY_CRIT_KILLS:
                sprintf(out, string_table_get(0xDD), stats->kills);
                sprintf(&textA[strlen(textA)], string_table_get(0xE2), req->kills);
                break;
            case TALLY_CRIT_ACCURACY:
                sprintf(out, string_table_get(0xDE), pct);
                sprintf(&textA[strlen(textA)], string_table_get(0xE3), req->accuracy);
                break;
            case TALLY_CRIT_FRIENDLIES:
                sprintf(out, string_table_get(0xDF), stats->friendlies);
                sprintf(&textA[strlen(textA)], string_table_get(0xE4), req->friendlies);
                break;
            case TALLY_CRIT_BONUSES:
                sprintf(out, string_table_get(0xE0), stats->bonuses);
                sprintf(&textA[strlen(textA)], string_table_get(0xE5), req->bonuses);
                break;
            }
            sprintf(&textB[strlen(textB)], (char *)s_str_newline);
            lenA = strlen(textA);
            lenB = strlen(textB);
        }
    }
    Font_SetText(8, textA, 8, -0x8A, -0xF);
    Font_SetText(8, textA, 9, -0x89, -0xD);
    Font_SetText(8, textB, 0xA, -0x8A, -0xF);
    Font_SetText(8, textB, 0xB, -0x89, -0xD);
    Font_ClearTabStops(8);
    Font_SetLayoutMode(2, 0x200, 0);

    if (newBest == 1) {
        sprintf(textB, string_table_get(0xEA), string_table_get(g_GameState.medals[level] + 0x6B));
    } else {
        sprintf(textB, string_table_get(0xEB));
    }
    sprintf(textA, (rank != oldRank) ? string_table_get(0xEC) : string_table_get(0xED), textB);
    Font_SetText(8, textA, 0xC, -0x100, 0x50);
    Font_SetText(8, textA, 0xD, -0xFF, 0x52);
    Font_SetText(5, string_table_get(rank + 0xA6), 2, -0x100, newBest ? 0x96 : 0x84);
    Font_SetText(5, string_table_get(rank + 0xA6), 3, -0xFF, newBest ? 0x98 : 0x86);

    for (i = 2; i < 0x10; i++) {
        Font_CentreLayer(8, i, 1.0f);
        Font_SetLayerColour(8, i, &g_TitleBlack);
        if (i & 1) {
            LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(8, i)), 0x19);
        }
    }
    Font_SetLayerColour(8, 2, &g_TitlePale);
    Font_CentreLayer(8, 2, 1.1f);
    Font_CentreLayer(8, 3, 1.1f);
    Font_SetLayerColour(8, 4, &g_TitleGold);
    Font_SetLayerColour(8, 6, &g_TitleGold);
    Font_SetLayerColour(8, 8, &g_TitleGreen);
    Font_SetLayerColour(8, 0xA, &g_TitleRed);
    Font_SetLayerColour(8, 0xC, &g_TitlePale);
    Font_SetLayerColour(8, 0xE, &g_TitleGold);

    for (i = 0; i < 4; i++) {
        if (i & 1) {
            Font_SetLayerColour(5, i, &g_TitleBlack);
            LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(5, i)), 0x19);
        } else {
            Font_SetLayerColour(5, i, &g_TitlePale);
        }
        Font_CentreLayer(5, i, (i < 2) ? 0.8f : 0.75f);
    }
    g_TallyUnusedCounterA = 0;
    g_TallyUnusedCounterB = 0;
    g_TallyUnusedTimer = 5.0f;
    return g_GameState.medals[level];
}

static const char s_bg_credits[] = "credits";

void ui_credits_run(u8 pad) {
    u8 musicStarted;
    u8 done;
    u32 state;
    f32 dt;
    f32 alpha;
    f32 fade;
    f32 elapsed;
    void *ctx;

    Credits_InitState();
    F5_PTR_SET(g_TitleBackdrop, Backdrop, backdrop_jpeg_create((char *)s_bg_credits, 2, 0x40, 0x1E, 0, g_GameThreadId));
    Credits_InitView();
    alpha = 1.0f;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop)), 0xA);
    fade = 1.0f;
    LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop)), 1);
    Backdrop_SetPosition(F5_PTR_GET(g_TitleBackdrop, Backdrop), -0x140, -0x96);
    F5_PTR_SET(g_TitleMedalShadow2Layer, FontLayer, Backdrop_GetLayer(backdrop_load_tiled((char *)s_bg_medal_shadow, 0x40, 0x40, 1)));
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->flags |= 0x02400003;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.r = 0;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.g = 0;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.b = 0;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.a = 0xFF;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool2, void), F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer), 0xF);
    ctx = Credits_Alloc();
    musicStarted = 0;
    done = 0;
    state = 0;
    g_TitleFrontendTimer = 0.0f;
    elapsed = 0.0f;
    g_CreditsDone = 0;
    while (1) {
        dt = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        elapsed += dt;
        g_TitleFrontendTimer += dt * 30.0f;
        Rand_Next();
        if ((elapsed > 0.5f) && !musicStarted) {
            g_TitleSongSeq = sndSeqPlay(0x20, 0x5E, sound_get_song_data(0x5E), 0);
            musicStarted = 1;
        }
        F5_PTR_SET(g_TitleView.root, void, NULL);
        switch (state) {
        case CREDITS_RUN_ACTIVE:
            fade -= dt * 1.5f;
            if (fade < 0.0f) {
                fade = 0.0f;
            }
            credits_update(ctx, alpha, dt);
            if (g_CreditsDone != 0) {
                state = 1;
            }
            break;
        case CREDITS_RUN_FADE_OUT:
            alpha -= dt;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            credits_update(ctx, 1.0f, dt);
            if ((alpha == 0.0f) && !Fade_IsActive()) {
                Fade_Begin(F5_PTR_GET(g_TitleFrontendPool2, void), &g_TitleView, 16.0f);
                state = 2;
                sndSeqVolume(0, 0x190, g_TitleSongSeq, 1);
            }
            break;
        case CREDITS_RUN_WAIT_FADE:
            if (Fade_Update(F5_PTR_GET(g_TitleFrontendPool2, void), &g_TitleView, dt)) {
                done = 1;
            }
            break;
        }
        if (fade > 0.05f) {
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleX = math_ease_in_out_quad(fade) * 3.2f;
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleY = math_ease_in_out_quad(fade) * 3.2f;
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->x = F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleX * -128.0f;
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->y = F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleY * -128.0f;
        }
        LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool2, void), F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer), fade > 0.05f);
        if (done == 1) {
            break;
        }
        dc0_retry_wait();
        ring_cursor_zeroer();
        F5_PTR_SET(g_TitleView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleFrontendPool, void)));
        dl_segment_begin(&g_TitleView);
        frame_counter_reset();
        F5_PTR_SET(g_TitleView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleFrontendPool2, void)));
        dl_segment_begin(&g_TitleView);
        dl_frame_seal();
        frame_post_seal_gc();
    }
    present_barrier_and_frame_record_drain();
    Fade_End(F5_PTR_GET(g_TitleFrontendPool2, void), &g_TitleView);
    jpeg_stream_stop();
    sndSilence();
    while (!sndIsIdle()) {
    }
    sndRemoveStudioInput();
}

void Credits_InitState(void) {
    g_TitleView.width = 0x280;
    g_TitleView.height = 0x12C;
    g_TitleView.originX = 0x140;
    F5_PTR_SET(g_TitleView.lights, void, NULL);
    F5_PTR_SET(g_TitleView.bitmaps, void, NULL);
    F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);
    g_TitleView.originY = 0x96;
    g_TitleView.fov = 45.0f;
    g_TitleView.nearZ = 0.1171875f;
    g_TitleView.farZ = 93.75f;
    Model_InitSystem(0);
    hal_SetDefaultRenderMode(0);
    hal_IsRenderReady(0);
    hal_MtxIdentity(&g_TitleView.viewMtx);
    F5_PTR_SET(g_TitleFrontendPool, void, LayerPool_Create(0x40));
    F5_PTR_SET(g_TitleFrontendPool2, void, LayerPool_Create(8));
    g_RenderFrameCount = 0;
    jpeg_stream_start(5);
}

void credits_update(CreditsCtx *ctx, f32 fade, f32 dt) {
    u8 i;
    u8 a;

    switch (ctx->state) {
    case CREDITS_PAGE_LOAD:
        ctx->mask = credits_layout_page(ctx);
        if (ctx->mask != 0) {
            for (i = 0; i < 16; i++) {
                if (!(ctx->mask & (1 << i))) {
                    LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), Font_GetLayer(9, i), 0);
                }
            }
            ctx->alpha = 0.0f;
            ctx->state = 1;
        } else if (ctx->mode == 1) {
            credits_scroll_buffers_alloc(ctx);
            ctx->alpha = 0.0f;
            ctx->state = 4;
            break;
        }
        /* fallthrough */
    case CREDITS_PAGE_FADE_IN:
        ctx->alpha += dt * 3.0f;
        if (ctx->alpha > 1.0f) {
            ctx->alpha = 1.0f;
            ctx->state = 2;
            ctx->timer = 6.0f;
        }
        break;
    case CREDITS_PAGE_HOLD:
        ctx->timer -= dt;
        if (ctx->timer < 0.0f) {
            if (ctx->endFlag != 0) {
                g_CreditsDone = 1;
            } else {
                ctx->state = 3;
            }
        }
        break;
    case CREDITS_PAGE_FADE_OUT:
        ctx->alpha -= dt * 3.0f;
        if (ctx->alpha < 0.0f) {
            ctx->alpha = 0.0f;
            ctx->state = 0;
        }
        break;
    case CREDITS_PAGE_SCROLL:
        ctx->alpha += dt / 3.0f;
        if (ctx->alpha > 1.0f) {
            ctx->alpha = 1.0f;
        }
        if (credits_scroll_step(ctx, dt)) {
            while (*F5_PTR_POSTINC(ctx->ptr, u8) != 0x7E) {
            }
            ctx->alpha = 0.0f;
            ctx->state = 0;
        }
        break;
    }
    a = (u8)(u32)(ctx->alpha * fade * 254.0f);
    for (i = 0; i < 16; i++) {
        if (ctx->mask & (1 << i)) {
            Font_SetLayerAlpha(9, i, a);
        }
    }
}

u32 credits_layout_page(Credits *c) {
    u8 buf[0x80];
    s32 type = 0;
    f32 scale[16] = {0.75f, 0.5f, 0.4f};
    f32 groupY = 0.0f;
    u8 done = 0;
    s32 currLayer = -1;
    s32 len = -1;
    s16 groupSize = -1;
    s16 grp = 0;
    f32 curY;
    s32 prevType;
    u32 mask;
    f32 minY;
    f32 maxY;
    u32 i;
    FontLayerCredits *l;
    u8 ch;

    Font_SetLayoutMode(2, 0x280, 0);
    curY = 0.0f;

    while (!done) {
        ch = *F5_PTR_POSTINC(c->text, u8);
        if (ch == 0) {
            F5_PTR_SET(c->text, u8, F5_PTR_GET(c->script, u8));
            c->hold = 5.0f;
            break;
        }
        if (ch == '#') {
            ch = *F5_PTR_POSTINC(c->text, u8);
            switch (ch) {
            case 's':
                prevType = type;
                ch = *F5_PTR_POSTINC(c->text, u8);
                type = *F5_PTR_GET(c->text, u8) - '0';
                F5_PTR_POSTINC(c->text, u8);
            flush:
                if (currLayer != -1) {
                    f32 x = -320.0f;
                    f32 dy;
                    s32 h;
                    if (groupSize == 2 && grp == 1) {
                        x = x - 128.0f;
                    }
                    if (groupSize == 2 && grp == 2) {
                        x = x + 128.0f;
                    }
                    if (groupSize == 3 && grp == 1) {
                        x = x - 213.0f;
                    }
                    if (groupSize == 3 && grp == 3) {
                        x = x + 213.0f;
                    }
                    Font_SetText(9, buf, currLayer, (s16)x, (s16)curY);
                    dy = Font_CentreLayer(9, currLayer, scale[prevType]);
                    l = Font_GetLayer(9, currLayer);
                    l->y -= dy;
                    h = F5_PTR_GET(l->positions, s16)[l->cols * 2 - 1] + Font_GetHeight(9);
                    curY = l->y + (f32)h * l->scaleY;
                    curY += 5.0f;
                }
                currLayer++;
                len = 0;
                break;
            case 'p': {
                s32 gap;
                ch = *F5_PTR_POSTINC(c->text, u8);
                gap = *F5_PTR_GET(c->text, u8) - '0';
                F5_PTR_POSTINC(c->text, u8);
                curY += (f32)(gap * Font_GetHeight(9)) * 0.5f;
                break;
            }
            case 'g':
                groupY = curY;
                ch = *F5_PTR_POSTINC(c->text, u8);
                groupSize = *F5_PTR_GET(c->text, u8) - '0';
                F5_PTR_POSTINC(c->text, u8);
                break;
            case 'e':
                curY = groupY;
                ch = *F5_PTR_POSTINC(c->text, u8);
                grp = *F5_PTR_GET(c->text, u8) - '0';
                F5_PTR_POSTINC(c->text, u8);
                break;
            case 'l':
                Font_SetLayoutMode(1, 0x280, 0);
                grp = 0;
                break;
            case 'r':
                Font_SetLayoutMode(0x10, 0x280, 0);
                grp = 0;
                break;
            case 'q':
                c->isLast = 1;
                break;
            case 'c':
                Font_SetLayoutMode(2, 0x280, 0);
                grp = 0;
                break;
            case 'm':
                ch = *F5_PTR_POSTINC(c->text, u8);
                c->scrolls = *F5_PTR_POSTINC(c->text, u8) - '0';
                if (c->scrolls == 1) {
                    return 0;
                }
                break;
            case '#': {
                u32 n = 0;
                ch = *F5_PTR_POSTINC(c->text, u8);
                for (;;) {
                    u8 d;
                    ch = *F5_PTR_POSTINC(c->text, u8);
                    d = ch - '0';
                    if (d < 10) {
                        n = n * 10 + d;
                    } else {
                        F5_PTR_POSTDEC(c->text, u8);
                        break;
                    }
                }
                c->hold = (f32)n;
                done = 1;
                prevType = type;
                goto flush;
            }
            }
        } else {
            buf[len++] = ch;
            buf[len] = 0;
        }
    }

    if (currLayer != 0) {
        if (currLayer != -1) {
            mask = (1U << currLayer) - 1;
        } else {
            mask = 0;
        }
    } else {
        mask = 0;
    }
    minY = 2000.0f;
    maxY = 0.0f;
    for (i = 0; i < 16; i++) {
        if (mask & (1U << i)) {
            f32 y;
            f32 bottom;
            l = Font_GetLayer(9, i);
            y = l->y;
            minY = (minY < y) ? minY : y;
            bottom = (f32)(F5_PTR_GET(l->positions, s16)[l->cols * 2 - 1] + Font_GetHeight(9)) * l->scaleY + l->y;
            maxY = (bottom < maxY) ? maxY : bottom;
        }
    }
    for (i = 0; i < 16; i++) {
        if (mask & (1U << i)) {
            l = Font_GetLayer(9, i);
            l->y -= (maxY - minY) * 0.5f;
        }
    }
    return mask;
}

u8 credits_scroll_step(CreditsScrollState *c, f32 dt) {
    u8 *bufs[16];
    u16 lens[16];
    f32 ys[16];
    u8 *p;
    f32 y;
    f32 firstY = 0.0f;
    u8 col;
    u8 numCenter;
    u8 midMax;
    u8 vis;
    u8 done;
    u8 hasFirst;
    u8 i;

    bufs[0] = F5_PTR_GET(c->leftBuf, u8);
    bufs[1] = F5_PTR_GET(c->rightBuf, u8);
    for (i = 2; i < 16; i++) {
        bufs[i] = F5_PTR_GET(c->centerBufs[i - 2], u8);
    }
    for (i = 0; i < 16; i++) {
        LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), Font_GetLayer(9, i), 0);
        *bufs[i] = 0;
        lens[i] = 0;
    }

    col = 0;
    midMax = 2;
    numCenter = 2;
    vis = 0;
    hasFirst = 0;
    done = 0;
    p = F5_PTR_GET(c->text, u8);
    y = -c->scroll - 170.0f;

    while (!done) {
        u8 ch = *p++;
        if (ch == 0) {
            break;
        }
        if (ch == '~') {
            c->active = 0;
            Credits_Free(c);
            return 1;
        }
        if (ch == '\t') {
            col = 1;
            continue;
        }
        if (ch == '#') {
            col = numCenter;
            if (vis == 1) {
                numCenter++;
                midMax = numCenter;
            }
            ys[col] = y;
            continue;
        }
        if (ch == '\n') {
            if (vis == 1) {
                for (i = 0; i < 2; i++) {
                    bufs[i][lens[i]++] = '\n';
                    bufs[i][lens[i]] = 0;
                }
            }
            col = 0;
            y += (f32)Font_GetLineAdvance(9) * 0.5f;
            if (y >= -170.0f && y <= 170.0f) {
                if (!hasFirst) {
                    firstY = y;
                    hasFirst = 1;
                }
                vis = 1;
            } else {
                vis = 0;
                if (y > 170.0f) {
                    done = 1;
                }
            }
            continue;
        }
        if (vis == 1) {
            bufs[col][lens[col]++] = ch;
            bufs[col][lens[col]] = 0;
        }
    }

    Font_SetLayoutMode(0x10, 0, 0);
    Font_SetText(9, F5_PTR_GET(c->leftBuf, u8), 0, -7, (s16)firstY);
    {
        LayerScale *l = Font_GetLayer(9, 0);
        l->scaleX = l->scaleY = 0.5f;
    }
    Font_SetLayoutMode(1, 0, 0);
    Font_SetText(9, F5_PTR_GET(c->rightBuf, u8), 1, 7, (s16)firstY);
    {
        LayerScale *l = Font_GetLayer(9, 1);
        l->scaleX = l->scaleY = 0.5f;
    }
    Font_SetLayoutMode(2, 0x280, 0);
    for (i = 2; i < numCenter; i++) {
        Font_SetText(9, F5_PTR_GET(c->centerBufs[i - 2], u8), i, -0x140, (s16)ys[i]);
        Font_CentreLayer(9, i, 0.6f);
    }
    c->mask = (1 << midMax) - 1;
    c->scroll += (dt * c->speed) * 1.007813f;
    return 0;
}

void Frontend_ProjectPoint(MeshObj *obj, void *mtx, Vec3 *cam, f32 scale) {
    Vec3 localVec;
    Vec3 view;
    s32 i;
    s32 count;
    PolyHdr *poly;

    for (i = 0; i < 64; i++) {
        g_TitleProjCache[i] = 0xFFFF;
    }

    count = F5_PTR_GET(obj->polyList, PolyList)->count;
    poly = F5_PTR_GET(F5_PTR_GET(obj->polyList, PolyList)->polys, PolyHdr);
    while (count > 0) {
        u32 layout = poly->layout;
        u32 flags = poly->flags;
        u16 *normIdx = (u16 *)((u8 *)poly + ((layout & 0xFC0) >> 4));
        u16 *vertIdx = (u16 *)((u8 *)poly + ((layout >> 16) & 0xFC));
        UvPair *uv = (UvPair *)((u8 *)poly + ((layout & 0x3F) * 4));

        if (flags & 4) {
            s32 n = (flags & 8) ? 3 : 2;
            while (n >= 0) {
                s32 slot;
                Vec3 *nrm;
                f32 dot2;
                i = *normIdx++;
                slot = i & 0x3F;
                nrm = &g_TitleProjNorms[slot];

                if (g_TitleProjCache[slot] != i) {
                    S16Vec *srcN;
                    g_TitleProjCache[slot] = i;
                    srcN = &F5_PTR_GET(obj->norms, S16Vec)[i];
                    localVec.x = (f32)srcN->x;
                    localVec.y = (f32)srcN->y;
                    localVec.z = (f32)srcN->z;
                    hal_MtxRotateVector(mtx, &localVec, nrm);
                    hal_VecNormalize(nrm);
                }

                {
                    S16Vec *srcV = &F5_PTR_GET(obj->verts, S16Vec)[*vertIdx++];
                    localVec.x = (f32)srcV->x * 0.00390625f;
                    localVec.y = (f32)srcV->y * 0.00390625f;
                    localVec.z = (f32)srcV->z * 0.00390625f;
                }
                hal_MtxTransformPoint(mtx, &localVec, &view);
                view.x -= cam->x;
                view.y -= cam->y;
                view.z -= cam->z;
                hal_VecNormalize(&view);

                dot2 = 2.0f * (nrm->x * view.x + nrm->y * view.y + nrm->z * view.z);
                view.x -= dot2 * nrm->x;
                view.y -= dot2 * nrm->y;
                view.z -= dot2 * nrm->z;

                uv->u = (u16)((scale * (1.0f - view.x)) * 4096.0f);
                uv->v = (u16)((scale * (1.0f - view.z)) * 4096.0f);
                uv++;
                n--;
            }
        }
        poly = (PolyHdr *)((u8 *)poly + ((poly->layout >> 22) & 0xFC));
        count--;
    }
}

static const char s_model_mempak_path[] = "frontend/mempak/mempak";
static const char s_model_mempak_name[] = "mempak";

void ui_legal_screen_run(u8 pad) {
    f32 holdTime;
    f32 alpha;
    f32 wobble;
    f32 timer;
    f32 dt;
    ModelInstMtx *inst;
    u8 state;
    u8 done;
    u8 i;

    Intro_InitState();
    Intro_InitView();
    hob_model_init();
    hob_model_load((char *)s_model_mempak_path, 0, 0, 0);
    inst = hob_inst_create((char *)s_model_mempak_name);
    Model_SetDrawFlags(inst, 0, 0x30800000, 0);
    attract_state_word_set_a(0x11);
    done = 0;
    state = 0;
    alpha = 0.0f;
    wobble = 1.0f;
    timer = 0.0f;
    holdTime = 2.0f;
    g_TitleFrontendTimer = 0.0f;
    if (g_ExpansionPakPresent != 0) {
        holdTime = 3.0f;
    }
    while (1) {
        dt = frame_timer_step_dt();
        pad_records_pump();
        pad_button_states_update();
        F5_PTR_SET(g_TitleView.root, void, NULL);
        g_TitleFrontendTimer += dt;
        switch (state) {
        case INTRO_STATE_FADE_IN:
            alpha += 2.0f * dt;
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
            for (i = 0; i < 14; i++) {
                Font_SetLayerAlpha(9, i, (u8)(u32)(alpha * 254.0f));
            }
            if (alpha == 1.0f) {
                state = 1;
            }
            break;
        case INTRO_STATE_HOLD:
            timer += dt;
            if (timer > holdTime) {
                timer = holdTime;
                state = 2;
            }
            break;
        case INTRO_STATE_FADE_OUT:
            alpha -= 2.0f * dt;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            for (i = 0; i < 14; i++) {
                Font_SetLayerAlpha(9, i, (u8)(u32)(alpha * 254.0f));
            }
            if (alpha == 0.0f) {
                done = 1;
            }
            break;
        }
        Slider_SetStyle(1, alpha);
        if ((state != 0) && (g_ExpansionPakPresent != 0)) {
            f32 sc = (__sinf(g_TitleFrontendTimer * 10.0f) * wobble * 0.3f) + 1.0f;
            if (g_TitleFrontendTimer > 1.0f) {
                wobble -= 2.0f * dt;
                if (wobble < 0.0f) {
                    wobble = 0.0f;
                }
            }
            if ((g_TitleFrontendTimer >= 0.5f) && (g_TitleFrontendTimer <= 1.0f)) {
                sc *= (math_ease_in_out_quad(2.0f * (g_TitleFrontendTimer - 0.5f)) * 0.95f) + 0.05f;
            }
            if (state == 2) {
                sc *= alpha;
            }
            sc *= 0.018f;
            if (sc > 0.005f) {
                Node *n;
                Node *root;
                hal_MtxSetScale(inst->mtx, sc, sc, sc);
                sincos_rotate_buffer_scaled(inst->mtx, -5.0f);
                rot_matrix_angle_neg_call(inst->mtx, (__sinf(g_TitleFrontendTimer * 1.2f) * 45.0f) + 180.0f);
                vec3_add_inplace(inst->mtx, 0.0f, 0.56f, 2.41421008f);
                do {
                n = &inst->node;
                root = F5_PTR_GET(g_TitleView.root, Node);
                F5_PTR_SET(inst->node.next, Node, root);
                if (root != NULL) {
                    F5_PTR_SET(root->prev, Node, n);
                }
                F5_PTR_SET(inst->node.prev, Node, NULL);
                F5_PTR_SET(g_TitleView.root, void, n);
                } while (0);
            }
        }
        if (done == 1) {
            break;
        }
        dc0_retry_wait();
        ring_cursor_zeroer();
        F5_PTR_SET(g_TitleView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleFrontendPool, void)));
        F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);
        dl_segment_begin(&g_TitleView);
        dl_frame_seal();
        frame_post_seal_gc();
    }
    present_barrier_and_frame_record_drain();
    sndSilence();
    while (!sndIsIdle()) {
    }
}

void Intro_InitState(void) {
    g_TitleView.width = 0x280;
    g_TitleView.height = 0x1E0;
    g_TitleView.originX = 0x140;
    F5_PTR_SET(g_TitleView.lights, void, NULL);
    F5_PTR_SET(g_TitleView.bitmaps, void, NULL);
    F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);
    g_TitleView.originY = 0xF0;
    g_TitleView.fov = 45.0f;
    g_TitleView.nearZ = 0.1171875f;
    g_TitleView.farZ = 93.75f;
    Model_InitSystem(1);
    dl_append_rect_arg_a_set(1);
    dl_append_rect_arg_b_set(1);
    color_rgb_bytes_store(0, 0, 0);
    hal_SetDefaultRenderMode(0);
    hal_IsRenderReady(0);
    hal_MtxIdentity(&g_TitleView.viewMtx);
    g_TitleFrontendTimer = 0.0f;
    g_RenderFrameCount = 0;
    F5_PTR_SET(g_TitleFrontendPool, void, LayerPool_Create(0x10));
    Font_Load(F5_PTR_GET(g_TitleFrontendPool, void), 9, 0xF, 0x94);
    Font_AddLayersToPool(9, 0x14);
}

static const ScaleTab14 s_credits_line_scales = {{0.84f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f}};
static const YTab14 s_credits_line_ys = {{0xffe0, 0x0019, 0x002a, 0x003b, 0x0059, 0x006a, 0x007b, 0x008c, 0x008c, 0x009d, 0x00c7, 0x00d8, 0x00d8, 0x014a}};

void Intro_InitView(void) {
    ScaleTab14 scales;
    YTab14 ys;
    u16 baseY;
    u8 lang;
    u8 i;

    scales = s_credits_line_scales;
    ys = s_credits_line_ys;
    baseY = g_GameInfo.volume[3] ? 0x84 : 0x48;
    i = 0;
    lang = (Frontend_IsLowMemory() > 0);
    Font_SetLayoutMode(2, 0x280, 0);

    for (; i < 14; i++) {
        s16 xOff = (i == 8) ? -0x62 : ((i == 12) ? -0x13 : 0);
        Font_SetText(9, F5_PTR_GET(g_TitleIntroLegalLines[lang][i], char), i, (s16)(xOff - 0x140), (s16)(ys.v[i] - (baseY + 0x14)));
        Font_SetLayerColour(9, i, (i == 8 || i == 12) ? (void *)g_TitleIntroRed : (void *)&g_TitlePale);
        Font_CentreLayer(9, i, scales.v[i]);
        if (i == 12 && !g_GameInfo.volume[3]) {
            break;
        }
    }
}

static const char s_bg_team[] = "team";
static const char s_bg_music[] = "music";

void ui_jukebox_run(u8 pad) {
    u8 done;
    u8 songArmed;
    u8 bgDone;
    u32 nextMenu;
    s32 group;
    s32 song;
    f32 delay;
    f32 prevT;
    void *shuttle;
    JukeboxMenu *menu;
    s32 pending;
    u32 songState;
    f32 t;
    f32 fade;
    f32 bgFade;
    u32 state;

    group = 0;
    song = 0;
    prevT = 0.0f;
    g_EndingSongIndex = 0;
    g_JukeboxSelectedIndex = 0;
    Rand_Seed(0xA234);
    Ending_LoadLevel();
    Ending_StartMusic();
    F5_PTR_SET(g_TitleBackdrop, Backdrop, backdrop_jpeg_create((g_GameInfo.progress & 0x20) ? (char *)s_bg_team : (char *)s_bg_music, 2, 0x40, 0x1E, 0, g_GameThreadId));
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool2, void), Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop)), 0xA);
    LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool2, void), Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop)), 1);
    Backdrop_SetPosition(F5_PTR_GET(g_TitleBackdrop, Backdrop), -0x100, -0x96);
    F5_PTR_SET(g_TitleMedalShadow2Layer, FontLayer, Backdrop_GetLayer(backdrop_load_tiled((char *)s_bg_medal_shadow, 0x40, 0x40, 1)));
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->flags |= 0x02400003;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.r = 0;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.g = 0;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.b = 0;
    F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->color.a = 0xFF;
    ui_layer_list_insert_sorted(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer), 0xF);
    menu = DeviceText(0xB, pad, 0);
    shuttle = Ending_CreateShuttle();
    g_TitleSongSeq = sndSeqPlay(0x1D, 0x3B, sound_get_song_data(0x3B), NULL);
    ui_jukebox_task_start(5);
    pending = -1;
    songState = 0;
    t = 0.0f;
    g_TitleFrontendTimer = 0.0f;
    fade = 1.0f;
    delay = 1.0f;
    songArmed = 0;
    done = 0;
    nextMenu = 0;
    bgDone = 0;
    bgFade = 0.0f;
    state = 0;

    while (1) {
        f32 dt = frame_timer_step_dt();
        HalNode *saved;
        pad_records_pump();
        pad_button_states_update();
        g_TitleFrontendTimer += dt;
        if (!bgDone) {
            FontLayerFull *bg;
            bgFade += dt * 3.0f;
            if (bgFade > 1.0f) {
                bgFade = 1.0f;
            }
            bg = Backdrop_GetLayer(F5_PTR_GET(g_TitleBackdrop, Backdrop));
            bg->flags |= 2;
            bg->rgba[0] = (u8)(u32)(bgFade * 255.0f);
            bg->rgba[1] = (u8)(u32)(bgFade * 255.0f);
            bg->rgba[2] = (u8)(u32)(bgFade * 255.0f);
            bg->rgba[3] = 0xFF;
            if (bgFade == 1.0f) {
                bgDone = 1;
            }
        }
        F5_PTR_SET(g_TitleView.root, void, NULL);
        switch (state) {
        case JUKEBOX_STATE_FADE_IN:
            fade -= dt * 0.5f;
            if (fade < 0.0f) {
                fade = 0.0f;
                state = 1;
            }
            break;
        case JUKEBOX_STATE_ACTIVE:
            if (g_GameInfo.progress & 0x20) {
                if (Input_GetMenuKeys(pad) & 0xD000) {
                    sndFXStart(0x17, 0x6E, 0x40);
                    state = 3;
                }
                break;
            }
            prevT = t;
            t += dt;
            if (t > 1.0f) {
                u8 oldSel = menu->selected;
                t = 1.0f;
                if (Input_GetMenuKeys(pad) & 0x500500) {
                    do {
                        menu->selected++;
                        if (menu->selected == menu->count) {
                            menu->selected = 0;
                        }
                    } while (!(((menu->mask >> menu->selected) & 1) && (menu->kind[menu->selected] != 0) && (menu->kind[menu->selected] != 0xD)));
                }
                if (Input_GetMenuKeys(pad) & 0xA00A00) {
                    do {
                        menu->selected--;
                        if (menu->selected == 0xFF) {
                            menu->selected = menu->count - 1;
                        }
                    } while (!(((menu->mask >> menu->selected) & 1) && (menu->kind[menu->selected] != 0) && (menu->kind[menu->selected] != 0xD)));
                }
                if (menu->selected != oldSel) {
                    sndFXStart(0x16, 0x3F, 0x40);
                    menu->shadow = 0.0f;
                    menu->phase = 0.5f;
                }
                if (Input_GetMenuKeys(pad) & 0x4000) {
                    if (menu->screen != 0xB) {
                        sndFXStart(0x17, 0x6E, 0x40);
                        nextMenu = menu->back;
                        state = 2;
                    } else {
                        goto do_exit;
                    }
                }
                if (Input_GetMenuKeys(pad) & 0x9000) {
                    switch (menu->kind[menu->selected]) {
                    case MENUITEM_SUBMENU:
                        nextMenu = menu->value[menu->selected];
                        if (((nextMenu == 0xC) && !(g_GameInfo.progress & 0x80000)) || ((nextMenu == 0xD) && !(g_GameInfo.progress & 0x100000))) {
                            sndFXStart(0x18, 0x64, 0x40);
                        } else if (nextMenu == 0xD) {
                            sndFXStart(0x17, 0x6E, 0x40);
                            g_GameInfo.flags |= 0x400;
                            state = 3;
                        } else {
                            sndFXStart(0x17, 0x6E, 0x40);
                            state = 2;
                        }
                        break;
                    case MENUITEM_START_GAME:
                        sndFXStart(0x43, 0x6E, 0x40);
                        sndSeqVolume(0, 0x6D6, g_TitleSongSeq, 1);
                        attract_state_word_set_b(8);
                        state = 3;
                        break;
                    case MENUITEM_BACK:
                    do_exit:
                        sndFXStart(0x17, 0x6E, 0x40);
                        sndSeqVolume(0, 0x3E8, g_TitleSongSeq, 1);
                        state = 3;
                        break;
                    case MENUITEM_JUKEBOX_NEXT:
                        sndFXStart(0x6C, 0x37, 0x40);
                        g_JukeboxSelectedIndex++;
                        if (F5_PTR_GET(g_JukeboxSongs[g_JukeboxSelectedIndex].name, u8)[0] == 0) {
                            g_JukeboxSelectedIndex = 0;
                        }
                        goto update_song_name;
                    case MENUITEM_JUKEBOX_PREV:
                        sndFXStart(0x6C, 0x37, 0x40);
                        if (g_JukeboxSelectedIndex == 0) {
                            do {
                                g_JukeboxSelectedIndex++;
                            } while (F5_PTR_GET(g_JukeboxSongs[g_JukeboxSelectedIndex].name, u8)[0] != 0);
                            g_JukeboxSelectedIndex--;
                        } else {
                            g_JukeboxSelectedIndex--;
                        }
                    update_song_name: {
                        u32 i;
                        name_table_entry_walk(F5_PTR_GET(menu->items[1], char), F5_PTR_GET(g_JukeboxSongs[g_JukeboxSelectedIndex].name, u8));
                        for (i = 0; i < menu->count; i++) {
                            if (((u8)(1 << i)) & 2) {
                                FontLayerFull *l;
                                Font_SetText(5, F5_PTR_GET(menu->items[i], char), (u16)i, (s16)(menu->pos[i].x - 0x100), (s16)(menu->pos[i].y + (menu->baseY + ((i * 0x24) - (menu->count * 0x12)))));
                                Font_CentreLayer(5, (u16)i, menu->scale[i]);
                                l = Font_GetLayer(5, (u16)i);
                                menu->layerX[i] = l->x;
                                menu->layerY[i] = l->y;
                            }
                        }
                        break;
                    }
                    case MENUITEM_JUKEBOX_PLAY:
                        sndFXStart(0x6C, 0x37, 0x40);
                        if (songState == 0) {
                            pending = g_JukeboxSelectedIndex;
                            g_EndingSongIndex = pending;
                        }
                        break;
                    }
                }
            }
            break;
        case JUKEBOX_STATE_SWITCH_MENU:
            t -= dt;
            if (t < 0.0f) {
                t = 0.0f;
                DeviceText((u8)nextMenu, pad, 0);
                state = 1;
            }
            break;
        case JUKEBOX_STATE_FADE_OUT:
            fade += dt * 0.5f;
            if (fade > 1.0f) {
                fade = 1.0f;
                done = 1;
            }
            break;
        }
        switch (songState) {
        case JUKEBOX_SONG_IDLE:
            if (pending != -1) {
                sndSeqVolume(0, 0x7D0, g_TitleSongSeq, 1);
                songState = 2;
            }
            break;
        case JUKEBOX_SONG_FADING_OUT:
            if (!sndSeqGetValid(g_TitleSongSeq)) {
                u32 i;
                AudioMsg *msg;
                sndSeqStop(g_TitleSongSeq);
                group = -1;
                song = g_JukeboxSongs[pending].song;
                for (i = 0; i < 0x5E; i++) {
                    if (g_JukeboxSongGroups[i].song == song) {
                        group = g_JukeboxSongGroups[i].group;
                        break;
                    }
                }
                Audio_FreeSong(-1);
                sndPopGroup();
                msg = (AudioMsg *)heap_alloc(0x20, 0);
                mem_fill_byte_fast(msg, 0, 0x20);
                msg->group = group;
                msg->song = song;
                msg->threadId = g_GameThreadId;
                drive_completion_release(g_GameThreadId, g_JukeboxTaskId, msg, 0);
                songState = 1;
            }
            break;
        case JUKEBOX_SONG_LOADING:
            if (queue_sync_acquire_gate(g_GameThreadId) != NULL) {
                g_TitleSongSeq = sndSeqPlay((u16)group, (u16)song, sound_get_song_data(song), NULL);
                sndSeqVolume(0x78, 0xA, g_TitleSongSeq, 0);
                pending = -1;
                songState = 0;
            }
            break;
        }
        Menu_Update(menu, dt, (g_GameInfo.progress & 0x20) ? 0.0f : t, (t == prevT) ? 0 : 1, 1);
        if ((menu->screen == 0xC) && (menu->selected != 1) && (g_EndingSongIndex == g_JukeboxSelectedIndex)) {
            s16 c0 = (s16)(s32)((((f32)g_TitlePale.r - 10.0f) + (__sinf((menu->phase * 3.1415927f) + 3.1415927f) * 10.0f)) - 10.0f);
            s16 c1 = (s16)(s32)((((f32)g_TitlePale.g - 10.0f) + (__sinf((menu->phase * 3.1415927f) + 3.1415927f) * 10.0f)) - 10.0f);
            s16 c2 = (s16)(s32)((((f32)g_TitlePale.b - 10.0f) + (__sinf((menu->phase * 3.1415927f) + 3.1415927f) * 25.0f)) - 25.0f);
            u8 col[3];
            c0 = (c0 < 0) ? 0 : ((c0 > 0xFF) ? 0xFF : c0);
            c1 = (c1 < 0) ? 0 : ((c1 > 0xFF) ? 0xFF : c1);
            c2 = (c2 < 0) ? 0 : ((c2 > 0xFF) ? 0xFF : c2);
            col[0] = (u8)c0;
            col[1] = (u8)c1;
            col[2] = (u8)c2;
            Font_SetLayerColour(5, 1, col);
        }
        if (fade > 0.05f) {
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleX = math_ease_in_out_quad(fade) * 3.2f;
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleY = math_ease_in_out_quad(fade) * 3.2f;
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->x = F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleX * -128.0f;
            F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->y = F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer)->scaleY * -128.0f;
        }
        LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool, void), F5_PTR_GET(g_TitleMedalShadow2Layer, FontLayer), fade > 0.05f);
        if (!songArmed && !sndSeqGetValid(g_TitleSongSeq)) {
            delay -= dt;
            if (delay < 0.0f) {
                pending = 0;
                if (g_GameInfo.progress & 0x20) {
                    pending = 0x12;
                }
                songArmed = 1;
            }
        }
        if (!(g_GameInfo.progress & 0x20)) {
            do { actor_mission_obj_update_special((EndingHalView *)&g_TitleView, shuttle, 1.0f - fade, dt); } while (0);
            F5_PTR_SET(g_EndingNode.next, EndingNode, F5_PTR_GET(g_TitleView.root, void));
            if (F5_PTR_GET(g_EndingNode.next, EndingNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(g_EndingNode.next, EndingNode)->prev, EndingNode, &g_EndingNode);
            }
            F5_PTR_SET(g_EndingNode.prev, EndingNode, NULL);
            F5_PTR_SET(g_TitleView.root, void, &g_EndingNode);
        }
        if (done == 1) {
            break;
        }
        dc0_retry_wait();
        ring_cursor_zeroer();
        saved = F5_PTR_GET(g_TitleView.root, HalNode);
        F5_PTR_SET(g_TitleView.root, void, NULL);
        F5_PTR_SET(g_TitleView.backBitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleFrontendPool2, void)));
        F5_PTR_SET(g_TitleView.bitmaps, void, NULL);
        dl_segment_begin(&g_TitleView);
        frame_counter_reset();
        F5_PTR_SET(g_TitleView.bitmaps, void, LayerPool_BuildDrawList(F5_PTR_GET(g_TitleFrontendPool, void)));
        F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);
        F5_PTR_SET(g_TitleView.root, void, saved);
        dl_segment_begin(&g_TitleView);
        dl_frame_seal();
        frame_post_seal_gc();
    }
    sndSilence();
    while (!sndIsIdle()) {
    }
    present_barrier_and_frame_record_drain();
    jpeg_stream_stop();
    speech_shutdown();
    ui_jukebox_task_stop();
}

static const char s_tex_ending_ref[] = "level/lv_5/ref_TM";

void Ending_LoadLevel(void) {
    g_TitleView.width = 0x200;
    g_TitleView.height = 0x12C;
    g_TitleView.originX = 0x100;
    F5_PTR_SET(g_TitleView.lights, void, NULL);
    F5_PTR_SET(g_TitleView.bitmaps, void, NULL);
    F5_PTR_SET(g_TitleView.backBitmaps, void, NULL);
    g_TitleView.originY = 0x96;
    g_TitleView.fov = 45.0f;
    g_TitleView.nearZ = 0.1171875f;
    g_TitleView.farZ = 93.75f;
    Model_InitSystem(1);
    dl_append_rect_arg_a_set(0);
    dl_append_rect_arg_b_set(1);
    hal_SetDefaultRenderMode(1);
    hal_IsRenderReady(3);
    hal_MtxIdentity(&g_TitleView.viewMtx);
    F5_PTR_SET(g_TitleFrontendPool, void, LayerPool_Create(0x10));
    F5_PTR_SET(g_TitleFrontendPool2, void, LayerPool_Create(0x10));
    g_RenderFrameCount = 0;
    Font_Load(F5_PTR_GET(g_TitleFrontendPool, void), 5, 0xD, 0x80);
    Font_SetLayoutMode(2, 0x200, 0);
    Font_AddLayersToPool(5, 0x14);
    LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(5, 8)), 0x19);
    LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(5, 0xA)), 0x19);
    LayerPool_SetPriority(F5_PTR_GET(g_TitleFrontendPool, void), (s32)F5_PTR_ADDR(Font_GetLayer(5, 0xC)), 0x19);
    hob_model_init();
    Speech_Init(0, g_SpeechVolume);
    jpeg_stream_start(5);
    TexAnim_Init(0x20);
    Glow_LoadTexture((char *)s_tex_ending_ref);
    actor_list_init();
    actor_pool_init();
    ObjLists_Create();
    particles_init();
}

static const char s_node_wing_rot_a[] = "wngrot_a";
static const char s_node_wing_rot_b[] = "wngrot_b";

void actor_mission_obj_update_special(EndingHalView *view, EndingRec *rec, f32 fade, f32 dt) {
    HalMatrix mtx;
    u8 i;

    for (i = 0; i < 4; i++) {
        g_EndingDrawLists[i] = 0;
        F5_PTR_SET(g_EndingDraw.ptrs[i], s32, &g_EndingDrawLists[i]);
    }
    F5_PTR_SET(g_EndingDraw.view, EndingHalView, view);
    F5_PTR_SET(g_EndingDraw.obj, void, &g_EndingObj);
    hal_MtxIdentity(&mtx);
    matrix_scatter_copy_orthonormalize(&g_EndingDraw.camPos, &mtx);
    F5_PTR_SET(g_EndingNode.child, void, NULL);
    F5_PTR_SET(g_EndingNode.parent, void, NULL);
    F5_PTR_SET(g_EndingNode.prev, EndingNode, NULL);
    F5_PTR_SET(g_EndingNode.next, EndingNode, NULL);
    g_EndingNode.nodeFlags = 0;
    F5_PTR_SET(g_EndingNode.obj, void, &g_EndingObj);
    cast_walk_rec_init_triple(&g_EndingNode.local, g_EndingDraw.camPos.x, g_EndingDraw.camPos.y, g_EndingDraw.camPos.z);
    F5_PTR_SET(g_EndingObj.next, void, NULL);
    F5_PTR_SET(g_EndingObj.prev, void, NULL);
    F5_PTR_SET(g_EndingObj.source, void, NULL);
    g_EndingObj.flags = 0x49000000;
    F5_PTR_SET(g_EndingObj.lights, void, NULL);
    g_EndingObj.numVerts = 0;
    g_EndingObj.numNormals = 0;
    g_EndingObj.prims = 0;
    node_pending_pair_clear(&g_EndingObj);
    switch (rec->state) {
    case SHOWCASE_STATE_FADE_IN:
        rec->alpha += dt;
        if (rec->alpha > 1.0f) {
            rec->alpha = 1.0f;
            rec->state = 1;
        }
        break;
    case SHOWCASE_STATE_DISPLAY:
        if (F5_PTR_GET(rec->glow, GlowObj) != NULL) {
            Vec3 pos;
            pos.x = __cosf((g_TitleFrontendTimer * 1.1f * 3.1415927f) / 180.0f) * 0.4f;
            pos.y = __sinf((g_TitleFrontendTimer * 1.3f * 3.1415927f) / 180.0f) * 0.4f;
            pos.z = (__sinf((g_TitleFrontendTimer * 3.1415927f) / 180.0f) * 0.1f) + 8.0f;
            Glow_Draw(F5_PTR_GET(rec->glow, GlowObj), &pos, 3.0f);
        }
        if (rec->anim[0] != 0xFF) {
            Sfx_AnimateGlows(rec->anim, F5_PTR_GET(rec->inst, EndingModelInst), dt);
            model_flares_submit(rec->anim, F5_PTR_GET(rec->inst, EndingModelInst), &g_EndingDraw);
        }
        rec->timer += dt;
        if ((rec->timer > 15.0f) || (Input_GetMenuKeys(0) & 0x2000)) {
            rec->state = 2;
        }
        break;
    case SHOWCASE_STATE_FADE_OUT:
        rec->alpha -= dt;
        if (rec->alpha < 0.0f) {
            if (F5_PTR_GET(rec->inst, EndingModelInst) != NULL) {
                hob_inst_destroy(F5_PTR_GET(rec->inst, EndingModelInst));
            }
            if (F5_PTR_GET(rec->glow, GlowObj) != NULL) {
                heap_free(F5_PTR_GET(rec->glow, GlowObj));
                F5_PTR_SET(rec->glow, GlowObj, NULL);
            }
            rec->idx += (Rand_Next() & 1) + 1;
            rec->idx %= 18;
            F5_PTR_SET(rec->inst, EndingModelInst, hob_inst_create(F5_PTR_GET(g_EndingShuttleDefs[rec->idx].name, char)));
            F5_PTR_SET(rec->glow, GlowObj, Glow_Create(F5_PTR_GET(rec->inst, EndingModelInst)));
            if (F5_PTR_GET(rec->glow, GlowObj)->count < 0) {
                heap_free(F5_PTR_GET(rec->glow, GlowObj));
                F5_PTR_SET(rec->glow, GlowObj, NULL);
            }
            Sfx_AttachCraftGlows(rec->anim, F5_PTR_GET(rec->inst, EndingModelInst));
            if (string_compare_strlen_bound(&k_str_ending_imp_shuttle, F5_PTR_GET(g_EndingShuttleDefs[rec->idx].name, char)) == 0) {
                s32 wingA, wingB;
                void *a = hob_inst_find_node_by_name(F5_PTR_GET(rec->inst, EndingModelInst), (char *)s_node_wing_rot_a, &wingA);
                void *b = hob_inst_find_node_by_name(F5_PTR_GET(rec->inst, EndingModelInst), (char *)s_node_wing_rot_b, &wingB);
                Bridge_ApplyTransform(a, b, F5_PTR(void, wingA), F5_PTR(void, wingB), 115.0f);
            }
            rec->alpha = 0.0f;
            rec->timer = 0.0f;
            rec->state = 0;
        }
        break;
    }
    rec->rot += dt * 30.0f;
    if ((rec->alpha * fade) > 0.05f) {
        f32 sc = g_EndingShuttleDefs[rec->idx].scale * math_ease_in_out_quad(rec->alpha) * 0.2f * fade;
        HalMatrix *m = &F5_PTR_GET(rec->inst, EndingModelInst)->mtx;
        hal_MtxSetScale(m, sc, sc, sc);
        rot_matrix_angle_neg_call(m, rec->rot);
        sincos_rotate_buffer_scaled(m, (__sinf(g_TitleFrontendTimer) * 10.0f) + 5.0f);
        rot_matrix_angle_fill(m, __sinf(g_TitleFrontendTimer * 0.5f) * 2.5f);
        vec3_add_inplace(m, 0.0f, g_EndingShuttleDefs[rec->idx].y + 0.1f, 7.0f);
        if (F5_PTR_SET(F5_PTR_GET(rec->inst, EndingModelInst)->node.next, Node, F5_PTR_GET(view->root, Node)) != NULL) {
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(rec->inst, EndingModelInst)->node.next, Node)->prev, Node, &F5_PTR_GET(rec->inst, EndingModelInst)->node);
        }
        F5_PTR_SET(F5_PTR_GET(rec->inst, EndingModelInst)->node.prev, Node, NULL);
        F5_PTR_SET(view->root, Node, &F5_PTR_GET(rec->inst, EndingModelInst)->node);
    }
}

void Frontend_LookupString(s32 rank) {
    string_table_get(rank + 0xA6);
}

void Title_Shutdown(s32 shutdownSpeech) {
    jpeg_stream_stop();
    if (shutdownSpeech & 0xFF) {
        speech_shutdown();
    }
}

void Title_StartMusic(void) {
    Audio_PushGroup(1);
    sound_load_song_data(g_GameThreadId, 1);
    sndVolume(0x7F, 0x32, 0xFE);
    sndVolume(0x78, 0x32, 0xFD);
    g_TitleReverb.durMs = 0xA0;
    g_TitleReverb.tapCount = 1;
    g_TitleReverb.delayMs0 = 0x9B;
    g_TitleReverb.level0 = 0x78;
    g_TitleReverb.mixLevel = 0x41;
    g_TitleReverb.coeff0 = 0x51E;
    g_TitleReverb.coeff1 = 0xF5C;
    g_TitleReverb.coeff2 = 0x1999;
    g_TitleReverb.coeffsOn = 1;
    g_TitleReverb.coeff3 = 0x800;
    sndAddStudioInput(&g_TitleReverb);
}

void Tally_StartMusic(void) {
    Audio_PushGroup(0xC);
    Audio_PushGroup(0x1D);
    sound_load_song_data(g_GameThreadId, 0x1C);
    sound_load_song_data(g_GameThreadId, 0x35);
    sound_load_song_data(g_GameThreadId, 0x36);
    sound_load_song_data(g_GameThreadId, 0x37);
    sndVolume(0x7F, 0x32, 0xFE);
    sndVolume(0x78, 0x32, 0xFD);
}

void Ending_StartMusic(void) {
    Audio_PushGroup(0x1D);
    sound_load_song_data(g_GameThreadId, 0x3B);
    sndVolume(0x7F, 0x32, 0xFE);
    sndVolume(0x78, 0x32, 0xFD);
    g_EndingReverb.durMs = 0xA0;
    g_EndingReverb.tapCount = 1;
    g_EndingReverb.delayMs0 = 0x9B;
    g_EndingReverb.level0 = 0x78;
    g_EndingReverb.mixLevel = 0x41;
    g_EndingReverb.coeff0 = 0x51E;
    g_EndingReverb.coeff1 = 0xF5C;
    g_EndingReverb.coeff2 = 0x1999;
    g_EndingReverb.coeffsOn = 1;
    g_EndingReverb.coeff3 = 0x800;
    sndAddStudioInput(&g_EndingReverb);
}

void Credits_InitView(void) {
    g_CreditsReverb.durMs = 0xA0;
    g_CreditsReverb.tapCount = 1;
    g_CreditsReverb.level0 = 0x78;
    g_CreditsReverb.mixLevel = 0x32;
    g_CreditsReverb.delayMs0 = 0xA0;
    g_CreditsReverb.coeff0 = 0x51E;
    g_CreditsReverb.coeff1 = 0xF5C;
    g_CreditsReverb.coeffsOn = 1;
    g_CreditsReverb.coeff2 = 0x1999;
    g_CreditsReverb.coeff3 = 0x800;
    sndAddStudioInput(&g_CreditsReverb);
    Audio_PushGroup(0x20);
    sound_load_song_data(g_GameThreadId, 0x5E);
    sndVolume(0x7F, 0x32, 0xFE);
    sndVolume(0x78, 0x32, 0xFD);
}

void Frontend_FormatTitle(char *outBuf) {
    if (g_GameInfo.language == 2) {
        sprintf(outBuf, "%s %s", string_table_get(0xC7), string_table_get(g_GameInfo.controlScheme + 0x93));
    } else {
        sprintf(outBuf, "%s %s", string_table_get(g_GameInfo.controlScheme + 0x93), string_table_get(0xC7));
    }
}

void SaveSlots_SetColours(f32 alpha, u8 updateCards, u8 updateText, u8 includeSelected, u8 skipUnselected) {
    u8 i;

    if (updateText) {
        for (i = 2; i < 5; i++) {
            Font_SetLayerAlpha(5, i, (u8)(alpha * 254.0f));
        }
    }
    if (updateCards) {
        for (i = 0; i < 3; i++) {
            if (i == g_TitleCardSel) {
                if (!includeSelected) {
                    continue;
                }
            } else {
                if (skipUnselected) {
                    continue;
                }
            }
            g_TitleSaveSlots[i].scale = alpha;
        }
    }
}

void option_Get(void *unused0) {
    void *inst;

    hob_model_load((char *)s_model_controller_path, 0, 0, 0);
    inst = hob_inst_create((char *)s_model_controller_name);
    F5_PTR_SET(g_TitleControllerInst, void, inst);
    Model_SetDrawFlags(inst, 0, 0x01060000, 0);
    TitleText_LoadModel();
    RebelLogo_Load(1, 0);
}

void TitleText_LoadModel(void) {
    void *inst;
    SubNode *sub;

    hob_model_load((char *)s_model_helmet_path, 0, 0, 0);
    inst = hob_inst_create((char *)s_model_helmet_name);
    F5_PTR_SET(g_TitleHelmetInst, void, inst);
    Model_SetDrawFlags(inst, 0, 0x60000, 0);
    sub = F5_PTR_GET(F5_PTR_GET(((NodeOuter *)hob_inst_find_node_by_name(F5_PTR_GET(g_TitleHelmetInst, void), (char *)s_node_layer_0, 0))->mid, NodeMid)->node, SubNode);
    sub->flags |= 0x800000;
}

void Menu_Reset(MenuConfirmPrompt *menu) {
    menu->count = 0;
    menu->mask = 0;
}

void Menu_ShowItems(MenuSimpleLayout *menu, u32 itemMask, u8 clearAlpha) {
    u32 i;

    for (i = 0; i < menu->count; i++) {
        if (itemMask & (1 << i)) {
            FontLayerPos *l;
            Font_SetText(5, F5_PTR_GET(menu->text[i], void), i, menu->pos[i].x - 0x100, menu->pos[i].y + (menu->baseY + ((s32)(i * 0x24) - (menu->count * 0x12))));
            Font_CentreLayer(5, i, menu->scale[i]);
            if (clearAlpha == 1) {
                Font_SetLayerAlpha(5, i, 0);
            }
            l = Font_GetLayer(5, i);
            menu->posX[i] = l->x;
            menu->posY[i] = l->y;
        }
    }
}

void *Star_Alloc(void) {
    Star *star;

    star = heap_alloc(0x18, 0);
    F5_PTR_SET(star->mesh, StarfieldMesh, (StarfieldMesh *)Starfield_Create());
    return star;
}

void Star_Init(Star *star, s32 unused, StarBackdrop *shown, StarBackdrop *next) {
    star->mode = (u8) (Rand_Next() & 1);
    star->time = 0.0f;
    F5_PTR_SET(star->shown, StarBackdrop, shown);
    F5_PTR_SET(star->next, StarBackdrop, next);
    star->lastCol = 0xCDCD;
    Starfield_BuildMesh(star);
}

void ui_passcode_wheel_config(PasscodeWheelState *wheel, f32 posY, f32 tiltX) {
    wheel->vel = 0.0f;
    wheel->posY = posY;
    wheel->tiltX = tiltX;
    wheel->angle = 86.8997f;
}

void Passcode_Submit(char *code) {
    u8 shouldSave = 0;

    switch (Cheat_Apply((s32)F5_PTR_ADDR(code), 0, &shouldSave)) {
    case PASSCODE_RESULT_INVALID:
        sndFXStart(0x66, 0x6E, 0x40);
        break;
    case PASSCODE_RESULT_VALID:
        sndFXStart(0x17, 0x5F, 0x40);
        break;
    }
    if (shouldSave != 0) {
        save_options_commit();
    }
}

s16 Title_GetTextWidth(s32 lineIdx)
{

  u16 res = 0;
  u16 lineCount;
  lineCount = g_TitleBiographyDefs[g_TitleBiographyPage].lineCount;
  if (((s16) lineIdx) < lineCount)
  {
    res = g_TitleBiographyDefs[g_TitleBiographyPage].firstLineTextId;
  }
  return res;
}

void *Passcode_Reset(void) {
    g_TitleHighScoreState.phase = 0;
    g_TitleHighScoreState.first = 0;
    g_TitleHighScoreState.time = 0.0f;
    return &g_TitleHighScoreState;
}

void ui_screen_options_slider_create(void *pool, u8 layerOrder) {
    F5_PTR_SET(g_TitleSlider, SliderWidget, (SliderWidget *)ui_screen_options_slider_alloc(Fade_CreateLayer(0x80, 0x10), -0x40, 0x50));
    ui_layer_list_insert_sorted(pool, &F5_PTR_GET(g_TitleSlider, SliderWidget)->layers[0], layerOrder - 1);
    ui_layer_list_insert_sorted(pool, &F5_PTR_GET(g_TitleSlider, SliderWidget)->layers[1], layerOrder);
    ui_layer_shadow_create(pool, F5_PTR_GET(g_TitleSlider, SliderWidget)->shadow, &F5_PTR_GET(g_TitleSlider, SliderWidget)->layers[1], 0x80, 0x10, 5.0f, layerOrder);
    F5_PTR_GET(g_TitleSlider, SliderWidget)->flag74 = 0;
}

FadeSprite *ui_screen_options_slider_alloc(void *bd, s16 x, s16 y) {
    FadeSprite *s;
    FadeSprite *s1;
    TexObj *tex;

    s = (FadeSprite *)heap_alloc(0x78, 0);
    mem_fill_byte_fast(s, 0, 0x78);
    tex = Backdrop_GetLayer(bd);
    s1 = s + 1;
    s->x = s1->x = (f32)x;
    s->y = s1->y = (f32)y;
    s->scaleY = s1->scaleY = 1.0f;
    s->scaleX = s1->scaleX = 1.0f;
    s->flags |= 3;
    s1->flags |= 3;
    s->mats = s1->mats = tex->mats;
    s->cols = s1->cols = 2;
    s->rows = s1->rows = 1;
    s->r = 0xFF;
    s->g = 0x8F;
    s->b = 0x20;
    s1->r = 0x18;
    s1->g = 0x28;
    s1->b = 0x48;
    return s;
}

void ui_screen_options_slider_update(void *pool, f32 alpha, f32 y, u8 value) {
    u8 alphaByte;
    BarLayer *b0 = &F5_PTR_GET(g_TitleSlider, SliderWidget)->layers[0];
    BarLayer *b1 = &F5_PTR_GET(g_TitleSlider, SliderWidget)->layers[1];

    b0->scaleX = (f32)value / 127.0f;
    alphaByte = (u8)(alpha * 255.0f);
    b1->alpha = alphaByte;
    b0->alpha = alphaByte;
    b1->y = y;
    b0->y = y;
    LayerPool_SetVisible(pool, b0, (alpha != 0.0f && b0->scaleX != 0.0f) ? 1 : 0);
    LayerPool_SetVisible(pool, b1, (alpha != 0.0f) ? 1 : 0);
    ui_layer_shadow_update(pool, pool, (BarLayer *)F5_PTR_GET(g_TitleSlider, SliderWidget)->shadow, 0.0f);
}

void Tally_SetFontAlpha(f32 alpha, f32 unused1) {
    u8 alphaByte;
    u8 i;

    alphaByte = (u8)(u32)(alpha * 254.0f);
    for (i = 0; i < 4; i++) {
        Font_SetLayerAlpha(5, i, alphaByte);
    }
    for (i = 2; i < 16; i++) {
        Font_SetLayerAlpha(8, i, alphaByte);
    }
}

CreditsAllocObj *Credits_Alloc(void) {
    u8 i;
    CreditsAllocObj *obj;
    s32 v;

    obj = (CreditsAllocObj *)heap_alloc(0x64, 0);
    mem_fill_byte_fast(obj, 0, 0x64);
    Font_Load(F5_PTR_GET(g_TitleFrontendPool, void), 9, 0x12, 0x1000);
    Font_AddLayersToPool(9, 0x14);
    for (i = 0; i < 18; i++) {
        Font_GetLayer(9, i);
        Font_SetLayerColour(9, i, &g_TitleLightBlue);
    }
    v = g_CreditsScriptText;
    obj->mode = 0;
    obj->state = 0;
    obj->endFlag = 0;
    obj->scriptCur = v;
    obj->scriptStart = v;
    return obj;
}

void credits_scroll_buffers_alloc(CreditsScrollBufs *bufs) {
    u8 i;

    for (i = 0; i < 16; i++) {
        if (i >= 2) {
            F5_PTR_SET(bufs->arr[i - 2], void, heap_alloc(0x80, 0));
        }
    }
    F5_PTR_SET(bufs->lineBufA, void, heap_alloc(0x1000, 0));
    F5_PTR_SET(bufs->lineBufB, void, heap_alloc(0x1000, 0));
    bufs->scrollIdx = 0;
    bufs->scrollSpeed = 18.5f;
}

void Credits_Free(CreditsFreeBufs *bufs) {
    u8 i;

    heap_free(F5_PTR_GET(bufs->lineBufA, void));
    heap_free(F5_PTR_GET(bufs->lineBufB, void));
    for (i = 2; i < 16; i++) {
        heap_free(F5_PTR_GET(bufs->arr[i - 2], void));
    }
}

void Medal_UpdateFade(f32 alpha, u8 isRebel) {
    if (alpha > 0.05f) {
        f32 s = alpha * 1.675f;
        F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->scaleX = (s * 512.0f) / 640.0f;
        if (isRebel != 0) {
            F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->scaleX *= 1.075f;
        }
        F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->scaleY = s;
        if (isRebel != 0) {
            F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->scaleY *= 1.075f;
        }
        Backdrop_SetPosition(F5_PTR_GET(g_TitleMedalShadowBackdrop, Backdrop),
            (s16)(s32)((F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->scaleX * -128.0f) + 14.0f),
            (s16)(s32)((F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer)->scaleY * -128.0f) + 18.0f));
    }
    LayerPool_SetVisible(F5_PTR_GET(g_TitleFrontendPool2, void), F5_PTR_GET(g_TitleMedalShadowLayer, FontLayer), (alpha > 0.05f) ? 1 : 0);
}

void Title_SetFontAlpha(f32 alpha) {
    f32 scaled;
    s32 alphaByte;
    s32 alphaU32;

    scaled = alpha * 254.0f;
    alphaU32 = (u32) scaled;
    alphaByte = alphaU32 & 0xFF;
    Font_SetLayerAlpha(8, 1, alphaByte);
    Font_SetLayerAlpha(8, 2, alphaByte);
    Font_SetLayerAlpha(8, 3, alphaByte);
}

void Menu_SetPending(MenuConfirmPrompt *menu, char *msg) {
    if (menu->msgFade == 0.0f) {
        F5_PTR_SET(menu->msg, char, msg);
    }
}

void SaveSlots_Select(u8 slot, char *bgName) {
    SaveSlots_Refresh(slot, bgName, 0);
}

Shuttle *Ending_CreateShuttle(void) {
    Shuttle *s;
    u8 i;

    s = heap_alloc(0x50, 0);
    mem_fill_byte_fast(s, 0, 0x50);
    for (i = 0; i < 0x12; i++) {
        hob_model_load(F5_PTR_GET(g_EndingShuttleDefs[i].path, void), 0, 0, 0);
    }
    fb_reinit_then_dc0_lock_sequence();
    s->state = 2;
    s->modelIdx = Rand_Next() % 0x12;
    s->phase = 0;
    s->timer = 0;
    s->inst = 0;
    return s;
}

void ui_jukebox_task_start(u8 priority) {
    s32 taskId;

    taskId = engine_task_alloc(4, 0x800, priority, &ui_jukebox_song_loader_thread);
    g_JukeboxTaskId = taskId;
    engine_task_start(taskId);
}

void ui_jukebox_task_stop(void) {
    if (g_JukeboxTaskId != -1) {
        engine_task_destroy(g_JukeboxTaskId);
    }
}

void ui_jukebox_song_loader_thread(s32 *threadId) {
    u8 replyMsg[20];
    JukeboxLoadReq *req;

    while (1) {
        req = drive_sync_wait_result(*threadId);
        Audio_PushGroup(req->groupId);
        sound_load_song_data(*threadId, req->songId);
        drive_completion_release(*threadId, req->replyQueue, replyMsg, 0);
        heap_free(req);
    }
}
