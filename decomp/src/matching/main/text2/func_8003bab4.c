typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f t;
} Matrix;

typedef struct HalObject HalObject;
struct HalObject {
    HalObject *next;
    HalObject *prev;
    void *source;
    u32 flags;
    void *lights;
    s32 numVerts;
    s32 numNormals;
    u32 pad1C;
    void *prims;
    void *verts;
    void *normals;
    u8 pad2C[0x30];
};

typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    HalNode *parent;
    HalNode *children;
    HalObject *objects;
    s32 unk_14;
    u32 pad18;
    Matrix local;
};

typedef struct {
    HalNode node;
    HalObject farObj;
    HalObject nearObj;
    u16 skyObj;
    u16 pad106;
    s32 frames;
    Vec3f lastDir;
} WorldVars;

typedef struct {
    u8 pad0[4];
    WorldVars *data;
} GameObj;

typedef struct {
    u8 pad0[0x20];
    f32 fovDeg;
    u32 pad24;
    f32 zFar;
} HalView;

typedef struct {
    HalView *view;
    HalNode **drawList0;
    HalNode **drawList1;
} DrawMsgArgs;

typedef struct {
    u8 pad0[0x28];
    Matrix view;
} ViewCam;

typedef struct {
    u32 pad0;
    ViewCam *cam;
} Viewport;

typedef struct {
    u8 pad0[0x10];
    f32 heightScale;
} TerrainInfo;

extern void *func_800020c0(s32, s32);
extern void func_80012900(HalObject *);
extern void func_80012930(u8, u8, u8, f32, f32);
extern void func_80012988(s32);
extern void func_800166c8(u32);
extern void func_800166d8(u32);
extern void func_80017e0c(Matrix *);
extern void func_80017e4c(Matrix *, f32, f32, f32);
extern void func_80017e80(Matrix *, f32, f32, f32);
extern void func_800180f0(Matrix *, f32, f32, f32);
extern void func_800188d0(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80035cac(u16, s32, void *);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void *func_8003ab80(Vec3f *, void **, f32);
extern void func_8003c958(HalView *);
extern s32 func_80053510(void *, u16, void *);
extern u32 func_8005fe70(void);
extern u32 func_8005fed8(void);
extern u8 func_8009f69c(void);

extern f32 D_80091f7c;
extern u32 D_800fe60c;
extern u8 D_80121709;
extern u32 D_80121720;
extern s32 D_80121740;
extern TerrainInfo D_80127990;
extern u8 D_801279e8[3];
extern f32 D_80127b8c;
extern u8 D_80129408;
extern u32 D_80129468;
extern u32 D_801294f8;
extern Viewport D_801298e8;

#define INIT_OBJ(o, flg) \
    do { \
        (o).flags = (flg); \
        (o).lights = NULL; \
        (o).numNormals = 0; \
        (o).numVerts = 0; \
        (o).prims = NULL; \
        (o).normals = NULL; \
        (o).verts = NULL; \
        func_80012900(&(o)); \
    } while (0)

s32 func_8003bab4(GameObj *obj, u16 msg, void *arg2) {
    WorldVars *wv = obj->data;
    switch (msg) {
    case 2:
        break;
    case 1:
        wv = (WorldVars *)func_800020c0(sizeof(WorldVars), 0);
        obj->data = wv;
        wv->farObj.next = &wv->nearObj;
        wv->farObj.source = NULL;
        wv->farObj.prev = NULL;
        INIT_OBJ(wv->farObj, func_8005fe70() | 0x80040000);
        wv->nearObj.next = NULL;
        wv->nearObj.prev = &wv->farObj;
        wv->nearObj.source = NULL;
        wv->nearObj.flags = func_8005fed8();
        wv->nearObj.flags |= 0x80050000;
        wv->nearObj.lights = NULL;
        wv->nearObj.numNormals = 0;
        wv->nearObj.numVerts = 0;
        wv->nearObj.prims = NULL;
        wv->nearObj.normals = NULL;
        wv->nearObj.verts = NULL;
        func_80012900(&wv->nearObj);
        wv->node.children = NULL;
        wv->node.parent = NULL;
        wv->node.prev = NULL;
        wv->node.next = NULL;
        wv->node.objects = &wv->farObj;
        wv->node.unk_14 = 0;
        func_80017e0c(&wv->node.local);
        func_80017e80(&wv->node.local, 1.0f, D_80127990.heightScale * 0.0625f, 1.0f);
        wv->frames = 0;
        wv->skyObj = func_800373bc((void *)func_80053510, NULL, 4, 100);
        break;
    case 4: {
        DrawMsgArgs *data = (DrawMsgArgs *)arg2;
        Vec3f centre;
        void *patches;
        wv->nearObj.prims = NULL;
        if (D_80121740 == 10) {
            D_80091f7c = 22.0f;
            patches = NULL;
        } else {
            patches = func_8003ab80(&centre, &wv->nearObj.prims, data->view->fovDeg);
        }
        func_8003c958(data->view);
        {
            f32 zFar = data->view->zFar;
            f32 fogStart = zFar * D_80127b8c;
            func_80012930(D_801279e8[0], D_801279e8[1], D_801279e8[2], fogStart, 32.0f / (zFar - fogStart));
        }
        func_80012988(1);
        {
            u8 ok = 0;
            if (D_80121709 != 1) {
                wv->frames++;
                if (wv->frames > 4 && !(D_80121720 & 1) && !(D_800fe60c & 1)) {
                    ok = (D_80129408 == 0);
                }
            }
            if (ok == 1) {
                Vec3f dir;
                dir.x = D_801298e8.cam->view.m[0][2];
                dir.y = D_801298e8.cam->view.m[1][2];
                dir.z = D_801298e8.cam->view.m[2][2];
                func_800188d0(&dir);
                if (func_80018960(&dir, &wv->lastDir) >= 0.9999f) {
                    D_80129468 |= 0x11;
                    D_801294f8 &= ~0x11;
                    wv->farObj.flags = (wv->farObj.flags & ~0x30000000) | 0x30000000;
                    wv->nearObj.flags = (wv->farObj.flags & ~0x30000000) | 0x30000000;
                } else {
                    D_801294f8 |= 0x11;
                    D_80129468 &= ~0x11;
                    wv->farObj.flags &= ~0x30000000;
                    wv->nearObj.flags &= ~0x30000000;
                }
                if (D_80121709 == 0 && !(D_80129468 & 1) && !func_8009f69c()) {
                    D_80129468 |= 0x11;
                    D_801294f8 &= ~0x11;
                }
            }
        }
        wv->lastDir.x = D_801298e8.cam->view.m[0][2];
        wv->lastDir.y = D_801298e8.cam->view.m[1][2];
        wv->lastDir.z = D_801298e8.cam->view.m[2][2];
        func_800188d0(&wv->lastDir);
        if (patches != NULL) {
            wv->farObj.prims = patches;
            func_800180f0(&wv->node.local, 1.0f, D_80127990.heightScale * 0.0625f, 1.0f);
            func_80017e4c(&wv->node.local, centre.x, centre.y, centre.z);
            wv->node.next = *data->drawList1;
            if (wv->node.next != NULL) {
                wv->node.next->prev = &wv->node;
            }
            *data->drawList1 = &wv->node;
            wv->node.prev = NULL;
        }
        if (D_80121709 != 1 || D_80121740 != 19) {
            func_80035cac(wv->skyObj, 4, data);
        }
        func_800166c8(D_80129468);
        func_800166d8(D_801294f8);
        break;
    }
    }
    return 1;
}
