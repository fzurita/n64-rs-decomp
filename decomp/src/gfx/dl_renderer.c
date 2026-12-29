/* Merged Pure-C TU: main/gfx/dl_renderer (81 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef enum DlPatchKind {
    DL_PATCH_VTX = 0,
    DL_PATCH_COL = 1
} DlPatchKind;

typedef enum HalLightType {
    HALLIGHT_AMBIENT     = 0,
    HALLIGHT_DIRECTIONAL = 1,
    HALLIGHT_POINT       = 2,
    HALLIGHT_SPOT        = 3
} HalLightType;

typedef enum HalObjAaModeFlag {
    HALOBJ_AA_OFF  = 0x10000000,
    HALOBJ_AA_ALT  = 0x20000000,
    HALOBJ_AA_FULL = 0x30000000
} HalObjAaModeFlag;

typedef struct HalCtx {
    u8 pad[0x61];
    volatile u8 parity;
} HalCtx;
typedef struct DLChunk {
    F5_PTR_CELL(struct DLChunk) next;
    F5_PTR_CELL(struct DLChunk) prev;
} DLChunk;
typedef struct HalCtxParity {
    u8 pad[0x61];
    u8 parity;
} HalCtxParity;
typedef struct BlockNode {
    F5_PTR_CELL(struct BlockNode) next;
    F5_PTR_CELL(struct BlockNode) prev;
} BlockNode;
typedef struct {
    F5_PTR_CELL(BlockNode) dlHead;
    F5_PTR_CELL(BlockNode) vtxHeads[2];
    F5_PTR_CELL(BlockNode) colHeads[2];
    F5_PTR_CELL(BlockNode) polyHead;
    F5_PTR_CELL(BlockNode) patchHead;
} UncacheSlot;
typedef struct DataBlockNode {
    F5_PTR_CELL(struct DataBlockNode) next;
    F5_PTR_CELL(struct DataBlockNode) prev;
    u32 data[64];
} DataBlockNode;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x1C];
    u32 cacheFlags;
    u8 pad30[0x14];
    F5_PTR_CELL(DataBlockNode) vtxChunks[2];
    F5_PTR_CELL(DataBlockNode) colChunks[2];
    u8 pad54[4];
    F5_PTR_CELL(DataBlockNode) patchHead;
} CachedMeshObj;
typedef struct {
    u32 w0;
    u32 w1;
} GfxCmd;
typedef struct {
    F5_PTR_CELL(GfxCmd) dl;
    u32 bufAddr;
    u8 count;
} VtxBatch;
typedef struct {
    F5_PTR_CELL(u32) buf;
    u8 count;
} PatchList;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    F5_PTR_CELL(Gfx) dl;
    u32 bufAddr;
    u8 count;
} GfxVtxBatch;
typedef struct {
    u16 idx;
    u16 stamp;
} VtxCacheSlot;
typedef struct {
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
} ClearRect;
typedef struct {
    u32 count;
    F5_PTR_CELL(ClearRect) rects;
} ClearRectList;
typedef struct {
    s32 width;
    u8 pad04[0x0C];
    s16 bpp;
    u8 pad12[0x02];
    u32 depthBuf;
    u8 pad18[0x1C];
    u8 clearR;
    u8 clearG;
    u8 clearB;
} HalCtxClear;
typedef struct HalCtxScissor {
    u32 w;
    u32 h;
    u8 pad8[8];
    s16 depth;
    u8 pad12[0x36];
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    u8 r;
    u8 g;
    u8 b;
} HalCtxScissor;
typedef struct HalCtxFb {
#ifdef PC_PORT
    /* On N64 BE, low 16 bits of u32 w/h sit at +2/+6; on PC LE they sit at +0/+4. */
    u16 w;
    u16 w_hi;
    u16 h;
    u16 h_hi;
#else
    u16 w_hi;
    u16 w;
    u16 h_hi;
    u16 h;
#endif
    u8 pad8[0x4C];
    u8 clipRectEnabled;
    u8 clipRectMode;
    u8 clipRectCount;
    u8 pad57[0xA];
    u8 ringBank;
    u8 pad62[0x26];
    s32 mtxRingAddrs[2];
} HalCtxFb;
typedef struct Slot {
    s32 a[0x40];
    s32 b[0x20];
} Slot;
typedef struct {
    u16 solidStart;
    u16 solidEnd;
    u16 hook2Start;
    u16 hook2End;
    u16 hook1Start;
    u16 hook1End;
} ViewRange;
typedef struct {
    u32 dl;
    u32 mat;
    F5_PTR_CELL(void) obj;
} SolidEntry;
typedef struct TransEntry {
    F5_PTR_CELL(struct TransEntry) next;
    u32 dl;
    u32 mat;
} TransEntry;
typedef struct {
    F5_PTR_CELL(TransEntry) trans[0x40];
    F5_PTR_CELL(TransEntry) ovl[0x20];
} ViewBuckets;
typedef struct {
    s32 frameCur;
    s32 framePrev;
    u32 cpuTicks;
    f32 frameDtSec;
    f32 rdpTimeSec;
    f32 avgFrameDtSec;
    f32 avgRdpTimeSec;
    f32 viPeriodSec;
    f32 frameStepSec;
    f32 sinceLastCallSec;
} TimingInfo;
typedef struct {
    u8 pad00[0x58];
    s32 frameCount;
    u8 pad5C[0x34];
    u8 sealedFrameReady;
    u8 sealedFrameArmed;
} HalCtxTiming;
typedef struct {
    u32 lastTime;
    f32 count;
    f32 sumA;
    f32 sumB;
    s32 prevRetraceTime;
    s32 retraceDeltaTicks;
} HalTimer;
typedef struct {
    u8 pad00[0x16];
    u8 limit;
    u8 defVal;
} AudioState;
typedef struct {
    u32 clockRate;
} ClockBox;
typedef struct {
    u8 pad0[0x62];
    u8 taskWaitState;
    u8 pad63[2];
    volatile u8 gfxTaskActive;
    volatile u8 gfxTaskPending;
} StructC430;
typedef struct {
    u8 pad0[0x12];
    u8 status[3];
    u8 count;
    u8 limit;
    u8 defVal;
} StructAA98;
typedef struct {
    u8 pad00[0x58];
    s32 frameCount;
    u8 pad5C[5];
    u8 parity;
    u8 pad62[3];
    volatile u8 gfxTaskActive;
    volatile u8 gfxTaskPending;
    u8 pad67[0x2D];
} HalCtxSync;
typedef struct {
    u32 type;
    u32 flags;
    u32 ucode_boot;
    u32 ucode_boot_size;
    u32 ucode;
    u32 ucode_size;
    u32 ucode_data;
    u32 pad1c[3];
    s32 fifoBase;
    s32 fifoEnd;
    u32 data_ptr;
    u32 data_size;
    F5_PTR_CELL(void) yieldBuf;
    s32 yieldBufSize;
} ViLatchCfg;
typedef struct {
    u8 kind;
    u8 pad[3];
    F5_PTR_CELL(void) ptr;
} EngineMsg8;
typedef struct {
    s32 lastTime;
    u8 pad04[0xC];
    s32 prevRetraceTime;
    s32 retraceDeltaTicks;
} HalTimerSlot;
typedef struct {
    F5_PTR_CELL(GfxCmd) dl;
    u32 bufAddr;
    u8 count;
} BatchC028;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} VtxPos;
typedef struct {
    u8 b[8];
} Vtx8;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 u;
    f32 v;
} Vec2f;
typedef struct {
    s16 u;
    s16 v;
} Vec2s;
typedef struct {
    u32 flags;
    u32 offsets;
    u32 matAndFlags;
} PolyHdr;
typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x14];
    F5_PTR_CELL(void) verts;
    u32 norms;
    u32 cacheFlags;
} MeshObj;
typedef struct {
    F5_PTR_CELL(F5Ptr32) list;
    u8 count;
} PolyQueue;
typedef struct {
    u32 cmd;
    F5_PTR_CELL(u32) buf;
    u8 count;
} ColorBuf;
typedef struct {
    u32 flags;
    u32 offsets;
#ifdef PC_PORT
    /* On N64 BE, matIdx is the high 16 bits of word +8 (offset +8); on PC LE, high 16 bits are at +10. */
    u16 flags2;
    u16 matIdx;
#else
    u16 matIdx;
#endif
} Prim;
typedef struct {
    s16 x, y, z, pad;
} Vec3s;
typedef struct {
    u8 pad00[0xC];
    u32 flags;
    u8 pad10[0x14];
    F5_PTR_CELL(void) verts;
} MeshVertObj;
typedef struct Light {
    u8 pad_0[0x8];
    u8 type;
    u8 pad_9[3];
    f32 pos[3];
    f32 dir[3];
    u8 pad_24[0xC];
    f32 radius;
    f32 cone_angle;
    f32 xform_pos[3];
    f32 xform_dir[3];
    f32 xform_radius;
    f32 cos_half_cone;
} Light;
typedef struct {
    u8 pad00[0x28];
    u8 aaMode;
    u8 aaModeSaved;
} HalState;
typedef struct MatSlot {
    u16 flags;
    u16 idx;
} MatSlot;
typedef struct {
    u8 pad0[0x80];
    s32 numTexBuckets;
    u32 texBucketClearCount;
} HalCtxBucketClear;
typedef struct {
    s32 heads;
    F5_PTR_CELL(u8) stamps;
} TexBucketTags;
typedef struct {
    u8 pad0[0x1000];
    u8 buf[0x400];
} DepthBucketTags;
typedef struct SortEntry {
    F5_PTR_CELL(struct SortEntry) next;
    F5_PTR_CELL(void) item;
} SortEntry;
typedef struct NodeLink {
    F5_PTR_CELL(struct NodeLink) next;
} NodeLink;
typedef struct Group20 {
    F5_PTR_CELL(struct Group20) next;
    u32 prev;
    F5_PTR_CELL(void) prims;
    u32 count;
} Group20;
typedef struct {
    u8 pad00[0xC];
    u32 flags;
    F5_PTR_CELL(NodeLink) list10;
    u8 pad14[0xC];
    F5_PTR_CELL(Group20) groups;
    F5_PTR_CELL(void) verts;
} MeshGroupObj;
typedef struct {
    f32 m[3][3];
    f32 tx, ty, tz;
} Mat34;
typedef struct {
    u32 flags;
#ifdef PC_PORT
    /* On N64 BE, word +4 packs (strideWords<<24)|(off<<16)|low16 and word +8 packs (matIdx<<16)|flags2.
     * On PC LE, low/high halves and bytes sit at opposite offsets within each 32-bit word. */
    u16 pad04;
    union {
        u16 off;
        struct { u8 pad06; u8 strideWords; } b;
    } u;
    u16 flags2;
    u16 matIdx;
#else
    union {
        u16 off;
        struct { u8 strideWords; u8 pad05; } b;
    } u;
    u16 pad06;
    u16 matIdx;
#endif
} PrimRef;
typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlotTex;
typedef struct {
    F5_PTR_CELL(F5Ptr32) heads;
    F5_PTR_CELL(u8) stamps;
} TexBuckets;
typedef struct {
    F5_PTR_CELL(SortEntry) heads[0x400];
    u8 stamps[0x400];
} DepthBuckets;
typedef struct {
    u32 flags;
#ifdef PC_PORT
    /* On N64 BE, off is the high 16 bits of word +4 (offset +4); on PC LE, it sits at +6. */
    u16 pad04;
    u16 off;
#else
    u16 off;
#endif
} PrimHdr;
typedef struct {
    u16 vtx;
    u16 stamp;
} VtxCacheEntry;
typedef struct PolyBlock {
    F5_PTR_CELL(struct PolyBlock) prev;
    F5_PTR_CELL(struct PolyBlock) next;
    F5_PTR_CELL(u32) entries[64];
} PolyBlock;
typedef struct BufChunk {
    F5_PTR_CELL(struct BufChunk) prev;
    F5_PTR_CELL(struct BufChunk) next;
    u8 data[1];
} BufChunk;
typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    F5_PTR_CELL(NodeLink) nodes;
    u8 pad14[0x18];
    u32 cacheFlags;
    u32 lastFrame;
    u8 pad34[0x10];
    F5_PTR_CELL(BufChunk) vtxChunks[2];
    F5_PTR_CELL(BufChunk) colChunks[2];
    F5_PTR_CELL(PolyBlock) blocks;
} MeshChunkObj;
typedef struct {
    u8 pad00[0x61];
    u8 bufIdx;
} HalCtxBufIdx;
typedef struct {
    u32 flags;
    u32 offsets;
#ifdef PC_PORT
    /* On N64 BE, matIdx is the high 16 bits of word +8 (offset +8); on PC LE, high 16 bits are at +10. */
    u16 flags2;
    u16 matIdx;
#else
    u16 matIdx;
    u16 flags2;
#endif
} PolyMatHdr;
typedef struct PolySortEntry {
    F5_PTR_CELL(struct PolySortEntry) next;
    F5_PTR_CELL(PolyMatHdr) poly;
} PolySortEntry;
typedef struct {
    F5_PTR_CELL(F5Ptr32) heads;
    F5_PTR_CELL(u8) gen;
} SolidBuckets;
typedef struct {
    F5_PTR_CELL(PolySortEntry) heads[0x400];
    u8 gen[0x400];
} TransBuckets;
typedef struct {
    F5_PTR_CELL(u32) list;
    u8 count;
} PatchQueue;
typedef struct {
    F5_PTR_CELL(Gfx) dl;
    u32 mat;
    F5_PTR_CELL(void) obj;
} SolidDlEntry;
typedef struct TransPolyEntry {
    F5_PTR_CELL(struct TransPolyEntry) next;
    F5_PTR_CELL(Gfx) dl;
    u32 mat;
    F5_PTR_CELL(void) obj;
    u8 onlyTrans;
    u8 pad11[3];
} TransPolyEntry;
typedef struct {
    F5_PTR_CELL(TransPolyEntry) trans[0x40];
    F5_PTR_CELL(TransPolyEntry) ovl[0x20];
} ViewPolyBuckets;
typedef struct {
    F5_PTR_CELL(Gfx) cmd;
    F5_PTR_CELL(void) buf;
    u8 count;
} VtxColBuf;
typedef struct {
    u8 pad00[0x80];
    u32 numTexBuckets;
} HalCtxTexBucketCount;
typedef struct {
    f32 m[4][4];
} HalMatrix;
typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x1C];
    u32 cacheFlags;
    u32 lastFrame;
    F5_PTR_CELL(Gfx) solidDL;
    F5_PTR_CELL(Gfx) transDL;
    u32 dlHead;
    u32 dlTail;
    u32 vtxHead0;
    u32 vtxHead1;
    u32 colHead0;
    u32 colHead1;
    u32 polyHead;
    u32 patchHead;
} MeshDlObj;
typedef struct {
    u16 flags;
    u16 texId;
} TexEntry;
typedef struct HmTile {
    F5_PTR_CELL(struct HmTile) next;
    u32 prev;
    u16 x;
    u16 y;
    u16 z;
    u16 tileAux;
    u8 lod;
    u8 lod1;
    u8 lod2;
    u8 lod3;
    u8 lod4;
    u8 stepShift;
    u16 morph0;
    u16 morph1;
    u16 morph2;
    u16 morph3;
    u16 morph4;
    s16 gridSize;
    s16 stepScale;
    F5_PTR_CELL(s8) heights;
    F5_PTR_CELL(u8) colors;
    u16 texIdx;
    u16 flags;
} HmTile;
typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x10];
    F5_PTR_CELL(HmTile) tiles;
    u8 pad24[0x08];
    u32 cacheFlags;
    u32 lastFrame;
    F5_PTR_CELL(Gfx) solidDL;
    F5_PTR_CELL(Gfx) transDL;
    u32 dlHead;
    u32 dlTail;
    u32 vtxHead0;
    u32 vtxHead1;
    u32 colHead0;
    u32 colHead1;
    u32 polyHead;
    u32 patchHead;
} HmObj;
typedef struct {
    u8 count;
} U8Box;
typedef struct HmBlock {
    F5_PTR_CELL(struct HmBlock) prev;
    F5_PTR_CELL(struct HmBlock) next;
    F5_PTR_CELL(u32) entries[64];
} HmBlock;
typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x10];
    F5_PTR_CELL(HmTile) tiles;
    u8 pad24[0x0C];
    u32 lastFrame;
    u8 pad34[0x20];
    F5_PTR_CELL(HmBlock) blocks;
} HmBlockObj;
typedef struct PrimItem {
    F5_PTR_CELL(struct PrimItem) next;
    u32 pad04;
    s16 x;
    s16 y;
    s16 z;
    u16 pad0E;
    u16 flags;
    u16 matIdx;
} PrimItem;
typedef struct {
    u8 pad00[0x20];
    F5_PTR_CELL(PrimItem) head;
} ObjArg;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct F5Vec3f {
    f32 x;
    f32 y;
    f32 z;
} F5Vec3f;
typedef struct SpriteVtxPos {
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 pad;
} SpriteVtxPos;
typedef struct VtxBufState {
    u32 cmd;
    F5_PTR_CELL(SpriteVtxPos) buf;
    u8 count;
} VtxBufState;
typedef struct HalSprite {
    u8 pad00[8];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 pad0e;
    u16 flags;
    u16 pad12;
    s16 dir_x;
    s16 dir_y;
    s16 dir_z;
    u16 pad1a;
    f32 angle_deg;
    f32 width;
    f32 height;
    u16 pivot_x;
    u16 pivot_y;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} HalSprite;
typedef struct SpriteVtxBatch {
    F5_PTR_CELL(Gfx) group_gfx;
    F5_PTR_CELL(VtxPos) buf;
    u8 count;
} SpriteVtxBatch;
typedef struct HalSpriteNode {
    F5_PTR_CELL(struct HalSpriteNode) next;
    u32 pad04;
    VtxPos vtx;
    u16 flags;
    u16 mat_idx;
    u8 pad14[0x0c];
    f32 width;
    f32 height;
    u32 pad28;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} HalSpriteNode;
typedef struct HalObject {
    u8 pad00[0x0c];
    u32 flags;
    u8 pad10[0x1c];
    u32 cacheFlags;
    u32 frame_id;
    F5_PTR_CELL(Gfx) solid_dl;
    F5_PTR_CELL(Gfx) trans_dl;
    u32 dlHead;
    u32 dlTail;
    u32 vtxHead0;
    u32 vtxHead1;
    u32 colHead0;
    u32 colHead1;
    u32 polyHead;
    u32 patchHead;
} HalObject;
typedef struct StampLink {
    F5_PTR_CELL(struct StampLink) next;
    F5_PTR_CELL(HalSpriteNode) rec;
} StampLink;
typedef struct StampTable {
    F5_PTR_CELL(F5Ptr32) heads;
    F5_PTR_CELL(u8) tags;
} StampTable;
typedef struct StampTableB {
    F5_PTR_CELL(StampLink) heads[1024];
    u8 tags[1024];
} StampTableB;
typedef struct TexMatEntry {
    u16 flags;
    u16 mat_id;
} TexMatEntry;
typedef struct SolidSpriteEntry {
    F5_PTR_CELL(Gfx) dl;
    F5_PTR_CELL(void) mtx;
    F5_PTR_CELL(HalObject) obj;
} SolidSpriteEntry;
typedef struct TransSpriteEntry {
    F5_PTR_CELL(struct TransSpriteEntry) next;
    F5_PTR_CELL(Gfx) dl;
    F5_PTR_CELL(void) mtx;
    F5_PTR_CELL(HalObject) obj;
    u8 no_solid;
    u8 pad[3];
} TransSpriteEntry;
typedef struct ColdTblState {
    u8 pad00[0x3b];
    u8 fog_r;
    u8 fog_g;
    u8 fog_b;
    u8 pad3e[0x1e];
    u32 frame_counter;
    u8 pad60[0x20];
    u32 stamp_count;
} ColdTblState;
typedef struct DrawObj {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0xC];
    f32 z;
} DrawObj;
typedef struct {
    f32 m[12];
} Mat34Flat;
typedef struct LightNode {
    F5_PTR_CELL(struct LightNode) next;
} LightNode;
typedef struct {
    u32 pad0;
    F5_PTR_CELL(LightNode) lights;
    u8 pad8[0x24];
    Mat34Flat matrix;
} HalView;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0xC];
    f32 fogDist;
} HalFogObj;
typedef struct HalCachedObj {
    u32 next;
    u32 prev;
    F5_PTR_CELL(struct HalCachedObj) source;
    u32 flags;
    u8 pad10[0x1C];
    u32 flags2;
    u32 viewStamp;
    s32 solidDL;
    s32 transDL;
} HalCachedObj;
typedef struct {
    s32 dl;
    F5_PTR_CELL(void) mat;
    F5_PTR_CELL(HalCachedObj) obj;
} SolidCachedEntry;
typedef struct TransCachedEntry {
    F5_PTR_CELL(struct TransCachedEntry) next;
    s32 dl;
    F5_PTR_CELL(void) mat;
    F5_PTR_CELL(HalCachedObj) obj;
    u8 noSolid;
} TransCachedEntry;
typedef struct { u32 stamp; } StampBox;
typedef struct { F5_PTR_CELL(TransCachedEntry) b[0x60]; } BucketLayer;
typedef struct SceneLightLink {
    F5_PTR_CELL(struct SceneLightLink) next;
} SceneLightLink;
typedef struct SceneDrawLink {
    F5_PTR_CELL(struct SceneDrawLink) next;
} SceneDrawLink;
typedef struct SceneNode {
    F5_PTR_CELL(struct SceneNode) next;
    u8 pad4[8];
    F5_PTR_CELL(struct SceneNode) child;
    F5_PTR_CELL(SceneDrawLink) objs;
    u8 pad14[8];
    Mat34Flat mtx;
} SceneNode;
typedef struct ViewCtx {
    u32 root;
    F5_PTR_CELL(SceneLightLink) lights;
} ViewCtx;
typedef struct {
    u32 w;
    u32 h;
} HalDim;
typedef struct CoordPair {
    s16 x;
    s16 y;
} CoordPair;
typedef struct HalBitmap {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(CoordPair) coords;
    u32 flags;
    f32 pos_x;
    f32 pos_y;
    f32 depth;
    f32 scale_x;
    f32 scale_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} HalBitmap;
typedef struct HalViewOrigin {
    u8 pad00[0x18];
    s32 origin_x;
    s32 origin_y;
} HalViewOrigin;
typedef struct StampNode {
    F5_PTR_CELL(struct StampNode) next;
    u16 x;
    u16 y;
} StampNode;
typedef struct BitmapStampTable {
    F5_PTR_CELL(F5Ptr32) heads;
    F5_PTR_CELL(u8) tags;
} BitmapStampTable;
typedef struct BitmapNode {
    F5_PTR_CELL(struct BitmapNode) next;
    F5_PTR_CELL(Gfx) dl;
} BitmapNode;
typedef struct TransBucketView {
    F5_PTR_CELL(void) pad[0x40];
    F5_PTR_CELL(BitmapNode) bm[0x20];
} TransBucketView;
typedef struct Node {
    F5_PTR_CELL(struct Node) next;
} Node;
typedef struct ViewSlot {
    u8 pad[4];
    u16 firstSolid;
    u16 endSolid;
    u16 firstOverlay;
    u16 endOverlay;
} ViewSlot;
typedef struct FixedMtx {
    s16 i[4][4];
    u16 f[4][4];
} FixedMtx;
typedef struct Vp_t {
    s16 vscale[4];
    s16 vtrans[4];
} Vp_t;
typedef struct SolidPassEntry {
    F5_PTR_CELL(Gfx) dl;
    F5_PTR_CELL(void) m1;
    F5_PTR_CELL(void) m2;
} SolidPassEntry;
typedef struct ViewRec {
    u16 first_solid;
    u16 end_solid;
    u16 pad[4];
} ViewRec;
typedef struct HalViewPass {
    F5_PTR_CELL(void) root;
    u32 lights;
    F5_PTR_CELL(void) bm1;
    F5_PTR_CELL(void) bm0;
    s32 width;
    s32 height;
#ifdef PC_PORT
    /* On N64 BE, center_x/center_y are low 16 bits of s32 at +0x18/+0x1C (+0x1A/+0x1E);
     * on PC LE, the low 16 bits sit at +0x18/+0x1C. */
    u16 center_x;
    u16 pad18;
    u16 center_y;
    u16 pad1c;
#else
    u16 pad18;
    u16 center_x;
    u16 pad1c;
    u16 center_y;
#endif
    f32 fov;
    f32 near_z;
    f32 far_z;
    u8 mtx[0x34];
} HalViewPass;
typedef struct HalCtxPass {
    u32 w;
    u32 h;
    f32 aspect;
    u32 full_h;
    s16 bpp;
    u16 pad12;
    u32 zbuf;
    u8 pad18[0x14];
    u8 dup_fb;
    u8 pad2d[0x0b];
    union {
        struct {
            u8 clear_en;
            u8 clear_depth;
            u8 clear_color;
            u8 fog_r;
        } fields;
        u32 clear_flags;
    } clear;
    u8 fog_g;
    u8 fog_b;
    u8 pad3e[2];
    f32 fog_start;
    f32 fog_end;
    u8 pad48[0x14];
    u32 frame_counter;
} HalCtxPass;
typedef struct {
    s32 width;        /* 0x00 */
    s32 height;       /* 0x04 */
    f32 aspect;       /* 0x08 */
    s32 modeHeight;   /* 0x0C */
    s16 bpp;          /* 0x10 */
    u16 pad12;        /* 0x12 */
    s32 depthBuf;     /* 0x14 */
    s32 mtxBufBase;   /* 0x18 */
    s32 mtxBufEnd;    /* 0x1C */
    s32 maxRingEntries; /* 0x20 */
    s32 frameFlags;   /* 0x24 */
    u8 aaMode;        /* 0x28 */
    u8 aaModeSaved;   /* 0x29 */
    u8 fbSlotSel;     /* 0x2A */
    u8 interlaceEn;   /* 0x2B */
    u8 dupFbFlag;     /* 0x2C */
    u8 modeCode;      /* 0x2D */
    u8 ditherFilter;  /* 0x2E */
    u8 divotEnable;   /* 0x2F */
    u8 gammaEnable;   /* 0x30 */
    u8 pad31[3];      /* 0x31 */
    u8 clearR;        /* 0x34 */
    u8 clearG;        /* 0x35 */
    u8 clearB;        /* 0x36 */
    u8 pad37;         /* 0x37 */
    u8 clearEn;       /* 0x38 */
    u8 clearColor;    /* 0x39 */
    u8 clearDepth;    /* 0x3A */
    u8 fogR;          /* 0x3B */
    u8 fogG;          /* 0x3C */
    u8 fogB;          /* 0x3D */
    u8 pad3E[2];      /* 0x3E */
    f32 fogNear;      /* 0x40 */
    f32 fogFar;       /* 0x44 */
    u8 pad48[0xC];    /* 0x48 */
    u8 clipRectEnabled; /* 0x54 */
    u8 pad55[3];      /* 0x55 */
    s32 cpuFrameTicks; /* 0x58 */
    u8 pad5C[4];      /* 0x5C */
    u8 curFbIndex;    /* 0x60 */
    u8 ringBank;      /* 0x61 */
    u8 taskWaitState; /* 0x62 */
    volatile u8 rdpBusy;        /* 0x63 */
    volatile u8 rspTaskActive;  /* 0x64 */
    volatile u8 gfxTaskActive;  /* 0x65 */
    volatile u8 gfxTaskPending; /* 0x66 */
    volatile u8 rspTaskState;   /* 0x67 */
    u8 pad68[0x14];   /* 0x68 */
    u16 maxMat;       /* 0x7C */
    u16 pad7E;        /* 0x7E */
    u32 texBuckets;   /* 0x80 */
    s32 sortPoolScale; /* 0x84 */
    volatile s32 mtxRingAddr0; /* 0x88 */
    s32 mtxRingAddr1; /* 0x8C */
} HalCtxInit;
typedef struct {
    u8 pad00[0x28];
    s32 fifoBase;
    s32 fifoEnd;
} HalDriver;
typedef struct {
    F5_PTR_CELL(void) heads;
    F5_PTR_CELL(u8) stamps;
} TexBucketMem;
typedef struct {
    F5_PTR_CELL(void) heads[0x400];
    u8 stamps[0x400];
} DepthBucketMem;
typedef struct DLChunkBuf {
    F5_PTR_CELL(struct DLChunkBuf) next;
    F5_PTR_CELL(struct DLChunkBuf) prev;
    u8 data[0x100];
} DLChunkBuf;
typedef struct {
    s16 flags;
    u8 pad02[0x12];
    char name[16];
} MatTmpl;
typedef volatile u8 vu8;
typedef struct {
    vu8 tag;
} StampGenTagView;
typedef struct {
    u8 pad00[0x38];
    F5_PTR_CELL(void) yieldBuf;
    s32 yieldBufSize;
} ViLatchEntry;
typedef struct {
    s32 dlHead;
    s32 vtxHead0;
    s32 vtxHead1;
    s32 colHead0;
    s32 colHead1;
    s32 polyHead;
    s32 patchHead;
} UncacheSlotWords;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x2C];
    s32 dlHead;
    s32 dlTail;
    s32 vtxHead0;
    s32 vtxHead1;
    s32 colHead0;
    s32 colHead1;
    s32 polyHead;
    s32 patchHead;
} HalObj;
typedef struct HalCtxFogRange {
    u8 pad[0x3B];
    s8 r;
    s8 g;
    s8 b;
    u8 pad3e[2];
    f32 fogNear;
    f32 fogFar;
} HalCtxFogRange;
typedef struct HalCtxFogColor {
    u8 pad[0x3B];
    s8 r;
    s8 g;
    s8 b;
} HalCtxFogColor;
typedef struct HalCtxClearColor {
    u8 pad[0x34];
    s8 r;
    s8 g;
    s8 b;
} HalCtxClearColor;
typedef struct HalCtxClipColor {
    u8 pad[0x48];
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s8 r;
    s8 g;
    s8 b;
    s8 pad53;
    s8 enabled;
    s8 mode;
    s8 count;
} HalCtxClipColor;
typedef struct HalCtxSlots {
    u8 pad[0x6C];
    F5_PTR_CELL(void) arr[4];
} HalCtxSlots;
typedef struct DLChunkLink {
    F5_PTR_CELL(struct DLChunkLink) next;
} DLChunkLink;
typedef struct SegPool { F5_PTR_CELL(s32) buf; u8 cnt; } SegPool;
typedef struct TimerCtx {
    u8 pad[0x10];
    s32 prevRetraceTime;
    s32 retraceDeltaTicks;
} TimerCtx;
typedef struct {
    s32 dl;
    s32 buf;
    u8 count;
} ColorBatchState;
typedef struct HalCtxBucketLimit {
    u8 pad[0x80];
    u32 texBuckets;
} HalCtxBucketLimit;
typedef struct BufInfo {
    s32 heads;
    F5_PTR_CELL(u8) tags;
} BufInfo;
typedef struct PoolBuf {
    u8 pad[0x1000];
    u8 arr[0x400];
} PoolBuf;

