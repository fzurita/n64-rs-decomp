/* Merged Pure-C TU: main/gfx/dl_renderer (81 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct HalCtx {
    u8 pad[0x61];
    volatile u8 parity;
} HalCtx;
typedef struct DLChunk {
    struct DLChunk *next;
    struct DLChunk *prev;
} DLChunk;
typedef struct HalCtx_u1 {
    u8 pad[0x61];
    u8 parity;
} HalCtx_u1;
typedef struct BlockNode {
    struct BlockNode *next;
    struct BlockNode *prev;
} BlockNode;
typedef struct {
    BlockNode *f0;
    BlockNode *f4[2];
    BlockNode *fC[2];
    BlockNode *f14;
    BlockNode *f18;
} UncacheSlot;
typedef struct BlockNode_u8 {
    struct BlockNode_u8 *next;
    struct BlockNode_u8 *prev;
    u32 data[64];
} BlockNode_u8;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x1C];
    u32 f2C;
    u8 pad30[0x14];
    BlockNode_u8 *f44[2];
    BlockNode_u8 *f4C[2];
    u8 pad54[4];
    BlockNode_u8 *f58;
} Obj8890;
typedef struct {
    u32 w0;
    u32 w1;
} GfxCmd;
typedef struct {
    GfxCmd *dl;
    u32 f4;
    u8 count;
} VtxBatch;
typedef struct {
    u32 *buf;
    u8 count;
} PatchList;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    Gfx *dl;
    u32 f4;
    u8 count;
} VtxBatch_u10;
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
    ClearRect *rects;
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
} HalCtx_u11;
typedef struct Gfx_u12 {
    u32 w0;
    u32 w1;
} Gfx_u12;
typedef struct HalCtx_u12 {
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
} HalCtx_u12;
typedef struct HalCtx_u13 {
    u16 w_hi;
    u16 w;
    u16 h_hi;
    u16 h;
    u8 pad8[0x4C];
    u8 f54;
    u8 f55;
    u8 f56;
    u8 pad57[0xA];
    u8 f61;
    u8 pad62[0x26];
    s32 f88[2];
} HalCtx_u13;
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
    void *obj;
} SolidEntry;
typedef struct TransEntry {
    struct TransEntry *next;
    u32 dl;
    u32 mat;
} TransEntry;
typedef struct {
    TransEntry *trans[0x40];
    TransEntry *ovl[0x20];
} ViewBuckets;
typedef struct Gfx_u15 {
    u32 w0;
    u32 w1;
} Gfx_u15;
typedef struct {
    s32 frameCur;
    s32 framePrev;
    u32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} TimingInfo;
typedef struct {
    u8 pad00[0x58];
    s32 frameCount;
    u8 pad5C[0x34];
    u8 f90;
    u8 f91;
} HalCtx_u16;
typedef struct {
    u32 lastTime;
    f32 count;
    f32 sumA;
    f32 sumB;
    u32 f10;
} HalTimer;
typedef struct {
    u8 pad00[0x16];
    u8 f16;
    u8 f17;
} AudioState;
typedef struct {
    u32 clockRate;
} ClockBox;
typedef struct {
    u8 pad0[0x62];
    u8 f62;
    u8 pad63[2];
    volatile u8 f65;
    volatile u8 f66;
} StructC430;
typedef struct {
    u8 pad0[0x12];
    u8 status[3];
    u8 count;
} StructAA98;
typedef struct {
    u8 pad00[0x58];
    s32 frameCount;
    u8 pad5C[5];
    u8 parity;
    u8 pad62[3];
    volatile u8 f65;
    volatile u8 f66;
    u8 pad67[0x2D];
} HalCtx_u18;
typedef struct {
    u32 type;
    u32 flags;
    u32 ucode_boot;
    u32 ucode_boot_size;
    u32 ucode;
    u32 ucode_size;
    u32 ucode_data;
    u32 pad1c[5];
    u32 data_ptr;
    u32 data_size;
} ViLatchCfg;
typedef struct {
    u8 kind;
    u8 pad[3];
    void *ptr;
} EngineMsg8;
typedef struct {
    s32 f00;
    u8 pad04[0xC];
    s32 f10;
    s32 f14;
} HalTimer_u18;
typedef struct {
    GfxCmd *dl;
    u32 f4;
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
    void *verts;
    u32 f28;
    u32 f2C;
} MeshObj;
typedef struct {
    void **list;
    u8 count;
} PolyQueue;
typedef struct {
    u32 f00;
    u32 *buf;
    u8 count;
} ColorBuf;
typedef struct {
    u32 flags;
    u32 offsets;
    u16 matIdx;
} Prim;
typedef struct {
    f32 x, y, z;
} Vec3f_u21;
typedef struct {
    s16 x, y, z, pad;
} Vec3s;
typedef struct {
    u8 pad00[0xC];
    u32 flags;
    u8 pad10[0x14];
    void *verts;
} MeshObj_u21;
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
    u8 f28;
    u8 f29;
} HalState;
typedef struct Gfx_u24 {
    u32 w0;
    u32 w1;
} Gfx_u24;
typedef struct MatSlot {
    u16 flags;
    u16 idx;
} MatSlot;
typedef struct Gfx_u25 {
    u32 w0;
    u32 w1;
} Gfx_u25;
typedef struct {
    u8 pad0[0x80];
    s32 unk80;
    u32 unk84;
} StructC430_u26;
typedef struct {
    s32 unk0;
    u8 *unk4;
} Struct0498;
typedef struct {
    u8 pad0[0x1000];
    u8 buf[0x400];
} Struct04A0;
typedef struct SortEntry {
    struct SortEntry *next;
    void *item;
} SortEntry;
typedef struct Node10 {
    struct Node10 *next;
} Node10;
typedef struct Group20 {
    struct Group20 *next;
    u32 f04;
    void *prims;
    u32 count;
} Group20;
typedef struct {
    u8 pad00[0xC];
    u32 flags;
    Node10 *list10;
    u8 pad14[0xC];
    Group20 *groups;
    void *verts;
} MeshObj_u27;
typedef struct {
    f32 m[3][3];
    f32 tx, ty, tz;
} Mat34;
typedef struct {
    f32 x, y, z;
} Vec3f_u27;
typedef struct {
    u32 flags;
    union {
        u16 off;
        u8 f04;
    } u;
    u16 pad06;
    u16 matIdx;
} Prim_u27;
typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot_u27;
typedef struct {
    SortEntry **heads;
    u8 *stamps;
} TexBuckets;
typedef struct {
    SortEntry *heads[0x400];
    u8 stamps[0x400];
} DepthBuckets;
typedef struct {
    u32 flags;
    u16 off;
} PrimHdr;
typedef struct {
    u16 vtx;
    u16 stamp;
} VtxCacheEntry;
typedef struct NodeLink {
    struct NodeLink *next;
} NodeLink;
typedef struct PolyBlock {
    struct PolyBlock *prev;
    struct PolyBlock *next;
    u32 *entries[64];
} PolyBlock;
typedef struct BufChunk {
    struct BufChunk *prev;
    struct BufChunk *next;
    u8 data[1];
} BufChunk;
typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    NodeLink *nodes;
    u8 pad14[0x18];
    u32 f2C;
    u32 lastFrame;
    u8 pad34[0x10];
    BufChunk *vtxChunks[2];
    BufChunk *colChunks[2];
    PolyBlock *blocks;
} MeshObj_u29;
typedef struct {
    u8 pad00[0x61];
    u8 bufIdx;
} HalCtx_u29;
typedef struct {
    u32 flags;
    u32 offsets;
    u16 matIdx;
    u16 flags2;
} PolyHdr_u30;
typedef struct SortEntry_u30 {
    struct SortEntry_u30 *next;
    PolyHdr_u30 *poly;
} SortEntry_u30;
typedef struct {
    SortEntry_u30 **heads;
    u8 *gen;
} SolidBuckets;
typedef struct {
    SortEntry_u30 *heads[0x400];
    u8 gen[0x400];
} TransBuckets;
typedef struct {
    u32 *list;
    u8 count;
} PatchQueue;
typedef struct {
    Gfx *dl;
    u32 mat;
    void *obj;
} SolidEntry_u30;
typedef struct TransEntry_u30 {
    struct TransEntry_u30 *next;
    Gfx *dl;
    u32 mat;
    void *obj;
    u8 onlyTrans;
    u8 pad11[3];
} TransEntry_u30;
typedef struct {
    TransEntry_u30 *trans[0x40];
    TransEntry_u30 *ovl[0x20];
} ViewBuckets_u30;
typedef struct {
    Gfx *cmd;
    void *buf;
    u8 count;
} VtxColBuf;
typedef struct {
    u8 pad00[0x80];
    u32 numTexBuckets;
} HalCtx_u30;
typedef struct {
    f32 m[4][4];
} HalMatrix;
typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x1C];
    u32 f2C;
    u32 lastFrame;
    Gfx *solidDL;
    Gfx *transDL;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
    u32 f54;
    u32 f58;
} MeshObj_u30;
typedef struct {
    u16 flags;
    u16 texId;
} TexEntry;
typedef struct {
    Gfx *dl;
    u32 mat;
    void *obj;
} SolidEntry_u31;
typedef struct HmTile {
    struct HmTile *next;
    u32 f04;
    u16 x;
    u16 y;
    u16 z;
    u16 f0E;
    u8 lod;
    u8 lod1;
    u8 lod2;
    u8 lod3;
    u8 lod4;
    u8 stepShift;
    u16 f16;
    u16 f18;
    u16 f1A;
    u16 f1C;
    u16 f1E;
    s16 gridSize;
    s16 f22;
    s8 *heights;
    u8 *colors;
    u16 texIdx;
    u16 flags;
} HmTile;
typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x10];
    HmTile *tiles;
    u8 pad24[0x08];
    u32 f2C;
    u32 lastFrame;
    Gfx *solidDL;
    Gfx *transDL;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
    u32 f54;
    u32 f58;
} HmObj;
typedef struct {
    u8 count;
} U8Box;
typedef struct HmBlock {
    struct HmBlock *prev;
    struct HmBlock *next;
    u32 *entries[64];
} HmBlock;
typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x10];
    HmTile *tiles;
    u8 pad24[0x0C];
    u32 lastFrame;
    u8 pad34[0x20];
    HmBlock *blocks;
} HmObj_u32;
typedef struct PrimItem {
    struct PrimItem *next;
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
    PrimItem *head;
} ObjArg;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot_u33;
typedef struct Gfx_u34 {
    u32 w0;
    u32 w1;
} Gfx_u34;
typedef struct F5Vec3f {
    f32 x;
    f32 y;
    f32 z;
} F5Vec3f;
typedef struct VtxPos_u34 {
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 pad;
} VtxPos_u34;
typedef struct VtxBufState {
    u32 unk0;
    VtxPos_u34 *buf;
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
typedef struct Gfx_u35 {
    u32 w0;
    u32 w1;
} Gfx_u35;
typedef struct VtxPos_u35 {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} VtxPos_u35;
typedef struct VtxBufState_u35 {
    Gfx_u35 *group_gfx;
    VtxPos_u35 *buf;
    u8 count;
} VtxBufState_u35;
typedef struct HalMatrix_u35 {
    f32 m[3][3];
    f32 tx;
    f32 ty;
    f32 tz;
} HalMatrix_u35;
typedef struct HalSprite_u35 {
    struct HalSprite_u35 *next;
    u32 pad04;
    VtxPos_u35 vtx;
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
} HalSprite_u35;
typedef struct HalObject {
    u8 pad00[0x0c];
    u32 flags;
    u8 pad10[0x1c];
    u32 unk2c;
    u32 frame_id;
    Gfx_u35 *solid_dl;
    Gfx_u35 *trans_dl;
    u32 unk3c;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4c;
    u32 unk50;
    u32 unk54;
    u32 unk58;
} HalObject;
typedef struct StampLink {
    struct StampLink *next;
    HalSprite_u35 *rec;
} StampLink;
typedef struct StampTable {
    StampLink **heads;
    u8 *tags;
} StampTable;
typedef struct StampTableB {
    StampLink *heads[1024];
    u8 tags[1024];
} StampTableB;
typedef struct TexMatEntry {
    u16 flags;
    u16 mat_id;
} TexMatEntry;
typedef struct SolidEntry_u35 {
    Gfx_u35 *dl;
    void *mtx;
    HalObject *obj;
} SolidEntry_u35;
typedef struct TransEntry_u35 {
    struct TransEntry_u35 *next;
    Gfx_u35 *dl;
    void *mtx;
    HalObject *obj;
    u8 no_solid;
    u8 pad[3];
} TransEntry_u35;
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
} HalMatrix_u37;
typedef struct LightNode {
    struct LightNode *next;
} LightNode;
typedef struct {
    u32 pad0;
    LightNode *lights;
    u8 pad8[0x24];
    HalMatrix_u37 matrix;
} HalView;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0xC];
    f32 fogDist;
} HalObject_u37;
typedef struct {
    f32 m[3][3];
    f32 tx, ty, tz;
} HalMatrix_u38;
typedef struct HalObject_u38 {
    u32 f00;
    u32 f04;
    struct HalObject_u38 *source;
    u32 flags;
    u8 pad10[0x1C];
    u32 flags2;
    u32 viewStamp;
    s32 solidDL;
    s32 transDL;
} HalObject_u38;
typedef struct {
    s32 dl;
    void *mat;
    HalObject_u38 *obj;
} SolidEntry_u38;
typedef struct TransEntry_u38 {
    struct TransEntry_u38 *next;
    s32 dl;
    void *mat;
    HalObject_u38 *obj;
    u8 noSolid;
} TransEntry_u38;
typedef struct { u32 stamp; } StampBox;
typedef struct { TransEntry_u38 *b[0x60]; } BucketLayer;
typedef struct HalMatrix_u39 {
    f32 m[12];
} HalMatrix_u39;
typedef struct Light_u39 {
    struct Light_u39 *next;
} Light_u39;
typedef struct DrawObj_u39 {
    struct DrawObj_u39 *next;
} DrawObj_u39;
typedef struct SceneNode {
    struct SceneNode *next;
    u8 pad4[8];
    struct SceneNode *child;
    DrawObj_u39 *objs;
    u8 pad14[8];
    HalMatrix_u39 mtx;
} SceneNode;
typedef struct ViewCtx {
    u32 f0;
    Light_u39 *lights;
} ViewCtx;
typedef struct {
    u32 w;
    u32 h;
} HalDim;
typedef struct Gfx_u41 {
    u32 w0;
    u32 w1;
} Gfx_u41;
typedef struct CoordPair {
    s16 x;
    s16 y;
} CoordPair;
typedef struct HalBitmap {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    CoordPair *coords;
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
typedef struct HalView_u41 {
    u8 pad00[0x18];
    s32 origin_x;
    s32 origin_y;
} HalView_u41;
typedef struct StampNode {
    struct StampNode *next;
    u16 x;
    u16 y;
} StampNode;
typedef struct StampTable_u41 {
    StampNode **heads;
    u8 *tags;
} StampTable_u41;
typedef struct BitmapNode {
    struct BitmapNode *next;
    Gfx_u41 *dl;
} BitmapNode;
typedef struct TransBucketView {
    void *pad[0x40];
    BitmapNode *bm[0x20];
} TransBucketView;
typedef struct Node {
    struct Node *next;
} Node;
typedef struct ViewSlot {
    u8 pad[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} ViewSlot;
typedef struct Gfx_u43 {
    u32 w0;
    u32 w1;
} Gfx_u43;
typedef struct FixedMtx {
    s16 i[4][4];
    u16 f[4][4];
} FixedMtx;
typedef struct Vp_t {
    s16 vscale[4];
    s16 vtrans[4];
} Vp_t;
typedef struct SolidEntry_u43 {
    Gfx_u43 *dl;
    void *m1;
    void *m2;
} SolidEntry_u43;
typedef struct ViewRec {
    u16 first_solid;
    u16 end_solid;
    u16 pad[4];
} ViewRec;
typedef struct HalView_u43 {
    void *root;
    u32 unk04;
    void *bm1;
    void *bm0;
    s32 width;
    s32 height;
    u16 pad18;
    u16 center_x;
    u16 pad1c;
    u16 center_y;
    f32 fov;
    f32 near_z;
    f32 far_z;
    u8 mtx[0x34];
} HalView_u43;
typedef struct ColdTblState_u43 {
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
    u8 clear_en;
    u8 clear_depth;
    u8 clear_color;
    u8 fog_r;
    u8 fog_g;
    u8 fog_b;
    u8 pad3e[2];
    f32 fog_start;
    f32 fog_end;
    u8 pad48[0x14];
    u32 frame_counter;
} ColdTblState_u43;
typedef struct {
    s32 width;        /* 0x00 */
    s32 height;       /* 0x04 */
    f32 aspect;       /* 0x08 */
    s32 modeHeight;   /* 0x0C */
    s16 bpp;          /* 0x10 */
    u16 pad12;        /* 0x12 */
    s32 f14;          /* 0x14 */
    s32 f18;          /* 0x18 */
    s32 f1C;          /* 0x1C */
    s32 f20;          /* 0x20 */
    s32 f24;          /* 0x24 */
    u8 f28;           /* 0x28 */
    u8 f29;           /* 0x29 */
    u8 f2A;           /* 0x2A */
    u8 f2B;           /* 0x2B */
    u8 f2C;           /* 0x2C */
    u8 f2D;           /* 0x2D */
    u8 f2E;           /* 0x2E */
    u8 f2F;           /* 0x2F */
    u8 f30;           /* 0x30 */
    u8 pad31[3];      /* 0x31 */
    u8 f34;           /* 0x34 */
    u8 f35;           /* 0x35 */
    u8 f36;           /* 0x36 */
    u8 pad37;         /* 0x37 */
    u8 f38;           /* 0x38 */
    u8 f39;           /* 0x39 */
    u8 f3A;           /* 0x3A */
    u8 f3B;           /* 0x3B */
    u8 f3C;           /* 0x3C */
    u8 f3D;           /* 0x3D */
    u8 pad3E[2];      /* 0x3E */
    f32 f40;          /* 0x40 */
    f32 f44;          /* 0x44 */
    u8 pad48[0xC];    /* 0x48 */
    u8 f54;           /* 0x54 */
    u8 pad55[3];      /* 0x55 */
    s32 f58;          /* 0x58 */
    u8 pad5C[4];      /* 0x5C */
    u8 f60;           /* 0x60 */
    u8 f61;           /* 0x61 */
    u8 f62;           /* 0x62 */
    volatile u8 f63;  /* 0x63 */
    volatile u8 f64;  /* 0x64 */
    volatile u8 f65;  /* 0x65 */
    volatile u8 f66;  /* 0x66 */
    volatile u8 f67;  /* 0x67 */
    u8 pad68[0x14];   /* 0x68 */
    u16 maxMat;       /* 0x7C */
    u16 pad7E;        /* 0x7E */
    u32 texBuckets;   /* 0x80 */
    s32 f84;          /* 0x84 */
    volatile s32 f88; /* 0x88 */
    s32 f8C;          /* 0x8C */
} HalCtx_u44;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
} HalDriver;
typedef struct {
    void *heads;
    u8 *stamps;
} TexBuckets_u44;
typedef struct {
    void *heads[0x400];
    u8 stamps[0x400];
} DepthBuckets_u44;
typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot_u44;
typedef struct DLChunk_u44 {
    struct DLChunk_u44 *next;
    struct DLChunk_u44 *prev;
    u8 data[0x100];
} DLChunk_u44;
typedef struct {
    s16 flags;
    u8 pad02[0x12];
    char name[16];
} MatTmpl;
typedef struct {
    s32 f00;
    u8 pad04[0xC];
    s32 f10;
    s32 f14;
} HalTimer_u44;
typedef volatile u8 vu8;
typedef struct {
    u8 pad00[0x38];
    void *f38;
    s32 f3C;
} S_8002e758;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
} UncacheSlot_u50;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x2C];
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
    s32 f58;
} HalObj;
typedef struct HalCtx_u53 {
    u8 pad[0x3B];
    s8 r;
    s8 g;
    s8 b;
    u8 pad3e[2];
    f32 f40;
    f32 f44;
} HalCtx_u53;
typedef struct HalCtx_u54 {
    u8 pad[0x3B];
    s8 r;
    s8 g;
    s8 b;
} HalCtx_u54;
typedef struct HalCtx_u56 {
    u8 pad[0x34];
    s8 r;
    s8 g;
    s8 b;
} HalCtx_u56;
typedef struct HalCtx_u61 {
    u8 pad[0x48];
    s16 f48;
    s16 f4a;
    s16 f4c;
    s16 f4e;
    s8 f50;
    s8 f51;
    s8 f52;
    s8 pad53;
    s8 f54;
    s8 f55;
    s8 f56;
} HalCtx_u61;
typedef struct HalCtx_u66 {
    u8 pad[0x6C];
    s32 arr[4];
} HalCtx_u66;
typedef struct HalCtx_u67 {
    u8 pad[0x6C];
    s32 arr[4];
} HalCtx_u67;
typedef struct HalCtx_u68 {
    u8 pad[0x6C];
    s32 arr[4];
} HalCtx_u68;
typedef struct DLChunk_u70 {
    struct DLChunk_u70 *next;
} DLChunk_u70;
typedef struct SegPool { s32 *buf; u8 cnt; } SegPool;
typedef struct Gfx_u73 {
    u32 w0;
    u32 w1;
} Gfx_u73;
typedef struct TimerCtx {
    u8 pad[0x10];
    s32 f10;
    s32 f14;
} TimerCtx;
typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
} StructC028;
typedef struct HalCtx_u80 {
    u8 pad[0x80];
    u32 f80;
} HalCtx_u80;
typedef struct BufInfo {
    s32 f0;
    u8 *f4;
} BufInfo;
typedef struct PoolBuf {
    u8 pad[0x1000];
    u8 arr[0x400];
} PoolBuf;

