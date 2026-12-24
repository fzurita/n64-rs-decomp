/* @rodata_f32 0x437f0000=D_80033ed0,D_80033ef8 0x42800000=D_80033ed4,D_80033f08 0x3b800000=D_80033ed8,D_80033f0c 0x38d1b717=D_80033ee8 0xc2c80000=D_80033eec 0x43200000=D_80033ef0 0x41800000=D_80033ef4,D_80033efc 0x3f000000=D_80033f00 0x4f000000=D_80033f04 */
/* @rodata_f64 0x3fe4000000000000=D_80033ee0,D_80033f10 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    f32 m[3][4];
} HalMatrix;

typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    void *parent;
    void *children;
    void *objects;
    u32 unk14;
    u8 pad18[4];
    HalMatrix local;
};

typedef struct HalSprite HalSprite;
struct HalSprite {
    HalSprite *next;
    HalSprite *prev;
    s16 pos[3];
    u16 pad0E;
    u16 flags;
    u16 material;
    u8 pad14[0x0C];
    f32 width;
    f32 height;
    u8 pad28[4];
    u8 rgba[4];
};

typedef struct {
    void *next;
    void *prev;
    void *source;
    u32 flags;
    void *lights;
    s32 numVerts;
    s32 numNormals;
    u32 pad1C;
    HalSprite *prims;
} HalObject;

typedef struct {
    Vec3f pos;
    f32 frame;
    HalNode node;
    HalObject obj;
    u8 pad80[0x38];
    HalSprite spr;
    f32 phase;
    f32 alpha;
    f32 baseSize;
    f32 size;
    f32 growth;
    f32 surfaceScale;
    Vec3f local;
    u16 objId;
    u16 ref;
} SfxWreckSmoke;

typedef struct {
    f32 surfaceScale;
    f32 size;
    u16 objId;
} SfxWreckSmokeParams;

typedef struct {
    u32 f00;
    SfxWreckSmoke *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;

typedef struct {
    HalNode *renderList;
} DrawView;

typedef struct {
    DrawView *view;
} DrawMsgArgs;

extern f64 fabs(f64);
extern void *func_800020c0(u32, u32);
extern s32 func_80003b60(void);
extern void func_80012900(HalObject *);
extern void func_80013e38(HalMatrix *, Vec3f *, Vec3f *);
extern u8 func_8001780c(DrawView *, void *, Vec3f *, f32, void *);
extern void func_800180b0(HalMatrix *, f32, f32, f32);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern void func_80036498(u16);
extern void *func_8003752c(u16);
extern u16 func_80037558(u16, u16);
extern u16 func_800375e8(u16);
extern void func_800513b0(HalMatrix *, void *, f32);
extern void func_8006c5f0(u16, Vec3f *, f32);

extern u16 D_8012a144[1];
extern u16 D_8012a4e0[];

s32 func_80069844(GameObj *obj, u16 msg, void *data) {
    SfxWreckSmoke *m = obj->data;

    switch (msg) {
    case 1: {
        m = (SfxWreckSmoke *)func_800020c0(sizeof(SfxWreckSmoke), 0);
        obj->data = m;
        m->node.children = NULL;
        m->node.parent = NULL;
        m->node.prev = NULL;
        m->node.next = NULL;
        m->node.unk14 = 0;
        m->node.objects = &m->obj;
        m->obj.source = NULL;
        m->obj.prev = NULL;
        m->obj.next = NULL;
        m->obj.flags = 0x49000000U;
        m->obj.lights = NULL;
        m->obj.numNormals = 0;
        m->obj.numVerts = 0;
        m->obj.prims = &m->spr;
        m->spr.prev = NULL;
        m->spr.next = NULL;
        m->spr.pos[2] = 0;
        m->spr.pos[1] = 0;
        m->spr.pos[0] = 0;
        m->spr.flags = 0x300;
        m->spr.flags |= func_80003b60() & 0x1C00;
        m->spr.rgba[2] = 0xFF;
        m->spr.rgba[1] = 0xFF;
        m->spr.rgba[0] = 0xFF;
        m->spr.rgba[3] = 0xFF;
        m->alpha = 255.0f;
        m->baseSize = ((SfxWreckSmokeParams *)data)->size;
        m->size = (f32)((fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.00390625f) + 0.625) * m->baseSize);
        m->growth = m->size * 2.0f - m->size;
        m->spr.height = m->size + 0.0001f;
        m->spr.width = m->spr.height;
        m->spr.material = D_8012a4e0[0];
        func_80012900(&m->obj);
        m->pos.x = -100.0f;
        m->pos.y = -100.0f;
        m->pos.z = -100.0f;
        m->phase = (f32)fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 160.0f);
        m->frame = m->phase * 16.0f;
        m->alpha = 255.0f - m->phase * 255.0f * 2.0f;
        m->objId = ((SfxWreckSmokeParams *)data)->objId;
        m->ref = func_80037558(0xFFFF, ((SfxWreckSmokeParams *)data)->objId);
        if (m->ref == 0xFFFF) {
            func_80036144(obj->id);
            return 1;
        }
        m->surfaceScale = ((SfxWreckSmokeParams *)data)->surfaceScale;
        func_80035a54(D_8012a144[0], obj);
        func_8006c5f0(m->objId, &m->local, m->surfaceScale);
        return 1;
    }
    case 2:
        if (m->ref != 0xFFFF) {
            func_80036498(m->ref);
        }
        return 1;
    case 3: {
        HalMatrix fm;
        if (func_800375e8(m->ref) == 0xFFFF) {
            func_80036144(obj->id);
            return 1;
        }
        m->phase += *(f32 *)data;
        m->frame = m->phase * 16.0f;
        m->alpha = 255.0f - m->phase * 255.0f * 2.0f;
        m->size += m->growth * *(f32 *)data * 2.0f;
        m->spr.height = m->baseSize;
        m->spr.width = m->spr.height;
        if (m->phase <= 0.5f) {
            m->spr.rgba[3] = (u8)(u32)m->alpha;
        } else {
            m->alpha = 255.0f;
            m->phase = 0.0f;
            m->frame = 0.0f;
            func_8006c5f0(m->objId, &m->local, m->surfaceScale);
            m->size = (f32)((fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.00390625f) + 0.625) * m->baseSize);
            m->growth = m->size * 2.0f - m->size;
            m->spr.height = m->size;
            m->spr.width = m->spr.height;
        }
        func_800513b0(&fm, func_8003752c(m->objId), 1.0f);
        func_80013e38(&fm, &m->local, &m->pos);
        return 1;
    }
    case 4: {
        func_800180b0(&m->node.local, m->pos.x, m->pos.y, m->pos.z);
        m->spr.material = D_8012a4e0[(s32)m->frame % 8];
        if (func_8001780c(((DrawMsgArgs *)data)->view, NULL, &m->pos, 1.0f, NULL)) {
            m->node.next = ((DrawMsgArgs *)data)->view->renderList;
            if (m->node.next != NULL) {
                ((DrawMsgArgs *)data)->view->renderList->prev = &m->node;
            }
            ((DrawMsgArgs *)data)->view->renderList = &m->node;
            m->node.prev = NULL;
        }
        break;
    }
    default:
        return 1;
    }
    return 1;
}