extern s32 g_dl_parity_chunk_tails[2];
extern u16 g_dl_uncache_slot_count;
extern u16 vtx_cache_gen_w;
extern u16 g_dl_fb_patch_cmd_count;
extern s16 rec_edge_lo_a;
extern s16 rec_span_lo_b;
extern u8 g_coldtbl_clear_pass_en;
extern u16 g_dl_segment_stack_count;
extern u16 g_dl_cached_obj_patch_count;
extern u8 g_vi_frame_record_count;
extern u8 k_dl_frame_init_subdl[];
extern u32 g_vi_callback_elapsed_ticks;
extern u32 g_vi_rsp_audio_elapsed_ticks;
extern ClockBox g_os_clock_rate_box;
extern u32 g_vi_frame_delta_ticks;
extern s32 present_barrier_msgq;
extern s32 present_barrier_and_frame_record_drain_msgq;
extern u8 gspF5Rogue_ucode_start[];
extern u8 asys_Sample[];
extern u32 g_vi_rsp_ucode_ptr;
extern u32 g_vi_rsp_ucode_data_ptr;
extern EngineMsg8 g_dl_gfx_task_msg;
extern u8 g_dl_vtx_hash_gc_cursor;
extern s32 ai_done_response_ring;
extern s32 g_vi_frame_start_timestamp;
extern s32 g_dl_frame_cpu_ticks;
extern u32 g_rdp_perf_tmem_ticks;
extern u32 g_rdp_perf_cmd_ticks;
extern u32 g_rdp_perf_pipe_ticks;
extern u8 k_dl_default_mat_color[];
extern u8 g_coldtbl_tex_state_alt_flag;
extern u8 g_coldtbl_aa_mode_cur;
extern u8 tex_state_id_edc;
extern f32 g_dl_prim_depth_word;
extern u8 dl_tex_blend_mode;
extern s32 stamp_tag_cursor_a;
extern s32 stamp_tag_cursor_b;
extern s32 g_dl_stamp_sort_pool;
extern f32 g_dl_cam_near_z;
extern f32 g_dl_persp_z_coef;
extern f32 g_dl_persp_z_bias;
extern u8 g_dl_poly_batch_count[1];
extern u8 k_dl_identity_rsp_mtx;
extern Mat34Flat g_dl_node_inv_mtx;
extern F5_PTR_CELL(SceneDrawLink) g_dl_cur_draw_obj;
extern F5_PTR_CELL(SceneLightLink) g_dl_segment_light_list;
extern BitmapNode g_dl_xlu_sprite_draw_nodes[];
extern u16 g_dl_renderer_table_cursor_lo;
extern f32 g_dl_cam_far_z;
extern u8 g_dl_view_inv_mtx;
extern u16 g_dl_mat_slot_capacity;
#ifdef PC_PORT
extern void pc_audit_note_oob_material(const char *site, u32 idx, u32 cap);
#endif
extern s32 g_boot_debug_font_ctx;
extern u8 g_heap_tertiary_inhibit_flag;
extern u8 g_coldtbl_clear_pass_en_b2;
extern u8 dl_append_rect_arg_b;
extern u8 dl_append_rect_arg_a;
extern u8 g_coldtbl_clear_rect_en;
extern f32 g_dl_aspect_ratio;

extern DLChunk *coldtbl_reclaim_one(void);
extern void coldtbl_age_pump(void);
extern void * prof_draw(void *, u32, s16, u8, u8, u8);
extern Gfx *debug_font_dl_flush(Gfx *);
extern f32 vi_time_ratio_sample(void);
extern void vi_mutex_acquire(void);
extern void sync_release_pair_post_b(void);
extern void vi_frame_timing_stats_get(u32 *, u32 *, u32 *);
extern u64 osGetTime(void);
extern void frame_record_table_scan(void);
extern void present_head_barrier(void);
extern void osYieldThread(void);
extern u8 gsys_IsQuitRequested(void);
extern void * vi_slot_claim_wait_value(u8);
extern void vi_rsp_wait_yield(void);
extern void vi_rdp_wait_yield(void);
extern void vi_sealed_frame_arm(void);
extern u8 vi_next_field_get(void);
extern void prof_start(void);
extern s32 prof_end(void);
extern void osDpGetCounters(u32 *);
extern void osDpSetStatus(u32);
extern s32 osSendMesg(void *, void *, s32);
extern void osWritebackDCacheAll(void);
extern f32 vec3_length(f32 *);
extern f32 __cosf(f32);
extern Gfx *rsp_othermode_cond_write(Gfx *, s32, s32);
extern Gfx *rsp_othermode_state_write(Gfx *, s32, s32);
extern f32 three_component_dot_product(F5Vec3f *, F5Vec3f *);
extern f32 hal_VecCross2D(F5Vec3f *, F5Vec3f *);
extern f32 __sinf(f32);
extern void hal_MtxIdentity(Mat34Flat *);
extern void rsp_matrix_pack(void *, void *);
extern void guPerspective(FixedMtx *, u16 *, f32, f32, f32, f32, f32);
extern void guScale(FixedMtx *, f32, f32, f32);
extern void guMtxCatL(FixedMtx *, FixedMtx *, FixedMtx *);
extern void *heap_alloc(s32, s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void coldtbl_init(u16, u16);
extern u16 hal_MaterialCreateAuto(void *, void *, u8);
extern s32 coldtbl_node_pool_init(void);
extern void fb_display_mode_reinit_cycle(void);
extern s32 coldtbl_cache_reset(void);
extern void debug_font_init(s32);
extern void heap_free(void *);
extern void vi_mode_blank_and_retrace_wait(void);
extern void hal_TexFreeAll(void);
extern void heap_tertiary_region_ptr_zero(void);
extern void vi_sealed_frame_wait(void);
extern void free_list_pair_push(void);

extern F5_PTR_CELL(Gfx) g_dl_fb_patch_cmd_ptrs[];
extern F5_PTR_CELL(Gfx) dl_write_cursor_ptr;
extern F5_PTR_CELL(Gfx) dl_segment_addr_stack[];
extern Gfx *dl_instance_material_state_emit(Gfx *, u16, s32);
extern void hal_MtxMul(Mat34Flat *, Mat34Flat *, Mat34Flat *);

typedef union {
    struct {
        F5_PTR_CELL(void) trans[0x40];
        F5_PTR_CELL(void) ovl[0x20];
    } split;
    F5_PTR_CELL(void) all[0x60];
} SegBucket;
typedef struct {
    F5_PTR_CELL(Gfx) dl;
    F5_PTR_CELL(void) mat;
    F5_PTR_CELL(void) obj;
} SolidSegRecord;

extern s32 child_link_frame_count;
extern TransPolyEntry child_link_walk_entries[];
extern HalCtxInit coldtbl_ptr;
extern u32 commit_generation_counter;
extern F5_PTR_CELL(DLChunk) dl_arena_freelist_pp;
extern F5_PTR_CELL(Gfx) dl_capacity_watermark;
extern F5_PTR_CELL(Gfx) dl_cursor_snapshot;
extern F5_PTR_CELL(Gfx) dl_cursor_snapshot_w;
extern F5_PTR_CELL(Gfx) dl_renderer_table[];
extern ViewRange dl_seg_record_table[];
extern s32 dl_segment_count;
extern VtxCacheSlot dl_vertex_slot_hash_hash_entries[32];
extern s32 frame_seg_counter;
extern F5_PTR_CELL(HalCachedObj) g_dl_cached_obj_patch_ptrs[];
extern VtxColBuf g_dl_col_batch;
extern F5_PTR_CELL(DLChunk) g_dl_col_chunk_heads[2];
extern F5_PTR_CELL(F5Ptr32) g_dl_cur_col_chunk_head_ptr;
extern F5_PTR_CELL(F5Ptr32) g_dl_cur_patch_chunk_head_ptr;
extern F5_PTR_CELL(F5Ptr32) g_dl_cur_poly_chunk_head_ptr;
extern F5_PTR_CELL(F5Ptr32) g_dl_cur_vtx_chunk_head_ptr;
extern DepthBuckets g_dl_depth_sort_buckets;
extern F5_PTR_CELL(F5Ptr32) g_dl_lane_head_ptr_slots;
extern F5_PTR_CELL(F5Ptr32) g_dl_lane_tail_ptr_slots;
extern u32 g_dl_light_slot_flags[32];
extern F5_PTR_CELL(void) g_dl_mat_name_table;
extern F5_PTR_CELL(u8) g_dl_mat_props_table;
extern F5_PTR_CELL(DLChunk) g_dl_parity_chunk_heads[2];
extern PatchQueue g_dl_patch_batch;
extern u8 g_dl_patch_batch_count[1];
extern F5_PTR_CELL(DLChunk) g_dl_patch_chunk_heads[2];
extern PolyQueue g_dl_poly_batch;
extern F5_PTR_CELL(DLChunk) g_dl_poly_chunk_heads[2];
extern u32 g_dl_renderer_table_cursor;
extern SegBucket g_dl_seg_buckets[4];
extern SolidSegRecord g_dl_seg_records[];
extern u8 g_dl_stamp_gen_tag;
extern TexBuckets g_dl_tex_sort_buckets;
extern UncacheSlot g_dl_uncache_slots[0x40];
extern SpriteVtxBatch g_dl_vtx_batch;
extern F5_PTR_CELL(DLChunk) g_dl_vtx_chunk_heads[2];
extern u8 g_dl_vtx_slot_hash_tbl[0x1000];
extern HalTimer g_vi_prev_timestamp;
extern u32 g_vi_retrace_timestamp;
extern u16 rec_edge_hi_a;
extern u16 rec_span_hi_b;
extern u32 render_state_cmd_operand_a;
extern u32 render_state_cmd_operand_b;
extern u32 render_state_operand_sel_tbl_a[];
extern u32 render_state_operand_sel_tbl_b[];
extern F5_PTR_CELL(FixedMtx) ring_write_cursor;
extern u32 stamp_index;
extern F5_PTR_CELL(MatSlot) texmat_table;
extern F5_PTR_CELL(ClearRectList) ushort_tbl_p;
extern StructAA98 vi_frame_record_table;
extern ViLatchCfg vi_latch_cfg_entries;

extern void dc0_lock_round(void);
extern void hal_MtxInverse(void *, void *);
extern void hal_MtxRotateVector(void *, void *, void *);
extern void hal_MtxTransformPoint(void *, void *, void *);
extern void hal_ShadePolyVertsAsm(void *, u16 *, void *, void *, u32, void *, void *, void *);
extern f32 hal_VecNormalize(void *);
extern void mix_tweak_word_pair_zero(void);
extern s32 osRecvMesg(void *, void *, s32);
extern u16 tex_rec_get_height(u16);
extern u16 tex_rec_get_width(u16);
extern void vi_mode_record_setup(s16, s16, u16, u16, s16, s32, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);
extern void vi_sealed_frame_clear(void);

void dl_parity_buffer_set_activate(void) {
    HalCtx *c = (HalCtx *)&coldtbl_ptr;
    F5_PTR_SET(g_dl_lane_head_ptr_slots, F5Ptr32, (F5Ptr32 *)&g_dl_parity_chunk_heads[c->parity]);
    F5_PTR_SET(g_dl_lane_tail_ptr_slots, F5Ptr32, (F5Ptr32 *)&g_dl_parity_chunk_tails[c->parity]);
    F5_PTR_SET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&g_dl_vtx_chunk_heads[c->parity]);
    F5_PTR_SET(g_dl_cur_col_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&g_dl_col_chunk_heads[c->parity]);
    F5_PTR_SET(g_dl_cur_patch_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&g_dl_patch_chunk_heads[c->parity]);
    F5_PTR_SET(g_dl_cur_poly_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&g_dl_poly_chunk_heads[c->parity]);
}

static __inline__ void prepend_chain(DLChunk *headChunk) {
    DLChunk *tail;
    DLChunk *head;
    if (headChunk != NULL) {
        tail = headChunk;
        while (F5_PTR_GET(tail->next, DLChunk) != NULL) {
            tail = F5_PTR_GET(tail->next, DLChunk);
        }
        head = F5_PTR_GET(dl_arena_freelist_pp, DLChunk);
        F5_PTR_SET(tail->next, DLChunk, head);
        if (head != NULL) {
            F5_PTR_SET(head->prev, DLChunk, tail);
        }
        F5_PTR_SET(dl_arena_freelist_pp, DLChunk, headChunk);
        F5_PTR_SET(headChunk->prev, DLChunk, NULL);
    }
}

void cblift_guarded_deref_host(void) {
    prepend_chain(F5_PTR_GET(g_dl_parity_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk));
    prepend_chain(F5_PTR_GET(g_dl_vtx_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk));
    prepend_chain(F5_PTR_GET(g_dl_col_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk));
    prepend_chain(F5_PTR_GET(g_dl_patch_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk));
    prepend_chain(F5_PTR_GET(g_dl_poly_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk));
    F5_PTR_SET(g_dl_parity_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk, NULL);
    F5_PTR_SET(g_dl_vtx_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk, NULL);
    F5_PTR_SET(g_dl_col_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk, NULL);
    F5_PTR_SET(g_dl_patch_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk, NULL);
    F5_PTR_SET(g_dl_poly_chunk_heads[((HalCtxParity *)&coldtbl_ptr)->parity], DLChunk, NULL);
    dl_parity_buffer_set_activate();
}

static __inline__ DLChunk *pop_chunk(void) {
    DLChunk *res = F5_PTR_GET(dl_arena_freelist_pp, DLChunk);
    if (res == NULL) {
        res = coldtbl_reclaim_one();
        if (res != NULL) {
            DLChunk *tail = res;
            DLChunk *head;
            while (F5_PTR_GET(tail->next, DLChunk) != NULL) {
                tail = F5_PTR_GET(tail->next, DLChunk);
            }
            head = F5_PTR_GET(dl_arena_freelist_pp, DLChunk);
            F5_PTR_SET(tail->next, DLChunk, head);
            if (head != NULL) {
                F5_PTR_SET(head->prev, DLChunk, tail);
            }
            F5_PTR_SET(dl_arena_freelist_pp, DLChunk, res);
            F5_PTR_SET(res->prev, DLChunk, NULL);
        }
        res = F5_PTR_GET(dl_arena_freelist_pp, DLChunk);
    }
    F5_PTR_SET(dl_arena_freelist_pp, DLChunk, F5_PTR_GET(F5_PTR_GET(dl_arena_freelist_pp, DLChunk)->next, DLChunk));
    if (F5_PTR_GET(dl_arena_freelist_pp, DLChunk) != NULL) {
        F5_PTR_SET(F5_PTR_GET(dl_arena_freelist_pp, DLChunk)->prev, DLChunk, NULL);
    }
    return res;
}

Gfx *dl_chunk_new(void) {
    DLChunk *c = pop_chunk();
    if (F5_PTR_LOAD(F5_PTR_GET(g_dl_lane_head_ptr_slots, F5Ptr32), DLChunk) == NULL) {
        F5_PTR_STORE(F5_PTR_GET(g_dl_lane_head_ptr_slots, F5Ptr32), DLChunk, c);
    } else {
        F5_PTR_SET(F5_PTR_LOAD(F5_PTR_GET(g_dl_lane_tail_ptr_slots, F5Ptr32), DLChunk)->next, DLChunk, c);
        F5_PTR_SET(c->prev, DLChunk, F5_PTR_LOAD(F5_PTR_GET(g_dl_lane_tail_ptr_slots, F5Ptr32), DLChunk));
    }
    F5_PTR_SET(c->next, DLChunk, NULL);
    F5_PTR_STORE(F5_PTR_GET(g_dl_lane_tail_ptr_slots, F5Ptr32), DLChunk, c);
    F5_PTR_SET(dl_capacity_watermark, Gfx, (Gfx *)((u8 *)c + 0x100));
    return (Gfx *)((u8 *)c + 8);
}

void *dl_vtx_chunk_alloc(void) {
    DLChunk *c = pop_chunk();
    if (F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32), DLChunk) != NULL) {
        F5_PTR_SET(F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32), DLChunk)->prev, DLChunk, c);
    }
    F5_PTR_SET(c->next, DLChunk, F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32), DLChunk));
    F5_PTR_STORE(F5_PTR_GET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32), DLChunk, c);
    return (Gfx *)((u8 *)c + 8);
}

void *dl_col_chunk_alloc(void) {
    DLChunk *c = pop_chunk();
    if (F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_col_chunk_head_ptr, F5Ptr32), DLChunk) != NULL) {
        F5_PTR_SET(F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_col_chunk_head_ptr, F5Ptr32), DLChunk)->prev, DLChunk, c);
    }
    F5_PTR_SET(c->next, DLChunk, F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_col_chunk_head_ptr, F5Ptr32), DLChunk));
    F5_PTR_STORE(F5_PTR_GET(g_dl_cur_col_chunk_head_ptr, F5Ptr32), DLChunk, c);
    return (Gfx *)((u8 *)c + 8);
}

void *dl_poly_chunk_alloc(void) {
    DLChunk *c = pop_chunk();
    if (F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_poly_chunk_head_ptr, F5Ptr32), DLChunk) != NULL) {
        F5_PTR_SET(F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_poly_chunk_head_ptr, F5Ptr32), DLChunk)->prev, DLChunk, c);
    }
    F5_PTR_SET(c->next, DLChunk, F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_poly_chunk_head_ptr, F5Ptr32), DLChunk));
    F5_PTR_STORE(F5_PTR_GET(g_dl_cur_poly_chunk_head_ptr, F5Ptr32), DLChunk, c);
    return (Gfx *)((u8 *)c + 8);
}

void *dl_patch_chunk_alloc(void) {
    DLChunk *c = pop_chunk();
    if (F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_patch_chunk_head_ptr, F5Ptr32), DLChunk) != NULL) {
        F5_PTR_SET(F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_patch_chunk_head_ptr, F5Ptr32), DLChunk)->prev, DLChunk, c);
    }
    F5_PTR_SET(c->next, DLChunk, F5_PTR_LOAD(F5_PTR_GET(g_dl_cur_patch_chunk_head_ptr, F5Ptr32), DLChunk));
    F5_PTR_STORE(F5_PTR_GET(g_dl_cur_patch_chunk_head_ptr, F5Ptr32), DLChunk, c);
    return (Gfx *)((u8 *)c + 8);
}

static __inline__ void free_chain(BlockNode *head) {
    if (head != NULL) {
        BlockNode *tail = head;
        while (F5_PTR_GET(tail->next, BlockNode) != NULL) {
            tail = F5_PTR_GET(tail->next, BlockNode);
        }
        F5_PTR_SET(tail->next, BlockNode, (BlockNode *)F5_PTR_GET(dl_arena_freelist_pp, DLChunk));
        if (F5_PTR_GET(dl_arena_freelist_pp, DLChunk) != NULL) {
            F5_PTR_SET(F5_PTR_GET(dl_arena_freelist_pp, DLChunk)->prev, DLChunk, (DLChunk *)tail);
        }
        F5_PTR_SET(dl_arena_freelist_pp, DLChunk, (DLChunk *)head);
        F5_PTR_SET(head->prev, BlockNode, NULL);
    }
}

void dl_inflight_batch_freelist_drain(void) {
    s32 i, j;

    for (i = 0; i < g_dl_uncache_slot_count; i++) {
        free_chain(F5_PTR_GET(g_dl_uncache_slots[i].dlHead, BlockNode));
        for (j = 0; j < 2; j++) {
            free_chain(F5_PTR_GET(g_dl_uncache_slots[i].vtxHeads[j], BlockNode));
            free_chain(F5_PTR_GET(g_dl_uncache_slots[i].colHeads[j], BlockNode));
        }
        free_chain(F5_PTR_GET(g_dl_uncache_slots[i].patchHead, BlockNode));
        free_chain(F5_PTR_GET(g_dl_uncache_slots[i].polyHead, BlockNode));
    }
    g_dl_uncache_slot_count = 0;
}

void dl_cached_obj_patch_buffers(CachedMeshObj *obj) {
    if ((obj->flags & 0x10) && (obj->flags & 0x60)) {
        DataBlockNode *p2;
        DataBlockNode *p1;
        DataBlockNode *pt;
        s32 i;

        obj->flags &= ~0x60;
        p2 = F5_PTR_GET(obj->vtxChunks[(obj->cacheFlags & 0x80000000U) == 0], DataBlockNode);
        pt = F5_PTR_GET(obj->patchHead, DataBlockNode);
        p1 = F5_PTR_GET(obj->colChunks[(obj->cacheFlags & 0x80000000U) == 0], DataBlockNode);
        while (F5_PTR_GET(p2->next, DataBlockNode) != NULL) {
            p2 = F5_PTR_GET(p2->next, DataBlockNode);
        }
        while (F5_PTR_GET(p1->next, DataBlockNode) != NULL) {
            p1 = F5_PTR_GET(p1->next, DataBlockNode);
        }
        while (F5_PTR_GET(pt->next, DataBlockNode) != NULL) {
            pt = F5_PTR_GET(pt->next, DataBlockNode);
        }
        i = 0;
        while (p2 != NULL || p1 != NULL) {
            u32 entry = pt->data[i++];
            u32 *cmd = F5_PTR(u32, (entry & 0xFFFFFF) | 0x80000000U);
            switch (entry >> 24) {
            case DL_PATCH_VTX:
                cmd[1] = (u32)p2->data;
                p2 = F5_PTR_GET(p2->prev, DataBlockNode);
                break;
            case DL_PATCH_COL:
                cmd[1] = (u32)p1->data;
                p1 = F5_PTR_GET(p1->prev, DataBlockNode);
                break;
            }
            if (i == 0x40) {
                pt = F5_PTR_GET(pt->prev, DataBlockNode);
                i = 0;
            }
        }
    }
}

static __inline__ GfxCmd *start_batch(GfxCmd *dl, s32 cacheFlags) {
    if (dl >= (GfxCmd *)F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }
    if (cacheFlags & 0x40000000) {
        if (g_dl_patch_batch.count >= 0x40) {
            F5_PTR_SET(g_dl_patch_batch.list, u32, dl_patch_chunk_alloc());
            g_dl_patch_batch.count = 0;
        }
        F5_PTR_GET(g_dl_patch_batch.list, u32)[g_dl_patch_batch.count++] = (u32)dl & 0xFFFFFF;
    }
    F5_PTR_SET(((VtxBatch *)&g_dl_vtx_batch)->dl, GfxCmd, dl);
    dl++;
    ((VtxBatch *)&g_dl_vtx_batch)->count = 0;
    ((VtxBatch *)&g_dl_vtx_batch)->bufAddr = F5_PTR_ADDR(dl_vtx_chunk_alloc());
    return dl;
}