extern s32 D_8010c3d8[2];
extern u16 D_80104e20;
extern u16 D_80105eb0;
extern u16 D_800ffbc6;
extern s16 D_8010c502;
extern s16 D_8010c504;
extern u8 D_8002e5e0;
extern u16 D_800ff18c;
extern u16 D_800ffbc4;
extern u8 D_8011aaad;
extern u8 D_8002e5e8[];
extern void *D_8011aadc;
extern void *D_8011aae8;
extern ClockBox D_800300a4;
extern u32 D_8010c4fc;
extern s32 D_8010c3e0;
extern s32 D_8010c410;
extern u8 gspF5Rogue_ucode_start[];
extern u8 asys_Sample[];
extern u32 D_8002e750;
extern u32 D_8002e754;
extern EngineMsg8 D_801046d0;
extern u8 D_80105eb2;
extern s32 ai_done_response_ring;
extern s32 D_8010c4f8;
extern s32 D_8010c50c;
extern u32 D_8010c518;
extern u32 D_8010f844;
extern u32 D_8010f84c;
extern u8 D_8002e5d0[];
extern u8 D_8010c490;
extern u8 D_8010c459;
extern u8 D_8010c500;
extern f32 D_8010ec80;
extern u8 D_80105f98;
extern s32 D_80105f70;
extern s32 D_80105f94;
extern s32 D_80105fa0;
extern f32 D_8010c4c4;
extern f32 D_8010c3cc;
extern f32 D_80107fb0;
extern u8 D_80107fac[1];
extern u8 D_8002e710;
extern HalMatrix_u39 D_801046e0;
extern DrawObj_u39 *D_80104710;
extern Light_u39 *D_80104714;
extern BitmapNode D_8010c1c8[];
extern u16 D_8010c052;
extern f32 D_8010c0b8;
extern u8 D_80105ec0;
extern u16 D_8010c4ac;
extern s32 D_800ffbf8;
extern u8 D_8010c492;
extern u8 D_8010c468;
extern u8 D_8010c469;
extern u8 D_8010c46a;
extern u8 D_8010c484;
extern f32 D_8010c438;

extern DLChunk *coldtbl_reclaim_one(void);
extern void coldtbl_age_pump(void);
extern Gfx_u15 *prof_draw(Gfx_u15 *, void *, s16, u8, u8, u8);
extern Gfx_u15 *debug_font_dl_flush(Gfx_u15 *);
extern f32 vi_time_ratio_sample(void);
extern void vi_mutex_acquire(void);
extern void sync_release_pair_post_b(void);
extern void vi_frame_timing_stats_get(u32 *, u32 *, u32 *);
extern u64 osGetTime(void);
extern void frame_record_table_scan(void);
extern void present_head_barrier(void);
extern void osYieldThread(void);
extern u8 gsys_IsQuitRequested(void);
extern u32 vi_slot_claim_wait_value(u8);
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
extern Gfx_u24 *rsp_othermode_cond_write(Gfx_u24 *, s32, s32);
extern Gfx_u25 *rsp_othermode_state_write(Gfx_u25 *, s32, s32);
extern f32 three_component_dot_product(F5Vec3f *, F5Vec3f *);
extern f32 hal_VecCross2D(F5Vec3f *, F5Vec3f *);
extern f32 __sinf(f32);
extern void hal_MtxIdentity(HalMatrix_u37 *);
extern void rsp_matrix_pack(s32, HalMatrix_u39 *);
extern void guPerspective(FixedMtx *, u16 *, f32, f32, f32, f32, f32);
extern void guScale(FixedMtx *, f32, f32, f32);
extern void guMtxCatL(FixedMtx *, FixedMtx *, FixedMtx *);
extern void *heap_alloc(s32, s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void coldtbl_init(u16, u16);
extern u16 hal_MaterialCreateAuto(MatTmpl *, s32, s32);
extern void coldtbl_node_pool_init(void);
extern s32 fb_display_mode_reinit_cycle();
extern s32 coldtbl_cache_reset();
extern void debug_font_init();
extern s32 heap_free();
extern s32 vi_mode_blank_and_retrace_wait();
extern s32 hal_TexFreeAll();
extern s32 heap_tertiary_region_ptr_zero();
extern s32 vi_sealed_frame_wait();
extern s32 free_list_pair_push();

void dl_parity_buffer_set_activate(void) {
    extern s32 D_80107fb8[2];
    extern s32 *D_80107fec;
    extern s32 D_8010c048[2];
    extern s32 D_8010c058[2];
    extern s32 D_8010c090[2];
    extern s32 *D_8010c09c;
    extern s32 D_8010c0a0[2];
    extern s32 *D_8010c0a8;
    extern s32 *D_8010c0ac;
    extern s32 *D_8010c0b4;
    extern s32 *D_8010c3d4;
    extern HalCtx D_8010c430;

    HalCtx *c = &D_8010c430;
    D_80107fec = &D_80107fb8[c->parity];
    D_8010c3d4 = &D_8010c3d8[c->parity];
    D_8010c0b4 = &D_8010c0a0[c->parity];
    D_8010c09c = &D_8010c048[c->parity];
    D_8010c0ac = &D_8010c090[c->parity];
    D_8010c0a8 = &D_8010c058[c->parity];
}

static __inline__ void prepend_chain(DLChunk *arg0) {
    extern DLChunk *D_80107fa0;

    DLChunk *tail;
    DLChunk *head;
    if (arg0 != NULL) {
        tail = arg0;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        head = D_80107fa0;
        tail->next = head;
        if (head != NULL) {
            head->prev = tail;
        }
        D_80107fa0 = arg0;
        arg0->prev = NULL;
    }
}

void cblift_guarded_deref_host(void) {
    extern DLChunk *D_80107fb8[2];
    extern DLChunk *D_8010c048[2];
    extern DLChunk *D_8010c058[2];
    extern DLChunk *D_8010c090[2];
    extern DLChunk *D_8010c0a0[2];
    extern HalCtx_u1 D_8010c430;

    prepend_chain(D_80107fb8[D_8010c430.parity]);
    prepend_chain(D_8010c0a0[D_8010c430.parity]);
    prepend_chain(D_8010c048[D_8010c430.parity]);
    prepend_chain(D_8010c090[D_8010c430.parity]);
    prepend_chain(D_8010c058[D_8010c430.parity]);
    D_80107fb8[D_8010c430.parity] = NULL;
    D_8010c0a0[D_8010c430.parity] = NULL;
    D_8010c048[D_8010c430.parity] = NULL;
    D_8010c090[D_8010c430.parity] = NULL;
    D_8010c058[D_8010c430.parity] = NULL;
    dl_parity_buffer_set_activate();
}

static __inline__ DLChunk *pop_chunk(void) {
    extern DLChunk *D_80107fa0;

    DLChunk *res = D_80107fa0;
    if (res == NULL) {
        res = coldtbl_reclaim_one();
        if (res != NULL) {
            DLChunk *tail = res;
            DLChunk *head;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            head = D_80107fa0;
            tail->next = head;
            if (head != NULL) {
                head->prev = tail;
            }
            D_80107fa0 = res;
            res->prev = NULL;
        }
        res = D_80107fa0;
    }
    D_80107fa0 = D_80107fa0->next;
    if (D_80107fa0 != NULL) {
        D_80107fa0->prev = NULL;
    }
    return res;
}

Gfx *dl_chunk_new(void) {
    extern void *D_80107fc4;
    extern DLChunk **D_80107fec;
    extern DLChunk **D_8010c3d4;

    DLChunk *c = pop_chunk();
    if (*D_80107fec == NULL) {
        *D_80107fec = c;
    } else {
        (*D_8010c3d4)->next = c;
        c->prev = *D_8010c3d4;
    }
    c->next = NULL;
    *D_8010c3d4 = c;
    D_80107fc4 = (u8 *)c + 0x100;
    return (Gfx *)((u8 *)c + 8);
}

void *dl_vtx_chunk_alloc(void) {
    extern DLChunk **D_8010c0b4;

    DLChunk *c = pop_chunk();
    if (*D_8010c0b4 != NULL) {
        (*D_8010c0b4)->prev = c;
    }
    c->next = *D_8010c0b4;
    *D_8010c0b4 = c;
    return (Gfx *)((u8 *)c + 8);
}

void *dl_col_chunk_alloc(void) {
    extern DLChunk **D_8010c09c;

    DLChunk *c = pop_chunk();
    if (*D_8010c09c != NULL) {
        (*D_8010c09c)->prev = c;
    }
    c->next = *D_8010c09c;
    *D_8010c09c = c;
    return (Gfx *)((u8 *)c + 8);
}

void *dl_poly_chunk_alloc(void) {
    extern DLChunk **D_8010c0a8;

    DLChunk *c = pop_chunk();
    if (*D_8010c0a8 != NULL) {
        (*D_8010c0a8)->prev = c;
    }
    c->next = *D_8010c0a8;
    *D_8010c0a8 = c;
    return (Gfx *)((u8 *)c + 8);
}

void *dl_patch_chunk_alloc(void) {
    extern DLChunk **D_8010c0ac;

    DLChunk *c = pop_chunk();
    if (*D_8010c0ac != NULL) {
        (*D_8010c0ac)->prev = c;
    }
    c->next = *D_8010c0ac;
    *D_8010c0ac = c;
    return (Gfx *)((u8 *)c + 8);
}

static __inline__ void free_chain(BlockNode *head) {
    extern BlockNode *D_80107fa0;

    if (head != NULL) {
        BlockNode *tail = head;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = D_80107fa0;
        if (D_80107fa0 != NULL) {
            D_80107fa0->prev = tail;
        }
        D_80107fa0 = head;
        head->prev = NULL;
    }
}

void dl_inflight_batch_freelist_drain(void) {
    extern UncacheSlot D_80104720[0x40];

    s32 i, j;

    for (i = 0; i < D_80104e20; i++) {
        free_chain(D_80104720[i].f0);
        for (j = 0; j < 2; j++) {
            free_chain(D_80104720[i].f4[j]);
            free_chain(D_80104720[i].fC[j]);
        }
        free_chain(D_80104720[i].f18);
        free_chain(D_80104720[i].f14);
    }
    D_80104e20 = 0;
}

void dl_cached_obj_patch_buffers(Obj8890 *arg0) {
    if ((arg0->flags & 0x10) && (arg0->flags & 0x60)) {
        BlockNode_u8 *p2;
        BlockNode_u8 *p1;
        BlockNode_u8 *pt;
        s32 i;

        arg0->flags &= ~0x60;
        p2 = arg0->f44[(arg0->f2C & 0x80000000U) == 0];
        pt = arg0->f58;
        p1 = arg0->f4C[(arg0->f2C & 0x80000000U) == 0];
        while (p2->next != NULL) {
            p2 = p2->next;
        }
        while (p1->next != NULL) {
            p1 = p1->next;
        }
        while (pt->next != NULL) {
            pt = pt->next;
        }
        i = 0;
        while (p2 != NULL || p1 != NULL) {
            u32 entry = pt->data[i++];
            u32 *cmd = (u32 *)((entry & 0xFFFFFF) | 0x80000000U);
            switch (entry >> 24) {
            case 0:
                cmd[1] = (u32)p2->data;
                p2 = p2->prev;
                break;
            case 1:
                cmd[1] = (u32)p1->data;
                p1 = p1->prev;
                break;
            }
            if (i == 0x40) {
                pt = pt->prev;
                i = 0;
            }
        }
    }
}

static __inline__ GfxCmd *start_batch(GfxCmd *dl, s32 arg1) {
    extern GfxCmd *D_80107fc4;
    extern VtxBatch D_8010c038;
    extern PatchList D_8010ec88;

    if (dl >= D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }
    if (arg1 & 0x40000000) {
        if (D_8010ec88.count >= 0x40) {
            D_8010ec88.buf = dl_patch_chunk_alloc();
            D_8010ec88.count = 0;
        }
        D_8010ec88.buf[D_8010ec88.count++] = (u32)dl & 0xFFFFFF;
    }
    D_8010c038.dl = dl;
    dl++;
    D_8010c038.count = 0;
    D_8010c038.f4 = dl_vtx_chunk_alloc();
    return dl;
}

GfxCmd *dl_vtx_batch_flush_and_open(GfxCmd *arg0, s32 arg1) {
    extern VtxBatch D_8010c038;

    GfxCmd *dl = D_8010c038.dl;
    u8 n = D_8010c038.count;

    dl->w0 = ((((n << 10) | (((n * 8) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x04000000);
    D_80105eb0++;
    dl->w1 = D_8010c038.f4;
    if (D_80105eb0 == 0) {
        D_80105eb0 = 1;
    }
    return start_batch(arg0, arg1);
}

Gfx *dl_vertex_slot_hash_lookup(Gfx *dl, u32 *outOffs, u8 *outIdx, u8 count, u16 *vtxIds, s32 flags) {
    extern VtxCacheSlot D_80104e30[32];
    extern u8 D_80104eb0[];
    extern VtxBatch_u10 D_8010c038;

    u8 cached[4];
    u8 miss = 0;
    u8 i;
    u8 *cp = cached;

    for (i = 0; i < count; i++) {
        u16 *vp = &vtxIds[i];
        u32 vid = *vp;
        u8 slot = D_80104eb0[vid];
        if (D_80104e30[slot].stamp == D_80105eb0 && D_80104e30[slot].idx == vid) {
            cp[i] = slot;
        } else {
            cp[i] = 0xFF;
            miss++;
        }
    }

    if (miss != 0) {
        if ((32 - D_8010c038.count) < miss) {
            dl = dl_vtx_batch_flush_and_open(dl, flags);
            for (i = 0; i < count; i++) {
                u16 *vp = &vtxIds[i];
                D_80104eb0[*vp] = D_8010c038.count;
                D_80104e30[D_8010c038.count].idx = *vp;
                D_80104e30[D_8010c038.count].stamp = D_80105eb0;
                outOffs[i] = D_8010c038.f4 + D_8010c038.count * 8;
                outIdx[i] = D_8010c038.count;
                D_8010c038.count++;
            }
            return dl;
        } else {
            for (i = 0; i < count; i++) {
                if (cached[i] == 0xFF) {
                    u16 *vp = &vtxIds[i];
                    D_80104eb0[*vp] = D_8010c038.count;
                    D_80104e30[D_8010c038.count].idx = *vp;
                    D_80104e30[D_8010c038.count].stamp = D_80105eb0;
                    outOffs[i] = D_8010c038.f4 + D_8010c038.count * 8;
                    outIdx[i] = D_8010c038.count;
                    D_8010c038.count++;
                } else {
                    outIdx[i] = cached[i];
                    outOffs[i] = D_8010c038.f4 + cached[i] * 8;
                }
            }
            return dl;
        }
    } else {
        for (i = 0; i < count; i++) {
            outIdx[i] = cached[i];
            outOffs[i] = D_8010c038.f4 + cached[i] * 8;
        }
    }
    return dl;
}

#define CHECK_DL(p) if ((p) >= D_80107fc4) { (p)->w0 = 0xB5000000; (p)->w1 = 0; (p) = dl_chunk_new(); }
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E) | ((a) & 1))
void dl_cmd_append(u8 clearColor, u8 clearDepth) {
    extern Gfx *D_800ffc00[];
    extern ClearRectList *D_80105eb4;
    extern Gfx *D_80107fc4;
    extern HalCtx_u11 D_8010c430;
    extern u16 D_8010c506;
    extern u16 D_8010c508;
    extern Gfx *D_8010f850;

    ClearRect defaultRect;
    ClearRectList defaultList;
    ClearRectList *list;
    ClearRect *r;
    u32 i;
    u8 cr = D_8010c430.clearR;
    u8 cg = D_8010c430.clearG;
    u8 cb = D_8010c430.clearB;

    EMIT_GFX(D_8010f850, 0xB900031D, 0x0F0A4000);
    EMIT_GFX(D_8010f850, 0xBA001402, 0x00300000);
    if (D_8010c430.depthBuf != 0) {
        EMIT_GFX(D_8010f850, 0xFE000000, D_8010c430.depthBuf + 0x80000000U);
    }

    if (D_80105eb4 == NULL) {
        defaultList.count = 1;
        defaultList.rects = &defaultRect;
        defaultRect.x0 = D_8010c502;
        defaultRect.y0 = D_8010c504;
        defaultRect.x1 = D_8010c506;
        defaultRect.y1 = D_8010c508;
        list = &defaultList;
    } else {
        list = D_80105eb4;
    }

    r = list->rects;
    for (i = 0; i < list->count; i++) {
        u16 x0;
        u16 y0;
        u16 x1;
        u16 y1;

        x0 = D_8010c502;
        if (x0 < r[i].x0) {
            x0 = r[i].x0;
        }
        y0 = D_8010c504;
        if (y0 < r[i].y0) {
            y0 = r[i].y0;
        }
        x1 = D_8010c506;
        if (r[i].x1 < x1) {
            x1 = r[i].x1;
        }
        y1 = D_8010c508;
        if (r[i].y1 < y1) {
            y1 = r[i].y1;
        }

        if (clearDepth != 0) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xE7000000, 0);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xFF100000 | ((D_8010c430.width - 1) & 0xFFF), D_8010c430.depthBuf);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xF7000000, 0xFFFCFFFC);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850,
                     0xF6000000 | ((x1 & 0x3FF) << 14) | ((y1 & 0x3FF) << 2),
                     ((x0 & 0x3FF) << 14) | ((y0 & 0x3FF) << 2));
        }

        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xE7000000, 0);
        D_800ffc00[D_800ffbc6++] = D_8010f850;

        if (D_8010c430.bpp >= 24) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xFF180000 | ((D_8010c430.width - 1) & 0xFFF), 0);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xF7000000,
                     (cr << 24) | (cg << 16) | (cb << 8) | 0xFF);
        } else {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xFF100000 | ((D_8010c430.width - 1) & 0xFFF), 0);
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xF7000000,
                     (GPACK_RGBA5551(cr, cg, cb, 1) << 16) | GPACK_RGBA5551(cr, cg, cb, 1));
        }

        if (clearColor != 0) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850,
                     0xF6000000 | ((x1 & 0x3FF) << 14) | ((y1 & 0x3FF) << 2),
                     ((x0 & 0x3FF) << 14) | ((y0 & 0x3FF) << 2));
        }
    }
}