GfxCmd *dl_vtx_batch_flush_and_open(GfxCmd *dlCur, s32 cacheFlags) {
    GfxCmd *dl = F5_PTR_GET(((VtxBatch *)&g_dl_vtx_batch)->dl, GfxCmd);
    u8 n = ((VtxBatch *)&g_dl_vtx_batch)->count;

    dl->w0 = ((((n << 10) | (((n * 8) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x04000000);
    vtx_cache_gen_w++;
    dl->w1 = ((VtxBatch *)&g_dl_vtx_batch)->bufAddr;
    if (vtx_cache_gen_w == 0) {
        vtx_cache_gen_w = 1;
    }
    return start_batch(dlCur, cacheFlags);
}

Gfx *dl_vertex_slot_hash_lookup(Gfx *dl, u32 *outOffs, u8 *outIdx, u8 count, u16 *vtxIds, s32 flags) {
    u8 cached[4];
    u8 miss = 0;
    u8 i;
    u8 *cp = cached;

    for (i = 0; i < count; i++) {
        u16 *vp = &vtxIds[i];
        u32 vid = *vp;
        u8 slot = g_dl_vtx_slot_hash_tbl[vid];
        if (dl_vertex_slot_hash_hash_entries[slot].stamp == vtx_cache_gen_w && dl_vertex_slot_hash_hash_entries[slot].idx == vid) {
            cp[i] = slot;
        } else {
            cp[i] = 0xFF;
            miss++;
        }
    }

    if (miss != 0) {
        if ((32 - ((GfxVtxBatch *)&g_dl_vtx_batch)->count) < miss) {
            dl = dl_vtx_batch_flush_and_open(dl, flags);
            for (i = 0; i < count; i++) {
                u16 *vp = &vtxIds[i];
                g_dl_vtx_slot_hash_tbl[*vp] = ((GfxVtxBatch *)&g_dl_vtx_batch)->count;
                dl_vertex_slot_hash_hash_entries[((GfxVtxBatch *)&g_dl_vtx_batch)->count].idx = *vp;
                dl_vertex_slot_hash_hash_entries[((GfxVtxBatch *)&g_dl_vtx_batch)->count].stamp = vtx_cache_gen_w;
                outOffs[i] = ((GfxVtxBatch *)&g_dl_vtx_batch)->bufAddr + ((GfxVtxBatch *)&g_dl_vtx_batch)->count * 8;
                outIdx[i] = ((GfxVtxBatch *)&g_dl_vtx_batch)->count;
                ((GfxVtxBatch *)&g_dl_vtx_batch)->count++;
            }
            return dl;
        } else {
            for (i = 0; i < count; i++) {
                if (cached[i] == 0xFF) {
                    u16 *vp = &vtxIds[i];
                    g_dl_vtx_slot_hash_tbl[*vp] = ((GfxVtxBatch *)&g_dl_vtx_batch)->count;
                    dl_vertex_slot_hash_hash_entries[((GfxVtxBatch *)&g_dl_vtx_batch)->count].idx = *vp;
                    dl_vertex_slot_hash_hash_entries[((GfxVtxBatch *)&g_dl_vtx_batch)->count].stamp = vtx_cache_gen_w;
                    outOffs[i] = ((GfxVtxBatch *)&g_dl_vtx_batch)->bufAddr + ((GfxVtxBatch *)&g_dl_vtx_batch)->count * 8;
                    outIdx[i] = ((GfxVtxBatch *)&g_dl_vtx_batch)->count;
                    ((GfxVtxBatch *)&g_dl_vtx_batch)->count++;
                } else {
                    outIdx[i] = cached[i];
                    outOffs[i] = ((GfxVtxBatch *)&g_dl_vtx_batch)->bufAddr + cached[i] * 8;
                }
            }
            return dl;
        }
    } else {
        for (i = 0; i < count; i++) {
            outIdx[i] = cached[i];
            outOffs[i] = ((GfxVtxBatch *)&g_dl_vtx_batch)->bufAddr + cached[i] * 8;
        }
    }
    return dl;
}

#define CHECK_DL(p) if ((p) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = dl_chunk_new(); }
#define CHECK_DL_CUR() if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w0 = 0xB5000000; F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w1 = 0; F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new()); }
#define EMIT_GFX_CUR(hi, lo) { Gfx *_g = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx); _g->w0 = (hi); _g->w1 = (lo); }
#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E) | ((a) & 1))
void dl_cmd_append(u8 clearColor, u8 clearDepth) {
    ClearRect defaultRect;
    ClearRectList defaultList;
    ClearRectList *list;
    ClearRect *r;
    u32 i;
    u8 cr = ((HalCtxClear *)&coldtbl_ptr)->clearR;
    u8 cg = ((HalCtxClear *)&coldtbl_ptr)->clearG;
    u8 cb = ((HalCtxClear *)&coldtbl_ptr)->clearB;

    EMIT_GFX_CUR(0xB900031D, 0x0F0A4000);
    EMIT_GFX_CUR(0xBA001402, 0x00300000);
    if (((HalCtxClear *)&coldtbl_ptr)->depthBuf != 0) {
        EMIT_GFX_CUR(0xFE000000, ((HalCtxClear *)&coldtbl_ptr)->depthBuf + 0x80000000U);
    }

    if (F5_PTR_GET(ushort_tbl_p, ClearRectList) == NULL) {
        defaultList.count = 1;
        F5_PTR_SET(defaultList.rects, ClearRect, &defaultRect);
        defaultRect.x0 = rec_edge_lo_a;
        defaultRect.y0 = rec_span_lo_b;
        defaultRect.x1 = rec_edge_hi_a;
        defaultRect.y1 = rec_span_hi_b;
        list = &defaultList;
    } else {
        list = F5_PTR_GET(ushort_tbl_p, ClearRectList);
    }

    r = F5_PTR_GET(list->rects, ClearRect);
    for (i = 0; i < list->count; i++) {
        u16 x0;
        u16 y0;
        u16 x1;
        u16 y1;

        x0 = rec_edge_lo_a;
        if (x0 < r[i].x0) {
            x0 = r[i].x0;
        }
        y0 = rec_span_lo_b;
        if (y0 < r[i].y0) {
            y0 = r[i].y0;
        }
        x1 = rec_edge_hi_a;
        if (r[i].x1 < x1) {
            x1 = r[i].x1;
        }
        y1 = rec_span_hi_b;
        if (r[i].y1 < y1) {
            y1 = r[i].y1;
        }

        if (clearDepth != 0) {
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0xE7000000, 0);
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0xFF100000 | ((((HalCtxClear *)&coldtbl_ptr)->width - 1) & 0xFFF), ((HalCtxClear *)&coldtbl_ptr)->depthBuf);
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0xF7000000, 0xFFFCFFFC);
            CHECK_DL_CUR();
            EMIT_GFX_CUR(
                     0xF6000000 | ((x1 & 0x3FF) << 14) | ((y1 & 0x3FF) << 2),
                     ((x0 & 0x3FF) << 14) | ((y0 & 0x3FF) << 2));
        }

        CHECK_DL_CUR();
        EMIT_GFX_CUR(0xE7000000, 0);
        F5_PTR_SET(g_dl_fb_patch_cmd_ptrs[g_dl_fb_patch_cmd_count++], Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));

        if (((HalCtxClear *)&coldtbl_ptr)->bpp >= 24) {
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0xFF180000 | ((((HalCtxClear *)&coldtbl_ptr)->width - 1) & 0xFFF), 0);
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0xF7000000,
                     (cr << 24) | (cg << 16) | (cb << 8) | 0xFF);
        } else {
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0xFF100000 | ((((HalCtxClear *)&coldtbl_ptr)->width - 1) & 0xFFF), 0);
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0xF7000000,
                     (GPACK_RGBA5551(cr, cg, cb, 1) << 16) | GPACK_RGBA5551(cr, cg, cb, 1));
        }

        if (clearColor != 0) {
            CHECK_DL_CUR();
            EMIT_GFX_CUR(
                     0xF6000000 | ((x1 & 0x3FF) << 14) | ((y1 & 0x3FF) << 2),
                     ((x0 & 0x3FF) << 14) | ((y0 & 0x3FF) << 2));
        }
    }
}

#define FILLRECT_HI(x, y) (0xF6000000U | (((x) & 0x3FF) << 14) | (((y) & 0x3FF) << 2))
#define FILLRECT_LO(x, y) ((((x) & 0x3FF) << 14) | (((y) & 0x3FF) << 2))
void frame_bucket_splicer(void) {
    u8 r = ((HalCtxScissor *)&coldtbl_ptr)->r;
    u8 g = ((HalCtxScissor *)&coldtbl_ptr)->g;
    u8 b = ((HalCtxScissor *)&coldtbl_ptr)->b;
    CHECK_DL_CUR();
    EMIT_GFX_CUR(0xE7000000, 0);
    CHECK_DL_CUR();
    EMIT_GFX_CUR(0xB900031D, 0x0F0A4000);
    CHECK_DL_CUR();
    EMIT_GFX_CUR(0xBA001402, 0x00300000);
    CHECK_DL_CUR();
    if (((HalCtxScissor *)&coldtbl_ptr)->depth >= 0x18) {
        EMIT_GFX_CUR(0xF7000000, (r << 24) | (g << 16) | (b << 8) | 0xFF);
    } else {
        u32 c = ((r << 8) & 0xF800) | ((g << 3) & 0x7C0) | ((b >> 2) & 0x3E);
        { u32 lo = ((c | 1) << 16) | 1; EMIT_GFX_CUR(0xF7000000, lo | c); }
    }
    if (((HalCtxScissor *)&coldtbl_ptr)->y0 != 0) {
        CHECK_DL_CUR();
        EMIT_GFX_CUR(FILLRECT_HI(((HalCtxScissor *)&coldtbl_ptr)->w, ((HalCtxScissor *)&coldtbl_ptr)->y0), FILLRECT_LO(0, 0));
    }
    if (((HalCtxScissor *)&coldtbl_ptr)->y1 < ((HalCtxScissor *)&coldtbl_ptr)->h) {
        CHECK_DL_CUR();
        EMIT_GFX_CUR(FILLRECT_HI(((HalCtxScissor *)&coldtbl_ptr)->w, ((HalCtxScissor *)&coldtbl_ptr)->h), FILLRECT_LO(0, ((HalCtxScissor *)&coldtbl_ptr)->y1));
    }
    if (((HalCtxScissor *)&coldtbl_ptr)->x0 != 0) {
        CHECK_DL_CUR();
        EMIT_GFX_CUR(FILLRECT_HI(((HalCtxScissor *)&coldtbl_ptr)->x0, ((HalCtxScissor *)&coldtbl_ptr)->y1), FILLRECT_LO(0, ((HalCtxScissor *)&coldtbl_ptr)->y0));
    }
    if (((HalCtxScissor *)&coldtbl_ptr)->x1 < ((HalCtxScissor *)&coldtbl_ptr)->w) {
        CHECK_DL_CUR();
        EMIT_GFX_CUR(FILLRECT_HI(((HalCtxScissor *)&coldtbl_ptr)->w, ((HalCtxScissor *)&coldtbl_ptr)->y1), FILLRECT_LO(((HalCtxScissor *)&coldtbl_ptr)->x1, ((HalCtxScissor *)&coldtbl_ptr)->y0));
    }
}

s32 ring_cursor_zeroer(void) {
    s32 i, j;
    rec_edge_lo_a = 0;
    rec_span_lo_b = 0;
    F5_PTR_SET(dl_cursor_snapshot, Gfx, NULL);
    rec_edge_hi_a = ((HalCtxFb *)&coldtbl_ptr)->w - 1;
    rec_span_hi_b = ((HalCtxFb *)&coldtbl_ptr)->h - 1;
    cblift_guarded_deref_host();
    dl_segment_count = 0;
    child_link_frame_count = 0;
    F5_PTR_SET(ring_write_cursor, FixedMtx, F5_PTR(FixedMtx, ((HalCtxFb *)&coldtbl_ptr)->mtxRingAddrs[((HalCtxFb *)&coldtbl_ptr)->ringBank]));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x40; j++) {
            F5_PTR_SET(g_dl_seg_buckets[i].split.trans[j], void, NULL);
        }
        for (j = 0; j < 0x20; j++) {
            F5_PTR_SET(g_dl_seg_buckets[i].split.ovl[j], void, NULL);
        }
    }
    g_dl_renderer_table_cursor = 0;
    stamp_index = 0;
    frame_seg_counter = 0;
    g_dl_cached_obj_patch_count = 0;
    g_dl_fb_patch_cmd_count = 0;
    g_dl_segment_stack_count = 0;
    if (((HalCtxFb *)&coldtbl_ptr)->clipRectEnabled != 0) {
        if (((HalCtxFb *)&coldtbl_ptr)->clipRectMode == 1) {
            if (((HalCtxFb *)&coldtbl_ptr)->clipRectCount < g_vi_frame_record_count) {
                g_coldtbl_clear_pass_en = 1;
                ((HalCtxFb *)&coldtbl_ptr)->clipRectCount++;
            } else {
                g_coldtbl_clear_pass_en = 0;
            }
        } else {
            g_coldtbl_clear_pass_en = 1;
        }
    }
    coldtbl_age_pump();
    return 1;
}

s32 dl_frame_consume(void) {
    s32 v;

    F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new());
    if (F5_PTR_GET(dl_cursor_snapshot, Gfx) != NULL) {
        F5_PTR_GET(dl_cursor_snapshot, Gfx)->w0 = 0x07000000;
        F5_PTR_GET(dl_cursor_snapshot, Gfx)->w1 = F5_PTR_ADDR(F5_PTR_GET(dl_write_cursor_ptr, Gfx)) - 8;
    } else {
        F5_PTR_SET(dl_cursor_snapshot_w, Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
        EMIT_GFX_CUR(0x06000000, (u32)k_dl_frame_init_subdl);
    }

    for (v = 0; v < frame_seg_counter; v++) {
        s32 i;
        s32 b;
        s32 s0 = dl_seg_record_table[v].solidStart;

        CHECK_DL_CUR();
        EMIT_GFX_CUR(0x06000000, F5_PTR_ADDR(F5_PTR_GET(g_dl_seg_records[s0].dl, Gfx)) - 8);
        s0++;

        for (i = dl_seg_record_table[v].hook1Start; i < dl_seg_record_table[v].hook1End; i++) {
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0x06000000, F5_PTR_ADDR(F5_PTR_GET(dl_renderer_table[i], Gfx)) - 8);
        }

        for (; s0 < dl_seg_record_table[v].solidEnd; s0++) {
            if (F5_PTR_GET(g_dl_seg_records[s0].mat, void) != NULL) {
                CHECK_DL_CUR();
                EMIT_GFX_CUR(0x01020040, F5_PTR_ADDR(F5_PTR_GET(g_dl_seg_records[s0].mat, void)));
            }
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0x06000000, F5_PTR_ADDR(F5_PTR_GET(g_dl_seg_records[s0].dl, Gfx)) - 8);
        }

        for (b = 0x3F; b >= 0; b--) {
            TransEntry *te = (TransEntry *)F5_PTR_GET(g_dl_seg_buckets[v].split.trans[b], void);
            while (te != NULL) {
                if (te->mat != 0) {
                    CHECK_DL_CUR();
                    EMIT_GFX_CUR(0x01020040, te->mat);
                }
                CHECK_DL_CUR();
                EMIT_GFX_CUR(0x06000000, te->dl - 8);
                te = F5_PTR_GET(te->next, TransEntry);
            }
        }

        for (i = dl_seg_record_table[v].hook2Start; i < dl_seg_record_table[v].hook2End; i++) {
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0x06000000, F5_PTR_ADDR(F5_PTR_GET(dl_renderer_table[i], Gfx)) - 8);
        }

        for (b = 0x1F; b >= 0; b--) {
            TransEntry *te = (TransEntry *)F5_PTR_GET(g_dl_seg_buckets[v].split.ovl[b], void);
            while (te != NULL) {
                CHECK_DL_CUR();
                EMIT_GFX_CUR(0x06000000, te->dl - 8);
                te = F5_PTR_GET(te->next, TransEntry);
            }
        }
    }

    CHECK_DL_CUR();
    F5_PTR_SET(dl_cursor_snapshot, Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
    F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
    return 1;
}

s32 dl_frame_seal(void) {
    dl_frame_consume();
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, F5_PTR_GET(dl_cursor_snapshot, Gfx));
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, prof_draw(F5_PTR_GET(dl_write_cursor_ptr, Gfx), g_vi_callback_elapsed_ticks, rec_span_hi_b - 0x2E, 0xFF, 0xFF, 0xFF));
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, prof_draw(F5_PTR_GET(dl_write_cursor_ptr, Gfx), g_vi_rsp_audio_elapsed_ticks, rec_span_hi_b - 0x26, 0xFF, 0, 0xFF));
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, debug_font_dl_flush(F5_PTR_GET(dl_write_cursor_ptr, Gfx)));
    CHECK_DL_CUR();
    {
        Gfx *g = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        g->w0 = 0xE9000000;
        g->w1 = 0;
    }
    CHECK_DL_CUR();
    {
        Gfx *g = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        g->w0 = 0xB8000000;
        g->w1 = 0;
    }
    return 1;
}

s32 sample_frame_time_ratios(TimingInfo *out) {
    u32 tA;
    u32 tB;
    u32 now;
    f32 frameStep;

    vi_mutex_acquire();
    now = osGetTime();
    if ((s32)g_vi_prev_timestamp.lastTime == -1) {
        out->sinceLastCallSec = 0.0f;
        out->framePrev = 0;
        out->frameCur = 0;
    } else {
        out->framePrev = ((HalCtxTiming *)&coldtbl_ptr)->frameCount - 1;
        out->frameCur = ((HalCtxTiming *)&coldtbl_ptr)->frameCount;
        out->sinceLastCallSec = (f32)(now - g_vi_prev_timestamp.lastTime) / (f32)g_os_clock_rate_box.clockRate;
    }

    vi_frame_timing_stats_get(&out->cpuTicks, &tA, &tB);
    g_vi_prev_timestamp.sumA += (out->frameDtSec = (f32)tA / (f32)g_os_clock_rate_box.clockRate);
    g_vi_prev_timestamp.sumB += (out->rdpTimeSec = (f32)tB / (f32)g_os_clock_rate_box.clockRate);
    g_vi_prev_timestamp.count += 1.0f;
    out->avgFrameDtSec = g_vi_prev_timestamp.sumA / g_vi_prev_timestamp.count;
    out->avgRdpTimeSec = g_vi_prev_timestamp.sumB / g_vi_prev_timestamp.count;
    out->viPeriodSec = vi_time_ratio_sample() / 1000.0f;
    g_vi_prev_timestamp.lastTime = now;

    if (((HalCtxTiming *)&coldtbl_ptr)->sealedFrameArmed != 0 && ((HalCtxTiming *)&coldtbl_ptr)->sealedFrameReady != 0) {
        if ((s32)g_vi_prev_timestamp.prevRetraceTime == -1) {
            frameStep = 0.0f;
        } else {
            f32 dt = (f32)(g_vi_retrace_timestamp - g_vi_prev_timestamp.prevRetraceTime) / (f32)g_os_clock_rate_box.clockRate;
            if ((vi_frame_record_table.defVal - vi_frame_record_table.limit) >= 2) {
                dt += (vi_time_ratio_sample() * 0.001f) * (f32)(vi_frame_record_table.defVal - vi_frame_record_table.limit);
            } else {
                dt += vi_time_ratio_sample() * 0.001f;
            }
            frameStep = dt;
        }
    } else {
        frameStep = (f32)g_vi_frame_delta_ticks / (f32)g_os_clock_rate_box.clockRate;
    }

    out->frameStepSec = frameStep;
    sync_release_pair_post_b();
    return 1;
}

void present_barrier_and_frame_record_drain(void) {
    u32 i;

    if (((StructC430 *)&coldtbl_ptr)->gfxTaskPending != 0) {
        osRecvMesg(&present_barrier_and_frame_record_drain_msgq, NULL, 1);
        ((StructC430 *)&coldtbl_ptr)->gfxTaskPending = 0;
        osYieldThread();
    }
    present_head_barrier();
    if (((StructC430 *)&coldtbl_ptr)->gfxTaskActive != 0) {
        osRecvMesg(&present_barrier_msgq, NULL, 1);
        ((StructC430 *)&coldtbl_ptr)->gfxTaskActive = 0;
        osYieldThread();
    }
    ((StructC430 *)&coldtbl_ptr)->taskWaitState = 0;
    frame_record_table_scan();
    do {
        dc0_lock_round();
        vi_mutex_acquire();
        for (i = 0; i < vi_frame_record_table.count; i++) {
            u8 st = vi_frame_record_table.status[i];
            if (st == 3) {
                break;
            }
            if (st == 4) {
                break;
            }
        }
        sync_release_pair_post_b();
    } while (i != vi_frame_record_table.count);
}

s32 frame_post_seal_gc(void) {
    u32 counters[4];
    s32 i;
    u8 hadRdp;

    g_dl_frame_cpu_ticks = prof_end();
    if (((HalCtxSync *)&coldtbl_ptr)->gfxTaskPending != 0) {
        osRecvMesg(&present_barrier_and_frame_record_drain_msgq, NULL, 1);
        vi_rsp_wait_yield();
    }
    present_head_barrier();
    dl_inflight_batch_freelist_drain();
    for (i = 0; i < g_dl_cached_obj_patch_count; i++) {
        dl_cached_obj_patch_buffers(F5_PTR_GET(g_dl_cached_obj_patch_ptrs[i], HalCachedObj));
    }

    hadRdp = ((HalCtxSync *)&coldtbl_ptr)->gfxTaskActive;
    if (F5_PTR_GET(g_dl_parity_chunk_heads[((HalCtxSync *)&coldtbl_ptr)->parity], DLChunk) != NULL) {
        u32 fb = F5_PTR_ADDR(vi_slot_claim_wait_value(1));
        if (fb != 0) {
            u8 field = vi_next_field_get();
            u32 seg;
            s32 j;
            for (j = 0; j < g_dl_fb_patch_cmd_count; j++) {
                F5_PTR_GET(g_dl_fb_patch_cmd_ptrs[j], Gfx)->w1 = fb;
            }
            seg = field ? 0x02000000 : 0x03000000;
            for (j = 0; j < g_dl_segment_stack_count; j++) {
                F5_PTR_GET(dl_segment_addr_stack[j], Gfx)->w1 &= 0xFCFFFFFF;
                F5_PTR_GET(dl_segment_addr_stack[j], Gfx)->w1 |= seg;
            }
            osWritebackDCacheAll();
            vi_latch_cfg_entries.ucode_boot = (u32)gspF5Rogue_ucode_start;
            vi_latch_cfg_entries.ucode_boot_size = (u32)asys_Sample - (u32)gspF5Rogue_ucode_start;
            vi_latch_cfg_entries.data_size = 0;
            vi_latch_cfg_entries.data_ptr = F5_PTR_ADDR(F5_PTR_GET(dl_cursor_snapshot_w, Gfx)) - 8;
            vi_latch_cfg_entries.ucode = g_vi_rsp_ucode_ptr;
            vi_latch_cfg_entries.ucode_data = g_vi_rsp_ucode_data_ptr;
            ((HalCtxSync *)&coldtbl_ptr)->gfxTaskPending = 1;
            ((HalCtxSync *)&coldtbl_ptr)->gfxTaskActive = 1;
            g_dl_gfx_task_msg.kind = 1;
            F5_PTR_SET(g_dl_gfx_task_msg.ptr, void, &vi_latch_cfg_entries);
            osSendMesg(&ai_done_response_ring, &g_dl_gfx_task_msg, 0);
            if (hadRdp != 0) {
                osRecvMesg(&present_barrier_msgq, NULL, 1);
                vi_rdp_wait_yield();
            }
            osDpGetCounters(counters);
            g_rdp_perf_tmem_ticks = (u32)((f64)(f32)counters[1] * 0.77034);
            g_rdp_perf_pipe_ticks = (u32)((f64)(f32)counters[2] * 0.77034) - g_rdp_perf_tmem_ticks;
            g_rdp_perf_cmd_ticks = (u32)((f64)(f32)counters[3] * 0.77034);
            osDpSetStatus(0x1C0);
            frame_record_table_scan();
            if (g_vi_prev_timestamp.prevRetraceTime == -1) {
                g_vi_prev_timestamp.retraceDeltaTicks = 0;
            } else {
                g_vi_prev_timestamp.retraceDeltaTicks = g_vi_retrace_timestamp - g_vi_prev_timestamp.prevRetraceTime;
            }
            g_vi_frame_start_timestamp = g_vi_retrace_timestamp;
        } else {
            if (hadRdp != 0) {
                osRecvMesg(&present_barrier_msgq, NULL, 1);
                vi_rdp_wait_yield();
            }
            osDpGetCounters(counters);
            g_rdp_perf_tmem_ticks = (u32)((f64)(f32)counters[1] * 0.77034);
            g_rdp_perf_pipe_ticks = (u32)((f64)(f32)counters[2] * 0.77034) - g_rdp_perf_tmem_ticks;
            g_rdp_perf_cmd_ticks = (u32)((f64)(f32)counters[3] * 0.77034);
            frame_record_table_scan();
            vi_sealed_frame_arm();
        }
    } else {
        ((HalCtxSync *)&coldtbl_ptr)->gfxTaskActive = 0;
        ((HalCtxSync *)&coldtbl_ptr)->gfxTaskPending = 0;
        frame_record_table_scan();
    }

    while (gsys_IsQuitRequested() != 0) {
    }
    ((HalCtxSync *)&coldtbl_ptr)->frameCount++;
    ((HalCtxSync *)&coldtbl_ptr)->parity ^= 1;
    dl_vertex_slot_hash_hash_entries[g_dl_vtx_hash_gc_cursor++].stamp = 0;
    if (g_dl_vtx_hash_gc_cursor == 0x20) {
        g_dl_vtx_hash_gc_cursor = 0;
    }
    prof_start();
    return 1;
}

static __inline__ GfxCmd *start_batch_u19(GfxCmd *dl, s32 cacheFlags) {
    if (dl >= (GfxCmd *)F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }
    if (cacheFlags & 0x40000000) {
        if (g_dl_patch_batch.count >= 0x40) {
            F5_PTR_SET(g_dl_patch_batch.list, u32, dl_patch_chunk_alloc());
            g_dl_patch_batch.count = 0;
        }
        F5_PTR_GET(g_dl_patch_batch.list, u32)[g_dl_patch_batch.count++] = ((u32)dl & 0xFFFFFF) | 0x01000000;
    }
    F5_PTR_SET(((BatchC028 *)&g_dl_col_batch)->dl, GfxCmd, dl);
    dl++;
    ((BatchC028 *)&g_dl_col_batch)->count = 0;
    ((BatchC028 *)&g_dl_col_batch)->bufAddr = F5_PTR_ADDR(dl_col_chunk_alloc());
    return dl;
}

GfxCmd *dl_col_batch_flush_and_open(GfxCmd *dlCur, s32 cacheFlags) {
    GfxCmd *dl = F5_PTR_GET(((BatchC028 *)&g_dl_col_batch)->dl, GfxCmd);

    dl->w0 = (((((((BatchC028 *)&g_dl_col_batch)->count * 4) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x02000000;
    dl->w1 = ((BatchC028 *)&g_dl_col_batch)->bufAddr;
    return start_batch_u19(dlCur, cacheFlags);
}

static inline Gfx *alloc_colors(Gfx *dl, u8 *colIdx, u32 **pColPtr, u8 count, u32 objFlags) {
    u8 base;

    if (((ColorBuf *)&g_dl_col_batch)->count + count > 64) {
        dl = dl_col_batch_flush_and_open(dl, objFlags);
    }
    base = ((ColorBuf *)&g_dl_col_batch)->count * 4;
    colIdx[1] = base;
    if (count == 1) {
        colIdx[0] = base;
        colIdx[3] = base;
        colIdx[2] = base;
    } else {
        colIdx[2] = base + 4;
        colIdx[3] = base + 8;
        if (count == 3) {
            colIdx[0] = base;
        } else {
            colIdx[0] = base + 12;
        }
    }
    *pColPtr = &F5_PTR_GET(((ColorBuf *)&g_dl_col_batch)->buf, u32)[((ColorBuf *)&g_dl_col_batch)->count];
    ((ColorBuf *)&g_dl_col_batch)->count += count;
    return dl;
}

u32 dl_mesh_prim_emit(PolyHdr *poly, MeshObj *obj, u32 prevFlags, void *lightArg) {
    F5_PTR_CELL(VtxPos) vtxPtrs[4];
    u8 vtxIdx[4];
    u32 colIdx;
    u32 *colPtr;
    Gfx *dl;
    u32 flags;
    u32 offsets;
    u16 *vtxIds;
    u32 *colors;
    s32 nGfx;
    s32 i;
    s32 n;

    if (obj->cacheFlags & 0x40000000) {
        if (g_dl_poly_batch.count >= 64) {
            F5_PTR_SET(g_dl_poly_batch.list, F5Ptr32, dl_poly_chunk_alloc());
            g_dl_poly_batch.count = 0;
        }
        F5_PTR_SET(F5_PTR_GET(g_dl_poly_batch.list, F5_PTR_CELL(void))[g_dl_poly_batch.count++], void, poly);
    }

    dl = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    offsets = poly->offsets;
    flags = poly->flags;
    vtxIds = (u16 *)((u8 *)poly + ((offsets >> 16) & 0xFC));
    colors = (u32 *)((u8 *)poly + ((offsets >> 10) & 0xFC));

    if ((prevFlags ^ flags) & 0x80) {
        CHECK_DL(dl);
        if (flags & 0x80) {
            Gfx *g = dl++;
            g->w0 = 0xB6000000;
            g->w1 = 0x2000;
        } else {
            Gfx *g = dl++;
            g->w0 = 0xB7000000;
            g->w1 = 0x2000;
        }
    }

    if ((flags & 2) && !(obj->flags & 0x10000) && g_coldtbl_tex_state_alt_flag != 0) {
        Gfx *g;
        CHECK_DL(dl);
        g = dl++;
        g->w0 = 0xFA008000;
        g->w1 = ((u8 *)colors)[3];
    }

    dl = alloc_colors(dl_vertex_slot_hash_lookup(dl, vtxPtrs, vtxIdx, (flags & 8) ? 4 : 3, vtxIds, obj->cacheFlags),
                      (u8 *)&colIdx, &colPtr,
                      (flags & 0x30) ? ((flags & 8) ? 4 : 3) : 1,
                      obj->cacheFlags);

    if (obj->flags & 1) {
        Vec3f *src = (Vec3f *)F5_PTR_GET(obj->verts, void);
        n = (flags & 8) ? 4 : 3;
        for (i = 0; i < n; i++) {
            Vec3f *v = &src[vtxIds[i]];
            F5_PTR_GET(vtxPtrs[i], VtxPos)->x = (s16)(s32)(v->x * 256.0f);
            F5_PTR_GET(vtxPtrs[i], VtxPos)->y = (s16)(s32)(v->y * 256.0f);
            F5_PTR_GET(vtxPtrs[i], VtxPos)->z = (s16)(s32)(v->z * 256.0f);
        }
    } else {
        Vtx8 *src = (Vtx8 *)F5_PTR_GET(obj->verts, void);
        *(Vtx8 *)F5_PTR_GET(vtxPtrs[0], VtxPos) = src[vtxIds[0]];
        *(Vtx8 *)F5_PTR_GET(vtxPtrs[1], VtxPos) = src[vtxIds[1]];
        *(Vtx8 *)F5_PTR_GET(vtxPtrs[2], VtxPos) = src[vtxIds[2]];
        if (flags & 8) {
            *(Vtx8 *)F5_PTR_GET(vtxPtrs[3], VtxPos) = src[vtxIds[3]];
        }
    }

    nGfx = 2;
    if (flags & 4) {
        nGfx = 4;
    }
    if (dl + nGfx > F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }

    dl[1].w0 = colIdx;
    dl[0].w1 = (vtxIdx[0] * 0x50000) | (vtxIdx[1] * 0x500) | (vtxIdx[2] * 5);
    if (flags & 8) {
        dl[0].w0 = 0xB4000004;
        dl[0].w1 |= (vtxIdx[3] * 5) << 24;
    } else {
        dl[0].w0 = 0xBF000000;
        dl[0].w1 |= (vtxIdx[0] * 5) << 24;
    }

    if (flags & 4) {
        Vec2s *dst = (Vec2s *)&dl[2];
        u8 *uvSrc;
        dl[0].w0 |= 2;
        uvSrc = (u8 *)poly + ((poly->offsets & 0x3F) * 4);
        if (poly->matAndFlags & 1) {
            Vec2f *src = (Vec2f *)uvSrc;
            n = (flags & 8) ? 4 : 3;
            for (i = 0; i < n; i++) {
                dst[i].u = (s16)(s32)(src[i].u * 4096.0f);
                dst[i].v = (s16)(s32)(src[i].v * 4096.0f);
            }
        } else {
            u32 *src = (u32 *)uvSrc;
            dl[2].w0 = src[0];
            dl[2].w1 = src[1];
            dl[3].w0 = src[2];
            if (flags & 8) {
                dl[3].w1 = src[3];
            }
        }
    }

    dl += nGfx;

    if ((flags & 0x40) && !(obj->flags & 0x100000)) {
        hal_ShadePolyVertsAsm(colPtr, vtxIds, colors, (u8 *)poly + ((poly->offsets & 0xFC0) >> 4),
                      flags,
                      (F5_PTR_GET(g_dl_mat_props_table, u8) != NULL) ? (void *)(F5_PTR_GET(g_dl_mat_props_table, u8) + (poly->matAndFlags >> 16) * 0x10) : (void *)k_dl_default_mat_color,
                      lightArg, obj);
    } else {
        u32 *cp = colPtr;
        cp[0] = colors[0];
        if (flags & 0x10) {
            cp[1] = colors[1];
            cp[2] = colors[2];
            if (flags & 8) {
                cp[3] = colors[3];
            }
        } else if (flags & 0x20) {
            cp[1] = colors[0];
            cp[2] = colors[0];
            if (flags & 8) {
                cp[3] = colors[0];
            }
        }
    }

    F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl);
    return flags;
}

void dl_cached_prim_update(Prim *prim, u32 *colDst, u32 *colSrc, Vec3s *vtxDst, Vec3s *vtxSrc, void *lightArg, MeshVertObj *obj, u8 mask, u8 count) {
    u32 offsets = prim->offsets;
    s32 i;
    u32 pflags = prim->flags;
    u16 *indices = (u16 *)((u8 *)prim + ((offsets >> 16) & 0xFC));
    u32 *primCols = (u32 *)((u8 *)prim + ((offsets >> 10) & 0xFC));
    u32 oflags = obj->flags;

    if (oflags & 0x40) {
        s32 n = (pflags & 8) ? 4 : 3;
        s32 bit;
        if (oflags & 1) {
            Vec3f *fv = (Vec3f *)F5_PTR_GET(obj->verts, void);
            s32 j = 0;
            bit = 1;
            for (i = 0; i < n; i++, bit <<= 1) {
                if (mask & bit) {
                    Vec3f *p = &fv[indices[i]];
                    vtxDst[j].x = (s16)(s32)(p->x * 256.0f);
                    vtxDst[j].y = (s16)(s32)(p->y * 256.0f);
                    vtxDst[j].z = (s16)(s32)(p->z * 256.0f);
                    j++;
                }
            }
        } else {
            Vec3s *sv = (Vec3s *)F5_PTR_GET(obj->verts, void);
            s32 j = 0;
            bit = 1;
            for (i = 0; i < n; i++, bit <<= 1) {
                if (mask & bit) {
                    vtxDst[j++] = sv[indices[i]];
                }
            }
        }
    } else if (vtxSrc != NULL) {
        for (i = 0; i < count; i++) {
            vtxDst[i] = vtxSrc[i];
        }
    }

    if (obj->flags & 0x20) {
        if ((pflags & 0x40) && !(obj->flags & 0x100000)) {
            hal_ShadePolyVertsAsm(colDst, indices, primCols, (u8 *)prim + ((prim->offsets & 0xFC0) >> 4), pflags, (F5_PTR_GET(g_dl_mat_props_table, u8) != NULL) ? (void *)(F5_PTR_GET(g_dl_mat_props_table, u8) + prim->matIdx * 0x10) : (void *)k_dl_default_mat_color, lightArg, obj);
            return;
        }
        colDst[0] = primCols[0];
        if (pflags & 0x10) {
            colDst[1] = primCols[1];
            colDst[2] = primCols[2];
            if (pflags & 8) {
                colDst[3] = primCols[3];
            }
        } else if (pflags & 0x20) {
            colDst[1] = primCols[0];
            colDst[2] = primCols[0];
            if (pflags & 8) {
                colDst[3] = primCols[0];
            }
        }
    } else if (colSrc != NULL) {
        if (pflags & 0x30) {
            i = (pflags & 8) ? 3 : 2;
        } else {
            i = 0;
        }
        for (; i >= 0; i--) {
            colDst[i] = colSrc[i];
        }
    }
}

void light_Transform(Light *light, void *invMtx) {
    f32 radVec[3];
    f32 xformRad[3];
    switch (light->type) {
    case HALLIGHT_DIRECTIONAL:
        hal_MtxRotateVector(invMtx, light->dir, light->xform_dir);
        hal_VecNormalize(light->xform_dir);
        return;
    case HALLIGHT_POINT:
        hal_MtxTransformPoint(invMtx, light->pos, light->xform_pos);
        if (light->radius != 0.0f) {
            radVec[0] = light->radius;
            radVec[2] = 0.0f;
            radVec[1] = 0.0f;
            hal_MtxRotateVector(invMtx, radVec, xformRad);
            light->xform_radius = vec3_length(xformRad);
        }
        return;
    case HALLIGHT_SPOT:
        hal_MtxTransformPoint(invMtx, light->pos, light->xform_pos);
        hal_MtxRotateVector(invMtx, light->dir, light->xform_dir);
        hal_VecNormalize(light->xform_dir);
        if (light->radius != 0.0f) {
            radVec[0] = light->radius;
            radVec[2] = 0.0f;
            radVec[1] = 0.0f;
            hal_MtxRotateVector(invMtx, radVec, xformRad);
            light->xform_radius = vec3_length(xformRad);
        }
        light->cos_half_cone = __cosf(light->cone_angle * 0.017453292f * 0.5f);
        break;
    }
}

#define EMIT(p, a, b) do { Gfx *_g = (p)++; _g->w0 = (a); _g->w1 = (b); } while (0)
Gfx *rsp_render_state_block_build(Gfx *dl, u32 flags, u8 *outBlend, u8 *outTexState) {
    u32 mode;
    u32 setGeo;
    u32 clrGeo;
    u32 v;

    { Gfx *_g = dl++; _g->w0 = 0xE7000000; _g->w1 = 0; }

    if (flags & 0x200000) {
        mode = 0;
        setGeo = 0x1000;
        clrGeo = 0;
    } else {
        mode = 0x80000;
        setGeo = 0;
        clrGeo = 0x1000;
    }

    if (!(flags & 0x8000)) {
        mode |= 0x2000;
    }

    if (flags & 0x80000) {
        { Gfx *g1 = dl++; u32 c = 0xB9000201; Gfx *g2 = dl++; g1->w0 = c; g1->w1 = 4; g2->w0 = 0xEE000000; g2->w1 = (u32)g_dl_prim_depth_word << 16; }
        clrGeo |= 1;
    } else {
        { Gfx *_g = dl; dl++; _g->w0 = 0xB9000201; _g->w1 = 0; setGeo |= 1; }
    }

    v = flags & 0x01C00000;
    if (v != 0) {
        mode |= render_state_operand_sel_tbl_a[(v >> 22) - 1];
    } else {
        mode |= render_state_cmd_operand_a;
    }

    v = flags & 0x0E000000;
    if (v != 0) {
        mode |= render_state_operand_sel_tbl_b[(v >> 25) - 1];
    } else {
        mode |= render_state_cmd_operand_b;
    }

    if (!(flags & 0x10000) && g_coldtbl_tex_state_alt_flag != 0) {
        setGeo |= 0x10000;
        tex_state_id_edc = 0x82;
    } else {
        clrGeo |= 0x10000;
        tex_state_id_edc = 1;
    }

    if (setGeo != 0) {
        EMIT(dl, 0xB7000000, setGeo);
    }
    if (clrGeo != 0) {
        EMIT(dl, 0xB6000000, clrGeo);
    }

    dl[0].w0 = 0xBE000000;
    dl[0].w1 = mode;
    dl[1].w0 = 0xFFF7CF0F;
    dl[1].w1 = 0;
    dl += 2;

    if ((flags & 0x30000000) != 0) {
        switch (flags & 0x30000000) {
            case HALOBJ_AA_FULL:
                g_coldtbl_aa_mode_cur = 1;
                break;
            case HALOBJ_AA_ALT:
                g_coldtbl_aa_mode_cur = 2;
                break;
            case HALOBJ_AA_OFF:
                g_coldtbl_aa_mode_cur = 0;
                break;
        }
    } else {
        ((HalState *)&coldtbl_ptr)->aaModeSaved = ((HalState *)&coldtbl_ptr)->aaMode;
    }

    *outTexState = 0x7F;
    *outBlend = 0xFF;
    return dl;
}

void bucket_dl_emit(u16 matId, s32 objFlags, s32 modeFlags, u8 *curTexState, u8 *curBlend) {
#ifdef PC_PORT
    /* PC_PORT: Guard against out-of-range / 0xFFFF material indices before
     * indexing texmat_table[matId]; fall through to untextured branch if OOB. */
    if (matId >= g_dl_mat_slot_capacity) {
        pc_audit_note_oob_material("bucket_dl_emit", matId, g_dl_mat_slot_capacity);
        modeFlags |= 8;
    }
    if (!(modeFlags & 8) && (F5_PTR_GET(texmat_table, MatSlot)[matId].flags & 1)) {
#else
    if ((F5_PTR_GET(texmat_table, MatSlot)[matId].flags & 1) && !(modeFlags & 8)) {
#endif
        CHECK_DL_CUR();
        EMIT_GFX_CUR(0xE7000000, 0);
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_instance_material_state_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), F5_PTR_GET(texmat_table, MatSlot)[matId].idx, modeFlags));
        if (*curTexState != tex_state_id_edc || *curBlend != dl_tex_blend_mode) {
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_othermode_cond_write(F5_PTR_GET(dl_write_cursor_ptr, Gfx), objFlags, modeFlags));
            *curTexState = tex_state_id_edc;
            *curBlend = dl_tex_blend_mode;
        }
    } else {
        CHECK_DL_CUR();
        dl_tex_blend_mode = 0;
        EMIT_GFX_CUR(0xE7000000, 0);
        if (*curTexState != tex_state_id_edc || *curBlend != dl_tex_blend_mode) {
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0xB9000002, 0);
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_othermode_cond_write(F5_PTR_GET(dl_write_cursor_ptr, Gfx), objFlags, modeFlags));
            *curTexState = tex_state_id_edc;
            *curBlend = dl_tex_blend_mode;
        }
        CHECK_DL_CUR();
        EMIT_GFX_CUR(0xFCFFFFFF, 0xFFFE793C);
        CHECK_DL_CUR();
        EMIT_GFX_CUR(0xBB000000, 0);
    }
}

void material_stamp_pair_emit(u16 matId, s32 objFlags, s32 modeFlags, u8 *curTexState) {
    modeFlags |= 1;
#ifdef PC_PORT
    /* PC_PORT: Guard against out-of-range / 0xFFFF material indices before
     * indexing texmat_table[matId]; fall through to untextured branch if OOB. */
    if (matId >= g_dl_mat_slot_capacity) {
        pc_audit_note_oob_material("material_stamp_pair_emit", matId, g_dl_mat_slot_capacity);
        modeFlags |= 8;
    }
    if (!(modeFlags & 8) && (F5_PTR_GET(texmat_table, MatSlot)[matId].flags & 1)) {
#else
    if ((F5_PTR_GET(texmat_table, MatSlot)[matId].flags & 1) && !(modeFlags & 8)) {
#endif
        CHECK_DL_CUR();
        EMIT_GFX_CUR(0xE7000000, 0);
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_instance_material_state_emit(F5_PTR_GET(dl_write_cursor_ptr, Gfx), F5_PTR_GET(texmat_table, MatSlot)[matId].idx, modeFlags));
        if (*curTexState != tex_state_id_edc) {
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_othermode_state_write(F5_PTR_GET(dl_write_cursor_ptr, Gfx), objFlags, modeFlags));
            *curTexState = tex_state_id_edc;
        }
    } else {
        if (!(tex_state_id_edc & 0x80)) {
            tex_state_id_edc = 1;
        }
        CHECK_DL_CUR();
        EMIT_GFX_CUR(0xB9000002, 0);
        if (*curTexState != tex_state_id_edc) {
            CHECK_DL_CUR();
            EMIT_GFX_CUR(0xE7000000, 0);
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_othermode_state_write(F5_PTR_GET(dl_write_cursor_ptr, Gfx), objFlags, modeFlags));
            *curTexState = tex_state_id_edc;
        }
        CHECK_DL_CUR();
        if (!(objFlags & 0x10000) && g_coldtbl_tex_state_alt_flag != 0) {
            EMIT_GFX_CUR(0xFCFFFFFF, 0xFFFE7638);
        } else {
            EMIT_GFX_CUR(0xFCFFFFFF, 0xFFFE793C);
        }
        CHECK_DL_CUR();
        EMIT_GFX_CUR(0xBB000000, 0);
    }
}

s32 *stamp_tag_sweep(void) {
    u32 i;

    g_dl_stamp_gen_tag++;
    if (g_dl_stamp_gen_tag == 0) {
        g_dl_stamp_gen_tag = 1;
    }
    for (i = 0; i < ((HalCtxBucketClear *)&coldtbl_ptr)->texBucketClearCount; i++) {
        F5_PTR_GET(((TexBucketTags *)&g_dl_tex_sort_buckets)->stamps, u8)[stamp_tag_cursor_a++] = 0;
        if (stamp_tag_cursor_a == ((HalCtxBucketClear *)&coldtbl_ptr)->numTexBuckets) {
            stamp_tag_cursor_a = 0;
        }
        ((DepthBucketTags *)&g_dl_depth_sort_buckets)->buf[stamp_tag_cursor_b++] = 0;
        if (stamp_tag_cursor_b == 0x400) {
            stamp_tag_cursor_b = 0;
        }
    }
    return &g_dl_stamp_sort_pool;
}

void stamp_bucket_writer(MeshGroupObj *obj, Mat34 *mat, void *viewToModel, u8 *outHasSolid, u8 *outHasTrans) {
    s32 i;
    NodeLink *n;
    SortEntry *pool;
    Group20 *g;

    for (i = 31; i >= 0; i--) {
        g_dl_light_slot_flags[i] = 0;
    }
    for (n = F5_PTR_GET(obj->list10, NodeLink); n != NULL; n = F5_PTR_GET(n->next, NodeLink)) {
        light_Transform(n, viewToModel);
    }

    pool = stamp_tag_sweep();
    *outHasSolid = 0;
    *outHasTrans = 0;

    for (g = F5_PTR_GET(obj->groups, Group20); g != NULL; g = F5_PTR_GET(g->next, Group20)) {
        PrimRef *p = F5_PTR_GET(g->prims, void);
        u32 j;
        for (j = 0; j < g->count; j++) {
            if (!(p->flags & 0x100)) {
                SortEntry *e;
                if (p->flags & 2) {
                    u16 vIdx;
                    s32 z;
                    *outHasTrans = 1;
                    vIdx = *F5_PTR(u16, (p->u.off & 0xFC) + F5_PTR_ADDR(p));
                    if (obj->flags & 1) {
                        Vec3f *v = F5_PTR(Vec3f, (vIdx * 0xC) + F5_PTR_ADDR(F5_PTR_GET(obj->verts, void)));
                        z = (s32)(mat->m[2][0] * v->x + mat->m[2][1] * v->y + mat->m[2][2] * v->z + mat->tz);
                    } else {
                        f32 pos[3];
                        pos[0] = (f32)F5_PTR(Vec3s, (vIdx * 8) + F5_PTR_ADDR(F5_PTR_GET(obj->verts, void)))->x * 0.00390625f;
                        pos[1] = (f32)F5_PTR(Vec3s, (vIdx * 8) + F5_PTR_ADDR(F5_PTR_GET(obj->verts, void)))->y * 0.00390625f;
                        pos[2] = (f32)F5_PTR(Vec3s, (vIdx * 8) + F5_PTR_ADDR(F5_PTR_GET(obj->verts, void)))->z * 0.00390625f;
                        z = (s32)(mat->m[2][0] * pos[0] + mat->m[2][1] * pos[1] + mat->m[2][2] * pos[2] + mat->tz);
                    }
                    i = (s32)(((f32)z * 256.0f) * 0.015625f);
                    i = (i < 0) ? 0 : ((i >= 0x200) ? 0x1FF : i);
                    if ((p->flags & 0x10) || (p->flags & 0x60) == 0x60) {
                        i |= 0x200;
                    }
                    e = pool++;
                    F5_PTR_SET(e->item, void, p);
                    if (g_dl_depth_sort_buckets.stamps[i] == g_dl_stamp_gen_tag) {
                        F5_PTR_SET(e->next, SortEntry, F5_PTR_GET(g_dl_depth_sort_buckets.heads[i], SortEntry));
                    } else {
                        F5_PTR_SET(e->next, SortEntry, NULL);
                        g_dl_depth_sort_buckets.stamps[i] = g_dl_stamp_gen_tag;
                    }
                    F5_PTR_SET(g_dl_depth_sort_buckets.heads[i], SortEntry, e);
                } else {
                    MatSlotTex *ms;
                    *outHasSolid = 1;
                    i = p->matIdx;
                    ms = F5_PTR(MatSlotTex, (i * 4) + F5_PTR_ADDR(F5_PTR_GET(texmat_table, MatSlot)));
                    if ((ms->flags & 1) && (p->flags & 4)) {
                        i = (ms->texIdx + 1) * 2;
                    } else {
                        i = 0;
                    }
                    if ((p->flags & 0x10) || (p->flags & 0x60) == 0x60) {
                        i |= 1;
                    }
                    e = pool++;
                    F5_PTR_SET(e->item, void, p);
                    if (F5_PTR_GET(g_dl_tex_sort_buckets.stamps, u8)[i] == g_dl_stamp_gen_tag) {
                        F5_PTR_SET(e->next, SortEntry, F5_PTR_GET(F5_PTR_GET(g_dl_tex_sort_buckets.heads, F5_PTR_CELL(SortEntry))[i], SortEntry));
                    } else {
                        F5_PTR_SET(e->next, SortEntry, NULL);
                        F5_PTR_GET(g_dl_tex_sort_buckets.stamps, u8)[i] = g_dl_stamp_gen_tag;
                    }
                    F5_PTR_SET(F5_PTR_GET(g_dl_tex_sort_buckets.heads, F5_PTR_CELL(SortEntry))[i], SortEntry, e);
                }
            }
            p = (PrimRef *)((u8 *)p + (p->u.b.strideWords & 0x3F) * 4);
        }
    }
}

s32 dl_vtx_cache_miss_mask(PrimHdr *prim, u8 *mask, u8 cachePos) {
    unsigned int _hti0;
    u8 nVerts = (prim->flags & 8) ? 4 : 3;
    u16 *indices = (u16 *)((u8 *)prim + (prim->off & 0xFC));
    u8 slots[4];
    u8 *sp_arr = slots;
    u8 misses = 0;
    s16 m;
    u8 i;
    u8 j;

    for (i = 0; i < nVerts; i++) {
        u16 *vp = &indices[i];
        s32 v = *vp;
        u8 s = g_dl_vtx_slot_hash_tbl[v];
        if (dl_vertex_slot_hash_hash_entries[s].stamp == vtx_cache_gen_w && dl_vertex_slot_hash_hash_entries[s].idx == v) {
            sp_arr[i] = s;
        } else {
            sp_arr[i] = 0xFF;
            misses++;
        }
    }

    _hti0 = misses;
    m = _hti0;
    if (misses == 0) {
        return 0;
    }

    if (cachePos + misses > 32) {
        vtx_cache_gen_w++;
        if (vtx_cache_gen_w == 0) {
            vtx_cache_gen_w = 1;
        }
        for (j = 0; j < nVerts; j++) {
            u16 *vp = &indices[j];
            g_dl_vtx_slot_hash_tbl[*vp] = j;
            dl_vertex_slot_hash_hash_entries[j].idx = *vp;
            dl_vertex_slot_hash_hash_entries[j].stamp = vtx_cache_gen_w;
        }
        *mask = 0xF;
        return nVerts;
    } else {
        u32 bit;
        *mask = 0;
        for (j = 0, bit = 1; j < nVerts; j++) {
            if (slots[j] == 0xFF) {
                u16 *vp = &indices[j];
                g_dl_vtx_slot_hash_tbl[*vp] = cachePos;
                dl_vertex_slot_hash_hash_entries[cachePos].idx = *vp;
                dl_vertex_slot_hash_hash_entries[cachePos++].stamp = vtx_cache_gen_w;
                *mask |= bit;
            }
            bit <<= 1;
        }
        return m;
    }
}

u8 dl_cached_mesh_update(void *modelView, void *viewToModel, MeshChunkObj *obj, void *lightArg) {
    u8 mask;
    PolyBlock *blk;
    u8 *colBuf;
    u8 *vtxBuf;
    BufChunk *curVtx;
    BufChunk *curCol;
    u16 colIdx;
    u16 vtxIdx;
    u16 nColors;
    u8 nVerts;
    u32 i;
    NodeLink *node;
    u8 bank;

    obj->lastFrame = commit_generation_counter;
    for (i = 0; i < 32; i++) {
        g_dl_light_slot_flags[i] = 0;
    }

    for (node = F5_PTR_GET(obj->nodes, NodeLink); node != NULL; node = F5_PTR_GET(node->next, NodeLink)) {
        light_Transform(node, viewToModel);
    }

    bank = obj->cacheFlags >> 31;
    blk = F5_PTR_GET(obj->blocks, PolyBlock);
    obj->cacheFlags ^= 0x80000000;
    if (blk != NULL) {
        while (F5_PTR_GET(blk->prev, PolyBlock) != NULL) {
            blk = F5_PTR_GET(blk->prev, PolyBlock);
        }
        if (F5_PTR_GET(obj->vtxChunks[bank], BufChunk) != NULL) {
            u8 f8;
            u8 f7;

            if (obj->flags & 0x40) {
                curVtx = F5_PTR_GET(obj->vtxChunks[bank], BufChunk);
                while (F5_PTR_GET(curVtx->prev, BufChunk) != NULL) {
                    curVtx = F5_PTR_GET(curVtx->prev, BufChunk);
                }
            }
            if (obj->flags & 0x20) {
                curCol = F5_PTR_GET(obj->colChunks[bank], BufChunk);
                while (F5_PTR_GET(curCol->prev, BufChunk) != NULL) {
                    curCol = F5_PTR_GET(curCol->prev, BufChunk);
                }
            }
            colIdx = 0;
            vtxIdx = 0;
            f8 = (obj->flags >> 8) & 1;
            f7 = (obj->flags >> 7) & 1;
            while (blk != NULL) {
                F5_PTR_CELL(u32) *p;
                for (i = 0, p = blk->entries; i < 64 && F5_PTR_GET(*p, u32) != NULL; i++, p++) {
                    if (F5_PTR_GET(*p, u32) != F5_PTR(u32, -1)) {
                        if (obj->flags & 0x20) {
                            if (*F5_PTR_GET(*p, u32) & 0x30) {
                                nColors = (*F5_PTR_GET(*p, u32) & 8) ? 4 : 3;
                            } else {
                                nColors = 1;
                            }
                        }
                        if (obj->flags & 0x40) {
                            nVerts = dl_vtx_cache_miss_mask(F5_PTR_GET(*p, u32), &mask, vtxIdx);
                        }
                        if ((obj->flags & 0x20) && colIdx + nColors > 64) {
                            colIdx = 0;
                            curCol = F5_PTR_GET(curCol->next, BufChunk);
                        }
                        if ((obj->flags & 0x40) && vtxIdx + nVerts > 32) {
                            vtxIdx = 0;
                            curVtx = F5_PTR_GET(curVtx->next, BufChunk);
                        }
                        if ((f8 && (*F5_PTR_GET(*p, u32) & 0x200)) || (f7 && (*F5_PTR_GET(*p, u32) & 0x400)) || (f8 == f7)) {
                            dl_cached_prim_update(F5_PTR_GET(*p, u32),
                                          curCol->data + colIdx * 4,
                                          NULL,
                                          curVtx->data + vtxIdx * 8,
                                          NULL,
                                          lightArg, obj, mask, nVerts);
                        }
                        colIdx += nColors;
                        vtxIdx += nVerts;
                    } else {
                        if (obj->flags & 0x20) {
                            colIdx = 0;
                            curCol = F5_PTR_GET(curCol->next, BufChunk);
                        }
                        if (obj->flags & 0x40) {
                            curVtx = F5_PTR_GET(curVtx->next, BufChunk);
                            vtx_cache_gen_w++;
                            vtxIdx = 0;
                            if (vtx_cache_gen_w == 0) {
                                vtx_cache_gen_w = 1;
                            }
                        }
                    }
                }
                blk = F5_PTR_GET(blk->next, PolyBlock);
            }
        } else {
            F5_PTR_SET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->vtxChunks[bank]);
            F5_PTR_SET(g_dl_cur_col_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->colChunks[bank]);
            vtxBuf = dl_vtx_chunk_alloc();
            colBuf = dl_col_chunk_alloc();
            curVtx = F5_PTR_GET(obj->vtxChunks[bank ^ 1], BufChunk);
            while (F5_PTR_GET(curVtx->prev, BufChunk) != NULL) {
                curVtx = F5_PTR_GET(curVtx->prev, BufChunk);
            }
            curCol = F5_PTR_GET(obj->colChunks[bank ^ 1], BufChunk);
            while (F5_PTR_GET(curCol->prev, BufChunk) != NULL) {
                curCol = F5_PTR_GET(curCol->prev, BufChunk);
            }
            colIdx = 0;
            vtxIdx = 0;
            while (blk != NULL) {
                F5_PTR_CELL(u32) *p;
                for (i = 0, p = blk->entries; i < 64 && F5_PTR_GET(*p, u32) != NULL; i++, p++) {
                    if (F5_PTR_GET(*p, u32) != F5_PTR(u32, -1)) {
                        if (*F5_PTR_GET(*p, u32) & 0x30) {
                            nColors = (*F5_PTR_GET(*p, u32) & 8) ? 4 : 3;
                        } else {
                            nColors = 1;
                        }
                        nVerts = dl_vtx_cache_miss_mask(F5_PTR_GET(*p, u32), &mask, vtxIdx);
                        if (colIdx + nColors > 64) {
                            colIdx = 0;
                            colBuf = dl_col_chunk_alloc();
                            curCol = F5_PTR_GET(curCol->next, BufChunk);
                        }
                        if (vtxIdx + nVerts > 32) {
                            vtxIdx = 0;
                            vtxBuf = dl_vtx_chunk_alloc();
                            curVtx = F5_PTR_GET(curVtx->next, BufChunk);
                        }
                        dl_cached_prim_update(F5_PTR_GET(*p, u32),
                                      colBuf + colIdx * 4,
                                      curCol->data + colIdx * 4,
                                      vtxBuf + vtxIdx * 8,
                                      curVtx->data + vtxIdx * 8,
                                      lightArg, obj, mask, nVerts);
                        colIdx += nColors;
                        vtxIdx += nVerts;
                    } else {
                        colIdx = 0;
                        colBuf = dl_col_chunk_alloc();
                        curCol = F5_PTR_GET(curCol->next, BufChunk);
                        vtxIdx = 0;
                        vtxBuf = dl_vtx_chunk_alloc();
                        curVtx = F5_PTR_GET(curVtx->next, BufChunk);
                        vtx_cache_gen_w++;
                        if (vtx_cache_gen_w == 0) {
                            vtx_cache_gen_w = 1;
                        }
                    }
                }
                blk = F5_PTR_GET(blk->next, PolyBlock);
            }
            vtx_cache_gen_w++;
            if (vtx_cache_gen_w == 0) {
                vtx_cache_gen_w = 1;
            }
            F5_PTR_SET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&g_dl_vtx_chunk_heads[((HalCtxBufIdx *)&coldtbl_ptr)->bufIdx]);
            F5_PTR_SET(g_dl_cur_col_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&g_dl_col_chunk_heads[((HalCtxBufIdx *)&coldtbl_ptr)->bufIdx]);
        }
    }
    return 1;
}