#undef EMIT_GFX
#define EMIT_GFX(p, hi, lo) { Gfx_u12 *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
#define FILLRECT_HI(x, y) (0xF6000000U | (((x) & 0x3FF) << 14) | (((y) & 0x3FF) << 2))
#define FILLRECT_LO(x, y) ((((x) & 0x3FF) << 14) | (((y) & 0x3FF) << 2))
void frame_bucket_splicer(void) {
    extern Gfx_u12 *D_80107fc4;
    extern HalCtx_u12 D_8010c430;
    extern Gfx_u12 *D_8010f850;

    u8 r = D_8010c430.r;
    u8 g = D_8010c430.g;
    u8 b = D_8010c430.b;
    CHECK_DL(D_8010f850);
    EMIT_GFX(D_8010f850, 0xE7000000, 0);
    CHECK_DL(D_8010f850);
    EMIT_GFX(D_8010f850, 0xB900031D, 0x0F0A4000);
    CHECK_DL(D_8010f850);
    EMIT_GFX(D_8010f850, 0xBA001402, 0x00300000);
    CHECK_DL(D_8010f850);
    if (D_8010c430.depth >= 0x18) {
        EMIT_GFX(D_8010f850, 0xF7000000, (r << 24) | (g << 16) | (b << 8) | 0xFF);
    } else {
        u32 c = ((r << 8) & 0xF800) | ((g << 3) & 0x7C0) | ((b >> 2) & 0x3E);
        { u32 lo = ((c | 1) << 16) | 1; EMIT_GFX(D_8010f850, 0xF7000000, lo | c); }
    }
    if (D_8010c430.y0 != 0) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, FILLRECT_HI(D_8010c430.w, D_8010c430.y0), FILLRECT_LO(0, 0));
    }
    if (D_8010c430.y1 < D_8010c430.h) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, FILLRECT_HI(D_8010c430.w, D_8010c430.h), FILLRECT_LO(0, D_8010c430.y1));
    }
    if (D_8010c430.x0 != 0) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, FILLRECT_HI(D_8010c430.x0, D_8010c430.y1), FILLRECT_LO(0, D_8010c430.y0));
    }
    if (D_8010c430.x1 < D_8010c430.w) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, FILLRECT_HI(D_8010c430.w, D_8010c430.y1), FILLRECT_LO(D_8010c430.x1, D_8010c430.y0));
    }
}

s32 ring_cursor_zeroer(void) {
    extern s32 D_80105f90;
    extern s32 D_801097f0;
    extern s32 D_8010c050;
    extern s32 D_8010c098;
    extern HalCtx_u13 D_8010c430;
    extern u16 D_8010c506;
    extern u16 D_8010c508;
    extern Slot D_8010f090[4];
    extern s32 D_8010f848;
    extern s32 D_8010f854;
    extern s32 D_8011a864;

    s32 i, j;
    D_8010c502 = 0;
    D_8010c504 = 0;
    D_8010f848 = 0;
    D_8010c506 = D_8010c430.w - 1;
    D_8010c508 = D_8010c430.h - 1;
    cblift_guarded_deref_host();
    D_8011a864 = 0;
    D_80105f90 = 0;
    D_8010f854 = D_8010c430.f88[D_8010c430.f61];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x40; j++) {
            D_8010f090[i].a[j] = 0;
        }
        for (j = 0; j < 0x20; j++) {
            D_8010f090[i].b[j] = 0;
        }
    }
    D_8010c050 = 0;
    D_8010c098 = 0;
    D_801097f0 = 0;
    D_800ffbc4 = 0;
    D_800ffbc6 = 0;
    D_800ff18c = 0;
    if (D_8010c430.f54 != 0) {
        if (D_8010c430.f55 == 1) {
            if (D_8010c430.f56 < D_8011aaad) {
                D_8002e5e0 = 1;
                D_8010c430.f56++;
            } else {
                D_8002e5e0 = 0;
            }
        } else {
            D_8002e5e0 = 1;
        }
    }
    coldtbl_age_pump();
    return 1;
}

#undef EMIT_GFX
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
s32 dl_frame_consume(void) {
    extern Gfx *D_80107fc4;
    extern SolidEntry D_80107ff0[];
    extern s32 D_801097f0;
    extern ViewRange D_8010c060[];
    extern Gfx *D_8010c0b0;
    extern u32 D_8010c0c8[];
    extern ViewBuckets D_8010f090[];
    extern Gfx *D_8010f848;
    extern Gfx *D_8010f850;

    s32 v;

    D_8010f850 = dl_chunk_new();
    if (D_8010f848 != NULL) {
        D_8010f848->w0 = 0x07000000;
        D_8010f848->w1 = (u32)D_8010f850 - 8;
    } else {
        D_8010c0b0 = D_8010f850;
        EMIT_GFX(D_8010f850, 0x06000000, (u32)D_8002e5e8);
    }

    for (v = 0; v < D_801097f0; v++) {
        s32 i;
        s32 b;
        s32 s0 = D_8010c060[v].solidStart;

        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0x06000000, D_80107ff0[s0].dl - 8);
        s0++;

        for (i = D_8010c060[v].hook1Start; i < D_8010c060[v].hook1End; i++) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0x06000000, D_8010c0c8[i] - 8);
        }

        for (; s0 < D_8010c060[v].solidEnd; s0++) {
            if (D_80107ff0[s0].mat != 0) {
                CHECK_DL(D_8010f850);
                EMIT_GFX(D_8010f850, 0x01020040, D_80107ff0[s0].mat);
            }
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0x06000000, D_80107ff0[s0].dl - 8);
        }

        for (b = 0x3F; b >= 0; b--) {
            TransEntry *te = D_8010f090[v].trans[b];
            while (te != NULL) {
                if (te->mat != 0) {
                    CHECK_DL(D_8010f850);
                    EMIT_GFX(D_8010f850, 0x01020040, te->mat);
                }
                CHECK_DL(D_8010f850);
                EMIT_GFX(D_8010f850, 0x06000000, te->dl - 8);
                te = te->next;
            }
        }

        for (i = D_8010c060[v].hook2Start; i < D_8010c060[v].hook2End; i++) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0x06000000, D_8010c0c8[i] - 8);
        }

        for (b = 0x1F; b >= 0; b--) {
            TransEntry *te = D_8010f090[v].ovl[b];
            while (te != NULL) {
                CHECK_DL(D_8010f850);
                EMIT_GFX(D_8010f850, 0x06000000, te->dl - 8);
                te = te->next;
            }
        }
    }

    CHECK_DL(D_8010f850);
    D_8010f848 = D_8010f850;
    D_8010f850++;
    return 1;
}

s32 dl_frame_seal(void) {
    extern Gfx_u15 *D_80107fc4;
    extern u16 D_8010c508;
    extern Gfx_u15 *D_8010f848;
    extern Gfx_u15 *D_8010f850;

    dl_frame_consume();
    D_8010f850 = D_8010f848;
    D_8010f850 = prof_draw(D_8010f850, D_8011aadc, D_8010c508 - 0x2E, 0xFF, 0xFF, 0xFF);
    D_8010f850 = prof_draw(D_8010f850, D_8011aae8, D_8010c508 - 0x26, 0xFF, 0, 0xFF);
    D_8010f850 = debug_font_dl_flush(D_8010f850);
    CHECK_DL(D_8010f850);
    {
        Gfx_u15 *g = D_8010f850++;
        g->w0 = 0xE9000000;
        g->w1 = 0;
    }
    CHECK_DL(D_8010f850);
    {
        Gfx_u15 *g = D_8010f850++;
        g->w0 = 0xB8000000;
        g->w1 = 0;
    }
    return 1;
}

s32 sample_frame_time_ratios(TimingInfo *out) {
    extern HalCtx_u16 D_8010c430;
    extern HalTimer D_8010c4e8;
    extern AudioState D_8011aa98;
    extern u32 D_8011aad8;

    u32 tA;
    u32 tB;
    u32 now;
    f32 f20;

    vi_mutex_acquire();
    now = osGetTime();
    if ((s32)D_8010c4e8.lastTime == -1) {
        out->f24 = 0.0f;
        out->framePrev = 0;
        out->frameCur = 0;
    } else {
        out->framePrev = D_8010c430.frameCount - 1;
        out->frameCur = D_8010c430.frameCount;
        out->f24 = (f32)(now - D_8010c4e8.lastTime) / (f32)D_800300a4.clockRate;
    }

    vi_frame_timing_stats_get(&out->f08, &tA, &tB);
    D_8010c4e8.sumA += (out->f0C = (f32)tA / (f32)D_800300a4.clockRate);
    D_8010c4e8.sumB += (out->f10 = (f32)tB / (f32)D_800300a4.clockRate);
    D_8010c4e8.count += 1.0f;
    out->f14 = D_8010c4e8.sumA / D_8010c4e8.count;
    out->f18 = D_8010c4e8.sumB / D_8010c4e8.count;
    out->f1C = vi_time_ratio_sample() / 1000.0f;
    D_8010c4e8.lastTime = now;

    if (D_8010c430.f91 != 0 && D_8010c430.f90 != 0) {
        if ((s32)D_8010c4e8.f10 == -1) {
            f20 = 0.0f;
        } else {
            f32 dt = (f32)(D_8011aad8 - D_8010c4e8.f10) / (f32)D_800300a4.clockRate;
            if ((D_8011aa98.f17 - D_8011aa98.f16) >= 2) {
                dt += (vi_time_ratio_sample() * 0.001f) * (f32)(D_8011aa98.f17 - D_8011aa98.f16);
            } else {
                dt += vi_time_ratio_sample() * 0.001f;
            }
            f20 = dt;
        }
    } else {
        f20 = (f32)D_8010c4fc / (f32)D_800300a4.clockRate;
    }

    out->f20 = f20;
    sync_release_pair_post_b();
    return 1;
}

void present_barrier_and_frame_record_drain(void) {
    extern void dc0_lock_round(void);
    extern void osRecvMesg(void *, void *, s32);
    extern StructC430 D_8010c430;
    extern StructAA98 D_8011aa98;

    u32 i;

    if (D_8010c430.f66 != 0) {
        osRecvMesg(&D_8010c410, NULL, 1);
        D_8010c430.f66 = 0;
        osYieldThread();
    }
    present_head_barrier();
    if (D_8010c430.f65 != 0) {
        osRecvMesg(&D_8010c3e0, NULL, 1);
        D_8010c430.f65 = 0;
        osYieldThread();
    }
    D_8010c430.f62 = 0;
    frame_record_table_scan();
    do {
        dc0_lock_round();
        vi_mutex_acquire();
        for (i = 0; i < D_8011aa98.count; i++) {
            u8 st = D_8011aa98.status[i];
            if (st == 3) {
                break;
            }
            if (st == 4) {
                break;
            }
        }
        sync_release_pair_post_b();
    } while (i != D_8011aa98.count);
}

s32 frame_post_seal_gc(void) {
    extern s32 osRecvMesg(void *, void *, s32);
    extern ViLatchCfg D_8002e758;
    extern Gfx *D_800ffb40[];
    extern Gfx *D_800ffc00[];
    extern void *D_800ffc80[];
    extern VtxCacheSlot D_80104e30[32];
    extern s32 D_80107fb8[2];
    extern u32 D_8010c0b0;
    extern HalCtx_u18 D_8010c430;
    extern HalTimer_u18 D_8010c4e8;
    extern s32 D_8011aad8;

    u32 counters[4];
    s32 i;
    u8 hadRdp;

    D_8010c50c = prof_end();
    if (D_8010c430.f66 != 0) {
        osRecvMesg(&D_8010c410, NULL, 1);
        vi_rsp_wait_yield();
    }
    present_head_barrier();
    dl_inflight_batch_freelist_drain();
    for (i = 0; i < D_800ffbc4; i++) {
        dl_cached_obj_patch_buffers(D_800ffc80[i]);
    }

    hadRdp = D_8010c430.f65;
    if (D_80107fb8[D_8010c430.parity] != 0) {
        u32 fb = vi_slot_claim_wait_value(1);
        if (fb != 0) {
            u8 field = vi_next_field_get();
            u32 seg;
            s32 j;
            for (j = 0; j < D_800ffbc6; j++) {
                D_800ffc00[j]->w1 = fb;
            }
            seg = field ? 0x02000000 : 0x03000000;
            for (j = 0; j < D_800ff18c; j++) {
                D_800ffb40[j]->w1 &= 0xFCFFFFFF;
                D_800ffb40[j]->w1 |= seg;
            }
            osWritebackDCacheAll();
            D_8002e758.ucode_boot = (u32)gspF5Rogue_ucode_start;
            D_8002e758.ucode_boot_size = (u32)asys_Sample - (u32)gspF5Rogue_ucode_start;
            D_8002e758.data_size = 0;
            D_8002e758.data_ptr = D_8010c0b0 - 8;
            D_8002e758.ucode = D_8002e750;
            D_8002e758.ucode_data = D_8002e754;
            D_8010c430.f66 = 1;
            D_8010c430.f65 = 1;
            D_801046d0.kind = 1;
            D_801046d0.ptr = &D_8002e758;
            osSendMesg(&ai_done_response_ring, &D_801046d0, 0);
            if (hadRdp != 0) {
                osRecvMesg(&D_8010c3e0, NULL, 1);
                vi_rdp_wait_yield();
            }
            osDpGetCounters(counters);
            D_8010c518 = (u32)((f64)(f32)counters[1] * 0.77034);
            D_8010f84c = (u32)((f64)(f32)counters[2] * 0.77034) - D_8010c518;
            D_8010f844 = (u32)((f64)(f32)counters[3] * 0.77034);
            osDpSetStatus(0x1C0);
            frame_record_table_scan();
            if (D_8010c4e8.f10 == -1) {
                D_8010c4e8.f14 = 0;
            } else {
                D_8010c4e8.f14 = D_8011aad8 - D_8010c4e8.f10;
            }
            D_8010c4f8 = D_8011aad8;
        } else {
            if (hadRdp != 0) {
                osRecvMesg(&D_8010c3e0, NULL, 1);
                vi_rdp_wait_yield();
            }
            osDpGetCounters(counters);
            D_8010c518 = (u32)((f64)(f32)counters[1] * 0.77034);
            D_8010f84c = (u32)((f64)(f32)counters[2] * 0.77034) - D_8010c518;
            D_8010f844 = (u32)((f64)(f32)counters[3] * 0.77034);
            frame_record_table_scan();
            vi_sealed_frame_arm();
        }
    } else {
        D_8010c430.f65 = 0;
        D_8010c430.f66 = 0;
        frame_record_table_scan();
    }

    while (gsys_IsQuitRequested() != 0) {
    }
    D_8010c430.frameCount++;
    D_8010c430.parity ^= 1;
    D_80104e30[D_80105eb2++].stamp = 0;
    if (D_80105eb2 == 0x20) {
        D_80105eb2 = 0;
    }
    prof_start();
    return 1;
}

static __inline__ GfxCmd *start_batch_u19(GfxCmd *dl, s32 arg1) {
    extern GfxCmd *D_80107fc4;
    extern BatchC028 D_8010c028;
    extern PatchList D_8010ec88;

    if (dl >= D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }
    if (arg1 & 0x40000000) {
        if (D_8010ec88.count >= 0x40) {
            D_8010ec88.buf = dl_patch_chunk_alloc();
            D_8010ec88.count = 0;
        }
        D_8010ec88.buf[D_8010ec88.count++] = ((u32)dl & 0xFFFFFF) | 0x01000000;
    }
    D_8010c028.dl = dl;
    dl++;
    D_8010c028.count = 0;
    D_8010c028.f4 = dl_col_chunk_alloc();
    return dl;
}

GfxCmd *dl_col_batch_flush_and_open(GfxCmd *arg0, s32 arg1) {
    extern BatchC028 D_8010c028;

    GfxCmd *dl = D_8010c028.dl;

    dl->w0 = (((((D_8010c028.count * 4) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x02000000;
    dl->w1 = D_8010c028.f4;
    return start_batch_u19(arg0, arg1);
}

static inline Gfx *alloc_colors(Gfx *dl, u8 *colIdx, u32 **pColPtr, u8 count, u32 objFlags) {
    extern ColorBuf D_8010c028;

    u8 base;

    if (D_8010c028.count + count > 64) {
        dl = dl_col_batch_flush_and_open(dl, objFlags);
    }
    base = D_8010c028.count * 4;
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
    *pColPtr = &D_8010c028.buf[D_8010c028.count];
    D_8010c028.count += count;
    return dl;
}

u32 dl_mesh_prim_emit(PolyHdr *poly, MeshObj *obj, u32 prevFlags, s32 lightArg) {
    extern void hal_ShadePolyVertsAsm(u32 *, u16 *, u32 *, void *, u32, void *, s32, MeshObj *);
    extern u8 *D_80107fa4;
    extern PolyQueue D_80107fa8;
    extern Gfx *D_80107fc4;
    extern Gfx *D_8010f850;

    VtxPos *vtxPtrs[4];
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

    if (obj->f2C & 0x40000000) {
        if (D_80107fa8.count >= 64) {
            D_80107fa8.list = dl_poly_chunk_alloc();
            D_80107fa8.count = 0;
        }
        D_80107fa8.list[D_80107fa8.count++] = poly;
    }

    dl = D_8010f850;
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

    if ((flags & 2) && !(obj->flags & 0x10000) && D_8010c490 != 0) {
        Gfx *g;
        CHECK_DL(dl);
        g = dl++;
        g->w0 = 0xFA008000;
        g->w1 = ((u8 *)colors)[3];
    }

    dl = alloc_colors(dl_vertex_slot_hash_lookup(dl, vtxPtrs, vtxIdx, (flags & 8) ? 4 : 3, vtxIds, obj->f2C),
                      (u8 *)&colIdx, &colPtr,
                      (flags & 0x30) ? ((flags & 8) ? 4 : 3) : 1,
                      obj->f2C);

    if (obj->flags & 1) {
        Vec3f *src = (Vec3f *)obj->verts;
        n = (flags & 8) ? 4 : 3;
        for (i = 0; i < n; i++) {
            Vec3f *v = &src[vtxIds[i]];
            vtxPtrs[i]->x = (s16)(s32)(v->x * 256.0f);
            vtxPtrs[i]->y = (s16)(s32)(v->y * 256.0f);
            vtxPtrs[i]->z = (s16)(s32)(v->z * 256.0f);
        }
    } else {
        Vtx8 *src = (Vtx8 *)obj->verts;
        *(Vtx8 *)vtxPtrs[0] = src[vtxIds[0]];
        *(Vtx8 *)vtxPtrs[1] = src[vtxIds[1]];
        *(Vtx8 *)vtxPtrs[2] = src[vtxIds[2]];
        if (flags & 8) {
            *(Vtx8 *)vtxPtrs[3] = src[vtxIds[3]];
        }
    }

    nGfx = 2;
    if (flags & 4) {
        nGfx = 4;
    }
    if (dl + nGfx > D_80107fc4) {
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
                      (D_80107fa4 != NULL) ? (void *)(D_80107fa4 + (poly->matAndFlags >> 16) * 0x10) : (void *)D_8002e5d0,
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

    D_8010f850 = dl;
    return flags;
}

void dl_cached_prim_update(Prim *prim, u32 *colDst, u32 *colSrc, Vec3s *vtxDst, Vec3s *vtxSrc, s32 arg5, MeshObj_u21 *obj, u8 mask, u8 count) {
    extern void hal_ShadePolyVertsAsm(void *, u16 *, void *, void *, u32, void *, s32, MeshObj_u21 *);
    extern u8 *D_80107fa4;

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
            Vec3f_u21 *fv = (Vec3f_u21 *)obj->verts;
            s32 j = 0;
            bit = 1;
            for (i = 0; i < n; i++, bit <<= 1) {
                if (mask & bit) {
                    Vec3f_u21 *p = &fv[indices[i]];
                    vtxDst[j].x = (s16)(s32)(p->x * 256.0f);
                    vtxDst[j].y = (s16)(s32)(p->y * 256.0f);
                    vtxDst[j].z = (s16)(s32)(p->z * 256.0f);
                    j++;
                }
            }
        } else {
            Vec3s *sv = (Vec3s *)obj->verts;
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
            hal_ShadePolyVertsAsm(colDst, indices, primCols, (u8 *)prim + ((prim->offsets & 0xFC0) >> 4), pflags, (D_80107fa4 != NULL) ? (void *)(D_80107fa4 + prim->matIdx * 0x10) : (void *)D_8002e5d0, arg5, obj);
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

void light_Transform(Light *arg0, void *arg1) {
    extern void hal_MtxTransformPoint(void *, f32 *, f32 *);
    extern void hal_MtxRotateVector(void *, f32 *, f32 *);
    extern f32 hal_VecNormalize(f32 *);

    f32 sp10[3];
    f32 sp20[3];
    switch (arg0->type) {
    case 1:
        hal_MtxRotateVector(arg1, arg0->dir, arg0->xform_dir);
        hal_VecNormalize(arg0->xform_dir);
        return;
    case 2:
        hal_MtxTransformPoint(arg1, arg0->pos, arg0->xform_pos);
        if (arg0->radius != 0.0f) {
            sp10[0] = arg0->radius;
            sp10[2] = 0.0f;
            sp10[1] = 0.0f;
            hal_MtxRotateVector(arg1, sp10, sp20);
            arg0->xform_radius = vec3_length(sp20);
        }
        return;
    case 3:
        hal_MtxTransformPoint(arg1, arg0->pos, arg0->xform_pos);
        hal_MtxRotateVector(arg1, arg0->dir, arg0->xform_dir);
        hal_VecNormalize(arg0->xform_dir);
        if (arg0->radius != 0.0f) {
            sp10[0] = arg0->radius;
            sp10[2] = 0.0f;
            sp10[1] = 0.0f;
            hal_MtxRotateVector(arg1, sp10, sp20);
            arg0->xform_radius = vec3_length(sp20);
        }
        arg0->cos_half_cone = __cosf(arg0->cone_angle * 0.017453292f * 0.5f);
        break;
    }
}

#define EMIT(p, a, b) do { Gfx *_g = (p)++; _g->w0 = (a); _g->w1 = (b); } while (0)
Gfx *rsp_render_state_block_build(Gfx *dl, u32 flags, u8 *arg2, u8 *arg3) {
    extern u32 D_8002e6f0[];
    extern u32 D_8002e700[];
    extern HalState D_8010c430;
    extern u32 D_8010c450;
    extern u32 D_8010c454;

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
        { Gfx *g1 = dl++; u32 c = 0xB9000201; Gfx *g2 = dl++; g1->w0 = c; g1->w1 = 4; g2->w0 = 0xEE000000; g2->w1 = (u32)D_8010ec80 << 16; }
        clrGeo |= 1;
    } else {
        { Gfx *_g = dl; dl++; _g->w0 = 0xB9000201; _g->w1 = 0; setGeo |= 1; }
    }

    v = flags & 0x01C00000;
    if (v != 0) {
        mode |= D_8002e6f0[(v >> 22) - 1];
    } else {
        mode |= D_8010c450;
    }

    v = flags & 0x0E000000;
    if (v != 0) {
        mode |= D_8002e700[(v >> 25) - 1];
    } else {
        mode |= D_8010c454;
    }

    if (!(flags & 0x10000) && D_8010c490 != 0) {
        setGeo |= 0x10000;
        D_8010c500 = 0x82;
    } else {
        clrGeo |= 0x10000;
        D_8010c500 = 1;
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
            case 0x30000000:
                D_8010c459 = 1;
                break;
            case 0x20000000:
                D_8010c459 = 2;
                break;
            case 0x10000000:
                D_8010c459 = 0;
                break;
        }
    } else {
        D_8010c430.f29 = D_8010c430.f28;
    }

    *arg3 = 0x7F;
    *arg2 = 0xFF;
    return dl;
}

#undef EMIT_GFX
#define EMIT_GFX(p, hi, lo) { Gfx_u24 *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
void bucket_dl_emit(u16 arg0, s32 arg1, s32 arg2, u8 *arg3, u8 *arg4) {
    extern Gfx_u24 *dl_instance_material_state_emit(Gfx_u24 *, u16, s32);
    extern Gfx_u24 *D_80107fc4;
    extern MatSlot *D_8010c034;
    extern Gfx_u24 *D_8010f850;

    if ((D_8010c034[arg0].flags & 1) && !(arg2 & 8)) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xE7000000, 0);
        D_8010f850 = dl_instance_material_state_emit(D_8010f850, D_8010c034[arg0].idx, arg2);
        if (*arg3 != D_8010c500 || *arg4 != D_80105f98) {
            D_8010f850 = rsp_othermode_cond_write(D_8010f850, arg1, arg2);
            *arg3 = D_8010c500;
            *arg4 = D_80105f98;
        }
    } else {
        CHECK_DL(D_8010f850);
        D_80105f98 = 0;
        EMIT_GFX(D_8010f850, 0xE7000000, 0);
        if (*arg3 != D_8010c500 || *arg4 != D_80105f98) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xB9000002, 0);
            D_8010f850 = rsp_othermode_cond_write(D_8010f850, arg1, arg2);
            *arg3 = D_8010c500;
            *arg4 = D_80105f98;
        }
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xFCFFFFFF, 0xFFFE793C);
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xBB000000, 0);
    }
}