#define LIVE_PAD1(v, k) v = (v + (u32)(k)) ^ (v >> 1)
#define LIVE_PAD5(v, k) LIVE_PAD1(v, (k) + 1); LIVE_PAD1(v, (k) + 2); LIVE_PAD1(v, (k) + 3); LIVE_PAD1(v, (k) + 4); LIVE_PAD1(v, (k) + 5)
#define LIVE_PAD20(v, k) LIVE_PAD5(v, (k)); LIVE_PAD5(v, (k) + 5); LIVE_PAD5(v, (k) + 10); LIVE_PAD5(v, (k) + 15)
#define LIVE_PAD60(v, k) LIVE_PAD20(v, (k)); LIVE_PAD20(v, (k) + 20); LIVE_PAD20(v, (k) + 40)
static inline Gfx *init_vtx_buf(Gfx *dl, u32 objF2C) {
    CHECK_DL(dl);
    if (objF2C & 0x40000000) {
        if (g_dl_patch_batch.count >= 64) {
            F5_PTR_SET(g_dl_patch_batch.list, u32, dl_patch_chunk_alloc());
            g_dl_patch_batch.count = 0;
        }
        F5_PTR_GET(g_dl_patch_batch.list, u32)[g_dl_patch_batch.count++] = (u32)dl & 0xFFFFFF;
    }
    F5_PTR_SET(((VtxColBuf *)&g_dl_vtx_batch)->cmd, Gfx, dl);
    dl++;
    ((VtxColBuf *)&g_dl_vtx_batch)->count = 0;
    F5_PTR_SET(((VtxColBuf *)&g_dl_vtx_batch)->buf, void, dl_vtx_chunk_alloc());
    return dl;
}

static inline Gfx *init_col_buf(Gfx *dl, u32 objF2C) {
    CHECK_DL(dl);
    if (objF2C & 0x40000000) {
        if (g_dl_patch_batch.count >= 64) {
            F5_PTR_SET(g_dl_patch_batch.list, u32, dl_patch_chunk_alloc());
            g_dl_patch_batch.count = 0;
        }
        F5_PTR_GET(g_dl_patch_batch.list, u32)[g_dl_patch_batch.count++] = ((u32)dl & 0xFFFFFF) | 0x01000000;
    }
    F5_PTR_SET(g_dl_col_batch.cmd, Gfx, dl);
    dl++;
    g_dl_col_batch.count = 0;
    F5_PTR_SET(g_dl_col_batch.buf, void, dl_col_chunk_alloc());
    return dl;
}

static inline void end_vtx_batch(void) {
    Gfx *dl = F5_PTR_GET(((VtxColBuf *)&g_dl_vtx_batch)->cmd, Gfx);
    u8 n = ((VtxColBuf *)&g_dl_vtx_batch)->count;
    dl->w0 = ((((n << 10) | (((n * 8) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x04000000);
    vtx_cache_gen_w++;
    dl->w1 = F5_PTR_ADDR(F5_PTR_GET(((VtxColBuf *)&g_dl_vtx_batch)->buf, void));
    if (vtx_cache_gen_w == 0) {
        vtx_cache_gen_w = 1;
    }
}

static inline void end_col_batch(void) {
    Gfx *dl = F5_PTR_GET(g_dl_col_batch.cmd, Gfx);
    dl->w0 = (((((g_dl_col_batch.count * 4) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x02000000;
    dl->w1 = F5_PTR_ADDR(F5_PTR_GET(g_dl_col_batch.buf, void));
}

s32 tile_stream_emit(HalMatrix *modelView, void *viewToModel, MeshDlObj *obj, void *lightArg, u8 addToLists) {
    u8 hasSolid;
    u8 hasTrans;
    u8 curBlend;
    u8 curTexState;
    u32 objFlags;
    s32 prevMat;
    u32 prevFlags;
    PolySortEntry *e;
    u32 i;
    s32 b;

    MeshDlObj *o1;
    obj->lastFrame = commit_generation_counter;
    o1 = F5_PTR(MeshDlObj, F5_PTR_ADDR(obj) | ((F5_PTR_ADDR(obj) << 1) & 1U));
    if (o1->flags & 8) {
        F5_PTR_SET(g_dl_lane_head_ptr_slots, F5Ptr32, (F5Ptr32 *)&o1->dlHead);
        F5_PTR_SET(g_dl_lane_tail_ptr_slots, F5Ptr32, (F5Ptr32 *)&o1->dlTail);
        F5_PTR_SET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&o1->vtxHead0);
        F5_PTR_SET(g_dl_cur_col_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&o1->colHead0);
        F5_PTR_SET(g_dl_cur_patch_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&o1->patchHead);
        F5_PTR_SET(g_dl_cur_poly_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&o1->polyHead);
        o1->dlHead = 0;
        o1->vtxHead0 = 0;
        o1->vtxHead1 = 0;
        o1->colHead0 = 0;
        o1->colHead1 = 0;
        o1->polyHead = 0;
        o1->patchHead = 0;
        g_dl_patch_batch.count = 0x40;
        g_dl_poly_batch.count = 0x40;
        o1->cacheFlags |= 0xC0000000;
        o1->flags |= 0x10;
    } else {
        o1->cacheFlags &= ~0x40000000;
    }

    objFlags = o1->flags;
    stamp_bucket_writer(o1, modelView, viewToModel, &hasSolid, &hasTrans);

    if (hasSolid != 0) {
        Gfx *dl = dl_chunk_new();
        F5_PTR_SET(o1->solidDL, Gfx, dl);
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl);
        if (addToLists != 0) {
            F5_PTR_SET(g_dl_seg_records[dl_segment_count].dl, Gfx, dl);
            F5_PTR_SET(g_dl_seg_records[dl_segment_count].mat, void, F5_PTR_GET(ring_write_cursor, FixedMtx));
            F5_PTR_SET(g_dl_seg_records[dl_segment_count].obj, void, o1);
            dl_segment_count++;
        }
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), objFlags, &curBlend, &curTexState));
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, init_vtx_buf(F5_PTR_GET(dl_write_cursor_ptr, Gfx), o1->cacheFlags));
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, init_col_buf(F5_PTR_GET(dl_write_cursor_ptr, Gfx), o1->cacheFlags));

        prevMat = -1;
        for (i = 0; i < ((HalCtxTexBucketCount *)&coldtbl_ptr)->numTexBuckets; i++) {
            if (F5_PTR_GET(((SolidBuckets *)&g_dl_tex_sort_buckets)->gen, u8)[i] == g_dl_stamp_gen_tag) {
                s32 mat;
                e = F5_PTR_GET(F5_PTR_GET(((SolidBuckets *)&g_dl_tex_sort_buckets)->heads, F5_PTR_CELL(PolySortEntry))[i], PolySortEntry);
                mat = F5_PTR_GET(e->poly, PolyMatHdr)->matIdx;
                if (mat != prevMat) {
                    bucket_dl_emit(mat, objFlags, ((i & ~1) == 0) ? 8 : 0, &curTexState, &curBlend);
                    prevMat = mat;
                }
                CHECK_DL_CUR();
                if (i & 1) {
                    EMIT_GFX_CUR(0xB7000000, 0x200);
                } else {
                    EMIT_GFX_CUR(0xB6000000, 0x200);
                }
                prevFlags = ~F5_PTR_GET(e->poly, PolyMatHdr)->flags;
                do {
                    prevFlags = dl_mesh_prim_emit(F5_PTR_GET(e->poly, PolyMatHdr), o1, prevFlags, lightArg);
                    e = F5_PTR_GET(e->next, PolySortEntry);
                } while (e != NULL);
            }
        }

        end_vtx_batch();
        end_col_batch();
        CHECK_DL_CUR();
        EMIT_GFX_CUR(0xB8000000, 0);
    } else {
        F5_PTR_SET(o1->solidDL, Gfx, NULL);
    }

    if (hasTrans != 0) {
        if (hasSolid != 0 && (o1->cacheFlags & 0x40000000)) {
            if (g_dl_poly_batch.count >= 64) {
                F5_PTR_SET(g_dl_poly_batch.list, F5Ptr32, dl_poly_chunk_alloc());
                g_dl_poly_batch.count = 0;
            }
            F5_PTR_SET(F5_PTR_GET(g_dl_poly_batch.list, F5_PTR_CELL(void))[g_dl_poly_batch.count++], void, (void *)-1);
        }
        F5_PTR_SET(o1->transDL, Gfx, F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new()));
        if (addToLists != 0) {
            s32 bucket;
            s32 idx;
            TransPolyEntry *te;
            b = (s32)(modelView->m[2][3] * 256.0f * 0.001953125f);
            if (b >= 0) {
                bucket = 63;
                if (b < 64) {
                    bucket = b;
                }
            } else {
                bucket = 0;
            }
            {
                TransPolyEntry *arr = child_link_walk_entries;
                idx = child_link_frame_count;
                child_link_frame_count = idx + 1;
                te = &arr[idx];
            }
            F5_PTR_SET(te->next, TransPolyEntry, F5_PTR_GET(g_dl_seg_buckets[frame_seg_counter].split.trans[bucket], void));
            F5_PTR_SET(g_dl_seg_buckets[frame_seg_counter].split.trans[bucket], void, te);
            F5_PTR_SET(te->dl, Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
            te->mat = F5_PTR_ADDR(F5_PTR_GET(ring_write_cursor, FixedMtx));
            F5_PTR_SET(te->obj, void, o1);
            te->onlyTrans = (hasSolid == 0);
        }
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), objFlags, &curBlend, &curTexState));
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, init_vtx_buf(F5_PTR_GET(dl_write_cursor_ptr, Gfx), o1->cacheFlags));
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, init_col_buf(F5_PTR_GET(dl_write_cursor_ptr, Gfx), o1->cacheFlags));

        prevMat = -1;
        {
        for (b = 0x3FF; b >= 0; b--) {
            if (((TransBuckets *)&g_dl_depth_sort_buckets)->gen[b] == g_dl_stamp_gen_tag) {
                e = F5_PTR_GET(((TransBuckets *)&g_dl_depth_sort_buckets)->heads[b], PolySortEntry);
                prevFlags = ~F5_PTR_GET(e->poly, PolyMatHdr)->flags;
                do {
                    i = F5_PTR_GET(e->poly, PolyMatHdr)->matIdx;
                    if ((s32)i != prevMat) {
                        CHECK_DL_CUR();
                        EMIT_GFX_CUR(0xE7000000, 0);
                        material_stamp_pair_emit((u16)i, objFlags, ((F5_PTR_GET(e->poly, PolyMatHdr)->flags & 4) == 0) ? 8 : 0, &curTexState);
                        CHECK_DL_CUR();
                        if (b & 0x200) {
                            EMIT_GFX_CUR(0xB7000000, 0x200);
                        } else {
                            EMIT_GFX_CUR(0xB6000000, 0x200);
                        }
                        prevMat = i;
                    }
                    prevFlags = dl_mesh_prim_emit(F5_PTR_GET(e->poly, PolyMatHdr), o1, prevFlags, lightArg);
                    e = F5_PTR_GET(e->next, PolySortEntry);
                } while (e != NULL);
            }
        }

        }
        end_vtx_batch();
        end_col_batch();
        CHECK_DL_CUR();
        EMIT_GFX_CUR(0xB8000000, 0);
    } else {
        F5_PTR_SET(o1->transDL, Gfx, NULL);
    }

    if (o1->cacheFlags & 0x40000000) {
        if (g_dl_poly_batch.count >= 64) {
            F5_PTR_SET(g_dl_poly_batch.list, F5Ptr32, dl_poly_chunk_alloc());
            g_dl_poly_batch.count = 0;
        }
        F5_PTR_SET(F5_PTR_GET(g_dl_poly_batch.list, F5_PTR_CELL(void))[g_dl_poly_batch.count++], void, NULL);
    }
    dl_parity_buffer_set_activate();
    if (((u32)modelView << 1) & 1U) {
        u32 padAcc = (u32)o1;
        LIVE_PAD60(padAcc, 0);
        LIVE_PAD60(padAcc, 60);
        LIVE_PAD60(padAcc, 120);
        child_link_frame_count = (s32)(padAcc + (u32)o1);
        {
            u32 cs0;
            u32 cs1;
            u32 cs2;
            u32 cs3;
            u32 cs4;
            u32 cs5;
            u32 cs6;
            obj = (MeshDlObj *)dl_chunk_new();
            cs0 = (u32)dl_chunk_new();
            cs1 = (u32)dl_chunk_new();
            cs2 = (u32)dl_chunk_new();
            cs3 = (u32)dl_chunk_new();
            cs4 = (u32)dl_chunk_new();
            cs5 = (u32)dl_chunk_new();
            cs6 = (u32)dl_chunk_new();
            dl_parity_buffer_set_activate();
            F5_PTR_SET(g_dl_lane_head_ptr_slots, F5Ptr32, (F5Ptr32 *)&obj->dlHead + (cs0 + (cs0 >> 1) + cs1 + (cs1 >> 1) + cs2 + (cs2 >> 1) + cs3 + (cs3 >> 1) + cs4 + (cs4 >> 1) + cs5 + (cs5 >> 1) + cs6 + (cs6 >> 1)));
        }
    }
    return 1;
}

s32 hal_BuildHeightmapDL(void *modelView, void *viewToModel, HmObj *obj, void *unused) {
    u8 curBlend;
    u8 curTexState;
    u32 objFlags;
    u16 prevTex;
    u16 texSize;
    HmTile *tile;
    Gfx *dl;

    obj->lastFrame = commit_generation_counter;
    if (obj->flags & 8) {
        F5_PTR_SET(g_dl_lane_head_ptr_slots, F5Ptr32, (F5Ptr32 *)&obj->dlHead);
        F5_PTR_SET(g_dl_lane_tail_ptr_slots, F5Ptr32, (F5Ptr32 *)&obj->dlTail);
        F5_PTR_SET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->vtxHead0);
        F5_PTR_SET(g_dl_cur_col_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->colHead0);
        F5_PTR_SET(g_dl_cur_patch_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->patchHead);
        F5_PTR_SET(g_dl_cur_poly_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->polyHead);
        obj->dlHead = 0;
        obj->vtxHead0 = 0;
        obj->vtxHead1 = 0;
        obj->colHead0 = 0;
        obj->colHead1 = 0;
        obj->polyHead = 0;
        obj->patchHead = 0;
        g_dl_patch_batch_count[0] = 0x40;
        g_dl_poly_batch.count = 0x40;
        obj->cacheFlags |= 0xC0000000;
        obj->flags |= 0x10;
    } else {
        obj->cacheFlags &= ~0x40000000;
    }

    objFlags = obj->flags;
    dl = dl_chunk_new();
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl);
    F5_PTR_SET(obj->solidDL, Gfx, dl);
    F5_PTR_SET(obj->transDL, Gfx, NULL);

    F5_PTR_SET(g_dl_seg_records[dl_segment_count].dl, Gfx, dl);
    F5_PTR_SET(g_dl_seg_records[dl_segment_count].mat, void, F5_PTR_GET(ring_write_cursor, FixedMtx));
    F5_PTR_SET(g_dl_seg_records[dl_segment_count].obj, void, obj);
    dl_segment_count++;

    F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_render_state_block_build(dl, objFlags, &curBlend, &curTexState));
    CHECK_DL_CUR();
    EMIT_GFX_CUR(0xB7000000, 0x2200);

    prevTex = 0xFFFF;
    for (tile = F5_PTR_GET(obj->tiles, HmTile); tile != NULL; tile = F5_PTR_GET(tile->next, HmTile)) {
        if (prevTex != tile->texIdx) {
            TexEntry *te = F5_PTR(TexEntry, tile->texIdx * 4 + F5_PTR_ADDR(F5_PTR_GET(texmat_table, MatSlot)));
            if (te->flags & 1) {
                texSize = tex_rec_get_width(te->texId);
            } else {
                texSize = 0;
            }
            bucket_dl_emit(tile->texIdx, objFlags, 0, &curTexState, &curBlend);
            prevTex = tile->texIdx;
        }
        if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + 5 > F5_PTR_GET(dl_capacity_watermark, Gfx)) {
            F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w0 = 0xB5000000;
            F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w1 = 0;
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new());
        }
        if (tile->lod == 2 && tile->morph0 == 0 && tile->lod1 == 2 && tile->lod2 == 2 && tile->lod3 == 2 && tile->lod4 == 2 && ((tile->morph1 | tile->morph2) | tile->morph3 | tile->morph4) == 0) {
            s8 *h = F5_PTR_GET(tile->heights, s8);
            u8 *c = F5_PTR_GET(tile->colors, u8);
            u32 *cmd = (u32 *)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
            cmd[0] = 0x05000000 | ((tile->gridSize & 0xFF) << 16) | ((tile->flags & 1) ? 0x300 : 0x200);
            cmd[1] = (h[0] << 20) | ((h[4] << 4) & 0xFFFF);
            cmd[2] = (h[20] << 20) | ((h[24] << 4) & 0xFFFF);
            cmd[3] = (c[0] << 24) | (c[1] << 16) | (c[2] << 8) | c[3];
            cmd[4] = (c[16] << 24) | (c[17] << 16) | (c[18] << 8) | c[19];
            cmd[5] = (c[80] << 24) | (c[81] << 16) | (c[82] << 8) | c[83];
            cmd[6] = (c[96] << 24) | (c[97] << 16) | (c[98] << 8) | c[99];
            cmd[7] = ((texSize - 1) << 5) & 0xFFFF;
            cmd[8] = (tile->x << 16) | tile->y;
            cmd[9] = (tile->z << 16) | ((tile->stepScale << 2) & 0xFFFF);
        } else {
            s32 gs = (u16)tile->gridSize;
            u8 ss = tile->stepShift;
            u32 *cmd;
            s32 step;
            u32 w0 = 0x05000000 | ((gs & 0xFF) << 16) | ((ss & 0xF) << 12) | ((tile->flags & 1) << 8) | tile->lod;
            cmd = (u32 *)F5_PTR_GET(dl_write_cursor_ptr, Gfx);
            cmd[0] = w0;
            cmd[1] = (tile->lod1 << 24) | (tile->lod2 << 16) | (tile->lod3 << 8) | tile->lod4;
            cmd[2] = F5_PTR_ADDR(F5_PTR_GET(tile->heights, s8));
            cmd[3] = F5_PTR_ADDR(F5_PTR_GET(tile->colors, u8));
            step = ((gs - 1) >> ss) + 1;
            cmd[4] = (((u16)tile->gridSize * (u16)tile->gridSize) << 16) | ((step * step * 4) & 0xFFFF);
            cmd[5] = (tile->morph0 << 16) | tile->morph1;
            cmd[6] = (tile->morph2 << 16) | tile->morph3;
            cmd[7] = (tile->morph4 << 16) | ((((texSize - 1) << (tile->lod + 5)) / ((u16)tile->gridSize - 1)) & 0xFFFF);
            cmd[8] = (tile->x << 16) | tile->y;
            cmd[9] = (tile->z << 16) | ((tile->stepScale << tile->lod) & 0xFFFF);
        }
        {
            Gfx *cur = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
            if (obj->cacheFlags & 0x40000000) {
                if (g_dl_poly_batch.count >= 64) {
                    F5_PTR_SET(g_dl_poly_batch.list, F5Ptr32, dl_poly_chunk_alloc());
                    g_dl_poly_batch.count = 0;
                }
                F5_PTR_SET(F5_PTR_GET(g_dl_poly_batch.list, F5_PTR_CELL(void))[g_dl_poly_batch.count++], void, cur);
            }
        }
        F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 5);
    }

    CHECK_DL_CUR();
    {
        Gfx *g = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        g->w0 = 0xB8000000;
        g->w1 = 0;
    }
    if (obj->cacheFlags & 0x40000000) {
        if (g_dl_poly_batch.count >= 64) {
            F5_PTR_SET(g_dl_poly_batch.list, F5Ptr32, dl_poly_chunk_alloc());
            g_dl_poly_batch.count = 0;
        }
        F5_PTR_SET(F5_PTR_GET(g_dl_poly_batch.list, F5_PTR_CELL(void))[g_dl_poly_batch.count++], void, NULL);
    }
    dl_parity_buffer_set_activate();
    return 1;
}

u8 hal_UpdateHeightmapDL(void *modelView, void *viewToModel, HmBlockObj *obj) {
    HmBlock *blk = F5_PTR_GET(obj->blocks, HmBlock);
    HmTile *tile;
    u16 prevTex;
    u16 texSize;
    u32 i;

    obj->lastFrame = commit_generation_counter;
    if (blk != NULL) {
        while (F5_PTR_GET(blk->prev, HmBlock) != NULL) {
            blk = F5_PTR_GET(blk->prev, HmBlock);
        }
        tile = F5_PTR_GET(obj->tiles, HmTile);
        prevTex = 0xFFFF;
        while (blk != NULL) {
            F5_PTR_CELL(u32) *base = blk->entries;
            for (i = 0; i < 64; i++) {
                if (F5_PTR_GET(base[i], u32) == NULL) {
                    break;
                }
                if (tile->flags & 2) {
                    tile->flags &= ~2;
                    if (prevTex != tile->texIdx) {
                        TexEntry *te = F5_PTR(TexEntry, tile->texIdx * 4 + F5_PTR_ADDR(F5_PTR_GET(texmat_table, MatSlot)));
                        if (te->flags & 1) {
                            texSize = tex_rec_get_width(te->texId);
                        } else {
                            texSize = 0;
                        }
                        prevTex = tile->texIdx;
                    }
                    if (tile->lod == 2 && tile->morph0 == 0 && tile->lod1 == 2 && tile->lod2 == 2 && tile->lod3 == 2 && tile->lod4 == 2 && tile->morph1 == 0 && tile->morph2 == 0 && tile->morph3 == 0 && tile->morph4 == 0) {
                        s8 *h = F5_PTR_GET(tile->heights, s8);
                        u8 *c = F5_PTR_GET(tile->colors, u8);
                        u32 *cmd = F5_PTR_GET(base[i], u32);
                        cmd[0] = 0x05000000 | ((tile->gridSize & 0xFF) << 16) | ((tile->flags & 1) ? 0x300 : 0x200);
                        cmd[1] = (h[0] << 20) | ((h[4] << 4) & 0xFFFF);
                        cmd[2] = (h[20] << 20) | ((h[24] << 4) & 0xFFFF);
                        cmd[3] = (c[0] << 24) | (c[1] << 16) | (c[2] << 8) | c[3];
                        cmd[4] = (c[16] << 24) | (c[17] << 16) | (c[18] << 8) | c[19];
                        cmd[5] = (c[80] << 24) | (c[81] << 16) | (c[82] << 8) | c[83];
                        cmd[6] = (c[96] << 24) | (c[97] << 16) | (c[98] << 8) | c[99];
                        cmd[7] = ((texSize - 1) << 5) & 0xFFFF;
                        cmd[8] = (tile->x << 16) | tile->y;
                        cmd[9] = (tile->z << 16) | ((tile->stepScale << 2) & 0xFFFF);
                    } else {
                        s32 gs = (u16)tile->gridSize;
                        u8 ss = tile->stepShift;
                        u32 *cmd;
                        s32 step;
                        u32 w0 = 0x05000000 | ((gs & 0xFF) << 16) | ((ss & 0xF) << 12) | ((tile->flags & 1) << 8) | tile->lod;
                        cmd = F5_PTR_GET(base[i], u32);
                        cmd[0] = w0;
                        cmd[1] = (tile->lod1 << 24) | (tile->lod2 << 16) | (tile->lod3 << 8) | tile->lod4;
                        cmd[2] = F5_PTR_ADDR(F5_PTR_GET(tile->heights, s8));
                        cmd[3] = F5_PTR_ADDR(F5_PTR_GET(tile->colors, u8));
                        step = ((gs - 1) >> ss) + 1;
                        cmd[4] = (((u16)tile->gridSize * (u16)tile->gridSize) << 16) | ((step * step * 4) & 0xFFFF);
                        cmd[5] = (tile->morph0 << 16) | tile->morph1;
                        cmd[6] = (tile->morph2 << 16) | tile->morph3;
                        cmd[7] = (tile->morph4 << 16) | ((((texSize - 1) << (tile->lod + 5)) / ((u16)tile->gridSize - 1)) & 0xFFFF);
                        cmd[8] = (tile->x << 16) | tile->y;
                        cmd[9] = (tile->z << 16) | ((tile->stepScale << tile->lod) & 0xFFFF);
                    }
                }
                tile = F5_PTR_GET(tile->next, HmTile);
            }
            blk = F5_PTR_GET(blk->next, HmBlock);
        }
    }
    obj->flags &= ~0x200;
    return 1;
}

void walk_sprite_rec_chain(ObjArg *obj, Mat34 *mat, u8 *outSolidFlat, u8 *outSolidLit, u8 *outTransFlat, u8 *outTransLit, u16 *outMinBucket, u16 *outMaxBucket) {
    SortEntry *pool = stamp_tag_sweep();
    PrimItem *item;

    *outSolidFlat = 0;
    *outSolidLit = 0;
    *outTransFlat = 0;
    *outTransLit = 0;
    *outMinBucket = 0xFFFF;
    *outMaxBucket = 0;

    item = F5_PTR_GET(obj->head, PrimItem);
    while (item != NULL) {
        u16 flags = item->flags;
        s32 idx;
        SortEntry *e;
        void *headPtr;
        if (flags & 0x100) {
            Vec3 pos;
            s32 z;

            if ((flags & 3) != 0) {
                *outTransLit = 1;
            } else {
                *outTransFlat = 1;
            }
            pos.x = (f32)item->x * 0.00390625f;
            pos.y = (f32)item->y * 0.00390625f;
            pos.z = (f32)item->z * 0.00390625f;
            z = (s32)(mat->m[2][0] * pos.x + mat->m[2][1] * pos.y + mat->m[2][2] * pos.z + mat->tz);
            idx = (s32)(((f32)z * 256.0f) * 0.015625f);
            idx = (idx < 0) ? 0 : ((idx >= 0x200) ? 0x1FF : idx);
            if (idx < *outMinBucket) {
                *outMinBucket = idx;
            }
            if (idx > *outMaxBucket) {
                *outMaxBucket = idx;
            }
            e = pool++;
            F5_PTR_SET(e->item, void, item);
            if (g_dl_depth_sort_buckets.stamps[idx] == g_dl_stamp_gen_tag) {
                F5_PTR_SET(e->next, SortEntry, F5_PTR_GET(g_dl_depth_sort_buckets.heads[idx], SortEntry));
            } else {
                F5_PTR_SET(e->next, SortEntry, NULL);
                g_dl_depth_sort_buckets.stamps[idx] = g_dl_stamp_gen_tag;
            }
            headPtr = &g_dl_depth_sort_buckets.heads[idx];
        } else {
            MatSlotTex *matSlot;

            if ((flags & 3) != 0) {
                *outSolidLit = 1;
            } else {
                *outSolidFlat = 1;
            }
            idx = item->matIdx;
            matSlot = F5_PTR(MatSlotTex, (idx * 4) + F5_PTR_ADDR(F5_PTR_GET(texmat_table, MatSlot)));
            if (matSlot->flags & 1) {
                idx = (matSlot->texIdx + 1) * 2;
            } else {
                idx = 0;
            }
            e = pool++;
            F5_PTR_SET(e->item, void, item);
            if (F5_PTR_GET(g_dl_tex_sort_buckets.stamps, u8)[idx] == g_dl_stamp_gen_tag) {
                F5_PTR_SET(e->next, SortEntry, F5_PTR_GET(F5_PTR_GET(g_dl_tex_sort_buckets.heads, F5_PTR_CELL(SortEntry))[idx], SortEntry));
            } else {
                F5_PTR_SET(e->next, SortEntry, NULL);
                F5_PTR_GET(g_dl_tex_sort_buckets.stamps, u8)[idx] = g_dl_stamp_gen_tag;
            }
            headPtr = F5_PTR(void, (idx * 4) + F5_PTR_ADDR(F5_PTR_GET(g_dl_tex_sort_buckets.heads, F5Ptr32)));
        }
        F5_PTR_STORE(headPtr, SortEntry, e);
        item = F5_PTR_GET(item->next, PrimItem);
    }
}