#undef EMIT_GFX
#define EMIT_GFX(p, hi, lo) { Gfx_u25 *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
void material_stamp_pair_emit(u16 arg0, s32 arg1, s32 arg2, u8 *arg3) {
    extern Gfx_u25 *dl_instance_material_state_emit(Gfx_u25 *, u16, s32);
    extern Gfx_u25 *D_80107fc4;
    extern MatSlot *D_8010c034;
    extern Gfx_u25 *D_8010f850;

    arg2 |= 1;
    if ((D_8010c034[arg0].flags & 1) && !(arg2 & 8)) {
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xE7000000, 0);
        D_8010f850 = dl_instance_material_state_emit(D_8010f850, D_8010c034[arg0].idx, arg2);
        if (*arg3 != D_8010c500) {
            D_8010f850 = rsp_othermode_state_write(D_8010f850, arg1, arg2);
            *arg3 = D_8010c500;
        }
    } else {
        if (!(D_8010c500 & 0x80)) {
            D_8010c500 = 1;
        }
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xB9000002, 0);
        if (*arg3 != D_8010c500) {
            CHECK_DL(D_8010f850);
            EMIT_GFX(D_8010f850, 0xE7000000, 0);
            D_8010f850 = rsp_othermode_state_write(D_8010f850, arg1, arg2);
            *arg3 = D_8010c500;
        }
        CHECK_DL(D_8010f850);
        if (!(arg1 & 0x10000) && D_8010c490 != 0) {
            EMIT_GFX(D_8010f850, 0xFCFFFFFF, 0xFFFE7638);
        } else {
            EMIT_GFX(D_8010f850, 0xFCFFFFFF, 0xFFFE793C);
        }
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xBB000000, 0);
    }
}

s32 *stamp_tag_sweep(void) {
    extern Struct0498 D_80100498;
    extern Struct04A0 D_801004a0;
    extern u8 D_8010c044;
    extern StructC430_u26 D_8010c430;

    u32 i;

    D_8010c044++;
    if (D_8010c044 == 0) {
        D_8010c044 = 1;
    }
    for (i = 0; i < D_8010c430.unk84; i++) {
        D_80100498.unk4[D_80105f70++] = 0;
        if (D_80105f70 == D_8010c430.unk80) {
            D_80105f70 = 0;
        }
        D_801004a0.buf[D_80105f94++] = 0;
        if (D_80105f94 == 0x400) {
            D_80105f94 = 0;
        }
    }
    return &D_80105fa0;
}

void stamp_bucket_writer(MeshObj_u27 *obj, Mat34 *mat, s32 arg2, u8 *arg3, u8 *arg4) {
    extern TexBuckets D_80100498;
    extern DepthBuckets D_801004a0;
    extern s32 D_80105ef0[32];
    extern MatSlot_u27 *D_8010c034;
    extern u8 D_8010c044;

    s32 i;
    Node10 *n;
    SortEntry *pool;
    Group20 *g;

    for (i = 31; i >= 0; i--) {
        D_80105ef0[i] = 0;
    }
    for (n = obj->list10; n != NULL; n = n->next) {
        light_Transform(n, arg2);
    }

    pool = stamp_tag_sweep();
    *arg3 = 0;
    *arg4 = 0;

    for (g = obj->groups; g != NULL; g = g->next) {
        Prim_u27 *p = g->prims;
        u32 j;
        for (j = 0; j < g->count; j++) {
            if (!(p->flags & 0x100)) {
                SortEntry *e;
                if (p->flags & 2) {
                    u16 vIdx;
                    s32 z;
                    *arg4 = 1;
                    vIdx = *(u16 *)((p->u.off & 0xFC) + (u32)p);
                    if (obj->flags & 1) {
                        Vec3f_u27 *v = (Vec3f_u27 *)((vIdx * 0xC) + (u32)obj->verts);
                        z = (s32)(mat->m[2][0] * v->x + mat->m[2][1] * v->y + mat->m[2][2] * v->z + mat->tz);
                    } else {
                        f32 pos[3];
                        pos[0] = (f32)((Vec3s *)((vIdx * 8) + (u32)obj->verts))->x * 0.00390625f;
                        pos[1] = (f32)((Vec3s *)((vIdx * 8) + (u32)obj->verts))->y * 0.00390625f;
                        pos[2] = (f32)((Vec3s *)((vIdx * 8) + (u32)obj->verts))->z * 0.00390625f;
                        z = (s32)(mat->m[2][0] * pos[0] + mat->m[2][1] * pos[1] + mat->m[2][2] * pos[2] + mat->tz);
                    }
                    i = (s32)(((f32)z * 256.0f) * 0.015625f);
                    i = (i < 0) ? 0 : ((i >= 0x200) ? 0x1FF : i);
                    if ((p->flags & 0x10) || (p->flags & 0x60) == 0x60) {
                        i |= 0x200;
                    }
                    e = pool++;
                    e->item = p;
                    if (D_801004a0.stamps[i] == D_8010c044) {
                        e->next = D_801004a0.heads[i];
                    } else {
                        e->next = NULL;
                        D_801004a0.stamps[i] = D_8010c044;
                    }
                    D_801004a0.heads[i] = e;
                } else {
                    MatSlot_u27 *ms;
                    *arg3 = 1;
                    i = p->matIdx;
                    ms = (MatSlot_u27 *)((i * 4) + (u32)D_8010c034);
                    if ((ms->flags & 1) && (p->flags & 4)) {
                        i = (ms->texIdx + 1) * 2;
                    } else {
                        i = 0;
                    }
                    if ((p->flags & 0x10) || (p->flags & 0x60) == 0x60) {
                        i |= 1;
                    }
                    e = pool++;
                    e->item = p;
                    if (D_80100498.stamps[i] == D_8010c044) {
                        e->next = D_80100498.heads[i];
                    } else {
                        e->next = NULL;
                        D_80100498.stamps[i] = D_8010c044;
                    }
                    D_80100498.heads[i] = e;
                }
            }
            p = (Prim_u27 *)((u8 *)p + (p->u.f04 & 0x3F) * 4);
        }
    }
}