static __inline__ Gfx *emit_vtx(Gfx *dl, u16 *out_idx, SpriteVtxPos *v) {
    if (32 - ((VtxBufState *)&g_dl_vtx_batch)->count <= 0) {
        dl = dl_vtx_batch_flush_and_open(dl, 0);
    }
    F5_PTR_GET(((VtxBufState *)&g_dl_vtx_batch)->buf, SpriteVtxPos)[((VtxBufState *)&g_dl_vtx_batch)->count] = *v;
    *out_idx = ((VtxBufState *)&g_dl_vtx_batch)->count++;
    return dl;
}

Gfx *texmat_cell_consumer(Gfx *dl, HalSprite *spr, void *mtx) {
    F5Vec3f pos_xf;
    F5Vec3f pos_in;
    F5Vec3f dir_xf;
    F5Vec3f dir_in;
    SpriteVtxPos vtx;
    u16 idx[4];
    f32 cos_a;
    f32 sin_a;
    f32 w;
    f32 h;
    f32 w0;
    f32 h0;
    u16 flags;

    pos_in.x = (f32)spr->pos_x * (1.0f / 256.0f);
    pos_in.y = (f32)spr->pos_y * (1.0f / 256.0f);
    pos_in.z = (f32)spr->pos_z * (1.0f / 256.0f);
    hal_MtxTransformPoint(mtx, &pos_in, &pos_xf);

    flags = spr->flags;
    if (flags & 2) {
        dir_in.x = (f32)spr->dir_x * (1.0f / 256.0f);
        dir_in.y = (f32)spr->dir_y * (1.0f / 256.0f);
        dir_in.z = (f32)spr->dir_z * (1.0f / 256.0f);
        hal_MtxRotateVector(mtx, &dir_in, &dir_xf);
        dir_xf.z = 0.0f;
        if (dir_xf.x == dir_xf.z && dir_xf.y == dir_xf.z) {
            return dl;
        }
        hal_VecNormalize(&dir_xf);
        pos_in.x = 0.0f;
        pos_in.z = 0.0f;
        pos_in.y = -1.0f;
        cos_a = three_component_dot_product(&pos_in, &dir_xf);
        sin_a = sqrtf(1.0f - cos_a * cos_a);
        if (hal_VecCross2D(&pos_in, &dir_xf) > 0.0f) {
            sin_a = -sin_a;
        }
    } else {
        f32 angle = 0.0f;
        if (flags & 1) {
            angle += spr->angle_deg * 0.017453292f;
        }
        if (flags & 0x400) {
            angle += 1.5707964f;
        }
        sin_a = __sinf(angle);
        cos_a = __cosf(angle);
    }

    vtx.pos_z = (s16)(s32)(pos_xf.z * 256.0f);
    w = spr->width;
    w0 = w * ((f32)spr->pivot_x * (1.0f / 256.0f) + 0.5f);
    h = spr->height;
    h0 = h * ((f32)spr->pivot_y * (1.0f / 256.0f) + 0.5f);

    vtx.pos_x = (s16)(s32)((pos_xf.x - w0 * cos_a - h0 * sin_a) * 256.0f);
    vtx.pos_y = (s16)(s32)((pos_xf.y + w0 * sin_a - h0 * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[0], &vtx);

    vtx.pos_x = (s16)(s32)((pos_xf.x + (w - w0) * cos_a - h0 * sin_a) * 256.0f);
    vtx.pos_y = (s16)(s32)((pos_xf.y - (w - w0) * sin_a - h0 * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[1], &vtx);

    vtx.pos_x = (s16)(s32)((pos_xf.x + (w - w0) * cos_a + (h - h0) * sin_a) * 256.0f);
    vtx.pos_y = (s16)(s32)((pos_xf.y - (w - w0) * sin_a + (h - h0) * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[2], &vtx);

    vtx.pos_x = (s16)(s32)((pos_xf.x - w0 * cos_a + (h - h0) * sin_a) * 256.0f);
    vtx.pos_y = (s16)(s32)((pos_xf.y + w0 * sin_a + (h - h0) * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[3], &vtx);

    if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }

    if (spr->flags & 0x200) {
        Gfx *gp = dl++;
        gp->w0 = 0xFA008000;
        gp->w1 = ((u32)spr->red << 24) | ((u32)spr->green << 16) | ((u32)spr->blue << 8) | (u32)spr->alpha;
    } else {
        Gfx *gp = dl++;
        gp->w0 = 0xFA008000;
        gp->w1 = 0xFFFFFFFF;
    }

    if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }

    {
        Gfx *gp = dl++;
        f32 z_scaled;
        gp->w0 = 0xEE000000;
        if (pos_xf.z <= g_dl_cam_near_z) {
            z_scaled = g_dl_cam_near_z * 256.0f;
        } else {
            z_scaled = pos_xf.z * 256.0f;
        }
        gp->w1 = (u32)(((((g_dl_persp_z_coef * z_scaled + g_dl_persp_z_bias) / z_scaled) * 511.0f) + 511.0f) * 32.0f) << 16;
    }

    if (dl + 4 > F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }
    dl[0].w0 = 0xB4000006;
    dl[0].w1 = (((u32)(u8)(idx[3] * 5)) << 24) | (((u32)(u8)(idx[0] * 5)) << 16) | (((u32)(u8)(idx[1] * 5)) << 8) | ((u32)(u8)(idx[2] * 5));
    dl[1].w0 = 0;
    dl[1].w1 = 0;
    dl[2].w0 = 0;
    dl[2].w1 = F5_PACK_BE_U16_PAIR(0x1000, 0);
    dl[3].w0 = 0x10001000;
    dl[3].w1 = F5_PACK_BE_U16_PAIR(0, 0x1000);
    dl += 4;

    return dl;
}

static __inline__ Gfx *emit_vtx_u35(Gfx *dl, u16 *out_idx, VtxPos *v) {
    if (32 - g_dl_vtx_batch.count <= 0) {
        dl = dl_vtx_batch_flush_and_open(dl, 0);
    }
    F5_PTR_GET(g_dl_vtx_batch.buf, VtxPos)[g_dl_vtx_batch.count] = *v;
    *out_idx = g_dl_vtx_batch.count++;
    return dl;
}

static __inline__ void vtx_open(void) {
    Gfx *p = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
    if (p >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        p->w0 = 0xB5000000;
        p->w1 = 0;
        p = dl_chunk_new();
    }
    F5_PTR_SET(g_dl_vtx_batch.group_gfx, Gfx, p++);
    g_dl_vtx_batch.count = 0;
    F5_PTR_SET(g_dl_vtx_batch.buf, VtxPos, dl_vtx_chunk_alloc());
    F5_PTR_SET(dl_write_cursor_ptr, Gfx, p);
}

static __inline__ void vtx_flush(void) {
    Gfx *p = F5_PTR_GET(g_dl_vtx_batch.group_gfx, Gfx);
    u8 cnt = g_dl_vtx_batch.count;
    p->w0 = 0x04000000 | (((cnt << 10) | ((((cnt * 8) + 15) & 0xFFF0) - 1)) & 0xFFFF);
    p->w1 = F5_PTR_ADDR(F5_PTR_GET(g_dl_vtx_batch.buf, VtxPos));
    vtx_cache_gen_w++;
    if (vtx_cache_gen_w == 0) {
        vtx_cache_gen_w = 1;
    }
}

static __inline__ void emit_sprite_quad_dim(HalSpriteNode *rec, u16 *vtx_idx_p, u32 tex_dim, u8 tri_flags) {
    u32 tf;
    if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + 3 > F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w0 = 0xB5000000;
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w1 = 0;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new());
    }
    tf = tri_flags;
    if (rec->flags & 0x200) {
        Gfx *out = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        { u32 _v = (*vtx_idx_p) * 5; u32 _bd; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; _bd = 0; } _bd = 0xBD000000; tf |= _bd; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = ((u32)rec->r << 24) | ((u32)rec->g << 16) | ((u32)rec->b << 8) | rec->a;
        out[1].w0 = ((u32)((ColdTblState *)&coldtbl_ptr)->fog_r << 24) | ((u32)((ColdTblState *)&coldtbl_ptr)->fog_g << 16) | ((u32)((ColdTblState *)&coldtbl_ptr)->fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = tex_dim;
        out[2].w1 = 0;
    } else {
        Gfx *out = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        { u32 _v = (*vtx_idx_p) * 5; u32 _bd; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; _bd = 0; } _bd = 0xBD000000; tf |= _bd; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = 0xFFFFFFFF;
        out[1].w0 = ((u32)((ColdTblState *)&coldtbl_ptr)->fog_r << 24) | ((u32)((ColdTblState *)&coldtbl_ptr)->fog_g << 16) | ((u32)((ColdTblState *)&coldtbl_ptr)->fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = tex_dim;
        out[2].w1 = 0;
    }
    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 3);
}

static __inline__ void emit_sprite_quad_inst(HalSpriteNode *rec, u16 *vtx_idx_p, u16 inst_idx, u8 tri_flags) {
    u32 tf;
    if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + 3 > F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w0 = 0xB5000000;
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w1 = 0;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new());
    }
    tf = tri_flags;
    if (rec->flags & 0x200) {
        Gfx *out = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        { u32 _v = (*vtx_idx_p) * 5; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; } tf |= 0xBD000000; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = ((u32)rec->r << 24) | ((u32)rec->g << 16) | ((u32)rec->b << 8) | rec->a;
        out[1].w0 = ((u32)((ColdTblState *)&coldtbl_ptr)->fog_r << 24) | ((u32)((ColdTblState *)&coldtbl_ptr)->fog_g << 16) | ((u32)((ColdTblState *)&coldtbl_ptr)->fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = (tex_rec_get_width((u16)inst_idx) << 21) | ((tex_rec_get_height((u16)inst_idx) << 5) & 0xFFE0);
        out[2].w1 = 0;
    } else {
        Gfx *out = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        { u32 _v = (*vtx_idx_p) * 5; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; } tf |= 0xBD000000; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = 0xFFFFFFFF;
        out[1].w0 = ((u32)((ColdTblState *)&coldtbl_ptr)->fog_r << 24) | ((u32)((ColdTblState *)&coldtbl_ptr)->fog_g << 16) | ((u32)((ColdTblState *)&coldtbl_ptr)->fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = (tex_rec_get_width((u16)inst_idx) << 21) | ((tex_rec_get_height((u16)inst_idx) << 5) & 0xFFE0);
        out[2].w1 = 0;
    }
    F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 3);
}

u32 bucket_record_emit(Mat34 *mtx, void *unused, HalObject *obj, void *unused2) {
    u8 has_b_opaque;
    u8 has_b_alpha;
    u8 has_a_opaque;
    u8 has_a_alpha;
    u16 min_bucket;
    u16 max_bucket;
    u8 memo_b;
    u8 memo_a;
    u16 vtx_idx;
    u32 mode_flags;
    u32 i;
    s32 bi;
    s32 prev_mat;
    u16 inst_idx;
    StampLink *link;
    HalSpriteNode *rec;

    obj->frame_id = commit_generation_counter;
    if (obj->flags & 8) {
        F5_PTR_SET(g_dl_lane_head_ptr_slots, F5Ptr32, (F5Ptr32 *)&obj->dlHead);
        F5_PTR_SET(g_dl_lane_tail_ptr_slots, F5Ptr32, (F5Ptr32 *)&obj->dlTail);
        F5_PTR_SET(g_dl_cur_vtx_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->vtxHead0);
        F5_PTR_SET(g_dl_cur_col_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->colHead0);
        F5_PTR_SET(g_dl_cur_patch_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->patchHead);
        F5_PTR_SET(g_dl_cur_poly_chunk_head_ptr, F5Ptr32, (F5Ptr32 *)&obj->polyHead);
        obj->dlHead = 0;
        obj->vtxHead0 = 0;
        obj->vtxHead1 = 0;
        obj->colHead0 = 0;
        obj->colHead1 = 0;
        obj->polyHead = 0;
        obj->patchHead = 0;
        g_dl_patch_batch_count[0] = 0x40;
        g_dl_poly_batch_count[0] = 0x40;
        obj->cacheFlags |= 0xC0000000;
        obj->flags |= 0x10;
    } else {
        obj->cacheFlags &= ~0x40000000;
    }

    mode_flags = obj->flags;
    mode_flags |= 0x280000;
    walk_sprite_rec_chain(obj, mtx, &has_b_opaque, &has_b_alpha, &has_a_opaque, &has_a_alpha, &min_bucket, &max_bucket);

    if (has_b_alpha != 0 || has_b_opaque != 0) {
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new());
        F5_PTR_SET(obj->solid_dl, Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
        F5_PTR_SET(g_dl_seg_records[dl_segment_count].dl, Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
        F5_PTR_SET(g_dl_seg_records[dl_segment_count].mat, void, F5_PTR_GET(ring_write_cursor, FixedMtx));
        F5_PTR_SET(g_dl_seg_records[dl_segment_count].obj, void, obj);
        dl_segment_count++;

        F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), mode_flags, &memo_b, &memo_a));
        CHECK_DL_CUR();
        {
            Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            gp->w0 = 0xB6000000;
            gp->w1 = 0x2200;
        }

        if (has_b_opaque != 0) {
            vtx_open();
            for (i = 0; i < ((ColdTblState *)&coldtbl_ptr)->stamp_count; i++) {
                if (F5_PTR_GET(((StampTable *)&g_dl_tex_sort_buckets)->tags, u8)[i] == g_dl_stamp_gen_tag) {
                    u32 tex_dim;
                    link = F5_PTR_GET(F5_PTR_GET(((StampTable *)&g_dl_tex_sort_buckets)->heads, F5_PTR_CELL(StampLink))[i], StampLink);
                    CHECK_DL_CUR();
                    {
                        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                        gp->w0 = 0xE7000000;
                        gp->w1 = 0;
                    }
                    bucket_dl_emit(F5_PTR_GET(link->rec, HalSpriteNode)->mat_idx, mode_flags, 4, &memo_a, &memo_b);
                    inst_idx = (i >> 1) - 1;
                    tex_dim = (tex_rec_get_width((u16)inst_idx) << 21) | ((tex_rec_get_height((u16)inst_idx) << 5) & 0xFFE0);
                    do {
                        rec = F5_PTR_GET(link->rec, HalSpriteNode);
                        if (!(rec->flags & 3)) {
                            u8 tri_flags;
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, emit_vtx_u35(F5_PTR_GET(dl_write_cursor_ptr, Gfx), &vtx_idx, &rec->vtx));
                            {
                                u16 fl = rec->flags;
                                tri_flags = (fl >> 10) & 1;
                                if (fl & 0x800) {
                                    tri_flags |= 2;
                                }
                                if (fl & 0x1000) {
                                    tri_flags |= 4;
                                }
                            }
                            emit_sprite_quad_dim(rec, &vtx_idx, tex_dim, tri_flags);
                        }
                        link = F5_PTR_GET(link->next, StampLink);
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        if (has_b_alpha != 0) {
            CHECK_DL_CUR();
            {
                Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                gp->w0 = 0x01020040;
                gp->w1 = (u32)&k_dl_identity_rsp_mtx;
            }
            vtx_open();
            for (i = 0; i < ((ColdTblState *)&coldtbl_ptr)->stamp_count; i++) {
                if (F5_PTR_GET(((StampTable *)&g_dl_tex_sort_buckets)->tags, u8)[i] == g_dl_stamp_gen_tag) {
                    link = F5_PTR_GET(F5_PTR_GET(((StampTable *)&g_dl_tex_sort_buckets)->heads, F5_PTR_CELL(StampLink))[i], StampLink);
                    CHECK_DL_CUR();
                    {
                        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                        gp->w0 = 0xE7000000;
                        gp->w1 = 0;
                    }
                    bucket_dl_emit(F5_PTR_GET(link->rec, HalSpriteNode)->mat_idx, mode_flags, 0x14, &memo_a, &memo_b);
                    do {
                        HalSpriteNode *r2 = F5_PTR_GET(link->rec, HalSpriteNode);
                        if (r2->flags & 3) {
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, texmat_cell_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), r2, mtx));
                        }
                        link = F5_PTR_GET(link->next, StampLink);
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        CHECK_DL_CUR();
        {
            Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            gp->w0 = 0xB8000000;
            gp->w1 = 0;
        }
    } else {
        F5_PTR_SET(obj->solid_dl, Gfx, 0);
    }

    if (has_a_alpha != 0 || has_a_opaque != 0) {
        s32 b;
        TransSpriteEntry *te;
        {
            Gfx *dl = dl_chunk_new();
            F5_PTR_SET(obj->trans_dl, Gfx, dl);
            F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl);
        }
        bi = (s32)((256.0f * mtx->tz) * (1.0f / 512.0f));
        b = (bi < 0) ? 0 : ((bi >= 0x40) ? 0x3F : bi);
        te = &((TransSpriteEntry *)child_link_walk_entries)[child_link_frame_count];
        child_link_frame_count++;
        F5_PTR_SET(te->next, TransSpriteEntry, F5_PTR_GET(g_dl_seg_buckets[frame_seg_counter].all[b], void));
        F5_PTR_SET(g_dl_seg_buckets[frame_seg_counter].all[b], void, te);
        F5_PTR_SET(te->dl, Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
        F5_PTR_SET(te->mtx, void, F5_PTR_GET(ring_write_cursor, FixedMtx));
        F5_PTR_SET(te->obj, HalObject, obj);
        te->no_solid = (has_b_alpha == 0 && has_b_opaque == 0);

        mode_flags |= 0x280000;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), mode_flags, &memo_b, &memo_a));
        CHECK_DL_CUR();
        {
            Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            gp->w0 = 0xB6000000;
            gp->w1 = 0x2200;
        }

        if (has_a_opaque != 0) {
            vtx_open();
            prev_mat = -1;
            for (bi = max_bucket; bi >= min_bucket; bi--) {
                if (((StampTableB *)&g_dl_depth_sort_buckets)->tags[bi] == g_dl_stamp_gen_tag) {
                    link = F5_PTR_GET(((StampTableB *)&g_dl_depth_sort_buckets)->heads[(u32)bi | (((u32)bi << 1) & 1U)], StampLink);
                    do {
                        rec = F5_PTR_GET(link->rec, HalSpriteNode);
                        if (!(rec->flags & 3)) {
                                    u8 tri_flags;
                            Gfx *dl;
                            i = rec->mat_idx;
                            if ((s32)i != prev_mat) {
                                CHECK_DL_CUR();
                                {
                                    Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                    gp->w0 = 0xE7000000;
                                    gp->w1 = 0;
                                }
                                material_stamp_pair_emit((u16)i, mode_flags, 4, &memo_a);
                                prev_mat = i;
                            }
                            {
                                Gfx *dl = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
                                if (32 - g_dl_vtx_batch.count <= 0) {
                                    dl = dl_vtx_batch_flush_and_open(dl, 0);
                                }
                                F5_PTR_GET(g_dl_vtx_batch.buf, VtxPos)[g_dl_vtx_batch.count] = rec->vtx;
                                vtx_idx = g_dl_vtx_batch.count++;
                                F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl);
                            }
                            inst_idx = F5_PTR_GET(texmat_table, MatSlot)[prev_mat].idx;
                            {
                                u16 fl = rec->flags;
                                tri_flags = (fl >> 10) & 1;
                                if (fl & 0x800) {
                                    tri_flags |= 2;
                                }
                                if (fl & 0x1000) {
                                    tri_flags |= 4;
                                }
                            }
                            emit_sprite_quad_inst(rec, &vtx_idx, inst_idx, tri_flags);
                        }
                        link = F5_PTR_GET(link->next, StampLink);
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        if (has_a_alpha != 0) {
            CHECK_DL_CUR();
            {
                Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                gp->w0 = 0x01020040;
                gp->w1 = (u32)&k_dl_identity_rsp_mtx;
            }
            vtx_open();
            prev_mat = -1;
            for (bi = max_bucket; bi >= min_bucket; bi--) {
                if (((StampTableB *)&g_dl_depth_sort_buckets)->tags[bi] == g_dl_stamp_gen_tag) {
                    link = F5_PTR_GET(((StampTableB *)&g_dl_depth_sort_buckets)->heads[bi], StampLink);
                    do {
                        rec = F5_PTR_GET(link->rec, HalSpriteNode);
                        if (rec->flags & 3) {
                            i = rec->mat_idx;
                            if ((s32)i != prev_mat) {
                                CHECK_DL_CUR();
                                {
                                    Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                                    gp->w0 = 0xE7000000;
                                    gp->w1 = 0;
                                }
                                material_stamp_pair_emit((u16)i, mode_flags, 0x14, &memo_a);
                                prev_mat = i;
                            }
                            F5_PTR_SET(dl_write_cursor_ptr, Gfx, texmat_cell_consumer(F5_PTR_GET(dl_write_cursor_ptr, Gfx), rec, mtx));
                        }
                        link = F5_PTR_GET(link->next, StampLink);
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        CHECK_DL_CUR();
        {
            Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            gp->w0 = 0xB8000000;
            gp->w1 = 0;
        }
    } else {
        F5_PTR_SET(obj->trans_dl, Gfx, 0);
    }

    dl_parity_buffer_set_activate();
    return 1;
}

u8 hal_BuildObjectDL(void *modelView, void *viewToModel, DrawObj *obj, void *view) {
    if (obj->flags & 0x80000) {
        f32 *p = &g_dl_prim_depth_word;
        f32 z;
        if (obj->z <= g_dl_cam_near_z) {
            z = g_dl_cam_near_z * 256.0f;
        } else {
            z = obj->z * 256.0f;
        }
        *p = (f32)(u16)(((((g_dl_persp_z_coef * z) + g_dl_persp_z_bias) / z) * 511.0f + 511.0f) * 32.0f);
    }
    if (obj->flags < 0) {
        return hal_BuildHeightmapDL(modelView, viewToModel, obj, view);
    }
    if (obj->flags & 0x40000000) {
        return bucket_record_emit(modelView, viewToModel, obj, view);
    }
    return tile_stream_emit(modelView, viewToModel, obj, view, 1);
}

static __inline__ void hal_SetFogDistance(f32 *out, f32 dist) {
    f32 z;
    u16 val;
    if (dist <= g_dl_cam_near_z) {
        z = g_dl_cam_near_z * 256.0f;
    } else {
        z = dist * 256.0f;
    }
    val = (u16)((((((g_dl_persp_z_coef * z) + g_dl_persp_z_bias) / z) * 511.0f) + 511.0f) * 32.0f);
    *out = (f32)val;
}

s32 record_emit_driver(HalFogObj *obj, Mat34Flat *parent, HalView *view) {
    Mat34Flat modelView;
    Mat34Flat viewToModel;

    if (obj->flags & 0x80000) {
        hal_SetFogDistance(&g_dl_prim_depth_word, obj->fogDist);
    }
    if (obj->flags & 0xC0000000) {
        return 0;
    }
    obj->flags = (obj->flags | 8) & ~0x10;
    if (parent == NULL) {
        hal_MtxIdentity(&modelView);
        tile_stream_emit(&modelView, NULL, obj, NULL, 0);
    } else {
        LightNode *l;
        hal_MtxInverse(&viewToModel, parent);
        hal_MtxInverse(&modelView, &view->matrix);
        hal_MtxMul(&modelView, parent, &modelView);
        for (l = F5_PTR_GET(view->lights, LightNode); l != NULL; l = F5_PTR_GET(l->next, LightNode)) {
            light_Transform(l, &viewToModel);
        }
        tile_stream_emit(&modelView, &viewToModel, obj, view, 0);
    }
    return 1;
}

u8 thng_build_dispatch(Mat34 *modelView, void *viewToModel, HalCachedObj *obj, void *view) {
    HalCachedObj *src;
    u8 ok = 1;

    if (obj->flags & 4) {
        src = F5_PTR_GET(obj->source, HalCachedObj);
        if (((StampBox *)&commit_generation_counter)->stamp == src->viewStamp) {
queue:
            if (src->solidDL != 0) {
                F5_PTR_SET(g_dl_seg_records[dl_segment_count].dl, Gfx, F5_PTR(Gfx, src->solidDL));
                F5_PTR_SET(g_dl_seg_records[dl_segment_count].mat, void, F5_PTR_GET(ring_write_cursor, FixedMtx));
                F5_PTR_SET(g_dl_seg_records[dl_segment_count].obj, void, obj);
                dl_segment_count++;
            }
            if (src->transDL != 0) {
                s32 z = (s32)(modelView->tz * 256.0f) / 512;
                s32 bucket = (z < 0) ? 0 : ((z >= 0x40) ? 0x3F : z);
                TransCachedEntry *arr = (TransCachedEntry *)child_link_walk_entries;
                TransCachedEntry *te = &arr[child_link_frame_count];
                F5_PTR_SET(te->next, TransCachedEntry, F5_PTR_GET(g_dl_seg_buckets[frame_seg_counter].all[bucket], void));
                F5_PTR_SET(g_dl_seg_buckets[frame_seg_counter].all[bucket], void, te);
                te->dl = src->transDL;
                F5_PTR_SET(te->mat, void, F5_PTR_GET(ring_write_cursor, FixedMtx));
                F5_PTR_SET(te->obj, HalCachedObj, obj);
                child_link_frame_count++;
                te->noSolid = (src->solidDL == 0);
            }
            return ok;
        } else {
            F5_PTR_SET(g_dl_cached_obj_patch_ptrs[g_dl_cached_obj_patch_count++], HalCachedObj, src);
            if (src->flags & 0x10) {
                if (src->flags & 0x260) {
                    src->flags2 &= ~0x40000000;
                    if (src->flags & 0xC0000000) {
                        if ((s32)obj->flags < 0) {
                            if (!hal_UpdateHeightmapDL(modelView, viewToModel, obj)) {
                                return 0;
                            }
                        }
                    } else {
                        if (!dl_cached_mesh_update(modelView, viewToModel, src, view)) {
                            return 0;
                        }
                    }
                    src->flags2 |= 0x20000000;
                }
                goto queue;
            } else {
                ok = hal_BuildObjectDL(modelView, viewToModel, src, view);
                if (ok != 0) {
                    src->flags2 |= 0x20000000;
                }
                return ok;
            }
        }
    } else if (obj->flags & 8) {
        if (obj->flags & 0x10) {
            if (obj->flags & 0x260) {
                if (obj->flags2 & 0x20000000) {
                    obj->flags2 &= ~0x20000000;
                    return 1;
                }
                obj->flags2 &= ~0x40000000;
                if (obj->flags & 0xC0000000) {
                    if ((s32)obj->flags < 0) {
                        if (!hal_UpdateHeightmapDL(modelView, viewToModel, obj)) {
                            return 0;
                        }
                    }
                } else {
                    if (!dl_cached_mesh_update(modelView, viewToModel, obj, view)) {
                        return 0;
                    }
                }
            }
            src = obj;
            goto queue;
        }
    }

    if (obj->flags2 & 0x20000000) {
        obj->flags2 &= ~0x20000000;
        if (((StampBox *)&commit_generation_counter)->stamp == obj->viewStamp) {
            src = F5_PTR_GET(obj->source, HalCachedObj);
            goto queue;
        }
    }
    return hal_BuildObjectDL(modelView, viewToModel, obj, view);
}

u8 hal_DrawNodeList(SceneNode *node, Mat34Flat *parent_mtx, Mat34Flat *parent_inv, ViewCtx *view) {
    Mat34Flat cur_mtx;
    Mat34Flat cur_inv;
    u8 ok = 1;
    do {
        hal_MtxMul(parent_mtx, &node->mtx, &cur_mtx);
        if (parent_inv != NULL) {
            hal_MtxInverse(&g_dl_node_inv_mtx, &node->mtx);
            hal_MtxMul(&g_dl_node_inv_mtx, parent_inv, &cur_inv);
        } else {
            hal_MtxInverse(&cur_inv, &node->mtx);
        }
        if (F5_PTR_GET(node->objs, SceneDrawLink) != NULL) {
            rsp_matrix_pack(F5_PTR_GET(ring_write_cursor, FixedMtx), &cur_mtx);
            F5_PTR_SET(g_dl_segment_light_list, SceneLightLink, F5_PTR_GET(view->lights, SceneLightLink));
            while (F5_PTR_GET(g_dl_segment_light_list, SceneLightLink) != NULL) {
                light_Transform(F5_PTR_GET(g_dl_segment_light_list, SceneLightLink), &cur_inv);
                F5_PTR_SET(g_dl_segment_light_list, SceneLightLink, F5_PTR_GET(F5_PTR_GET(g_dl_segment_light_list, SceneLightLink)->next, SceneLightLink));
            }
            F5_PTR_SET(g_dl_cur_draw_obj, SceneDrawLink, F5_PTR_GET(node->objs, SceneDrawLink));
            while (F5_PTR_GET(g_dl_cur_draw_obj, SceneDrawLink) != NULL && ok) {
                ok = thng_build_dispatch(&cur_mtx, &cur_inv, F5_PTR_GET(g_dl_cur_draw_obj, SceneDrawLink), view);
                F5_PTR_SET(g_dl_cur_draw_obj, SceneDrawLink, F5_PTR_GET(F5_PTR_GET(g_dl_cur_draw_obj, SceneDrawLink)->next, SceneDrawLink));
            }
            F5_PTR_POSTINC(ring_write_cursor, FixedMtx);
        }
        if (F5_PTR_GET(node->child, SceneNode) != NULL && ok) {
            ok = hal_DrawNodeList(F5_PTR_GET(node->child, SceneNode), &cur_mtx, &cur_inv, view);
        }
        node = F5_PTR_GET(node->next, SceneNode);
    } while (node != NULL && ok);
    return ok;
}

void dl_quad_emit(s32 unusedDl, s16 x0, s16 y0, s16 x1, s16 y1, u16 dsdx, u16 dtdy) {
    u32 s, t;
    if (y1 < 0 || x1 < 0) {
        return;
    }
    if (y0 >= (s16)(((HalDim *)&coldtbl_ptr)->h * 4) || x0 >= (s16)(((HalDim *)&coldtbl_ptr)->w * 4)) {
        return;
    }
    if (y0 < 0) {
        t = (u32)(-y0) >> 1;
        y0 = 0;
    } else {
        t = 0;
    }
    if (x0 < 0) {
        s = (u32)(-x0) >> 1;
        x0 = 0;
    } else {
        s = 0;
    }
    if (y1 > ((HalDim *)&coldtbl_ptr)->h * 4) {
        y1 = ((HalDim *)&coldtbl_ptr)->h * 4;
    }
    if (x1 > ((HalDim *)&coldtbl_ptr)->w * 4) {
        x1 = ((HalDim *)&coldtbl_ptr)->w * 4;
    }
    if (F5_PTR_GET(dl_write_cursor_ptr, Gfx) + 1 >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w0 = 0xB5000000;
        F5_PTR_GET(dl_write_cursor_ptr, Gfx)->w1 = 0;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new());
    }
    {
        Gfx *dl = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        dl[0].w0 = 0xE4000000 | ((x1 & 0xFFF) << 12) | (y1 & 0xFFF);
        dl[0].w1 = ((x0 & 0xFFF) << 12) | (y0 & 0xFFF);
        dl[1].w0 = (s << 21) | ((t << 5) & 0xFFE0);
        dl[1].w1 = (dsdx << 16) | dtdy;
        F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl + 2);
    }
}

void sprite_layer_tile_dl_emit(HalBitmap *bm, HalViewOrigin *view) {
    u8 out_a;
    u8 out_b;
    u16 dsdx;
    u16 dtdy;
    u16 max_mat;
    u16 tile;
    Gfx *dl_start;
    StampNode *node;
    u16 min_mat;
    u16 row;
    u16 col;
    u32 idx;
    StampNode *cursor;
    u16 mat;
    u32 state_mode;
    u16 base_x;
    u16 base_y;
    CoordPair *coords;
    u16 w;
    u16 h;

    cursor = stamp_tag_sweep();
    min_mat = 0xFFFF;
    max_mat = 0;
    idx = 0;
    for (row = 0; row < bm->rows; row++) {
        for (col = 0; col < bm->cols; col++) {
            tile = F5_PTR_GET(bm->tiles, u16)[idx];
            if (tile != 0xFFFF) {
#ifdef PC_PORT
                if (tile >= g_dl_mat_slot_capacity) {
                    pc_audit_note_oob_material("sprite_layer_tile_dl_emit", tile, g_dl_mat_slot_capacity);
                    idx++;
                    continue;
                }
#endif
                if (F5_PTR_GET(texmat_table, MatSlot)[tile].flags & 1) {
                    mat = F5_PTR_GET(texmat_table, MatSlot)[tile].idx + 1;
                } else {
                    mat = 0;
                }
                if (mat < min_mat) {
                    min_mat = mat;
                }
                if (max_mat < mat) {
                    max_mat = mat;
                }
                node = cursor++;
                node->x = col;
                node->y = row;
                if (F5_PTR_GET(((BitmapStampTable *)&g_dl_tex_sort_buckets)->tags, u8)[mat] == g_dl_stamp_gen_tag) {
                    F5_PTR_SET(node->next, StampNode, F5_PTR_GET(F5_PTR_GET(((BitmapStampTable *)&g_dl_tex_sort_buckets)->heads, F5_PTR_CELL(StampNode))[mat], StampNode));
                } else {
                    F5_PTR_SET(node->next, StampNode, 0);
                    F5_PTR_GET(((BitmapStampTable *)&g_dl_tex_sort_buckets)->tags, u8)[mat] = g_dl_stamp_gen_tag;
                }
                F5_PTR_SET(F5_PTR_GET(((BitmapStampTable *)&g_dl_tex_sort_buckets)->heads, F5_PTR_CELL(StampNode))[mat], StampNode, node);
            }
            idx++;
        }
    }

    F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new());
    dl_start = F5_PTR_GET(dl_write_cursor_ptr, Gfx);

    state_mode = 0x210000;
    if (!(bm->flags & 4)) {
        state_mode = 0x230000;
    }
    if (!(bm->flags & 8)) {
        state_mode |= 0x40000;
    }
    if (bm->flags & 0x20) {
        state_mode |= 0x8000;
    }
    state_mode |= bm->flags & 0x1C00000;
    state_mode |= bm->flags & 0xE000000;
    if (bm->flags & 0xC) {
        f32 z;
        f32 *prim_z_p;
        CHECK_DL_CUR();
        prim_z_p = &g_dl_prim_depth_word;
        if (bm->depth <= g_dl_cam_near_z) {
            z = g_dl_cam_near_z * 256.0f;
        } else {
            z = bm->depth * 256.0f;
        }
        *prim_z_p = (f32)((u16)(u32)(((((g_dl_persp_z_coef * z + g_dl_persp_z_bias) / z) * 511.0f) + 511.0f) * 32.0f));
        state_mode |= 0x80000;
    }

    F5_PTR_SET(dl_write_cursor_ptr, Gfx, rsp_render_state_block_build(F5_PTR_GET(dl_write_cursor_ptr, Gfx), state_mode, &out_a, &out_b));
    CHECK_DL_CUR();

    if (bm->flags & 2) {
        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xFA008000;
        gp->w1 = ((u32)bm->r << 24) | ((u32)bm->g << 16) | ((u32)bm->b << 8) | (u32)bm->a;
    } else {
        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xFA008000;
        gp->w1 = 0xFFFFFFFF;
    }

    base_x = (s32)((bm->pos_x + (f32)view->origin_x) * 4.0f);
    base_y = (s32)((bm->pos_y + (f32)view->origin_y) * 4.0f);
    dsdx = (u32)(1024.0f / bm->scale_x);
    dtdy = (u32)(1024.0f / bm->scale_y);

    if (bm->flags & 0x10) {
        coords = F5_PTR_GET(bm->coords, CoordPair);
    } else {
        u32 mat_id;
        idx = 0;
#ifdef PC_PORT
        {
            u32 ntiles = (u32)bm->rows * (u32)bm->cols;
            while (idx < ntiles && (F5_PTR_GET(bm->tiles, u16)[idx] == 0xFFFF ||
                                    F5_PTR_GET(bm->tiles, u16)[idx] >= g_dl_mat_slot_capacity)) {
                idx++;
            }
            if (idx >= ntiles) {
                w = 0;
                h = 0;
            } else {
                mat_id = F5_PTR_GET(texmat_table, MatSlot)[F5_PTR_GET(bm->tiles, u16)[idx]].idx;
                w = (u32)((f32)tex_rec_get_width(mat_id) * bm->scale_x * 4.0f);
                h = (u32)((f32)tex_rec_get_height(mat_id) * bm->scale_y * 4.0f);
            }
        }
#else
        while (F5_PTR_GET(bm->tiles, u16)[idx] == 0xFFFF) {
            idx++;
        }
        mat_id = F5_PTR_GET(texmat_table, MatSlot)[F5_PTR_GET(bm->tiles, u16)[idx]].idx;
        w = (u32)((f32)tex_rec_get_width(mat_id) * bm->scale_x * 4.0f);
        h = (u32)((f32)tex_rec_get_height(mat_id) * bm->scale_y * 4.0f);
#endif
    }

    if (!(bm->flags & 1)) {
        F5_PTR_SET(dl_renderer_table[g_dl_renderer_table_cursor++], Gfx, dl_start);
        for (mat = min_mat; mat <= max_mat; mat++) {
            if (F5_PTR_GET(((BitmapStampTable *)&g_dl_tex_sort_buckets)->tags, u8)[mat] == g_dl_stamp_gen_tag) {
                node = F5_PTR_GET(F5_PTR_GET(((BitmapStampTable *)&g_dl_tex_sort_buckets)->heads, F5_PTR_CELL(StampNode))[mat], StampNode);
                idx = node->x + node->y * bm->cols;
                tile = F5_PTR_GET(bm->tiles, u16)[idx];
                CHECK_DL_CUR();
                {
                    Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    gp->w0 = 0xE7000000;
                    gp->w1 = 0;
                }
                bucket_dl_emit(tile, state_mode, 4, &out_b, &out_a);
                while (node != 0) {
                    s16 qx;
                    s16 qy;
#ifdef PC_PORT
                    /* PC_PORT: Compute tile end coordinates directly from
                     * base + (pos + dim) * scale so adjacent tiles share exact
                     * float32->s16 boundaries without 1-px hairline seams. */
                    s16 qx_end;
                    s16 qy_end;
                    if (bm->flags & 0x10) {
                        u32 mat_id = F5_PTR_GET(texmat_table, MatSlot)[tile].idx;
                        u16 tw = tex_rec_get_width(mat_id);
                        u16 th = tex_rec_get_height(mat_id);
                        idx = node->x + node->y * bm->cols;
                        qx = base_x + (s32)((f32)coords[idx].x * bm->scale_x * 4.0f);
                        qy = base_y + (s32)((f32)coords[idx].y * bm->scale_y * 4.0f);
                        qx_end = base_x + (s32)((f32)(coords[idx].x + tw) * bm->scale_x * 4.0f);
                        qy_end = base_y + (s32)((f32)(coords[idx].y + th) * bm->scale_y * 4.0f);
                    } else {
                        u32 mat_id = F5_PTR_GET(texmat_table, MatSlot)[tile].idx;
                        f32 tw_s = (f32)tex_rec_get_width(mat_id) * bm->scale_x * 4.0f;
                        f32 th_s = (f32)tex_rec_get_height(mat_id) * bm->scale_y * 4.0f;
                        qx = base_x + (s32)(tw_s * (f32)node->x);
                        qy = base_y + (s32)(th_s * (f32)node->y);
                        qx_end = base_x + (s32)(tw_s * (f32)(node->x + 1));
                        qy_end = base_y + (s32)(th_s * (f32)(node->y + 1));
                    }
                    dl_quad_emit(F5_PTR_ADDR(F5_PTR_GET(dl_write_cursor_ptr, Gfx)), qx, qy, qx_end, qy_end, dsdx, dtdy);
#else
                    if (bm->flags & 0x10) {
                        u32 mat_id = F5_PTR_GET(texmat_table, MatSlot)[tile].idx;
                        idx = node->x + node->y * bm->cols;
                        w = (u32)((f32)tex_rec_get_width(mat_id) * bm->scale_x * 4.0f);
                        h = (u32)((f32)tex_rec_get_height(mat_id) * bm->scale_y * 4.0f);
                        qx = base_x + (s32)((f32)coords[idx].x * bm->scale_x * 4.0f);
                        qy = base_y + (s32)((f32)coords[idx].y * bm->scale_y * 4.0f);
                    } else {
                        qx = base_x + w * node->x;
                        qy = base_y + h * node->y;
                    }
                    dl_quad_emit(F5_PTR_ADDR(F5_PTR_GET(dl_write_cursor_ptr, Gfx)), qx, qy, (s16)(qx + w), (s16)(qy + h), dsdx, dtdy);
#endif
                    node = F5_PTR_GET(node->next, StampNode);
                }
            }
        }
    } else {
        BitmapNode *bn;
        idx = 0;
        if (bm->flags & 0xC) {
            idx = (s32)(bm->depth * 256.0f * (1.0f / 1024.0f));
            idx = (idx >= 32) ? 31 : idx;
        }
        bn = &g_dl_xlu_sprite_draw_nodes[stamp_index];
        stamp_index++;
        F5_PTR_SET(bn->next, BitmapNode, F5_PTR_GET(g_dl_seg_buckets[frame_seg_counter].split.ovl[idx], void));
        F5_PTR_SET(g_dl_seg_buckets[frame_seg_counter].split.ovl[idx], void, bn);
        F5_PTR_SET(bn->dl, Gfx, dl_start);

        for (mat = min_mat; mat <= max_mat; mat++) {
            if (F5_PTR_GET(((BitmapStampTable *)&g_dl_tex_sort_buckets)->tags, u8)[mat] == g_dl_stamp_gen_tag) {
                node = F5_PTR_GET(F5_PTR_GET(((BitmapStampTable *)&g_dl_tex_sort_buckets)->heads, F5_PTR_CELL(StampNode))[mat], StampNode);
                idx = node->x + node->y * bm->cols;
                tile = F5_PTR_GET(bm->tiles, u16)[idx];
                CHECK_DL_CUR();
                {
                    Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
                    gp->w0 = 0xE7000000;
                    gp->w1 = 0;
                }
                material_stamp_pair_emit(tile, state_mode, 4, &out_b);
                while (node != 0) {
                    s16 qx;
                    s16 qy;
#ifdef PC_PORT
                    /* PC_PORT: Compute tile end coordinates directly from
                     * base + (pos + dim) * scale so adjacent tiles share exact
                     * float32->s16 boundaries without 1-px hairline seams. */
                    s16 qx_end;
                    s16 qy_end;
                    if (bm->flags & 0x10) {
                        u32 mat_id = F5_PTR_GET(texmat_table, MatSlot)[tile].idx;
                        u16 tw = tex_rec_get_width(mat_id);
                        u16 th = tex_rec_get_height(mat_id);
                        idx = node->x + node->y * bm->cols;
                        qx = base_x + (s32)((f32)coords[idx].x * bm->scale_x * 4.0f);
                        qy = base_y + (s32)((f32)coords[idx].y * bm->scale_y * 4.0f);
                        qx_end = base_x + (s32)((f32)(coords[idx].x + tw) * bm->scale_x * 4.0f);
                        qy_end = base_y + (s32)((f32)(coords[idx].y + th) * bm->scale_y * 4.0f);
                    } else {
                        u32 mat_id = F5_PTR_GET(texmat_table, MatSlot)[tile].idx;
                        f32 tw_s = (f32)tex_rec_get_width(mat_id) * bm->scale_x * 4.0f;
                        f32 th_s = (f32)tex_rec_get_height(mat_id) * bm->scale_y * 4.0f;
                        qx = base_x + (s32)(tw_s * (f32)node->x);
                        qy = base_y + (s32)(th_s * (f32)node->y);
                        qx_end = base_x + (s32)(tw_s * (f32)(node->x + 1));
                        qy_end = base_y + (s32)(th_s * (f32)(node->y + 1));
                    }
                    dl_quad_emit(F5_PTR_ADDR(F5_PTR_GET(dl_write_cursor_ptr, Gfx)), qx, qy, qx_end, qy_end, dsdx, dtdy);
#else
                    if (bm->flags & 0x10) {
                        u32 mat_id = F5_PTR_GET(texmat_table, MatSlot)[tile].idx;
                        idx = node->x + node->y * bm->cols;
                        w = (u32)((f32)tex_rec_get_width(mat_id) * bm->scale_x * 4.0f);
                        h = (u32)((f32)tex_rec_get_height(mat_id) * bm->scale_y * 4.0f);
                        qx = base_x + (s32)((f32)coords[idx].x * bm->scale_x * 4.0f);
                        qy = base_y + (s32)((f32)coords[idx].y * bm->scale_y * 4.0f);
                    } else {
                        qx = base_x + w * node->x;
                        qy = base_y + h * node->y;
                    }
                    dl_quad_emit(F5_PTR_ADDR(F5_PTR_GET(dl_write_cursor_ptr, Gfx)), qx, qy, (s16)(qx + w), (s16)(qy + h), dsdx, dtdy);
#endif
                    node = F5_PTR_GET(node->next, StampNode);
                }
            }
        }
    }

    CHECK_DL_CUR();
    {
        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xB8000000;
        gp->w1 = 0;
    }
}

void sprite_render_dispatch(Node *list, void *view, u8 isBack) {
    if (list != NULL) {
        if (isBack) {
            dl_seg_record_table[frame_seg_counter].hook2Start = F5_BE_SUBWORD_U16(g_dl_renderer_table_cursor, g_dl_renderer_table_cursor_lo);
        } else {
            dl_seg_record_table[frame_seg_counter].hook1Start = F5_BE_SUBWORD_U16(g_dl_renderer_table_cursor, g_dl_renderer_table_cursor_lo);
        }
        while (list != NULL) {
            sprite_layer_tile_dl_emit(list, view);
            list = F5_PTR_GET(list->next, Node);
        }
        if (isBack) {
            dl_seg_record_table[frame_seg_counter].hook2End = F5_BE_SUBWORD_U16(g_dl_renderer_table_cursor, g_dl_renderer_table_cursor_lo);
        } else {
            dl_seg_record_table[frame_seg_counter].hook1End = F5_BE_SUBWORD_U16(g_dl_renderer_table_cursor, g_dl_renderer_table_cursor_lo);
        }
    } else {
        if (isBack) {
            dl_seg_record_table[frame_seg_counter].hook2Start = 0;
            dl_seg_record_table[frame_seg_counter].hook2End = 0;
        } else {
            dl_seg_record_table[frame_seg_counter].hook1Start = 0;
            dl_seg_record_table[frame_seg_counter].hook1End = 0;
        }
    }
}

u8 dl_segment_begin(HalViewPass *view) {
    FixedMtx scale_mtx;
    Vp_t vp;
    u16 persp_norm;
    f64 frame_pad;
    f32 z0;
    f32 fog_near;
    f32 z1;
    f32 fog_far;
    f32 diff;
    f32 asp;
    f32 fz_val;
    f32 wf;
    f32 blk;
    f64 wd;
    f64 d0;

#ifdef PC_PORT
    /* On N64 MIPS GCC 2.8.1, function arguments were evaluated right-to-left so
     * the side-effecting comma expressions in args 5 and 6 initialized `asp`
     * before arg 4 was read; on modern PC compilers argument evaluation order
     * is unspecified (typically left-to-right on x86-64), so compute `asp`
     * explicitly before calling guPerspective. */
    asp = ((f32)view->width / (f32)view->height)
        * ((f32)((HalCtxPass *)&coldtbl_ptr)->full_h / (f32)((HalCtxPass *)&coldtbl_ptr)->w)
        * ((HalCtxPass *)&coldtbl_ptr)->aspect;
    guPerspective(
        F5_PTR_GET(ring_write_cursor, FixedMtx),
        &persp_norm,
        view->fov,
        asp,
        view->near_z * 256.0f,
        view->far_z * 256.0f,
        1.0f
    );
#else
    guPerspective(
        F5_PTR_GET(ring_write_cursor, FixedMtx),
        &persp_norm,
        view->fov,
        asp,
        (asp = ((f32)view->width / (f32)view->height) * (wf = (f32)((HalCtxPass *)&coldtbl_ptr)->full_h / (wf = (f32)(wd = (f64)((HalCtxPass *)&coldtbl_ptr)->w))), view->near_z * 256.0f),
        (((((u32)view << 1) & 1U) ? (rec_edge_lo_a = 0) : 0),
         asp = asp * ((HalCtxPass *)&coldtbl_ptr)->aspect,
         ((((u32)&coldtbl_ptr << 1) & 1U) ? (rec_span_lo_b = 0) : 0),
         fz_val = view->far_z,
         (((F5_PTR_ADDR(F5_PTR_GET(ring_write_cursor, FixedMtx)) << 1) & 1U) ? (blk = view->fov, g_dl_cam_near_z = fz_val, g_dl_cam_far_z = blk) : 0.0f),
         (fz_val = fz_val * 256.0f)),
        1.0f
    );
#endif
    guScale(&scale_mtx, 1.0f, 1.0f, -1.0f);
    guMtxCatL(&scale_mtx, F5_PTR_GET(ring_write_cursor, FixedMtx), F5_PTR_GET(ring_write_cursor, FixedMtx));

    g_dl_cam_near_z = view->near_z;
    g_dl_cam_far_z = view->far_z;

    rec_edge_lo_a = view->center_x - view->width / 2;
    rec_span_lo_b = view->center_y - view->height / 2;
    rec_edge_hi_a = view->center_x + view->width / 2 - 1;

#ifdef PC_PORT
    /* On N64 BE, guMtxF2L packs column pairs (c0,c1) and (c2,c3) into 32-bit
     * words so FixedMtx->i[r][2]/f[r][2] hold column 2 (the upper halfword).
     * On PC LE, the upper halfword of each packed u32 pair sits at index c^1
     * (i[r][3]/f[r][3]); reading [2] read m[2][3]/m[3][3] instead of z_coef
     * and z_bias, collapsing fog_near == fog_far and disabling all distance fog. */
    g_dl_persp_z_coef = (f32)(((s32)F5_PTR_GET(ring_write_cursor, FixedMtx)->i[2][3] << 16) | F5_PTR_GET(ring_write_cursor, FixedMtx)->f[2][3]) * (1.0f / 65536.0f);
    g_dl_persp_z_bias = (f32)(((s32)F5_PTR_GET(ring_write_cursor, FixedMtx)->i[3][3] << 16) | F5_PTR_GET(ring_write_cursor, FixedMtx)->f[3][3]) * (1.0f / 65536.0f);
#else
    g_dl_persp_z_coef = (f32)(((s32)F5_PTR_GET(ring_write_cursor, FixedMtx)->i[2][2] << 16) | F5_PTR_GET(ring_write_cursor, FixedMtx)->f[2][2]) * (1.0f / 65536.0f);
    g_dl_persp_z_bias = (f32)(((s32)F5_PTR_GET(ring_write_cursor, FixedMtx)->i[3][2] << 16) | F5_PTR_GET(ring_write_cursor, FixedMtx)->f[3][2]) * (1.0f / 65536.0f);
#endif
    rec_span_hi_b = view->center_y + view->height / 2 - 1;

    dl_seg_record_table[frame_seg_counter].solidStart = (u16)dl_segment_count;

    vp.vscale[0] = (view->width * 4) >> 1;
    vp.vscale[1] = (view->height * 4) >> 1;
    vp.vscale[2] = 511;
    vp.vscale[3] = 0;
    vp.vtrans[0] = view->center_x << 2;
    vp.vtrans[1] = view->center_y << 2;
    vp.vtrans[2] = 511;
    vp.vtrans[3] = 0;

    F5_PTR_SET(dl_write_cursor_ptr, Gfx, dl_chunk_new());
    F5_PTR_SET(g_dl_seg_records[dl_segment_count].dl, Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
    F5_PTR_SET(g_dl_seg_records[dl_segment_count].mat, void, NULL);
    F5_PTR_SET(g_dl_seg_records[dl_segment_count].obj, void, NULL);
    dl_segment_count++;

    {
        Gfx *gp;
        gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xE7000000;
        gp->w1 = 0;

        gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xE6000000;
        gp->w1 = 0;

        gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xE8000000;
        gp->w1 = 0;

        gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0x01030040;
        gp->w1 = F5_PTR_ADDR(F5_PTR_POSTINC(ring_write_cursor, FixedMtx));

        gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xBC00000E;
        gp->w1 = persp_norm;

        gp = F5_PTR_GET(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0x03800000;
        gp->w1 = 0;
        gp[1].w0 = ((u32)(u16)vp.vscale[0] << 16) | (u16)vp.vscale[1];
        gp[1].w1 = ((u32)(u16)vp.vscale[2] << 16) | (u16)vp.vscale[3];
        gp[2].w0 = ((u32)(u16)vp.vtrans[0] << 16) | (u16)vp.vtrans[1];
        gp[2].w1 = ((u32)(u16)vp.vtrans[2] << 16) | (u16)vp.vtrans[3];
        F5_PTR_ADD(dl_write_cursor_ptr, Gfx, 3);
    }

    z0 = ((HalCtxPass *)&coldtbl_ptr)->fog_start;
    if (z0 <= g_dl_cam_near_z) {
        z0 = g_dl_cam_near_z * 256.0f;
    } else {
        z0 = z0 * 256.0f;
    }
    z0 = (g_dl_persp_z_coef * z0 + g_dl_persp_z_bias) / z0;
    if (z0 < -1.0f) {
        fog_near = 0.0f;
    } else {
        fog_near = (z0 + 1.0f) * 0.5f;
    }

    z1 = ((HalCtxPass *)&coldtbl_ptr)->fog_end;
    if (z1 <= g_dl_cam_near_z) {
        z1 = g_dl_cam_near_z * 256.0f;
    } else {
        z1 = z1 * 256.0f;
    }
    z1 = (g_dl_persp_z_coef * z1 + g_dl_persp_z_bias) / z1;
    if (z1 < -1.0f) {
        fog_far = 0.0f;
    } else {
        fog_far = (z1 + 1.0f) * 0.5f;
    }

    if (fog_far <= fog_near) {
        fog_near = fog_far - 0.0001;
    }
    diff = fog_far - fog_near;

    {
        Gfx *gp;
        gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xBC000008;
        gp->w1 = (s32)((0.5f / diff) * 65536.0f);

        gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xBC00000A;
        gp->w1 = (s32)(((0.5f - fog_near) / diff) * 65536.0f);

        gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xF8000000;
        gp->w1 = ((u32)((HalCtxPass *)&coldtbl_ptr)->clear.fields.fog_r << 24) | ((u32)((HalCtxPass *)&coldtbl_ptr)->fog_g << 16) | ((u32)((HalCtxPass *)&coldtbl_ptr)->fog_b << 8) | 0xFF;
    }

    if (((HalCtxPass *)&coldtbl_ptr)->dup_fb != 0) {
        F5_PTR_SET(dl_segment_addr_stack[g_dl_segment_stack_count++], Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
    }

    {
        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xED000000;
        gp->w1 = (((s32)((f32)((HalCtxPass *)&coldtbl_ptr)->w * 4.0f) & 0xFFF) << 12) | ((s32)((f32)((HalCtxPass *)&coldtbl_ptr)->h * 4.0f) & 0xFFF);
    }

    if (((HalCtxPass *)&coldtbl_ptr)->clear.fields.clear_en != 0 && (((HalCtxPass *)&coldtbl_ptr)->clear.clear_flags & 0x00FFFF00) != 0) {
        dl_cmd_append(((HalCtxPass *)&coldtbl_ptr)->clear.fields.clear_color, ((HalCtxPass *)&coldtbl_ptr)->clear.fields.clear_depth);
    } else {
        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xFE000000;
        gp->w1 = ((HalCtxPass *)&coldtbl_ptr)->zbuf + 0x80000000;

        F5_PTR_SET(g_dl_fb_patch_cmd_ptrs[g_dl_fb_patch_cmd_count++], Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
        if (((HalCtxPass *)&coldtbl_ptr)->bpp >= 24) {
            Gfx *gp2 = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            gp2->w0 = 0xFF180000 | ((((HalCtxPass *)&coldtbl_ptr)->w - 1) & 0xFFF);
            gp2->w1 = 0;
        } else {
            Gfx *gp2 = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
            gp2->w0 = 0xFF100000 | ((((HalCtxPass *)&coldtbl_ptr)->w - 1) & 0xFFF);
            gp2->w1 = 0;
        }
    }

    if (g_coldtbl_clear_pass_en != 0) {
        g_coldtbl_clear_pass_en = 0;
        frame_bucket_splicer();
    }

    CHECK_DL_CUR();
    {
        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xE7000000;
        gp->w1 = 0;
    }
    CHECK_DL_CUR();

    if (((HalCtxPass *)&coldtbl_ptr)->dup_fb != 0) {
        F5_PTR_SET(dl_segment_addr_stack[g_dl_segment_stack_count++], Gfx, F5_PTR_GET(dl_write_cursor_ptr, Gfx));
    }

    {
        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xED000000
            | ((rec_edge_lo_a >= 0) ? (((s32)((f32)(u16)rec_edge_lo_a * 4.0f) & 0xFFF) << 12) : 0)
            | ((rec_span_lo_b >= 0) ? ((s32)((f32)(u16)rec_span_lo_b * 4.0f) & 0xFFF) : 0);
        gp->w1 = (((s32)((((u16)rec_edge_hi_a < ((HalCtxPass *)&coldtbl_ptr)->w) ? (f32)(u16)rec_edge_hi_a : (f32)(((HalCtxPass *)&coldtbl_ptr)->w - 1)) * 4.0f) & 0xFFF) << 12)
            | ((s32)((((u16)rec_span_hi_b < ((HalCtxPass *)&coldtbl_ptr)->h) ? (f32)(u16)rec_span_hi_b : (f32)(((HalCtxPass *)&coldtbl_ptr)->h - 1)) * 4.0f) & 0xFFF);
    }

    {
        Gfx *gp = F5_PTR_POSTINC(dl_write_cursor_ptr, Gfx);
        gp->w0 = 0xB8000000;
        gp->w1 = 0;
    }

    if (F5_PTR_GET(view->root, void) != 0) {
        hal_MtxInverse(&g_dl_view_inv_mtx, view->mtx);
        if (!hal_DrawNodeList(F5_PTR_GET(view->root, void), view->mtx, 0, view)) {
            return 0;
        }
    }

    if (((u32)view << 1) & 1U) {
        hal_MtxInverse(&frame_pad, &frame_pad);
        d0 = (f64)view->fov;
        wd = (f64)view->near_z;
        wf = (f32)(d0 + wd);
        g_dl_cam_near_z = wf;
    }
    dl_seg_record_table[frame_seg_counter].solidEnd = (u16)dl_segment_count;
    sprite_render_dispatch(F5_PTR_GET(view->bm0, void), view, 0);
    sprite_render_dispatch(F5_PTR_GET(view->bm1, void), view, 1);

    frame_seg_counter++;
    ((HalCtxPass *)&coldtbl_ptr)->frame_counter++;
    if (((HalCtxPass *)&coldtbl_ptr)->frame_counter == 0) {
        ((HalCtxPass *)&coldtbl_ptr)->frame_counter = 1;
    }
    return 1;
}

u8 coldtbl_init_caller(s16 width, s16 height, s16 padTop, s16 padBottom, s16 bpp, void *fbPtrs, s32 depthBuf, DLChunkBuf *chunkArena, u32 chunkArenaSize, s32 *ringPtrs, s32 mtxBufBase, s32 mtxBufSize, s32 fifoBase, s32 fifoSize, u32 flags, u8 swapMode, u16 maxMat, u16 maxTex) {
    MatTmpl tmpl;
    s32 i;
    u32 u;
    DLChunkBuf *chunk;
    DLChunkBuf *prev;
    DLChunkBuf *end;

    coldtbl_ptr.width = width;
    coldtbl_ptr.height = height;
    coldtbl_ptr.modeHeight = height + padTop + padBottom;
    coldtbl_ptr.bpp = bpp;
    if (!(flags & 0x200)) {
        coldtbl_ptr.depthBuf = depthBuf;
    } else {
        coldtbl_ptr.depthBuf = 0;
    }

    coldtbl_ptr.aaMode = coldtbl_ptr.aaModeSaved = (flags & 1) ? 1 : ((flags & 2) ? 2 : 0);

    coldtbl_ptr.fbSlotSel = (flags >> 2) & 1;
    coldtbl_ptr.gammaEnable = (flags >> 5) & 1;
    coldtbl_ptr.ditherFilter = (flags >> 3) & 1;
    coldtbl_ptr.divotEnable = (flags >> 4) & 1;
    coldtbl_ptr.interlaceEn = (flags >> 6) & 1;
    coldtbl_ptr.dupFbFlag = (flags >> 7) & 1;
    coldtbl_ptr.modeCode = (flags >> 8) & 1;
    coldtbl_ptr.mtxBufBase = mtxBufBase;
    coldtbl_ptr.mtxBufEnd = mtxBufBase + mtxBufSize;
    coldtbl_ptr.maxMat = maxMat;
    coldtbl_ptr.aspect = 1.3333334f;

    F5_PTR_SET(texmat_table, MatSlot, heap_alloc(coldtbl_ptr.maxMat * 4, 0));
    if (!(flags & 0x1000)) {
        F5_PTR_SET(g_dl_mat_props_table, u8, heap_alloc(coldtbl_ptr.maxMat * 0x10, 0));
    } else {
        F5_PTR_SET(g_dl_mat_props_table, u8, NULL);
    }
    if (!(flags & 0x800)) {
        F5_PTR_SET(g_dl_mat_name_table, void, heap_alloc(g_dl_mat_slot_capacity * 0x10, 0));
    } else {
        F5_PTR_SET(g_dl_mat_name_table, void, NULL);
    }

    for (i = 0; i < coldtbl_ptr.maxMat; i++) {
        F5_PTR_GET(texmat_table, MatSlot)[i].flags = 0;
    }

    tmpl.flags = 2;
    {
        typedef struct { u32 a, b, c; } Str12;
        *(Str12 *)tmpl.name = *(const Str12 *)"mat_default";
    }
    if (hal_MaterialCreateAuto(&tmpl, 0, 1) == 0xFFFF) {
        return 0;
    }

    {
        s32 n = coldtbl_ptr.maxMat + 1;
        coldtbl_ptr.texBuckets = n * 2;
        coldtbl_ptr.sortPoolScale = ((u32)(n * 2) / 255U) + 2;
        F5_PTR_SET(((TexBucketMem *)&g_dl_tex_sort_buckets)->heads, void, heap_alloc(n * 8, 0));
    }
    F5_PTR_SET(((TexBucketMem *)&g_dl_tex_sort_buckets)->stamps, u8, heap_alloc(coldtbl_ptr.texBuckets, 0));

    coldtbl_ptr.ringBank = 0;
    coldtbl_ptr.mtxRingAddr0 = ringPtrs[0];
    F5_PTR_SET(ushort_tbl_p, ClearRectList, NULL);
    ((StampGenTagView *)&g_dl_stamp_gen_tag)->tag = 1;
    coldtbl_ptr.mtxRingAddr1 = ringPtrs[1];
    coldtbl_ptr.clearColor = ((flags >> 9) ^ 1) & 1;
    coldtbl_ptr.fogR = 0xFF;
    coldtbl_ptr.fogG = 0xFF;
    coldtbl_ptr.fogB = 0xFF;
    coldtbl_ptr.maxRingEntries = 0x40;
    coldtbl_ptr.gfxTaskActive = 0;
    coldtbl_ptr.clearR = 0;
    coldtbl_ptr.clearG = 0;
    coldtbl_ptr.clearB = 0;
    coldtbl_ptr.clearEn = 1;
    coldtbl_ptr.clearDepth = 1;
    coldtbl_ptr.fogNear = 400.0f;
    coldtbl_ptr.fogFar = 720.0f;
    coldtbl_ptr.curFbIndex = 0;
    coldtbl_ptr.clipRectEnabled = 0;
    coldtbl_ptr.frameFlags = 0;
    vi_latch_cfg_entries.fifoBase = fifoBase;
    coldtbl_ptr.rdpBusy = coldtbl_ptr.gfxTaskActive;
    coldtbl_ptr.gfxTaskPending = 0;
    { s32 endBase = fifoBase - 0x10; vi_latch_cfg_entries.fifoEnd = endBase + fifoSize; }
    coldtbl_ptr.rspTaskActive = coldtbl_ptr.gfxTaskPending;
    coldtbl_ptr.rspTaskState = 0;

    for (u = 0; u < coldtbl_ptr.texBuckets; u++) {
        F5_PTR_GET(((TexBucketMem *)&g_dl_tex_sort_buckets)->stamps, u8)[u] = 0;
    }
    stamp_tag_cursor_a = 0;
    for (u = 0; u < 0x400; u++) {
        ((DepthBucketMem *)&g_dl_depth_sort_buckets)->stamps[u] = 0;
    }
    if ((u << 1) & 1U) { stamp_tag_cursor_b = 1; }
    stamp_tag_cursor_b = 0;
    coldtbl_init(maxTex, maxTex);

    chunk = chunkArena;
    end = chunkArena + (chunkArenaSize / sizeof(DLChunkBuf));
    prev = NULL;
    while (chunk < end) {
        F5_PTR_SET(chunk->prev, DLChunkBuf, prev);
        prev = chunk;
        F5_PTR_SET(chunk->next, DLChunkBuf, chunk + 1);
        chunk++;
    }
    F5_PTR_SET(chunk[-1].next, DLChunkBuf, NULL);
    F5_PTR_SET(dl_arena_freelist_pp, DLChunk, (DLChunk *)chunkArena);

    {
        u8 k;
        for (k = 0; k < 2; k++) {
            F5_PTR_SET(g_dl_parity_chunk_heads[k], DLChunk, NULL);
            F5_PTR_SET(g_dl_vtx_chunk_heads[k], DLChunk, NULL);
            F5_PTR_SET(g_dl_col_chunk_heads[k], DLChunk, NULL);
            F5_PTR_SET(g_dl_patch_chunk_heads[k], DLChunk, NULL);
            F5_PTR_SET(g_dl_poly_chunk_heads[k], DLChunk, NULL);
        }
    }
    g_dl_uncache_slot_count = 0;
    commit_generation_counter = 1;
    mem_fill_byte_fast(g_dl_vtx_slot_hash_tbl, 0, 0x1000);
    for (i = 31; i >= 0; i--) {
        dl_vertex_slot_hash_hash_entries[i].stamp = 0;
    }
    vtx_cache_gen_w = 1;
    g_dl_vtx_hash_gc_cursor = 0;
    coldtbl_ptr.cpuFrameTicks = 0;
    g_vi_prev_timestamp.lastTime = -1;
    g_vi_prev_timestamp.prevRetraceTime = -1;
    g_vi_prev_timestamp.retraceDeltaTicks = 0;
    coldtbl_ptr.taskWaitState = 0;
    return 1;
}

s32 vi_mode_apply_with_coldtbl(s16 width, s16 height, u16 padTop, u16 padBottom, s16 bpp, void *fbPtrs, s32 depthBuf, s32 chunkArenaAddr, s32 chunkArenaSize, s32 *ringPtrs, s32 mtxBufBase, s32 mtxBufSize, s32 fifoBase, s32 fifoSize, u32 flags, u8 swapMode, u16 maxMat, u16 maxTex) {
    mix_tweak_word_pair_zero();
    vi_sealed_frame_clear();
    vi_mode_record_setup(width, height, padTop, padBottom, bpp,
        (flags >> 2) & 1, (flags >> 3) & 1, (flags >> 4) & 1,
        (flags >> 5) & 1, (flags >> 6) & 1, (flags >> 7) & 1,
        (flags >> 8) & 1, bpp >= 0x18, fbPtrs, swapMode, 0);
    if (!coldtbl_init_caller(width, height, padTop, padBottom, bpp, fbPtrs, depthBuf, F5_PTR(DLChunkBuf, chunkArenaAddr), chunkArenaSize, ringPtrs, mtxBufBase, mtxBufSize, fifoBase, fifoSize, flags, swapMode, maxMat, maxTex)) {
        return 0;
    }
    coldtbl_node_pool_init();
    F5_PTR_SET(vi_latch_cfg_entries.yieldBuf, void, heap_alloc(0x1000, 0x80));
    vi_latch_cfg_entries.yieldBufSize = 0xC00;
    return 1;
}

s32 vi_mode_reinit_with_coldtbl(s16 width, s16 height, u16 padTop, u16 padBottom, s32 bpp, void *fbPtrs, s32 depthBuf, s32 chunkArenaAddr, s32 chunkArenaSize, s32 *ringPtrs, s32 mtxBufBase, s32 mtxBufSize, s32 fifoBase, s32 fifoSize, u32 flags, u8 swapMode, u16 maxMat, u16 maxTex) {
    s32 swapModeVal;

    present_barrier_and_frame_record_drain();
    fb_display_mode_reinit_cycle();
    dc0_lock_round();
    mix_tweak_word_pair_zero();
    vi_sealed_frame_clear();
    swapModeVal = swapMode;
    vi_mode_record_setup(width, height, padTop, padBottom, (s32) (s16) bpp, (flags >> 2) & 1, (flags >> 3) & 1, (flags >> 4) & 1, (flags >> 5) & 1, (flags >> 6) & 1, (flags >> 7) & 1, (flags >> 8) & 1, (s16) bpp >= 0x18, fbPtrs, swapModeVal, 1);
    if (coldtbl_init_caller(width, height, (s16)padTop, (s16)padBottom, (s32) (s16) bpp, fbPtrs, depthBuf, F5_PTR(DLChunkBuf, chunkArenaAddr), chunkArenaSize, ringPtrs, mtxBufBase, mtxBufSize, fifoBase, fifoSize, flags, swapModeVal, maxMat, maxTex) & 0xFF) {
        if (coldtbl_cache_reset() & 0xFF) {
            debug_font_init(g_boot_debug_font_ctx);
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 hal_Shutdown(void) {
    hal_TexFreeAll();
    heap_free(F5_PTR_GET(texmat_table, MatSlot));
    if (F5_PTR_GET(g_dl_mat_props_table, u8) != NULL) {
        heap_free(F5_PTR_GET(g_dl_mat_props_table, u8));
    }
    if (F5_PTR_GET(g_dl_mat_name_table, void) != NULL) {
        heap_free(F5_PTR_GET(g_dl_mat_name_table, void));
    }
    heap_free(F5_PTR_GET(g_dl_tex_sort_buckets.heads, F5Ptr32));
    heap_free(F5_PTR_GET(g_dl_tex_sort_buckets.stamps, u8));
    vi_mode_blank_and_retrace_wait();
    return 1;
}

s32 dc0_retry_wait(void) {
    vi_sealed_frame_wait();
    g_heap_tertiary_inhibit_flag = 1;
    heap_tertiary_region_ptr_zero();
    return 1;
}

s32 frame_counter_reset(void) {
    s32 i, j;
    dl_frame_consume();
    dl_segment_count = 0;
    child_link_frame_count = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x40; j++) {
            F5_PTR_SET(g_dl_seg_buckets[i].split.trans[j], void, NULL);
        }
        for (j = 0; j < 0x20; j++) {
            F5_PTR_SET(g_dl_seg_buckets[i].split.ovl[j], void, NULL);
        }
    }
    g_dl_renderer_table_cursor = 0;
    stamp_index = 0;
    frame_seg_counter = 0;
    return 1;
}

static __inline__ UncacheSlotWords *alloc_slot(void) {
    if (g_dl_uncache_slot_count < 0x40) {
        return (UncacheSlotWords *)&g_dl_uncache_slots[g_dl_uncache_slot_count++];
    }
    return NULL;
}

s32 desc_chunk_list_append(HalObj *obj) {
    UncacheSlotWords *slot;
    if (obj->flags & 0x10) {
        slot = alloc_slot();
        if (slot != NULL) {
            slot->dlHead = obj->dlHead;
            slot->vtxHead0 = obj->vtxHead0;
            slot->vtxHead1 = obj->vtxHead1;
            slot->colHead0 = obj->colHead0;
            slot->colHead1 = obj->colHead1;
            slot->polyHead = obj->polyHead;
            slot->patchHead = obj->patchHead;
            obj->flags &= ~0x18;
            return 1;
        }
    }
    return 0;
}

s32 node_pending_pair_clear(HalObject *obj) {
    obj->cacheFlags = 0;
    obj->frame_id = 0;
    return 1;
}

s32 dl_tex_cache_flush(void) {
    free_list_pair_push();
    return 1;
}

s32 dl_color_store_and_coldtbl_gradient_set(s8 r, s8 g, s8 b, f32 fogNear, f32 fogDensity) {
    HalCtxFogRange *c = (HalCtxFogRange *)&coldtbl_ptr;
    c->r = r;
    c->g = g;
    c->b = b;
    c->fogNear = fogNear;
    c->fogFar = (32.0f / fogDensity) + fogNear;
    return 1;
}

s32 dl_color_bytes_store(s8 r, s8 g, s8 b) {
    HalCtxFogColor *c = (HalCtxFogColor *)&coldtbl_ptr;
    c->r = r;
    c->g = g;
    c->b = b;
    return 1;
}

s32 tex_alt_state_flag_set(u8 enabled) {
    g_coldtbl_tex_state_alt_flag = enabled;
    return 1;
}

s32 color_rgb_bytes_store(s8 r, s8 g, s8 b) {
    HalCtxClearColor *c = (HalCtxClearColor *)&coldtbl_ptr;
    c->r = r;
    c->g = g;
    c->b = b;
    return 1;
}

s32 Model_InitSystem(u8 clearPassEnable) {
    g_coldtbl_clear_pass_en_b2 = clearPassEnable;
    return 1;
}

s32 dl_append_rect_arg_b_set(u8 clearDepth) {
    dl_append_rect_arg_b = clearDepth;
    return 1;
}

s32 dl_append_rect_arg_a_set(u8 clearColor) {
    dl_append_rect_arg_a = clearColor;
    return 1;
}

s32 dl_ushort_table_ptr_set(ClearRectList *rectList) {
    F5_PTR_SET(ushort_tbl_p, ClearRectList, rectList);
    return 1;
}

s32 hal_SetClearRect(s8 mode, s16 x0, s16 y0, s16 x1, s16 y1, s8 r, s8 g, s8 b) {
    HalCtxClipColor *c = (HalCtxClipColor *)&coldtbl_ptr;
    c->enabled = 1;
    c->x0 = x0;
    c->y0 = y0;
    c->x1 = x1;
    c->mode = mode;
    c->count = 0;
    c->r = r;
    c->g = g;
    c->b = b;
    c->y1 = y1;
    return 1;
}

s32 hal_ClearRectOff(void) {
    g_coldtbl_clear_rect_en = 0;
    return 1;
}

s32 hal_SetDefaultRenderMode(s32 modeIdx) {
    render_state_cmd_operand_a = render_state_operand_sel_tbl_a[(u8)modeIdx];
    return 1;
}

s32 hal_IsRenderReady(s32 modeIdx) {
    render_state_cmd_operand_b = render_state_operand_sel_tbl_b[(u8)modeIdx];
    return 1;
}

void dl_aspect_ratio_set(f32 aspect) {
    g_dl_aspect_ratio = aspect;
}

s32 audio_callback_slot_claim(void *cb) {
    HalCtxSlots *c = (HalCtxSlots *)&coldtbl_ptr;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (F5_PTR_GET(c->arr[i], void) == NULL) {
            F5_PTR_SET(c->arr[i], void, cb);
            return 1;
        }
    }
    return 0;
}

void coldtbl_f64_slots_zero_first_match(void *cb) {
    HalCtxSlots *c = (HalCtxSlots *)&coldtbl_ptr;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (F5_PTR_GET(c->arr[i], void) == cb) {
            F5_PTR_SET(c->arr[i], void, NULL);
            return;
        }
    }
}

void coldtbl_f64_slots_zero_all(void) {
    HalCtxSlots *c = (HalCtxSlots *)&coldtbl_ptr;
    s32 i;
    for (i = 3; i >= 0; i--) {
        F5_PTR_SET(c->arr[i], void, NULL);
    }
}

void free_list_pair_unlink(DLChunk *headChunk) {
    DLChunk *tail;
    DLChunk *head;
    if (headChunk != NULL) {
        tail = headChunk;
        while (F5_PTR_GET(tail->next, DLChunk) != NULL) {
            tail = F5_PTR_GET(tail->next, DLChunk);
        }
        head = F5_PTR_GET(dl_arena_freelist_pp, DLChunk);
        F5_PTR_SET(tail->next, DLChunk, head);
        if (head != NULL) {
            F5_PTR_SET(head->prev, DLChunk, tail);
        }
        F5_PTR_SET(dl_arena_freelist_pp, DLChunk, headChunk);
        F5_PTR_SET(headChunk->prev, DLChunk, NULL);
    }
}

s32 coldtbl_record_bytes_total(void) {
    DLChunkLink *cur = (DLChunkLink *)F5_PTR_GET(dl_arena_freelist_pp, DLChunk);
    s32 total = 0;
    while (cur != NULL) {
        total += 0x108;
        cur = F5_PTR_GET(cur->next, DLChunkLink);
    }
    return total;
}

DLChunk *dl_chunk_pop(void) {
    DLChunk *res = F5_PTR_GET(dl_arena_freelist_pp, DLChunk);
    if (res == NULL) {
        prepend_chain(coldtbl_reclaim_one());
        res = F5_PTR_GET(dl_arena_freelist_pp, DLChunk);
    }
    F5_PTR_SET(dl_arena_freelist_pp, DLChunk, F5_PTR_GET(F5_PTR_GET(dl_arena_freelist_pp, DLChunk)->next, DLChunk));
    if (F5_PTR_GET(dl_arena_freelist_pp, DLChunk) != NULL) {
        F5_PTR_SET(F5_PTR_GET(dl_arena_freelist_pp, DLChunk)->prev, DLChunk, NULL);
    }
    return res;
}

void dl_patch_list_append(s32 dlAddr, s32 cacheFlags, u8 patchKind) {
    if (cacheFlags & 0x40000000) {
        if (((SegPool *)&g_dl_patch_batch)->cnt >= 0x40) {
            F5_PTR_SET(((SegPool *)&g_dl_patch_batch)->buf, s32, dl_patch_chunk_alloc());
            ((SegPool *)&g_dl_patch_batch)->cnt = 0;
        }
        F5_PTR_GET(((SegPool *)&g_dl_patch_batch)->buf, s32)[((SegPool *)&g_dl_patch_batch)->cnt++] = (dlAddr & 0xFFFFFF) | (patchKind << 0x18);
    }
}

void dl_fb_and_scissor_patch(u32 fbAddr, u8 isOddField) {

    s32 i;
    u32 mask;
    for (i = 0; i < g_dl_fb_patch_cmd_count; i++) {
        F5_PTR_GET(g_dl_fb_patch_cmd_ptrs[i], Gfx)->w1 = fbAddr;
    }
    mask = isOddField ? 0x02000000 : 0x03000000;
    for (i = 0; i < g_dl_segment_stack_count; i++) {
        F5_PTR_GET(dl_segment_addr_stack[i], Gfx)->w1 &= 0xFCFFFFFF;
        F5_PTR_GET(dl_segment_addr_stack[i], Gfx)->w1 |= mask;
    }
}

void frame_time_delta_latch(void) {
    TimerCtx *t = (TimerCtx *)&g_vi_prev_timestamp;
    if (t->prevRetraceTime == -1) {
        t->retraceDeltaTicks = 0;
    } else {
        t->retraceDeltaTicks = g_vi_retrace_timestamp - t->prevRetraceTime;
    }
    g_vi_prev_timestamp.prevRetraceTime = g_vi_retrace_timestamp;
}

void dl_poly_queue_append(s32 cacheFlags, s32 polyAddr) {
    if (cacheFlags & 0x40000000) {
        if (((SegPool *)&g_dl_poly_batch)->cnt >= 0x40) {
            F5_PTR_SET(((SegPool *)&g_dl_poly_batch)->buf, s32, dl_poly_chunk_alloc());
            ((SegPool *)&g_dl_poly_batch)->cnt = 0;
        }
        F5_PTR_GET(((SegPool *)&g_dl_poly_batch)->buf, s32)[((SegPool *)&g_dl_poly_batch)->cnt++] = polyAddr;
    }
}

void dl_poly_queue_terminate(s32 cacheFlags) {
    if (cacheFlags & 0x40000000) {
        if (((SegPool *)&g_dl_poly_batch)->cnt >= 0x40) {
            F5_PTR_SET(((SegPool *)&g_dl_poly_batch)->buf, s32, dl_poly_chunk_alloc());
            ((SegPool *)&g_dl_poly_batch)->cnt = 0;
        }
        F5_PTR_GET(((SegPool *)&g_dl_poly_batch)->buf, s32)[((SegPool *)&g_dl_poly_batch)->cnt++] = 0;
    }
}

void dl_tile_queue_append(s32 cacheFlags, s32 tileAddr) {
    if (cacheFlags & 0x40000000) {
        if (((SegPool *)&g_dl_poly_batch)->cnt >= 0x40) {
            F5_PTR_SET(((SegPool *)&g_dl_poly_batch)->buf, s32, dl_poly_chunk_alloc());
            ((SegPool *)&g_dl_poly_batch)->cnt = 0;
        }
        F5_PTR_GET(((SegPool *)&g_dl_poly_batch)->buf, s32)[((SegPool *)&g_dl_poly_batch)->cnt++] = tileAddr;
    }
}

void dl_tile_queue_terminate(s32 cacheFlags) {
    if (cacheFlags & 0x40000000) {
        if (((SegPool *)&g_dl_poly_batch)->cnt >= 0x40) {
            F5_PTR_SET(((SegPool *)&g_dl_poly_batch)->buf, s32, dl_poly_chunk_alloc());
            ((SegPool *)&g_dl_poly_batch)->cnt = 0;
        }
        F5_PTR_GET(((SegPool *)&g_dl_poly_batch)->buf, s32)[((SegPool *)&g_dl_poly_batch)->cnt++] = 0;
    }
}

s32 dl_color_batch_alloc(s32 dlAddr, u8 *outColIdx, u8 count, s32 *outBufAddr, s32 cacheFlags) {
    u8 base;

    if (((ColorBatchState *)&g_dl_col_batch)->count + count >= 0x41) {
        dlAddr = (s32)F5_PTR_ADDR(dl_col_batch_flush_and_open(F5_PTR(GfxCmd, dlAddr), cacheFlags));
    }
    base = ((ColorBatchState *)&g_dl_col_batch)->count * 4;
    outColIdx[1] = base;
    if (count == 1) {
        outColIdx[0] = base;
        outColIdx[3] = base;
        outColIdx[2] = base;
    } else {
        outColIdx[2] = base + 4;
        outColIdx[3] = base + 8;
        if (count == 3) {
            outColIdx[0] = outColIdx[1];
        } else {
            outColIdx[0] = base + 0xC;
        }
    }
    *outBufAddr = ((ColorBatchState *)&g_dl_col_batch)->buf + (((ColorBatchState *)&g_dl_col_batch)->count * 4);
    ((ColorBatchState *)&g_dl_col_batch)->count += count;
    return dlAddr;
}

void reset_stamp_table_heads_and_cursors(void) {
    u32 i;
    g_dl_stamp_gen_tag = 1;
    for (i = 0; i < ((HalCtxBucketLimit *)&coldtbl_ptr)->texBuckets; i++) {
        F5_PTR_GET(((BufInfo *)&g_dl_tex_sort_buckets)->tags, u8)[i] = 0;
    }
    stamp_tag_cursor_a = 0;
    for (i = 0; i < 0x400; i++) {
        ((PoolBuf *)&g_dl_depth_sort_buckets)->arr[i] = 0;
    }
    stamp_tag_cursor_b = 0;
}