s32 dl_vtx_cache_miss_mask(PrimHdr *prim, u8 *mask, u8 cachePos) {
    extern VtxCacheEntry D_80104e30[32];
    extern u8 D_80104eb0[0x1000];

    unsigned int _hti0;
    u8 nVerts = (prim->flags & 8) ? 4 : 3;
    u8 *indices = (u8 *)prim + (prim->off & 0xFC);
    u8 slots[4];
    u8 *sp_arr = slots;
    u8 misses = 0;
    s16 m;
    u8 i;
    u8 j;

    for (i = 0; i < nVerts; i++) {
        s32 v = *(u16 *)((u8 *)indices + (i << 1));
        u8 s = D_80104eb0[v];
        if (D_80104e30[s].stamp == D_80105eb0 && D_80104e30[s].vtx == v) {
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
        D_80105eb0++;
        if (D_80105eb0 == 0) {
            D_80105eb0 = 1;
        }
        for (j = 0; j < nVerts; j++) {
            D_80104eb0[*(u16 *)((u8 *)indices + (j << 1))] = j;
            D_80104e30[j].vtx = *(u16 *)((u8 *)indices + (j << 1));
            D_80104e30[j].stamp = D_80105eb0;
        }
        *mask = 0xF;
        return nVerts;
    } else {
        u32 bit;
        *mask = 0;
        for (j = 0, bit = 1; j < nVerts; j++) {
            if (slots[j] == 0xFF) {
                D_80104eb0[*(u16 *)((u8 *)indices + (j << 1))] = cachePos;
                D_80104e30[cachePos].vtx = *(u16 *)((u8 *)indices + (j << 1));
                D_80104e30[cachePos++].stamp = D_80105eb0;
                *mask |= bit;
            }
            bit <<= 1;
        }
        return m;
    }
}

u8 dl_cached_mesh_update(s32 arg0, s32 arg1, MeshObj_u29 *obj, s32 arg3) {
    extern u32 D_80105ef0[32];
    extern BufChunk *D_8010c048[];
    extern BufChunk **D_8010c09c;
    extern BufChunk *D_8010c0a0[];
    extern BufChunk **D_8010c0b4;
    extern HalCtx_u29 D_8010c430;
    extern u32 D_8010c48c;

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

    obj->lastFrame = D_8010c48c;
    for (i = 0; i < 32; i++) {
        D_80105ef0[i] = 0;
    }

    for (node = obj->nodes; node != NULL; node = node->next) {
        light_Transform(node, arg1);
    }

    bank = obj->f2C >> 31;
    blk = obj->blocks;
    obj->f2C ^= 0x80000000;
    if (blk != NULL) {
        while (blk->prev != NULL) {
            blk = blk->prev;
        }
        if (obj->vtxChunks[bank] != NULL) {
            u8 f8;
            u8 f7;

            if (obj->flags & 0x40) {
                curVtx = obj->vtxChunks[bank];
                while (curVtx->prev != NULL) {
                    curVtx = curVtx->prev;
                }
            }
            if (obj->flags & 0x20) {
                curCol = obj->colChunks[bank];
                while (curCol->prev != NULL) {
                    curCol = curCol->prev;
                }
            }
            colIdx = 0;
            vtxIdx = 0;
            f8 = (obj->flags >> 8) & 1;
            f7 = (obj->flags >> 7) & 1;
            while (blk != NULL) {
                u32 **p;
                for (i = 0, p = blk->entries; i < 64 && *p != NULL; i++, p++) {
                    if (*p != (u32 *)-1) {
                        if (obj->flags & 0x20) {
                            if (**p & 0x30) {
                                nColors = (**p & 8) ? 4 : 3;
                            } else {
                                nColors = 1;
                            }
                        }
                        if (obj->flags & 0x40) {
                            nVerts = dl_vtx_cache_miss_mask(*p, &mask, vtxIdx);
                        }
                        if ((obj->flags & 0x20) && colIdx + nColors > 64) {
                            colIdx = 0;
                            curCol = curCol->next;
                        }
                        if ((obj->flags & 0x40) && vtxIdx + nVerts > 32) {
                            vtxIdx = 0;
                            curVtx = curVtx->next;
                        }
                        if ((f8 && (**p & 0x200)) || (f7 && (**p & 0x400)) || (f8 == f7)) {
                            dl_cached_prim_update(*p,
                                          curCol->data + colIdx * 4,
                                          NULL,
                                          curVtx->data + vtxIdx * 8,
                                          NULL,
                                          arg3, obj, mask, nVerts);
                        }
                        colIdx += nColors;
                        vtxIdx += nVerts;
                    } else {
                        if (obj->flags & 0x20) {
                            colIdx = 0;
                            curCol = curCol->next;
                        }
                        if (obj->flags & 0x40) {
                            curVtx = curVtx->next;
                            D_80105eb0++;
                            vtxIdx = 0;
                            if (D_80105eb0 == 0) {
                                D_80105eb0 = 1;
                            }
                        }
                    }
                }
                blk = blk->next;
            }
        } else {
            D_8010c0b4 = &obj->vtxChunks[bank];
            D_8010c09c = &obj->colChunks[bank];
            vtxBuf = dl_vtx_chunk_alloc();
            colBuf = dl_col_chunk_alloc();
            curVtx = obj->vtxChunks[bank ^ 1];
            while (curVtx->prev != NULL) {
                curVtx = curVtx->prev;
            }
            curCol = obj->colChunks[bank ^ 1];
            while (curCol->prev != NULL) {
                curCol = curCol->prev;
            }
            colIdx = 0;
            vtxIdx = 0;
            while (blk != NULL) {
                u32 **p;
                for (i = 0, p = blk->entries; i < 64 && *p != NULL; i++, p++) {
                    if (*p != (u32 *)-1) {
                        if (**p & 0x30) {
                            nColors = (**p & 8) ? 4 : 3;
                        } else {
                            nColors = 1;
                        }
                        nVerts = dl_vtx_cache_miss_mask(*p, &mask, vtxIdx);
                        if (colIdx + nColors > 64) {
                            colIdx = 0;
                            colBuf = dl_col_chunk_alloc();
                            curCol = curCol->next;
                        }
                        if (vtxIdx + nVerts > 32) {
                            vtxIdx = 0;
                            vtxBuf = dl_vtx_chunk_alloc();
                            curVtx = curVtx->next;
                        }
                        dl_cached_prim_update(*p,
                                      colBuf + colIdx * 4,
                                      curCol->data + colIdx * 4,
                                      vtxBuf + vtxIdx * 8,
                                      curVtx->data + vtxIdx * 8,
                                      arg3, obj, mask, nVerts);
                        colIdx += nColors;
                        vtxIdx += nVerts;
                    } else {
                        colIdx = 0;
                        colBuf = dl_col_chunk_alloc();
                        curCol = curCol->next;
                        vtxIdx = 0;
                        vtxBuf = dl_vtx_chunk_alloc();
                        curVtx = curVtx->next;
                        D_80105eb0++;
                        if (D_80105eb0 == 0) {
                            D_80105eb0 = 1;
                        }
                    }
                }
                blk = blk->next;
            }
            D_80105eb0++;
            if (D_80105eb0 == 0) {
                D_80105eb0 = 1;
            }
            D_8010c0b4 = &D_8010c0a0[D_8010c430.bufIdx];
            D_8010c09c = &D_8010c048[D_8010c430.bufIdx];
        }
    }
    return 1;
}

#define LIVE_PAD1(v, k) v = (v + (u32)(k)) ^ (v >> 1)
#define LIVE_PAD5(v, k) LIVE_PAD1(v, (k) + 1); LIVE_PAD1(v, (k) + 2); LIVE_PAD1(v, (k) + 3); LIVE_PAD1(v, (k) + 4); LIVE_PAD1(v, (k) + 5)
#define LIVE_PAD20(v, k) LIVE_PAD5(v, (k)); LIVE_PAD5(v, (k) + 5); LIVE_PAD5(v, (k) + 10); LIVE_PAD5(v, (k) + 15)
#define LIVE_PAD60(v, k) LIVE_PAD20(v, (k)); LIVE_PAD20(v, (k) + 20); LIVE_PAD20(v, (k) + 40)
#undef EMIT_GFX
#define EMIT_GFX(p, hi, lo) { Gfx *_g = (p)++; _g->w0 = (hi); _g->w1 = (lo); }
static inline Gfx *init_vtx_buf(Gfx *dl, u32 objF2C) {
    extern Gfx *D_80107fc4;
    extern VtxColBuf D_8010c038;
    extern PatchQueue D_8010ec88;

    CHECK_DL(dl);
    if (objF2C & 0x40000000) {
        if (D_8010ec88.count >= 64) {
            D_8010ec88.list = dl_patch_chunk_alloc();
            D_8010ec88.count = 0;
        }
        D_8010ec88.list[D_8010ec88.count++] = (u32)dl & 0xFFFFFF;
    }
    D_8010c038.cmd = dl;
    dl++;
    D_8010c038.count = 0;
    D_8010c038.buf = dl_vtx_chunk_alloc();
    return dl;
}

static inline Gfx *init_col_buf(Gfx *dl, u32 objF2C) {
    extern Gfx *D_80107fc4;
    extern VtxColBuf D_8010c028;
    extern PatchQueue D_8010ec88;

    CHECK_DL(dl);
    if (objF2C & 0x40000000) {
        if (D_8010ec88.count >= 64) {
            D_8010ec88.list = dl_patch_chunk_alloc();
            D_8010ec88.count = 0;
        }
        D_8010ec88.list[D_8010ec88.count++] = ((u32)dl & 0xFFFFFF) | 0x01000000;
    }
    D_8010c028.cmd = dl;
    dl++;
    D_8010c028.count = 0;
    D_8010c028.buf = dl_col_chunk_alloc();
    return dl;
}

static inline void end_vtx_batch(void) {
    extern VtxColBuf D_8010c038;

    Gfx *dl = D_8010c038.cmd;
    u8 n = D_8010c038.count;
    dl->w0 = ((((n << 10) | (((n * 8) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x04000000);
    D_80105eb0++;
    dl->w1 = (u32)D_8010c038.buf;
    if (D_80105eb0 == 0) {
        D_80105eb0 = 1;
    }
}

static inline void end_col_batch(void) {
    extern VtxColBuf D_8010c028;

    Gfx *dl = D_8010c028.cmd;
    dl->w0 = (((((D_8010c028.count * 4) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x02000000;
    dl->w1 = (u32)D_8010c028.buf;
}

s32 tile_stream_emit(HalMatrix *modelView, s32 viewToModel, MeshObj_u30 *obj, s32 lightArg, u8 addToLists) {
    extern SolidBuckets D_80100498;
    extern TransBuckets D_801004a0;
    extern s32 D_80105f90;
    extern PolyQueue D_80107fa8;
    extern Gfx *D_80107fc4;
    extern u32 *D_80107fec;
    extern SolidEntry_u30 D_80107ff0[];
    extern s32 D_801097f0;
    extern TransEntry_u30 D_801097f8[];
    extern u8 D_8010c044;
    extern u32 *D_8010c09c;
    extern u32 *D_8010c0a8;
    extern u32 *D_8010c0ac;
    extern u32 *D_8010c0b4;
    extern u32 *D_8010c3d4;
    extern HalCtx_u30 D_8010c430;
    extern u32 D_8010c48c;
    extern PatchQueue D_8010ec88;
    extern ViewBuckets_u30 D_8010f090[];
    extern Gfx *D_8010f850;
    extern u32 D_8010f854;
    extern s32 D_8011a864;

    u8 hasSolid;
    u8 hasTrans;
    u8 sp1A;
    u8 sp1B;
    u32 objFlags;
    s32 prevMat;
    u32 prevFlags;
    SortEntry_u30 *e;
    u32 i;
    s32 b;

    MeshObj_u30 *o1;
    obj->lastFrame = D_8010c48c;
    o1 = (MeshObj_u30 *)((u32)obj | (((u32)obj << 1) & 1U));
    if (o1->flags & 8) {
        D_80107fec = &o1->f3C;
        D_8010c3d4 = &o1->f40;
        D_8010c0b4 = &o1->f44;
        D_8010c09c = &o1->f4C;
        D_8010c0ac = &o1->f58;
        D_8010c0a8 = &o1->f54;
        o1->f3C = 0;
        o1->f44 = 0;
        o1->f48 = 0;
        o1->f4C = 0;
        o1->f50 = 0;
        o1->f54 = 0;
        o1->f58 = 0;
        D_8010ec88.count = 0x40;
        D_80107fa8.count = 0x40;
        o1->f2C |= 0xC0000000;
        o1->flags |= 0x10;
    } else {
        o1->f2C &= ~0x40000000;
    }

    objFlags = o1->flags;
    stamp_bucket_writer(o1, modelView, viewToModel, &hasSolid, &hasTrans);

    if (hasSolid != 0) {
        Gfx *dl = dl_chunk_new();
        o1->solidDL = dl;
        D_8010f850 = dl;
        if (addToLists != 0) {
            D_80107ff0[D_8011a864].dl = dl;
            D_80107ff0[D_8011a864].mat = D_8010f854;
            D_80107ff0[D_8011a864].obj = o1;
            D_8011a864++;
        }
        D_8010f850 = rsp_render_state_block_build(D_8010f850, objFlags, &sp1A, &sp1B);
        D_8010f850 = init_vtx_buf(D_8010f850, o1->f2C);
        D_8010f850 = init_col_buf(D_8010f850, o1->f2C);

        prevMat = -1;
        for (i = 0; i < D_8010c430.numTexBuckets; i++) {
            if (D_80100498.gen[i] == D_8010c044) {
                s32 mat;
                e = D_80100498.heads[i];
                mat = e->poly->matIdx;
                if (mat != prevMat) {
                    bucket_dl_emit(mat, objFlags, ((i & ~1) == 0) ? 8 : 0, &sp1B, &sp1A);
                    prevMat = mat;
                }
                CHECK_DL(D_8010f850);
                if (i & 1) {
                    EMIT_GFX(D_8010f850, 0xB7000000, 0x200);
                } else {
                    EMIT_GFX(D_8010f850, 0xB6000000, 0x200);
                }
                prevFlags = ~e->poly->flags;
                do {
                    prevFlags = dl_mesh_prim_emit(e->poly, o1, prevFlags, lightArg);
                    e = e->next;
                } while (e != NULL);
            }
        }

        end_vtx_batch();
        end_col_batch();
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xB8000000, 0);
    } else {
        o1->solidDL = NULL;
    }

    if (hasTrans != 0) {
        if (hasSolid != 0 && (o1->f2C & 0x40000000)) {
            if (D_80107fa8.count >= 64) {
                D_80107fa8.list = dl_poly_chunk_alloc();
                D_80107fa8.count = 0;
            }
            D_80107fa8.list[D_80107fa8.count++] = (void *)-1;
        }
        o1->transDL = D_8010f850 = dl_chunk_new();
        if (addToLists != 0) {
            s32 bucket;
            s32 idx;
            TransEntry_u30 *te;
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
                TransEntry_u30 *arr = D_801097f8;
                idx = D_80105f90;
                D_80105f90 = idx + 1;
                te = &arr[idx];
            }
            te->next = D_8010f090[D_801097f0].trans[bucket];
            D_8010f090[D_801097f0].trans[bucket] = te;
            te->dl = D_8010f850;
            te->mat = D_8010f854;
            te->obj = o1;
            te->onlyTrans = (hasSolid == 0);
        }
        D_8010f850 = rsp_render_state_block_build(D_8010f850, objFlags, &sp1A, &sp1B);
        D_8010f850 = init_vtx_buf(D_8010f850, o1->f2C);
        D_8010f850 = init_col_buf(D_8010f850, o1->f2C);

        prevMat = -1;
        {
        for (b = 0x3FF; b >= 0; b--) {
            if (D_801004a0.gen[b] == D_8010c044) {
                e = D_801004a0.heads[b];
                prevFlags = ~e->poly->flags;
                do {
                    i = e->poly->matIdx;
                    if ((s32)i != prevMat) {
                        CHECK_DL(D_8010f850);
                        EMIT_GFX(D_8010f850, 0xE7000000, 0);
                        material_stamp_pair_emit((u16)i, objFlags, ((e->poly->flags & 4) == 0) ? 8 : 0, &sp1B);
                        CHECK_DL(D_8010f850);
                        if (b & 0x200) {
                            EMIT_GFX(D_8010f850, 0xB7000000, 0x200);
                        } else {
                            EMIT_GFX(D_8010f850, 0xB6000000, 0x200);
                        }
                        prevMat = i;
                    }
                    prevFlags = dl_mesh_prim_emit(e->poly, o1, prevFlags, lightArg);
                    e = e->next;
                } while (e != NULL);
            }
        }

        }
        end_vtx_batch();
        end_col_batch();
        CHECK_DL(D_8010f850);
        EMIT_GFX(D_8010f850, 0xB8000000, 0);
    } else {
        o1->transDL = NULL;
    }

    if (o1->f2C & 0x40000000) {
        if (D_80107fa8.count >= 64) {
            D_80107fa8.list = dl_poly_chunk_alloc();
            D_80107fa8.count = 0;
        }
        D_80107fa8.list[D_80107fa8.count++] = NULL;
    }
    dl_parity_buffer_set_activate();
    if (((u32)modelView << 1) & 1U) {
        u32 padAcc = (u32)o1;
        LIVE_PAD60(padAcc, 0);
        LIVE_PAD60(padAcc, 60);
        LIVE_PAD60(padAcc, 120);
        D_80105f90 = (s32)(padAcc + (u32)o1);
        {
            u32 cs0;
            u32 cs1;
            u32 cs2;
            u32 cs3;
            u32 cs4;
            u32 cs5;
            u32 cs6;
            obj = (MeshObj_u30 *)dl_chunk_new();
            cs0 = (u32)dl_chunk_new();
            cs1 = (u32)dl_chunk_new();
            cs2 = (u32)dl_chunk_new();
            cs3 = (u32)dl_chunk_new();
            cs4 = (u32)dl_chunk_new();
            cs5 = (u32)dl_chunk_new();
            cs6 = (u32)dl_chunk_new();
            dl_parity_buffer_set_activate();
            D_80107fec = &obj->f3C + (cs0 + (cs0 >> 1) + cs1 + (cs1 >> 1) + cs2 + (cs2 >> 1) + cs3 + (cs3 >> 1) + cs4 + (cs4 >> 1) + cs5 + (cs5 >> 1) + cs6 + (cs6 >> 1));
        }
    }
    return 1;
}

s32 hal_BuildHeightmapDL(u32 arg0, s32 arg1, HmObj *obj, s32 unused) {
    extern u16 tex_rec_get_width(u16);
    extern PolyQueue D_80107fa8;
    extern Gfx *D_80107fc4;
    extern u32 *D_80107fec;
    extern SolidEntry_u31 D_80107ff0[];
    extern u32 D_8010c034;
    extern u32 *D_8010c09c;
    extern u32 *D_8010c0a8;
    extern u32 *D_8010c0ac;
    extern u32 *D_8010c0b4;
    extern u32 *D_8010c3d4;
    extern u32 D_8010c48c;
    extern U8Box D_8010ec8c;
    extern Gfx *D_8010f850;
    extern u32 D_8010f854;
    extern s32 D_8011a864;

    u8 sp18;
    u8 sp19;
    u32 objFlags;
    u16 prevTex;
    u16 texSize;
    HmTile *tile;
    Gfx *dl;

    obj->lastFrame = D_8010c48c;
    if (obj->flags & 8) {
        D_80107fec = &obj->f3C;
        D_8010c3d4 = &obj->f40;
        D_8010c0b4 = &obj->f44;
        D_8010c09c = &obj->f4C;
        D_8010c0ac = &obj->f58;
        D_8010c0a8 = &obj->f54;
        obj->f3C = 0;
        obj->f44 = 0;
        obj->f48 = 0;
        obj->f4C = 0;
        obj->f50 = 0;
        obj->f54 = 0;
        obj->f58 = 0;
        D_8010ec8c.count = 0x40;
        D_80107fa8.count = 0x40;
        obj->f2C |= 0xC0000000;
        obj->flags |= 0x10;
    } else {
        obj->f2C &= ~0x40000000;
    }

    objFlags = obj->flags;
    dl = dl_chunk_new();
    D_8010f850 = dl;
    obj->solidDL = dl;
    obj->transDL = NULL;

    D_80107ff0[D_8011a864].dl = dl;
    D_80107ff0[D_8011a864].mat = D_8010f854;
    D_80107ff0[D_8011a864].obj = obj;
    D_8011a864++;

    D_8010f850 = rsp_render_state_block_build(dl, objFlags, &sp18, &sp19);
    CHECK_DL(D_8010f850);
    EMIT_GFX(D_8010f850, 0xB7000000, 0x2200);

    prevTex = 0xFFFF;
    for (tile = obj->tiles; tile != NULL; tile = tile->next) {
        if (prevTex != tile->texIdx) {
            TexEntry *te = (TexEntry *)(tile->texIdx * 4 + D_8010c034);
            if (te->flags & 1) {
                texSize = tex_rec_get_width(te->texId);
            } else {
                texSize = 0;
            }
            bucket_dl_emit(tile->texIdx, objFlags, 0, &sp19, &sp18);
            prevTex = tile->texIdx;
        }
        if (D_8010f850 + 5 > D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = dl_chunk_new();
        }
        if (tile->lod == 2 && tile->f16 == 0 && tile->lod1 == 2 && tile->lod2 == 2 && tile->lod3 == 2 && tile->lod4 == 2 && ((tile->f18 | tile->f1A) | tile->f1C | tile->f1E) == 0) {
            s8 *h = tile->heights;
            u8 *c = tile->colors;
            u32 *cmd = (u32 *)D_8010f850;
            cmd[0] = 0x05000000 | ((tile->gridSize & 0xFF) << 16) | ((tile->flags & 1) ? 0x300 : 0x200);
            cmd[1] = (h[0] << 20) | ((h[4] << 4) & 0xFFFF);
            cmd[2] = (h[20] << 20) | ((h[24] << 4) & 0xFFFF);
            cmd[3] = (c[0] << 24) | (c[1] << 16) | (c[2] << 8) | c[3];
            cmd[4] = (c[16] << 24) | (c[17] << 16) | (c[18] << 8) | c[19];
            cmd[5] = (c[80] << 24) | (c[81] << 16) | (c[82] << 8) | c[83];
            cmd[6] = (c[96] << 24) | (c[97] << 16) | (c[98] << 8) | c[99];
            cmd[7] = ((texSize - 1) << 5) & 0xFFFF;
            cmd[8] = (tile->x << 16) | tile->y;
            cmd[9] = (tile->z << 16) | ((tile->f22 << 2) & 0xFFFF);
        } else {
            s32 gs = (u16)tile->gridSize;
            u8 ss = tile->stepShift;
            u32 *cmd;
            s32 step;
            u32 w0 = 0x05000000 | ((gs & 0xFF) << 16) | ((ss & 0xF) << 12) | ((tile->flags & 1) << 8) | tile->lod;
            cmd = (u32 *)D_8010f850;
            cmd[0] = w0;
            cmd[1] = (tile->lod1 << 24) | (tile->lod2 << 16) | (tile->lod3 << 8) | tile->lod4;
            cmd[2] = (u32)tile->heights;
            cmd[3] = (u32)tile->colors;
            step = ((gs - 1) >> ss) + 1;
            cmd[4] = (((u16)tile->gridSize * (u16)tile->gridSize) << 16) | ((step * step * 4) & 0xFFFF);
            cmd[5] = (tile->f16 << 16) | tile->f18;
            cmd[6] = (tile->f1A << 16) | tile->f1C;
            cmd[7] = (tile->f1E << 16) | ((((texSize - 1) << (tile->lod + 5)) / ((u16)tile->gridSize - 1)) & 0xFFFF);
            cmd[8] = (tile->x << 16) | tile->y;
            cmd[9] = (tile->z << 16) | ((tile->f22 << tile->lod) & 0xFFFF);
        }
        {
            Gfx *cur = D_8010f850;
            if (obj->f2C & 0x40000000) {
                if (D_80107fa8.count >= 64) {
                    D_80107fa8.list = dl_poly_chunk_alloc();
                    D_80107fa8.count = 0;
                }
                D_80107fa8.list[D_80107fa8.count++] = cur;
            }
        }
        D_8010f850 += 5;
    }

    CHECK_DL(D_8010f850);
    {
        Gfx *g = D_8010f850++;
        g->w0 = 0xB8000000;
        g->w1 = 0;
    }
    if (obj->f2C & 0x40000000) {
        if (D_80107fa8.count >= 64) {
            D_80107fa8.list = dl_poly_chunk_alloc();
            D_80107fa8.count = 0;
        }
        D_80107fa8.list[D_80107fa8.count++] = NULL;
    }
    dl_parity_buffer_set_activate();
    return 1;
}

u8 hal_UpdateHeightmapDL(s32 arg0, s32 arg1, HmObj_u32 *obj) {
    extern u16 tex_rec_get_width(u16);
    extern u32 D_8010c034;
    extern u32 D_8010c48c;

    HmBlock *blk = obj->blocks;
    HmTile *tile;
    u16 prevTex;
    u16 texSize;
    u32 i;

    obj->lastFrame = D_8010c48c;
    if (blk != NULL) {
        while (blk->prev != NULL) {
            blk = blk->prev;
        }
        tile = obj->tiles;
        prevTex = 0xFFFF;
        while (blk != NULL) {
            u32 **base = blk->entries;
            for (i = 0; i < 64; i++) {
                if (base[i] == NULL) {
                    break;
                }
                if (tile->flags & 2) {
                    tile->flags &= ~2;
                    if (prevTex != tile->texIdx) {
                        TexEntry *te = (TexEntry *)(tile->texIdx * 4 + D_8010c034);
                        if (te->flags & 1) {
                            texSize = tex_rec_get_width(te->texId);
                        } else {
                            texSize = 0;
                        }
                        prevTex = tile->texIdx;
                    }
                    if (tile->lod == 2 && tile->f16 == 0 && tile->lod1 == 2 && tile->lod2 == 2 && tile->lod3 == 2 && tile->lod4 == 2 && tile->f18 == 0 && tile->f1A == 0 && tile->f1C == 0 && tile->f1E == 0) {
                        s8 *h = tile->heights;
                        u8 *c = tile->colors;
                        u32 *cmd = base[i];
                        cmd[0] = 0x05000000 | ((tile->gridSize & 0xFF) << 16) | ((tile->flags & 1) ? 0x300 : 0x200);
                        cmd[1] = (h[0] << 20) | ((h[4] << 4) & 0xFFFF);
                        cmd[2] = (h[20] << 20) | ((h[24] << 4) & 0xFFFF);
                        cmd[3] = (c[0] << 24) | (c[1] << 16) | (c[2] << 8) | c[3];
                        cmd[4] = (c[16] << 24) | (c[17] << 16) | (c[18] << 8) | c[19];
                        cmd[5] = (c[80] << 24) | (c[81] << 16) | (c[82] << 8) | c[83];
                        cmd[6] = (c[96] << 24) | (c[97] << 16) | (c[98] << 8) | c[99];
                        cmd[7] = ((texSize - 1) << 5) & 0xFFFF;
                        cmd[8] = (tile->x << 16) | tile->y;
                        cmd[9] = (tile->z << 16) | ((tile->f22 << 2) & 0xFFFF);
                    } else {
                        s32 gs = (u16)tile->gridSize;
                        u8 ss = tile->stepShift;
                        u32 *cmd;
                        s32 step;
                        u32 w0 = 0x05000000 | ((gs & 0xFF) << 16) | ((ss & 0xF) << 12) | ((tile->flags & 1) << 8) | tile->lod;
                        cmd = base[i];
                        cmd[0] = w0;
                        cmd[1] = (tile->lod1 << 24) | (tile->lod2 << 16) | (tile->lod3 << 8) | tile->lod4;
                        cmd[2] = (u32)tile->heights;
                        cmd[3] = (u32)tile->colors;
                        step = ((gs - 1) >> ss) + 1;
                        cmd[4] = (((u16)tile->gridSize * (u16)tile->gridSize) << 16) | ((step * step * 4) & 0xFFFF);
                        cmd[5] = (tile->f16 << 16) | tile->f18;
                        cmd[6] = (tile->f1A << 16) | tile->f1C;
                        cmd[7] = (tile->f1E << 16) | ((((texSize - 1) << (tile->lod + 5)) / ((u16)tile->gridSize - 1)) & 0xFFFF);
                        cmd[8] = (tile->x << 16) | tile->y;
                        cmd[9] = (tile->z << 16) | ((tile->f22 << tile->lod) & 0xFFFF);
                    }
                }
                tile = tile->next;
            }
            blk = blk->next;
        }
    }
    obj->flags &= ~0x200;
    return 1;
}

void walk_sprite_rec_chain(ObjArg *arg0, Mat34 *arg1, u8 *arg2, u8 *arg3, u8 *arg4, u8 *arg5, u16 *arg6, u16 *arg7) {
    extern TexBuckets D_80100498;
    extern DepthBuckets D_801004a0;
    extern MatSlot_u33 *D_8010c034;
    extern u8 D_8010c044;

    SortEntry *pool = stamp_tag_sweep();
    PrimItem *item;

    *arg2 = 0;
    *arg3 = 0;
    *arg4 = 0;
    *arg5 = 0;
    *arg6 = 0xFFFF;
    *arg7 = 0;

    item = arg0->head;
    while (item != NULL) {
        u16 flags = item->flags;
        s32 idx;
        SortEntry *e;
        SortEntry **headPtr;
        if (flags & 0x100) {
            Vec3 pos;
            s32 z;

            if ((flags & 3) != 0) {
                *arg5 = 1;
            } else {
                *arg4 = 1;
            }
            pos.x = (f32)item->x * 0.00390625f;
            pos.y = (f32)item->y * 0.00390625f;
            pos.z = (f32)item->z * 0.00390625f;
            z = (s32)(arg1->m[2][0] * pos.x + arg1->m[2][1] * pos.y + arg1->m[2][2] * pos.z + arg1->tz);
            idx = (s32)(((f32)z * 256.0f) * 0.015625f);
            idx = (idx < 0) ? 0 : ((idx >= 0x200) ? 0x1FF : idx);
            if (idx < *arg6) {
                *arg6 = idx;
            }
            if (idx > *arg7) {
                *arg7 = idx;
            }
            e = pool++;
            e->item = item;
            if (D_801004a0.stamps[idx] == D_8010c044) {
                e->next = D_801004a0.heads[idx];
            } else {
                e->next = NULL;
                D_801004a0.stamps[idx] = D_8010c044;
            }
            headPtr = &D_801004a0.heads[idx];
        } else {
            MatSlot_u33 *mat;

            if ((flags & 3) != 0) {
                *arg3 = 1;
            } else {
                *arg2 = 1;
            }
            idx = item->matIdx;
            mat = (MatSlot_u33 *)((idx * 4) + (u32)D_8010c034);
            if (mat->flags & 1) {
                idx = (mat->texIdx + 1) * 2;
            } else {
                idx = 0;
            }
            e = pool++;
            e->item = item;
            if (D_80100498.stamps[idx] == D_8010c044) {
                e->next = D_80100498.heads[idx];
            } else {
                e->next = NULL;
                D_80100498.stamps[idx] = D_8010c044;
            }
            headPtr = (SortEntry **)((idx * 4) + (u32)D_80100498.heads);
        }
        *headPtr = e;
        item = item->next;
    }
}

static __inline__ Gfx_u34 *emit_vtx(Gfx_u34 *dl, u16 *out_idx, VtxPos_u34 *v) {
    extern VtxBufState D_8010c038;

    if (32 - D_8010c038.count <= 0) {
        dl = dl_vtx_batch_flush_and_open(dl, 0);
    }
    D_8010c038.buf[D_8010c038.count] = *v;
    *out_idx = D_8010c038.count++;
    return dl;
}

Gfx_u34 *texmat_cell_consumer(Gfx_u34 *dl, HalSprite *spr, void *mtx) {
    extern void hal_MtxTransformPoint(void *, F5Vec3f *, F5Vec3f *);
    extern void hal_MtxRotateVector(void *, F5Vec3f *, F5Vec3f *);
    extern f32 hal_VecNormalize(F5Vec3f *);
    extern Gfx_u34 *D_80107fc4;

    F5Vec3f pos_xf;
    F5Vec3f pos_in;
    F5Vec3f dir_xf;
    F5Vec3f dir_in;
    VtxPos_u34 vtx;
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

    if (dl >= D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }

    if (spr->flags & 0x200) {
        Gfx_u34 *gp = dl++;
        gp->w0 = 0xFA008000;
        gp->w1 = ((u32)spr->red << 24) | ((u32)spr->green << 16) | ((u32)spr->blue << 8) | (u32)spr->alpha;
    } else {
        Gfx_u34 *gp = dl++;
        gp->w0 = 0xFA008000;
        gp->w1 = 0xFFFFFFFF;
    }

    if (dl >= D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }

    {
        Gfx_u34 *gp = dl++;
        f32 z_scaled;
        gp->w0 = 0xEE000000;
        if (pos_xf.z <= D_8010c4c4) {
            z_scaled = D_8010c4c4 * 256.0f;
        } else {
            z_scaled = pos_xf.z * 256.0f;
        }
        gp->w1 = (u32)(((((D_8010c3cc * z_scaled + D_80107fb0) / z_scaled) * 511.0f) + 511.0f) * 32.0f) << 16;
    }

    if (dl + 4 > D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }
    dl[0].w0 = 0xB4000006;
    dl[0].w1 = (((u32)(u8)(idx[3] * 5)) << 24) | (((u32)(u8)(idx[0] * 5)) << 16) | (((u32)(u8)(idx[1] * 5)) << 8) | ((u32)(u8)(idx[2] * 5));
    dl[1].w0 = 0;
    dl[1].w1 = 0;
    dl[2].w0 = 0;
    dl[2].w1 = 0x10000000;
    dl[3].w0 = 0x10001000;
    dl[3].w1 = 0x00001000;
    dl += 4;

    return dl;
}

static __inline__ Gfx_u35 *emit_vtx_u35(Gfx_u35 *dl, u16 *out_idx, VtxPos_u35 *v) {
    extern VtxBufState_u35 D_8010c038;

    if (32 - D_8010c038.count <= 0) {
        dl = dl_vtx_batch_flush_and_open(dl, 0);
    }
    D_8010c038.buf[D_8010c038.count] = *v;
    *out_idx = D_8010c038.count++;
    return dl;
}

static __inline__ void vtx_open(void) {
    extern Gfx_u35 *D_8010f850;
    extern Gfx_u35 *D_80107fc4;
    extern VtxBufState_u35 D_8010c038;

    Gfx_u35 *p = D_8010f850;
    if (p >= D_80107fc4) {
        p->w0 = 0xB5000000;
        p->w1 = 0;
        p = dl_chunk_new();
    }
    D_8010c038.group_gfx = p++;
    D_8010c038.count = 0;
    D_8010c038.buf = dl_vtx_chunk_alloc();
    D_8010f850 = p;
}

static __inline__ void vtx_flush(void) {
    extern VtxBufState_u35 D_8010c038;

    Gfx_u35 *p = D_8010c038.group_gfx;
    u8 cnt = D_8010c038.count;
    p->w0 = 0x04000000 | (((cnt << 10) | ((((cnt * 8) + 15) & 0xFFF0) - 1)) & 0xFFFF);
    p->w1 = (u32)D_8010c038.buf;
    D_80105eb0++;
    if (D_80105eb0 == 0) {
        D_80105eb0 = 1;
    }
}

static __inline__ void emit_sprite_quad_dim(HalSprite_u35 *rec, u16 *vtx_idx_p, u32 tex_dim, u8 tri_flags) {
    extern ColdTblState D_8010c430;
    extern Gfx_u35 *D_8010f850;
    extern Gfx_u35 *D_80107fc4;

    u32 tf;
    if (D_8010f850 + 3 > D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = dl_chunk_new();
    }
    tf = tri_flags;
    if (rec->flags & 0x200) {
        Gfx_u35 *out = D_8010f850;
        { u32 _v = (*vtx_idx_p) * 5; u32 _bd; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; _bd = 0; } _bd = 0xBD000000; tf |= _bd; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = ((u32)rec->r << 24) | ((u32)rec->g << 16) | ((u32)rec->b << 8) | rec->a;
        out[1].w0 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = tex_dim;
        out[2].w1 = 0;
    } else {
        Gfx_u35 *out = D_8010f850;
        { u32 _v = (*vtx_idx_p) * 5; u32 _bd; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; _bd = 0; } _bd = 0xBD000000; tf |= _bd; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = 0xFFFFFFFF;
        out[1].w0 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = tex_dim;
        out[2].w1 = 0;
    }
    D_8010f850 += 3;
}

static __inline__ void emit_sprite_quad_inst(HalSprite_u35 *rec, u16 *vtx_idx_p, u16 inst_idx, u8 tri_flags) {
    extern u32 tex_rec_get_width(u32);
    extern u32 tex_rec_get_height(u32);
    extern ColdTblState D_8010c430;
    extern Gfx_u35 *D_8010f850;
    extern Gfx_u35 *D_80107fc4;

    u32 tf;
    if (D_8010f850 + 3 > D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = dl_chunk_new();
    }
    tf = tri_flags;
    if (rec->flags & 0x200) {
        Gfx_u35 *out = D_8010f850;
        { u32 _v = (*vtx_idx_p) * 5; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; } tf |= 0xBD000000; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = ((u32)rec->r << 24) | ((u32)rec->g << 16) | ((u32)rec->b << 8) | rec->a;
        out[1].w0 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = (tex_rec_get_width((u16)inst_idx) << 21) | ((tex_rec_get_height((u16)inst_idx) << 5) & 0xFFE0);
        out[2].w1 = 0;
    } else {
        Gfx_u35 *out = D_8010f850;
        { u32 _v = (*vtx_idx_p) * 5; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; } tf |= 0xBD000000; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = 0xFFFFFFFF;
        out[1].w0 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = (tex_rec_get_width((u16)inst_idx) << 21) | ((tex_rec_get_height((u16)inst_idx) << 5) & 0xFFE0);
        out[2].w1 = 0;
    }
    D_8010f850 += 3;
}

u32 bucket_record_emit(HalMatrix_u35 *mtx, void *unused, HalObject *obj, s32 unused2) {
    extern u32 tex_rec_get_width(u32);
    extern u32 tex_rec_get_height(u32);
    extern u32 D_8010c48c;
    extern ColdTblState D_8010c430;
    extern void *D_80107fec;
    extern void *D_8010c3d4;
    extern void *D_8010c0b4;
    extern void *D_8010c09c;
    extern void *D_8010c0ac;
    extern void *D_8010c0a8;
    extern u8 D_8010ec8c[1];
    extern Gfx_u35 *D_8010f850;
    extern Gfx_u35 *D_80107fc4;
    extern void *D_8010f854;
    extern SolidEntry_u35 D_80107ff0[];
    extern u32 D_8011a864;
    extern VtxBufState_u35 D_8010c038;
    extern StampTable D_80100498;
    extern StampTableB D_801004a0;
    extern u8 D_8010c044;
    extern u32 D_80105f90;
    extern TransEntry_u35 D_801097f8[];
    extern TransEntry_u35 *D_8010f090[][0x60];
    extern u32 D_801097f0;
    extern TexMatEntry *D_8010c034;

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
    HalSprite_u35 *rec;

    obj->frame_id = D_8010c48c;
    if (obj->flags & 8) {
        D_80107fec = &obj->unk3c;
        D_8010c3d4 = &obj->unk40;
        D_8010c0b4 = &obj->unk44;
        D_8010c09c = &obj->unk4c;
        D_8010c0ac = &obj->unk58;
        D_8010c0a8 = &obj->unk54;
        obj->unk3c = 0;
        obj->unk44 = 0;
        obj->unk48 = 0;
        obj->unk4c = 0;
        obj->unk50 = 0;
        obj->unk54 = 0;
        obj->unk58 = 0;
        D_8010ec8c[0] = 0x40;
        D_80107fac[0] = 0x40;
        obj->unk2c |= 0xC0000000;
        obj->flags |= 0x10;
    } else {
        obj->unk2c &= ~0x40000000;
    }

    mode_flags = obj->flags;
    mode_flags |= 0x280000;
    walk_sprite_rec_chain(obj, mtx, &has_b_opaque, &has_b_alpha, &has_a_opaque, &has_a_alpha, &min_bucket, &max_bucket);

    if (has_b_alpha != 0 || has_b_opaque != 0) {
        D_8010f850 = dl_chunk_new();
        obj->solid_dl = D_8010f850;
        D_80107ff0[D_8011a864].dl = D_8010f850;
        D_80107ff0[D_8011a864].mtx = D_8010f854;
        D_80107ff0[D_8011a864].obj = obj;
        D_8011a864++;

        D_8010f850 = rsp_render_state_block_build(D_8010f850, mode_flags, &memo_b, &memo_a);
        if (D_8010f850 >= D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = dl_chunk_new();
        }
        {
            Gfx_u35 *gp = D_8010f850++;
            gp->w0 = 0xB6000000;
            gp->w1 = 0x2200;
        }

        if (has_b_opaque != 0) {
            vtx_open();
            for (i = 0; i < D_8010c430.stamp_count; i++) {
                if (D_80100498.tags[i] == D_8010c044) {
                    u32 tex_dim;
                    link = D_80100498.heads[i];
                    if (D_8010f850 >= D_80107fc4) {
                        D_8010f850->w0 = 0xB5000000;
                        D_8010f850->w1 = 0;
                        D_8010f850 = dl_chunk_new();
                    }
                    {
                        Gfx_u35 *gp = D_8010f850++;
                        gp->w0 = 0xE7000000;
                        gp->w1 = 0;
                    }
                    bucket_dl_emit(link->rec->mat_idx, mode_flags, 4, &memo_a, &memo_b);
                    inst_idx = (i >> 1) - 1;
                    tex_dim = (tex_rec_get_width((u16)inst_idx) << 21) | ((tex_rec_get_height((u16)inst_idx) << 5) & 0xFFE0);
                    do {
                        rec = link->rec;
                        if (!(rec->flags & 3)) {
                            u8 tri_flags;
                            D_8010f850 = emit_vtx_u35(D_8010f850, &vtx_idx, &rec->vtx);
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
                        link = link->next;
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        if (has_b_alpha != 0) {
            if (D_8010f850 >= D_80107fc4) {
                D_8010f850->w0 = 0xB5000000;
                D_8010f850->w1 = 0;
                D_8010f850 = dl_chunk_new();
            }
            {
                Gfx_u35 *gp = D_8010f850++;
                gp->w0 = 0x01020040;
                gp->w1 = (u32)&D_8002e710;
            }
            vtx_open();
            for (i = 0; i < D_8010c430.stamp_count; i++) {
                if (D_80100498.tags[i] == D_8010c044) {
                    link = D_80100498.heads[i];
                    if (D_8010f850 >= D_80107fc4) {
                        D_8010f850->w0 = 0xB5000000;
                        D_8010f850->w1 = 0;
                        D_8010f850 = dl_chunk_new();
                    }
                    {
                        Gfx_u35 *gp = D_8010f850++;
                        gp->w0 = 0xE7000000;
                        gp->w1 = 0;
                    }
                    bucket_dl_emit(link->rec->mat_idx, mode_flags, 0x14, &memo_a, &memo_b);
                    do {
                        HalSprite_u35 *r2 = link->rec;
                        if (r2->flags & 3) {
                            D_8010f850 = texmat_cell_consumer(D_8010f850, r2, mtx);
                        }
                        link = link->next;
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        if (D_8010f850 >= D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = dl_chunk_new();
        }
        {
            Gfx_u35 *gp = D_8010f850++;
            gp->w0 = 0xB8000000;
            gp->w1 = 0;
        }
    } else {
        obj->solid_dl = 0;
    }

    if (has_a_alpha != 0 || has_a_opaque != 0) {
        s32 b;
        TransEntry_u35 *te;
        {
            Gfx_u35 *dl = dl_chunk_new();
            obj->trans_dl = dl;
            D_8010f850 = dl;
        }
        bi = (s32)((256.0f * mtx->tz) * (1.0f / 512.0f));
        b = (bi < 0) ? 0 : ((bi >= 0x40) ? 0x3F : bi);
        te = &D_801097f8[D_80105f90];
        D_80105f90++;
        te->next = D_8010f090[D_801097f0][b];
        D_8010f090[D_801097f0][b] = te;
        te->dl = D_8010f850;
        te->mtx = D_8010f854;
        te->obj = obj;
        te->no_solid = (has_b_alpha == 0 && has_b_opaque == 0);

        mode_flags |= 0x280000;
        D_8010f850 = rsp_render_state_block_build(D_8010f850, mode_flags, &memo_b, &memo_a);
        if (D_8010f850 >= D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = dl_chunk_new();
        }
        {
            Gfx_u35 *gp = D_8010f850++;
            gp->w0 = 0xB6000000;
            gp->w1 = 0x2200;
        }

        if (has_a_opaque != 0) {
            vtx_open();
            prev_mat = -1;
            for (bi = max_bucket; bi >= min_bucket; bi--) {
                if (D_801004a0.tags[bi] == D_8010c044) {
                    link = D_801004a0.heads[(u32)bi | (((u32)bi << 1) & 1U)];
                    do {
                        rec = link->rec;
                        if (!(rec->flags & 3)) {
                                    u8 tri_flags;
                            Gfx_u35 *dl;
                            i = rec->mat_idx;
                            if ((s32)i != prev_mat) {
                                if (D_8010f850 >= D_80107fc4) {
                                    D_8010f850->w0 = 0xB5000000;
                                    D_8010f850->w1 = 0;
                                    D_8010f850 = dl_chunk_new();
                                }
                                {
                                    Gfx_u35 *gp = D_8010f850++;
                                    gp->w0 = 0xE7000000;
                                    gp->w1 = 0;
                                }
                                material_stamp_pair_emit((u16)i, mode_flags, 4, &memo_a);
                                prev_mat = i;
                            }
                            {
                                Gfx_u35 *dl = D_8010f850;
                                if (32 - D_8010c038.count <= 0) {
                                    dl = dl_vtx_batch_flush_and_open(dl, 0);
                                }
                                D_8010c038.buf[D_8010c038.count] = rec->vtx;
                                vtx_idx = D_8010c038.count++;
                                D_8010f850 = dl;
                            }
                            inst_idx = D_8010c034[prev_mat].mat_id;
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
                        link = link->next;
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        if (has_a_alpha != 0) {
            if (D_8010f850 >= D_80107fc4) {
                D_8010f850->w0 = 0xB5000000;
                D_8010f850->w1 = 0;
                D_8010f850 = dl_chunk_new();
            }
            {
                Gfx_u35 *gp = D_8010f850++;
                gp->w0 = 0x01020040;
                gp->w1 = (u32)&D_8002e710;
            }
            vtx_open();
            prev_mat = -1;
            for (bi = max_bucket; bi >= min_bucket; bi--) {
                if (D_801004a0.tags[bi] == D_8010c044) {
                    link = D_801004a0.heads[bi];
                    do {
                        rec = link->rec;
                        if (rec->flags & 3) {
                            i = rec->mat_idx;
                            if ((s32)i != prev_mat) {
                                if (D_8010f850 >= D_80107fc4) {
                                    D_8010f850->w0 = 0xB5000000;
                                    D_8010f850->w1 = 0;
                                    D_8010f850 = dl_chunk_new();
                                }
                                {
                                    Gfx_u35 *gp = D_8010f850++;
                                    gp->w0 = 0xE7000000;
                                    gp->w1 = 0;
                                }
                                material_stamp_pair_emit((u16)i, mode_flags, 0x14, &memo_a);
                                prev_mat = i;
                            }
                            D_8010f850 = texmat_cell_consumer(D_8010f850, rec, mtx);
                        }
                        link = link->next;
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        if (D_8010f850 >= D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = dl_chunk_new();
        }
        {
            Gfx_u35 *gp = D_8010f850++;
            gp->w0 = 0xB8000000;
            gp->w1 = 0;
        }
    } else {
        obj->trans_dl = 0;
    }

    dl_parity_buffer_set_activate();
    return 1;
}

u8 hal_BuildObjectDL(s32 arg0, s32 arg1, DrawObj *arg2, s32 arg3) {
    if (arg2->flags & 0x80000) {
        f32 *p = &D_8010ec80;
        f32 z;
        if (arg2->z <= D_8010c4c4) {
            z = D_8010c4c4 * 256.0f;
        } else {
            z = arg2->z * 256.0f;
        }
        *p = (f32)(u16)(((((D_8010c3cc * z) + D_80107fb0) / z) * 511.0f + 511.0f) * 32.0f);
    }
    if (arg2->flags < 0) {
        return hal_BuildHeightmapDL(arg0, arg1, arg2, arg3);
    }
    if (arg2->flags & 0x40000000) {
        return bucket_record_emit(arg0, arg1, arg2, arg3);
    }
    return tile_stream_emit(arg0, arg1, arg2, arg3, 1);
}

static __inline__ void hal_SetFogDistance(f32 *out, f32 dist) {
    f32 z;
    u16 val;
    if (dist <= D_8010c4c4) {
        z = D_8010c4c4 * 256.0f;
    } else {
        z = dist * 256.0f;
    }
    val = (u16)((((((D_8010c3cc * z) + D_80107fb0) / z) * 511.0f) + 511.0f) * 32.0f);
    *out = (f32)val;
}

s32 record_emit_driver(HalObject_u37 *obj, HalMatrix_u37 *parent, HalView *view) {
    extern void hal_MtxMul(HalMatrix_u37 *, HalMatrix_u37 *, HalMatrix_u37 *);
    extern void hal_MtxInverse(HalMatrix_u37 *, HalMatrix_u37 *);

    HalMatrix_u37 modelView;
    HalMatrix_u37 viewToModel;

    if (obj->flags & 0x80000) {
        hal_SetFogDistance(&D_8010ec80, obj->fogDist);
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
        for (l = view->lights; l != NULL; l = l->next) {
            light_Transform(l, &viewToModel);
        }
        tile_stream_emit(&modelView, &viewToModel, obj, view, 0);
    }
    return 1;
}

u8 thng_build_dispatch(HalMatrix_u38 *modelView, s32 viewToModel, HalObject_u38 *obj, void *view) {
    extern HalObject_u38 *D_800ffc80[];
    extern s32 D_80105f90;
    extern SolidEntry_u38 D_80107ff0[];
    extern s32 D_801097f0;
    extern TransEntry_u38 D_801097f8[];
    extern StampBox D_8010c48c;
    extern BucketLayer D_8010f090[];
    extern void *D_8010f854;
    extern s32 D_8011a864;

    HalObject_u38 *src;
    u8 ok = 1;

    if (obj->flags & 4) {
        src = obj->source;
        if (D_8010c48c.stamp == src->viewStamp) {
queue:
            if (src->solidDL != 0) {
                D_80107ff0[D_8011a864].dl = src->solidDL;
                D_80107ff0[D_8011a864].mat = D_8010f854;
                D_80107ff0[D_8011a864].obj = obj;
                D_8011a864++;
            }
            if (src->transDL != 0) {
                s32 z = (s32)(modelView->tz * 256.0f) / 512;
                s32 bucket = (z < 0) ? 0 : ((z >= 0x40) ? 0x3F : z);
                TransEntry_u38 *arr = D_801097f8;
                TransEntry_u38 *te = &arr[D_80105f90];
                te->next = D_8010f090[D_801097f0].b[bucket];
                D_8010f090[D_801097f0].b[bucket] = te;
                te->dl = src->transDL;
                te->mat = D_8010f854;
                te->obj = obj;
                D_80105f90++;
                te->noSolid = (src->solidDL == 0);
            }
            return ok;
        } else {
            D_800ffc80[D_800ffbc4++] = src;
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
        if (D_8010c48c.stamp == obj->viewStamp) {
            src = obj->source;
            goto queue;
        }
    }
    return hal_BuildObjectDL(modelView, viewToModel, obj, view);
}

u8 hal_DrawNodeList(SceneNode *node, HalMatrix_u39 *parent_mtx, HalMatrix_u39 *parent_inv, ViewCtx *view) {
    extern void hal_MtxMul(HalMatrix_u39 *, HalMatrix_u39 *, HalMatrix_u39 *);
    extern void hal_MtxInverse(HalMatrix_u39 *, HalMatrix_u39 *);
    extern s32 D_8010f854;

    HalMatrix_u39 cur_mtx;
    HalMatrix_u39 cur_inv;
    u8 ok = 1;
    do {
        hal_MtxMul(parent_mtx, &node->mtx, &cur_mtx);
        if (parent_inv != NULL) {
            hal_MtxInverse(&D_801046e0, &node->mtx);
            hal_MtxMul(&D_801046e0, parent_inv, &cur_inv);
        } else {
            hal_MtxInverse(&cur_inv, &node->mtx);
        }
        if (node->objs != NULL) {
            rsp_matrix_pack(D_8010f854, &cur_mtx);
            D_80104714 = view->lights;
            while (D_80104714 != NULL) {
                light_Transform(D_80104714, &cur_inv);
                D_80104714 = D_80104714->next;
            }
            D_80104710 = node->objs;
            while (D_80104710 != NULL && ok) {
                ok = thng_build_dispatch(&cur_mtx, &cur_inv, D_80104710, view);
                D_80104710 = D_80104710->next;
            }
            D_8010f854 += 0x40;
        }
        if (node->child != NULL && ok) {
            ok = hal_DrawNodeList(node->child, &cur_mtx, &cur_inv, view);
        }
        node = node->next;
    } while (node != NULL && ok);
    return ok;
}

void dl_quad_emit(s32 arg0, s16 x0, s16 y0, s16 x1, s16 y1, u16 dsdx, u16 dtdy) {
    extern Gfx *D_80107fc4;
    extern HalDim D_8010c430;
    extern Gfx *D_8010f850;

    u32 s, t;
    if (y1 < 0 || x1 < 0) {
        return;
    }
    if (y0 >= (s16)(D_8010c430.h * 4) || x0 >= (s16)(D_8010c430.w * 4)) {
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
    if (y1 > D_8010c430.h * 4) {
        y1 = D_8010c430.h * 4;
    }
    if (x1 > D_8010c430.w * 4) {
        x1 = D_8010c430.w * 4;
    }
    if (D_8010f850 + 1 >= D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = dl_chunk_new();
    }
    {
        Gfx *dl = D_8010f850;
        dl[0].w0 = 0xE4000000 | ((x1 & 0xFFF) << 12) | (y1 & 0xFFF);
        dl[0].w1 = ((x0 & 0xFFF) << 12) | (y0 & 0xFFF);
        dl[1].w0 = (s << 21) | ((t << 5) & 0xFFE0);
        dl[1].w1 = (dsdx << 16) | dtdy;
        D_8010f850 = dl + 2;
    }
}

void sprite_layer_tile_dl_emit(HalBitmap *bm, HalView_u41 *view) {
    extern u16 tex_rec_get_width(u32);
    extern u16 tex_rec_get_height(u32);
    extern TexMatEntry *D_8010c034;
    extern StampTable_u41 D_80100498;
    extern u8 D_8010c044;
    extern Gfx_u41 *D_8010f850;
    extern Gfx_u41 *D_80107fc4;
    extern u32 D_8010c050;
    extern Gfx_u41 *D_8010c0c8[];
    extern u32 D_8010c098;
    extern TransBucketView D_8010f090[];
    extern u32 D_801097f0;

    u8 out_a;
    u8 out_b;
    u16 dsdx;
    u16 dtdy;
    u16 max_mat;
    u16 tile;
    Gfx_u41 *dl_start;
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
            tile = bm->tiles[idx];
            if (tile != 0xFFFF) {
                if (D_8010c034[tile].flags & 1) {
                    mat = D_8010c034[tile].mat_id + 1;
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
                if (D_80100498.tags[mat] == D_8010c044) {
                    node->next = D_80100498.heads[mat];
                } else {
                    node->next = 0;
                    D_80100498.tags[mat] = D_8010c044;
                }
                D_80100498.heads[mat] = node;
            }
            idx++;
        }
    }

    D_8010f850 = dl_chunk_new();
    dl_start = D_8010f850;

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
        if (D_8010f850 >= D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = dl_chunk_new();
        }
        prim_z_p = &D_8010ec80;
        if (bm->depth <= D_8010c4c4) {
            z = D_8010c4c4 * 256.0f;
        } else {
            z = bm->depth * 256.0f;
        }
        *prim_z_p = (f32)((u16)(u32)(((((D_8010c3cc * z + D_80107fb0) / z) * 511.0f) + 511.0f) * 32.0f));
        state_mode |= 0x80000;
    }

    D_8010f850 = rsp_render_state_block_build(D_8010f850, state_mode, &out_a, &out_b);
    if (D_8010f850 >= D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = dl_chunk_new();
    }

    if (bm->flags & 2) {
        Gfx_u41 *gp = D_8010f850++;
        gp->w0 = 0xFA008000;
        gp->w1 = ((u32)bm->r << 24) | ((u32)bm->g << 16) | ((u32)bm->b << 8) | (u32)bm->a;
    } else {
        Gfx_u41 *gp = D_8010f850++;
        gp->w0 = 0xFA008000;
        gp->w1 = 0xFFFFFFFF;
    }

    base_x = (s32)((bm->pos_x + (f32)view->origin_x) * 4.0f);
    base_y = (s32)((bm->pos_y + (f32)view->origin_y) * 4.0f);
    dsdx = (u32)(1024.0f / bm->scale_x);
    dtdy = (u32)(1024.0f / bm->scale_y);

    if (bm->flags & 0x10) {
        coords = bm->coords;
    } else {
        u32 mat_id;
        idx = 0;
        while (bm->tiles[idx] == 0xFFFF) {
            idx++;
        }
        mat_id = D_8010c034[bm->tiles[idx]].mat_id;
        w = (u32)((f32)tex_rec_get_width(mat_id) * bm->scale_x * 4.0f);
        h = (u32)((f32)tex_rec_get_height(mat_id) * bm->scale_y * 4.0f);
    }

    if (!(bm->flags & 1)) {
        D_8010c0c8[D_8010c050++] = dl_start;
        for (mat = min_mat; mat <= max_mat; mat++) {
            if (D_80100498.tags[mat] == D_8010c044) {
                node = D_80100498.heads[mat];
                idx = node->x + node->y * bm->cols;
                tile = bm->tiles[idx];
                if (D_8010f850 >= D_80107fc4) {
                    D_8010f850->w0 = 0xB5000000;
                    D_8010f850->w1 = 0;
                    D_8010f850 = dl_chunk_new();
                }
                {
                    Gfx_u41 *gp = D_8010f850++;
                    gp->w0 = 0xE7000000;
                    gp->w1 = 0;
                }
                bucket_dl_emit(tile, state_mode, 4, &out_b, &out_a);
                while (node != 0) {
                    s16 qx;
                    s16 qy;
                    if (bm->flags & 0x10) {
                        u32 mat_id = D_8010c034[tile].mat_id;
                        idx = node->x + node->y * bm->cols;
                        w = (u32)((f32)tex_rec_get_width(mat_id) * bm->scale_x * 4.0f);
                        h = (u32)((f32)tex_rec_get_height(mat_id) * bm->scale_y * 4.0f);
                        qx = base_x + (s32)((f32)coords[idx].x * bm->scale_x * 4.0f);
                        qy = base_y + (s32)((f32)coords[idx].y * bm->scale_y * 4.0f);
                    } else {
                        qx = base_x + w * node->x;
                        qy = base_y + h * node->y;
                    }
                    dl_quad_emit(D_8010f850, qx, qy, (s16)(qx + w), (s16)(qy + h), dsdx, dtdy);
                    node = node->next;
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
        bn = &D_8010c1c8[D_8010c098];
        D_8010c098++;
        bn->next = D_8010f090[D_801097f0].bm[idx];
        D_8010f090[D_801097f0].bm[idx] = bn;
        bn->dl = dl_start;

        for (mat = min_mat; mat <= max_mat; mat++) {
            if (D_80100498.tags[mat] == D_8010c044) {
                node = D_80100498.heads[mat];
                idx = node->x + node->y * bm->cols;
                tile = bm->tiles[idx];
                if (D_8010f850 >= D_80107fc4) {
                    D_8010f850->w0 = 0xB5000000;
                    D_8010f850->w1 = 0;
                    D_8010f850 = dl_chunk_new();
                }
                {
                    Gfx_u41 *gp = D_8010f850++;
                    gp->w0 = 0xE7000000;
                    gp->w1 = 0;
                }
                material_stamp_pair_emit(tile, state_mode, 4, &out_b);
                while (node != 0) {
                    s16 qx;
                    s16 qy;
                    if (bm->flags & 0x10) {
                        u32 mat_id = D_8010c034[tile].mat_id;
                        idx = node->x + node->y * bm->cols;
                        w = (u32)((f32)tex_rec_get_width(mat_id) * bm->scale_x * 4.0f);
                        h = (u32)((f32)tex_rec_get_height(mat_id) * bm->scale_y * 4.0f);
                        qx = base_x + (s32)((f32)coords[idx].x * bm->scale_x * 4.0f);
                        qy = base_y + (s32)((f32)coords[idx].y * bm->scale_y * 4.0f);
                    } else {
                        qx = base_x + w * node->x;
                        qy = base_y + h * node->y;
                    }
                    dl_quad_emit(D_8010f850, qx, qy, (s16)(qx + w), (s16)(qy + h), dsdx, dtdy);
                    node = node->next;
                }
            }
        }
    }

    if (D_8010f850 >= D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = dl_chunk_new();
    }
    {
        Gfx_u41 *gp = D_8010f850++;
        gp->w0 = 0xB8000000;
        gp->w1 = 0;
    }
}

void sprite_render_dispatch(Node *arg0, s32 arg1, u8 arg2) {
    extern s32 D_801097f0;
    extern ViewSlot D_8010c060[];

    if (arg0 != NULL) {
        if (arg2) {
            D_8010c060[D_801097f0].f4 = D_8010c052;
        } else {
            D_8010c060[D_801097f0].f8 = D_8010c052;
        }
        while (arg0 != NULL) {
            sprite_layer_tile_dl_emit(arg0, arg1);
            arg0 = arg0->next;
        }
        if (arg2) {
            D_8010c060[D_801097f0].f6 = D_8010c052;
        } else {
            D_8010c060[D_801097f0].fA = D_8010c052;
        }
    } else {
        if (arg2) {
            D_8010c060[D_801097f0].f4 = 0;
            D_8010c060[D_801097f0].f6 = 0;
        } else {
            D_8010c060[D_801097f0].f8 = 0;
            D_8010c060[D_801097f0].fA = 0;
        }
    }
}

u8 dl_segment_begin(HalView_u43 *view) {
    extern void hal_MtxInverse(void *, void *);
    extern ColdTblState_u43 D_8010c430;
    extern FixedMtx *D_8010f854;
    extern s16 D_8010c506;
    extern s16 D_8010c508;
    extern ViewRec D_8010c060[];
    extern u32 D_801097f0;
    extern u32 D_8011a864;
    extern Gfx_u43 *D_8010f850;
    extern SolidEntry_u43 D_80107ff0[];
    extern Gfx_u43 *D_800ffb40[];
    extern Gfx_u43 *D_800ffc00[];
    extern Gfx_u43 *D_80107fc4;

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

    guPerspective(
        D_8010f854,
        &persp_norm,
        view->fov,
        asp,
        (asp = ((f32)view->width / (f32)view->height) * (wf = (f32)D_8010c430.full_h / (wf = (f32)(wd = (f64)D_8010c430.w))), view->near_z * 256.0f),
        (((((u32)view << 1) & 1U) ? (D_8010c502 = 0) : 0),
         asp = asp * D_8010c430.aspect,
         ((((u32)&D_8010c430 << 1) & 1U) ? (D_8010c504 = 0) : 0),
         fz_val = view->far_z,
         ((((u32)D_8010f854 << 1) & 1U) ? (blk = view->fov, D_8010c4c4 = fz_val, D_8010c0b8 = blk) : 0.0f),
         (fz_val = fz_val * 256.0f)),
        1.0f
    );
    guScale(&scale_mtx, 1.0f, 1.0f, -1.0f);
    guMtxCatL(&scale_mtx, D_8010f854, D_8010f854);

    D_8010c4c4 = view->near_z;
    D_8010c0b8 = view->far_z;

    D_8010c502 = view->center_x - view->width / 2;
    D_8010c504 = view->center_y - view->height / 2;
    D_8010c506 = view->center_x + view->width / 2 - 1;

    D_8010c3cc = (f32)(((s32)D_8010f854->i[2][2] << 16) | D_8010f854->f[2][2]) * (1.0f / 65536.0f);
    D_80107fb0 = (f32)(((s32)D_8010f854->i[3][2] << 16) | D_8010f854->f[3][2]) * (1.0f / 65536.0f);
    D_8010c508 = view->center_y + view->height / 2 - 1;

    D_8010c060[D_801097f0].first_solid = (u16)D_8011a864;

    vp.vscale[0] = (view->width * 4) >> 1;
    vp.vscale[1] = (view->height * 4) >> 1;
    vp.vscale[2] = 511;
    vp.vscale[3] = 0;
    vp.vtrans[0] = view->center_x << 2;
    vp.vtrans[1] = view->center_y << 2;
    vp.vtrans[2] = 511;
    vp.vtrans[3] = 0;

    D_8010f850 = dl_chunk_new();
    D_80107ff0[D_8011a864].dl = D_8010f850;
    D_80107ff0[D_8011a864].m1 = 0;
    D_80107ff0[D_8011a864].m2 = 0;
    D_8011a864++;

    {
        Gfx_u43 *gp;
        gp = D_8010f850++;
        gp->w0 = 0xE7000000;
        gp->w1 = 0;

        gp = D_8010f850++;
        gp->w0 = 0xE6000000;
        gp->w1 = 0;

        gp = D_8010f850++;
        gp->w0 = 0xE8000000;
        gp->w1 = 0;

        gp = D_8010f850++;
        gp->w0 = 0x01030040;
        gp->w1 = (u32)D_8010f854++;

        gp = D_8010f850++;
        gp->w0 = 0xBC00000E;
        gp->w1 = persp_norm;

        gp = D_8010f850;
        gp->w0 = 0x03800000;
        gp->w1 = 0;
        gp[1].w0 = ((u32)(u16)vp.vscale[0] << 16) | (u16)vp.vscale[1];
        gp[1].w1 = ((u32)(u16)vp.vscale[2] << 16) | (u16)vp.vscale[3];
        gp[2].w0 = ((u32)(u16)vp.vtrans[0] << 16) | (u16)vp.vtrans[1];
        gp[2].w1 = ((u32)(u16)vp.vtrans[2] << 16) | (u16)vp.vtrans[3];
        D_8010f850 += 3;
    }

    z0 = D_8010c430.fog_start;
    if (z0 <= D_8010c4c4) {
        z0 = D_8010c4c4 * 256.0f;
    } else {
        z0 = z0 * 256.0f;
    }
    z0 = (D_8010c3cc * z0 + D_80107fb0) / z0;
    if (z0 < -1.0f) {
        fog_near = 0.0f;
    } else {
        fog_near = (z0 + 1.0f) * 0.5f;
    }

    z1 = D_8010c430.fog_end;
    if (z1 <= D_8010c4c4) {
        z1 = D_8010c4c4 * 256.0f;
    } else {
        z1 = z1 * 256.0f;
    }
    z1 = (D_8010c3cc * z1 + D_80107fb0) / z1;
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
        Gfx_u43 *gp;
        gp = D_8010f850++;
        gp->w0 = 0xBC000008;
        gp->w1 = (s32)((0.5f / diff) * 65536.0f);

        gp = D_8010f850++;
        gp->w0 = 0xBC00000A;
        gp->w1 = (s32)(((0.5f - fog_near) / diff) * 65536.0f);

        gp = D_8010f850++;
        gp->w0 = 0xF8000000;
        gp->w1 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8) | 0xFF;
    }

    if (D_8010c430.dup_fb != 0) {
        D_800ffb40[D_800ff18c++] = D_8010f850;
    }

    {
        Gfx_u43 *gp = D_8010f850++;
        gp->w0 = 0xED000000;
        gp->w1 = (((s32)((f32)D_8010c430.w * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_8010c430.h * 4.0f) & 0xFFF);
    }

    if (D_8010c430.clear_en != 0 && (*(u32 *)&D_8010c430.clear_en & 0x00FFFF00) != 0) {
        dl_cmd_append(D_8010c430.clear_color, D_8010c430.clear_depth);
    } else {
        Gfx_u43 *gp = D_8010f850++;
        gp->w0 = 0xFE000000;
        gp->w1 = D_8010c430.zbuf + 0x80000000;

        D_800ffc00[D_800ffbc6++] = D_8010f850;
        if (D_8010c430.bpp >= 24) {
            Gfx_u43 *gp2 = D_8010f850++;
            gp2->w0 = 0xFF180000 | ((D_8010c430.w - 1) & 0xFFF);
            gp2->w1 = 0;
        } else {
            Gfx_u43 *gp2 = D_8010f850++;
            gp2->w0 = 0xFF100000 | ((D_8010c430.w - 1) & 0xFFF);
            gp2->w1 = 0;
        }
    }

    if (D_8002e5e0 != 0) {
        D_8002e5e0 = 0;
        frame_bucket_splicer();
    }

    if (D_8010f850 >= D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = dl_chunk_new();
    }
    {
        Gfx_u43 *gp = D_8010f850++;
        gp->w0 = 0xE7000000;
        gp->w1 = 0;
    }
    if (D_8010f850 >= D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = dl_chunk_new();
    }

    if (D_8010c430.dup_fb != 0) {
        D_800ffb40[D_800ff18c++] = D_8010f850;
    }

    {
        Gfx_u43 *gp = D_8010f850++;
        gp->w0 = 0xED000000
            | ((D_8010c502 >= 0) ? (((s32)((f32)(u16)D_8010c502 * 4.0f) & 0xFFF) << 12) : 0)
            | ((D_8010c504 >= 0) ? ((s32)((f32)(u16)D_8010c504 * 4.0f) & 0xFFF) : 0);
        gp->w1 = (((s32)((((u16)D_8010c506 < D_8010c430.w) ? (f32)(u16)D_8010c506 : (f32)(D_8010c430.w - 1)) * 4.0f) & 0xFFF) << 12)
            | ((s32)((((u16)D_8010c508 < D_8010c430.h) ? (f32)(u16)D_8010c508 : (f32)(D_8010c430.h - 1)) * 4.0f) & 0xFFF);
    }

    {
        Gfx_u43 *gp = D_8010f850++;
        gp->w0 = 0xB8000000;
        gp->w1 = 0;
    }

    if (view->root != 0) {
        hal_MtxInverse(&D_80105ec0, view->mtx);
        if (!hal_DrawNodeList(view->root, view->mtx, 0, view)) {
            return 0;
        }
    }

    if (((u32)view << 1) & 1U) {
        hal_MtxInverse(&frame_pad, &frame_pad);
        d0 = (f64)view->fov;
        wd = (f64)view->near_z;
        wf = (f32)(d0 + wd);
        D_8010c4c4 = wf;
    }
    D_8010c060[D_801097f0].end_solid = (u16)D_8011a864;
    sprite_render_dispatch(view->bm0, view, 0);
    sprite_render_dispatch(view->bm1, view, 1);

    D_801097f0++;
    D_8010c430.frame_counter++;
    if (D_8010c430.frame_counter == 0) {
        D_8010c430.frame_counter = 1;
    }
    return 1;
}

u8 coldtbl_init_caller(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6, DLChunk_u44 *arg7, u32 arg8, s32 *arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, u32 arg14, u8 arg15, u16 arg16, u16 arg17) {
    extern HalDriver D_8002e758;
    extern TexBuckets_u44 D_80100498;
    extern DepthBuckets_u44 D_801004a0;
    extern VtxCacheSlot D_80104e30[32];
    extern u8 D_80104eb0[0x1000];
    extern s32 D_80105eb4;
    extern void *D_80105f9c;
    extern DLChunk_u44 *D_80107fa0;
    extern void *D_80107fa4;
    extern s32 D_80107fb8[2];
    extern MatSlot_u44 *D_8010c034;
    extern vu8 D_8010c044;
    extern s32 D_8010c048[2];
    extern s32 D_8010c058[2];
    extern s32 D_8010c090[2];
    extern s32 D_8010c0a0[2];
    extern HalCtx_u44 D_8010c430;
    extern s32 D_8010c48c;
    extern HalTimer_u44 D_8010c4e8;

    MatTmpl tmpl;
    s32 i;
    u32 u;
    DLChunk_u44 *chunk;
    DLChunk_u44 *prev;
    DLChunk_u44 *end;

    D_8010c430.width = arg0;
    D_8010c430.height = arg1;
    D_8010c430.modeHeight = arg1 + arg2 + arg3;
    D_8010c430.bpp = arg4;
    if (!(arg14 & 0x200)) {
        D_8010c430.f14 = arg6;
    } else {
        D_8010c430.f14 = 0;
    }

    D_8010c430.f28 = D_8010c430.f29 = (arg14 & 1) ? 1 : ((arg14 & 2) ? 2 : 0);

    D_8010c430.f2A = (arg14 >> 2) & 1;
    D_8010c430.f30 = (arg14 >> 5) & 1;
    D_8010c430.f2E = (arg14 >> 3) & 1;
    D_8010c430.f2F = (arg14 >> 4) & 1;
    D_8010c430.f2B = (arg14 >> 6) & 1;
    D_8010c430.f2C = (arg14 >> 7) & 1;
    D_8010c430.f2D = (arg14 >> 8) & 1;
    D_8010c430.f18 = arg10;
    D_8010c430.f1C = arg10 + arg11;
    D_8010c430.maxMat = arg16;
    D_8010c430.aspect = 1.3333334f;

    D_8010c034 = heap_alloc(D_8010c430.maxMat * 4, 0);
    if (!(arg14 & 0x1000)) {
        D_80107fa4 = heap_alloc(D_8010c430.maxMat * 0x10, 0);
    } else {
        D_80107fa4 = NULL;
    }
    if (!(arg14 & 0x800)) {
        D_80105f9c = heap_alloc(D_8010c4ac * 0x10, 0);
    } else {
        D_80105f9c = NULL;
    }

    for (i = 0; i < D_8010c430.maxMat; i++) {
        D_8010c034[i].flags = 0;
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
        s32 n = D_8010c430.maxMat + 1;
        D_8010c430.texBuckets = n * 2;
        D_8010c430.f84 = ((u32)(n * 2) / 255U) + 2;
        D_80100498.heads = heap_alloc(n * 8, 0);
    }
    D_80100498.stamps = heap_alloc(D_8010c430.texBuckets, 0);

    D_8010c430.f61 = 0;
    D_8010c430.f88 = arg9[0];
    D_80105eb4 = 0;
    D_8010c044 = 1;
    D_8010c430.f8C = arg9[1];
    D_8010c430.f39 = ((arg14 >> 9) ^ 1) & 1;
    D_8010c430.f3B = 0xFF;
    D_8010c430.f3C = 0xFF;
    D_8010c430.f3D = 0xFF;
    D_8010c430.f20 = 0x40;
    D_8010c430.f65 = 0;
    D_8010c430.f34 = 0;
    D_8010c430.f35 = 0;
    D_8010c430.f36 = 0;
    D_8010c430.f38 = 1;
    D_8010c430.f3A = 1;
    D_8010c430.f40 = 400.0f;
    D_8010c430.f44 = 720.0f;
    D_8010c430.f60 = 0;
    D_8010c430.f54 = 0;
    D_8010c430.f24 = 0;
    D_8002e758.f28 = arg12;
    D_8010c430.f63 = D_8010c430.f65;
    D_8010c430.f66 = 0;
    { s32 endBase = arg12 - 0x10; D_8002e758.f2C = endBase + arg13; }
    D_8010c430.f64 = D_8010c430.f66;
    D_8010c430.f67 = 0;

    for (u = 0; u < D_8010c430.texBuckets; u++) {
        D_80100498.stamps[u] = 0;
    }
    D_80105f70 = 0;
    for (u = 0; u < 0x400; u++) {
        D_801004a0.stamps[u] = 0;
    }
    if ((u << 1) & 1U) { D_80105f94 = 1; }
    D_80105f94 = 0;
    coldtbl_init(arg17, arg17);

    chunk = arg7;
    end = arg7 + (arg8 / sizeof(DLChunk_u44));
    prev = NULL;
    while (chunk < end) {
        chunk->prev = prev;
        prev = chunk;
        chunk->next = chunk + 1;
        chunk++;
    }
    chunk[-1].next = NULL;
    D_80107fa0 = arg7;

    {
        u8 k;
        for (k = 0; k < 2; k++) {
            D_80107fb8[k] = 0;
            D_8010c0a0[k] = 0;
            D_8010c048[k] = 0;
            D_8010c090[k] = 0;
            D_8010c058[k] = 0;
        }
    }
    D_80104e20 = 0;
    D_8010c48c = 1;
    mem_fill_byte_fast(D_80104eb0, 0, 0x1000);
    for (i = 31; i >= 0; i--) {
        D_80104e30[i].stamp = 0;
    }
    D_80105eb0 = 1;
    D_80105eb2 = 0;
    D_8010c430.f58 = 0;
    D_8010c4e8.f00 = -1;
    D_8010c4e8.f10 = -1;
    D_8010c4e8.f14 = 0;
    D_8010c430.f62 = 0;
    return 1;
}

s32 vi_mode_apply_with_coldtbl(s16 arg0, s16 arg1, u16 arg2, u16 arg3, s16 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, u32 arg14, u8 arg15, u16 arg16, u16 arg17) {
    extern void vi_mode_record_setup(s16, s16, u16, u16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
    extern void vi_sealed_frame_clear(void);
    extern void mix_tweak_word_pair_zero(void);
    extern S_8002e758 D_8002e758;

    mix_tweak_word_pair_zero();
    vi_sealed_frame_clear();
    vi_mode_record_setup(arg0, arg1, arg2, arg3, arg4,
        (arg14 >> 2) & 1, (arg14 >> 3) & 1, (arg14 >> 4) & 1,
        (arg14 >> 5) & 1, (arg14 >> 6) & 1, (arg14 >> 7) & 1,
        (arg14 >> 8) & 1, arg4 >= 0x18, arg5, arg15, 0);
    if (!coldtbl_init_caller(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16, arg17)) {
        return 0;
    }
    coldtbl_node_pool_init();
    D_8002e758.f38 = heap_alloc(0x1000, 0x80);
    D_8002e758.f3C = 0xC00;
    return 1;
}

s32 vi_mode_reinit_with_coldtbl(s16 arg0, s16 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, u32 arg14, u8 arg15, u16 arg16, u16 arg17) {
    extern s32 vi_mode_record_setup();
    extern s32 dc0_lock_round();
    extern s32 vi_sealed_frame_clear();
    extern s32 mix_tweak_word_pair_zero();

    s32 temp_s6;

    present_barrier_and_frame_record_drain();
    fb_display_mode_reinit_cycle();
    dc0_lock_round();
    mix_tweak_word_pair_zero();
    vi_sealed_frame_clear();
    temp_s6 = arg15;
    vi_mode_record_setup(arg0, arg1, arg2, arg3, (s32) (s16) arg4, (arg14 >> 2) & 1, (arg14 >> 3) & 1, (arg14 >> 4) & 1, (arg14 >> 5) & 1, (arg14 >> 6) & 1, (arg14 >> 7) & 1, (arg14 >> 8) & 1, (s16) arg4 >= 0x18, arg5, temp_s6, 1);
    if (coldtbl_init_caller(arg0, arg1, (s16)arg2, (s16)arg3, (s32) (s16) arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, temp_s6, arg16, arg17) & 0xFF) {
        if (coldtbl_cache_reset() & 0xFF) {
            debug_font_init(D_800ffbf8);
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 hal_Shutdown(void) {
    extern s32 D_80100498;
    extern s32 D_80105f9c;
    extern s32 D_80107fa4;
    extern s32 D_8010c034;

    hal_TexFreeAll();
    heap_free(D_8010c034);
    if (D_80107fa4 != 0) {
        heap_free(D_80107fa4);
    }
    if (D_80105f9c != 0) {
        heap_free(D_80105f9c);
    }
    heap_free((*(s32 *)(&D_80100498)));
    heap_free((*(s32 *)((s8 *)(&D_80100498) + (4))));
    vi_mode_blank_and_retrace_wait();
    return 1;
}

s32 dc0_retry_wait(void) {
    vi_sealed_frame_wait();
    D_8010c492 = 1;
    heap_tertiary_region_ptr_zero();
    return 1;
}

s32 frame_counter_reset(void) {
    extern s32 D_80105f90;
    extern s32 D_801097f0;
    extern s32 D_8010c050;
    extern s32 D_8010c098;
    extern Slot D_8010f090[4];
    extern s32 D_8011a864;

    s32 i, j;
    dl_frame_consume();
    D_8011a864 = 0;
    D_80105f90 = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x40; j++) {
            D_8010f090[i].a[j] = 0;
        }
        for (j = 0; j < 0x20; j++) {
            D_8010f090[i].b[j] = 0;
        }
    }
    D_8010c050 = 0;
    D_8010c098 = 0;
    D_801097f0 = 0;
    return 1;
}

static __inline__ UncacheSlot_u50 *alloc_slot(void) {
    extern UncacheSlot_u50 D_80104720[0x40];

    if (D_80104e20 < 0x40) {
        return &D_80104720[D_80104e20++];
    }
    return NULL;
}

s32 desc_chunk_list_append(HalObj *arg0) {
    UncacheSlot_u50 *slot;
    if (arg0->flags & 0x10) {
        slot = alloc_slot();
        if (slot != NULL) {
            slot->f0 = arg0->f3c;
            slot->f4 = arg0->f44;
            slot->f8 = arg0->f48;
            slot->fc = arg0->f4c;
            slot->f10 = arg0->f50;
            slot->f14 = arg0->f54;
            slot->f18 = arg0->f58;
            arg0->flags &= ~0x18;
            return 1;
        }
    }
    return 0;
}

s32 node_pending_pair_clear(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x30))) = 0;
    return 1;
}

s32 dl_tex_cache_flush(void) {
    free_list_pair_push();
    return 1;
}

s32 dl_color_store_and_coldtbl_gradient_set(s8 arg0, s8 arg1, s8 arg2, f32 arg3, f32 arg4) {
    extern HalCtx_u53 D_8010c430;

    HalCtx_u53 *c = &D_8010c430;
    c->r = arg0;
    c->g = arg1;
    c->b = arg2;
    c->f40 = arg3;
    c->f44 = (32.0f / arg4) + arg3;
    return 1;
}

s32 dl_color_bytes_store(s8 arg0, s8 arg1, s8 arg2) {
    extern HalCtx_u54 D_8010c430;

    HalCtx_u54 *c = &D_8010c430;
    c->r = arg0;
    c->g = arg1;
    c->b = arg2;
    return 1;
}

s32 tex_alt_state_flag_set(u8 arg0) {
    D_8010c490 = arg0;
    return 1;
}

s32 color_rgb_bytes_store(s8 arg0, s8 arg1, s8 arg2) {
    extern HalCtx_u56 D_8010c430;

    HalCtx_u56 *c = &D_8010c430;
    c->r = arg0;
    c->g = arg1;
    c->b = arg2;
    return 1;
}

s32 Model_InitSystem(u8 arg0) {
    D_8010c468 = arg0;
    return 1;
}

s32 dl_append_rect_arg_b_set(u8 arg0) {
    D_8010c469 = arg0;
    return 1;
}

s32 dl_append_rect_arg_a_set(u8 arg0) {
    D_8010c46a = arg0;
    return 1;
}

s32 dl_ushort_table_ptr_set(s32 arg0) {
    extern s32 D_80105eb4;

    D_80105eb4 = arg0;
    return 1;
}

s32 hal_SetClearRect(s8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s8 arg5, s8 arg6, s8 arg7) {
    extern HalCtx_u61 D_8010c430;

    HalCtx_u61 *c = &D_8010c430;
    c->f54 = 1;
    c->f48 = arg1;
    c->f4a = arg2;
    c->f4c = arg3;
    c->f55 = arg0;
    c->f56 = 0;
    c->f50 = arg5;
    c->f51 = arg6;
    c->f52 = arg7;
    c->f4e = arg4;
    return 1;
}

s32 hal_ClearRectOff(void) {
    D_8010c484 = 0;
    return 1;
}

s32 hal_SetDefaultRenderMode(s32 arg0) {
    extern s32 D_8002e6f0[];
    extern s32 D_8010c450;

    D_8010c450 = D_8002e6f0[(u8)arg0];
    return 1;
}

s32 hal_IsRenderReady(s32 arg0) {
    extern s32 D_8002e700[];
    extern s32 D_8010c454;

    D_8010c454 = D_8002e700[(u8)arg0];
    return 1;
}

void dl_aspect_ratio_set(f32 arg0) {
    D_8010c438 = arg0;
}

s32 audio_callback_slot_claim(s32 arg0) {
    extern HalCtx_u66 D_8010c430;

    HalCtx_u66 *c = &D_8010c430;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (c->arr[i] == 0) {
            c->arr[i] = arg0;
            return 1;
        }
    }
    return 0;
}

void coldtbl_f64_slots_zero_first_match(s32 arg0) {
    extern HalCtx_u67 D_8010c430;

    HalCtx_u67 *c = &D_8010c430;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (c->arr[i] == arg0) {
            c->arr[i] = 0;
            return;
        }
    }
}

void coldtbl_f64_slots_zero_all(void) {
    extern HalCtx_u68 D_8010c430;

    HalCtx_u68 *c = &D_8010c430;
    s32 i;
    for (i = 3; i >= 0; i--) {
        c->arr[i] = 0;
    }
}

void free_list_pair_unlink(DLChunk *arg0) {
    extern DLChunk *D_80107fa0;

    DLChunk *tail;
    DLChunk *head;
    if (arg0 != NULL) {
        tail = arg0;
        while (tail->next != NULL) {
            tail = tail->next;
        }
        head = D_80107fa0;
        tail->next = head;
        if (head != NULL) {
            head->prev = tail;
        }
        D_80107fa0 = arg0;
        arg0->prev = NULL;
    }
}

s32 coldtbl_record_bytes_total(void) {
    extern DLChunk_u70 *D_80107fa0;

    DLChunk_u70 *cur = D_80107fa0;
    s32 total = 0;
    while (cur != NULL) {
        total += 0x108;
        cur = cur->next;
    }
    return total;
}

DLChunk *dl_chunk_pop(void) {
    extern DLChunk *D_80107fa0;

    DLChunk *res = D_80107fa0;
    if (res == NULL) {
        prepend_chain(coldtbl_reclaim_one());
        res = D_80107fa0;
    }
    D_80107fa0 = D_80107fa0->next;
    if (D_80107fa0 != NULL) {
        D_80107fa0->prev = NULL;
    }
    return res;
}

void dl_patch_list_append(s32 arg0, s32 arg1, u8 arg2) {
    extern SegPool D_8010ec88;

    if (arg1 & 0x40000000) {
        if (D_8010ec88.cnt >= 0x40) {
            D_8010ec88.buf = dl_patch_chunk_alloc();
            D_8010ec88.cnt = 0;
        }
        D_8010ec88.buf[D_8010ec88.cnt++] = (arg0 & 0xFFFFFF) | (arg2 << 0x18);
    }
}

void dl_fb_and_scissor_patch(u32 arg0, u8 arg1) {
    extern Gfx_u73 *D_800ffb40[];
    extern Gfx_u73 *D_800ffc00[];

    s32 i;
    u32 mask;
    for (i = 0; i < D_800ffbc6; i++) {
        D_800ffc00[i]->w1 = arg0;
    }
    mask = arg1 ? 0x02000000 : 0x03000000;
    for (i = 0; i < D_800ff18c; i++) {
        D_800ffb40[i]->w1 &= 0xFCFFFFFF;
        D_800ffb40[i]->w1 |= mask;
    }
}

void frame_time_delta_latch(void) {
    extern TimerCtx D_8010c4e8;
    extern s32 D_8011aad8;

    TimerCtx *t = &D_8010c4e8;
    if (t->f10 == -1) {
        t->f14 = 0;
    } else {
        t->f14 = D_8011aad8 - t->f10;
    }
    D_8010c4e8.f10 = D_8011aad8;
}

void dl_poly_queue_append(s32 arg0, s32 arg1) {
    extern SegPool D_80107fa8;

    if (arg0 & 0x40000000) {
        if (D_80107fa8.cnt >= 0x40) {
            D_80107fa8.buf = dl_poly_chunk_alloc();
            D_80107fa8.cnt = 0;
        }
        D_80107fa8.buf[D_80107fa8.cnt++] = arg1;
    }
}

void dl_poly_queue_terminate(s32 arg0) {
    extern SegPool D_80107fa8;

    if (arg0 & 0x40000000) {
        if (D_80107fa8.cnt >= 0x40) {
            D_80107fa8.buf = dl_poly_chunk_alloc();
            D_80107fa8.cnt = 0;
        }
        D_80107fa8.buf[D_80107fa8.cnt++] = 0;
    }
}

void dl_tile_queue_append(s32 arg0, s32 arg1) {
    extern SegPool D_80107fa8;

    if (arg0 & 0x40000000) {
        if (D_80107fa8.cnt >= 0x40) {
            D_80107fa8.buf = dl_poly_chunk_alloc();
            D_80107fa8.cnt = 0;
        }
        D_80107fa8.buf[D_80107fa8.cnt++] = arg1;
    }
}

void dl_tile_queue_terminate(s32 arg0) {
    extern SegPool D_80107fa8;

    if (arg0 & 0x40000000) {
        if (D_80107fa8.cnt >= 0x40) {
            D_80107fa8.buf = dl_poly_chunk_alloc();
            D_80107fa8.cnt = 0;
        }
        D_80107fa8.buf[D_80107fa8.cnt++] = 0;
    }
}

s32 dl_color_batch_alloc(s32 arg0, u8 *arg1, u8 arg2, s32 *arg3, s32 arg4) {
    extern StructC028 D_8010c028;

    u8 base;

    if (D_8010c028.unk8 + arg2 >= 0x41) {
        arg0 = dl_col_batch_flush_and_open(arg0, arg4);
    }
    base = D_8010c028.unk8 * 4;
    arg1[1] = base;
    if (arg2 == 1) {
        arg1[0] = base;
        arg1[3] = base;
        arg1[2] = base;
    } else {
        arg1[2] = base + 4;
        arg1[3] = base + 8;
        if (arg2 == 3) {
            arg1[0] = arg1[1];
        } else {
            arg1[0] = base + 0xC;
        }
    }
    *arg3 = D_8010c028.unk4 + (D_8010c028.unk8 * 4);
    D_8010c028.unk8 += arg2;
    return arg0;
}

void reset_stamp_table_heads_and_cursors(void) {
    extern BufInfo D_80100498;
    extern PoolBuf D_801004a0;
    extern u8 D_8010c044;
    extern HalCtx_u80 D_8010c430;

    u32 i;
    D_8010c044 = 1;
    for (i = 0; i < D_8010c430.f80; i++) {
        D_80100498.f4[i] = 0;
    }
    D_80105f70 = 0;
    for (i = 0; i < 0x400; i++) {
        D_801004a0.arr[i] = 0;
    }
    D_80105f94 = 0;
}
