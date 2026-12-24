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
#include "f5_fpu_intrinsics.h"
extern char D_80031f70[];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f t;
} Matrix;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} ObjFrame;

typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    u8 pad8[0x14];
    Matrix local;
};

typedef struct {
    u8 pad0[0xC];
    HalNode node;
} ModelInst;

typedef struct {
    u8 pad0[0x1C];
    f32 fogDist;
    u8 pad20[0x3C];
} HalObject;

typedef struct {
    u8 pad0[0x2B44];
    void *c_mat;
} CloudVars;

typedef struct {
    s32 unk_00;
    f32 domeScale;
    f32 heightOfs;
    f32 heightDiv;
    f32 horizonY;
    f32 horizonR;
    ModelInst *inst;
    HalObject seg[16];
    u8 pad5DC[0x8F8];
    ModelInst *moons[2];
    s32 numMoons;
    Vec3f moonDir[2];
    f32 moonScale[2];
    CloudVars *clouds;
    Vec3f lightDir;
    s32 unk_F10;
} SkyVars;

typedef struct {
    u8 pad0[4];
    SkyVars *data;
} GameObj;

typedef struct {
    u8 pad0[0x28];
    f32 zFar;
} HalView;

typedef struct {
    HalView *view;
    HalNode **drawList;
} DrawMsgArgs;

typedef struct {
    u8 pad0[0x10];
    Vec3f dir;
} LightInfo;

typedef struct {
    u8 pad0[0x48];
    LightInfo *lightInfo;
} TerrainInfo;

typedef struct {
    u8 pad0[0x28];
    Matrix view;
} ViewCam;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern void func_80013ef4(Matrix *, Vec3f *, Vec3f *);
extern void func_80017e4c(Matrix *, f32, f32, f32);
extern void func_80017edc(Matrix *, f32);
extern void func_80017f78(Matrix *, f32);
extern void func_80018014(Matrix *, f32);
extern void func_800180f0(Matrix *, f32, f32, f32);
extern void func_800188d0(Vec3f *);
extern s32 sprintf(char *, const char *, ...);
extern void func_8004dcec(const char *, void *, s32, s32);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern void func_80050dc0(ModelInst *, void *, s32, s32);
extern void func_800513b0(Matrix *, ObjFrame *, f32);
extern void func_80051578(ObjFrame *, Matrix *);
extern void func_80051770(ObjFrame *);
extern void func_800519a0(SkyVars *);
extern void func_80051d34(HalNode **, HalView *, SkyVars *, ObjFrame *, Vec3f *);
extern void func_800523b4(SkyVars *);
extern void func_80052be4(ObjFrame *, SkyVars *);
extern void func_80052d5c(DrawMsgArgs *, SkyVars *, ObjFrame *);
extern s32 func_8005fc00(s32);
extern f32 func_8005ff90(void);
extern f32 func_8005ffbc(void);

typedef struct {
    u8 level;
} MissionInfo;

extern u8 D_80121708;
extern u8 D_80121709;
extern MissionInfo D_80121710;
extern u8 D_80121733;
extern s32 D_80121740;
extern TerrainInfo D_80127990;
extern ViewCam *D_801298ec;

static __inline__ void setup_sun(Vec3f *out, f32 div, f32 rx, f32 ry, f32 rz) {
    Vec3f dir;
    Matrix mtx;
    dir.x = -D_80127990.lightInfo->dir.x;
    dir.z = -D_80127990.lightInfo->dir.z;
    if (dir.x == 0.0f) {
        dir.x = 1.0f;
    }
    dir.y = -sqrtf(dir.x * dir.x + dir.z * dir.z) / div;
    func_800188d0(&dir);
    func_800180f0(&mtx, 18.0f, 18.0f, 18.0f);
    func_80017edc(&mtx, rx);
    func_80018014(&mtx, rz);
    func_80017f78(&mtx, ry);
    func_80013ef4(&mtx, &dir, out);
}

s32 func_80053510(GameObj *arg0, u16 arg1, void *arg2) {
    SkyVars *sv = arg0->data;
    s32 i;
    switch (arg1) {
    case 3:
        break;
    case 1: {
        char buf[40];
        sv = (SkyVars *)func_800020c0(sizeof(SkyVars), 0);
        arg0->data = sv;
        i = D_80121710.level;
        if (D_80121709 != 0) {
            if (i == 0x13) {
                i = 0;
            }
            if (D_80121708 != 0) {
                i = 0x11;
            }
        }
        switch (i) {
        case 9:
            i = 8;
            break;
        case 16:
            i = 0;
            break;
        case 17:
            i = 5;
            break;
        case 20:
            i = 1;
            break;
        }
        sprintf(buf, "level/sky_%c", i < 10 ? i + '0' : i + 'a' - 10);
        func_8004dcec(buf, NULL, (func_8005fc00(0) != 0) * 2, 0);
        sv->inst = func_8004e714(D_80031f70);
        func_800523b4(sv);
        if (D_80121709 != 0 && D_80121708 != 0) {
            sv->heightOfs = 7.0f;
            sv->heightDiv = 1.5f;
        } else {
            sv->heightOfs = (func_8005ff90() * 18.0f) / 18.0f;
            sv->heightDiv = (func_8005ffbc() * 18.0f) / 18.0f;
        }
        sv->unk_00 = 0;
        sv->numMoons = 0;
        sv->clouds = NULL;
        switch (D_80121740) {
        case 10:
            func_800519a0(sv);
            break;
        case 5: {
            const char *pkg;
            if (D_80121733 != 0 || D_80121709 != 0) {
                pkg = "gnrc_stuff/1ade_moon";
            } else {
                pkg = "gnrc_stuff/jade_moon";
            }
            func_8004dcec(pkg, NULL, 0, 0);
            sv->moons[0] = func_8004e714("jade_moon");
            setup_sun(&sv->moonDir[0], 2.0f, 0.0f, 0.0f, 13.0f);
            sv->moonScale[0] = 2.0f;
            func_80050dc0(sv->moons[0], NULL, 0x00470000, 0);
            sv->numMoons = 1;
            break;
        }
        case 0:
        case 16:
            func_8004dcec("gnrc_stuff/tat_sun", NULL, 0, 0);
            sv->moons[0] = func_8004e714("tat_sun");
            setup_sun(&sv->moonDir[0], 1.8f, 0.0f, 0.0f, 0.0f);
            sv->moonScale[0] = 1.4f;
            func_80050dc0(sv->moons[0], NULL, 0x09070000, 0);
            sv->moons[1] = func_8004e714("tat_sun2");
            setup_sun(&sv->moonDir[1], 1.8f, -10.0f, 15.0f, 0.0f);
            sv->moonScale[1] = 1.5f;
            func_80050dc0(sv->moons[1], NULL, 0x09070000, 0);
            sv->numMoons = 2;
            break;
        case 1:
            func_8004dcec("gnrc_stuff/bark_moon", NULL, 0, 0);
            sv->moons[0] = func_8004e714("moon");
            setup_sun(&sv->moonDir[0], 1.8f, 5.0f, 30.0f, 0.0f);
            sv->moonScale[0] = 1.0f;
            func_80050dc0(sv->moons[0], NULL, 0x00070000, 0);
            sv->numMoons = 1;
            break;
        }
        sv->lightDir = D_80127990.lightInfo->dir;
        sv->unk_F10 = 0;
        break;
    }
    case 2: {
        for (i = 0; i < sv->numMoons; i++) {
            func_8004f000(sv->moons[i]);
        }
        func_8004f000(sv->inst);
        if (sv->clouds != NULL) {
            func_8000227c(sv->clouds->c_mat);
            func_8000227c(sv->clouds);
        }
        break;
    }
    case 4: {
        DrawMsgArgs *msg = (DrawMsgArgs *)arg2;
        Vec3f centre;
        ObjFrame cam;
        func_80051578(&cam, &D_801298ec->view);
        if (sv->inst != NULL) {
            HalNode *node;
            sv->domeScale = 18.0f;
            for (i = 0; i < 16; i++) {
                sv->seg[i].fogDist = msg->view->zFar - 0.2f;
            }
            centre.x = cam.pos.x;
            centre.y = (cam.pos.y / sv->heightDiv) + sv->heightOfs;
            centre.z = cam.pos.z;
            for (i = 0; i < sv->numMoons; i++) {
                ObjFrame moon;
                node = &sv->moons[i]->node;
                moon.pos.x = centre.x + sv->moonDir[i].x;
                moon.pos.y = centre.y + sv->moonDir[i].y;
                moon.pos.z = centre.z + sv->moonDir[i].z;
                moon.fwd.x = -(moon.pos.x - cam.pos.x);
                moon.fwd.y = -(moon.pos.y - cam.pos.y);
                moon.fwd.z = -(moon.pos.z - cam.pos.z);
                if (D_80121740 == 0) {
                    moon.up.x = cam.up.x;
                    moon.up.y = cam.up.y;
                    moon.up.z = cam.up.z;
                } else {
                    moon.up.x = 0.0f;
                    moon.up.z = 0.0f;
                    moon.up.y = 1.0f;
                }
                func_80051770(&moon);
                func_800513b0(&node->local, &moon, sv->moonScale[i]);
                node->next = *msg->drawList;
                if (node->next != NULL) {
                    node->next->prev = node;
                }
                *msg->drawList = node;
                node->prev = NULL;
            }
            if (sv->clouds != NULL) {
                func_80051d34(msg->drawList, msg->view, sv, &cam, &centre);
            }
            node = &sv->inst->node;
            func_800180f0(&node->local, sv->domeScale, sv->domeScale, sv->domeScale);
            func_80017e4c(&node->local, centre.x, centre.y, centre.z);
            func_80052be4(&cam, sv);
            if (D_80121740 != 10) {
                func_80052d5c(msg, sv, &cam);
            }
            node->next = *msg->drawList;
            if (node->next != NULL) {
                node->next->prev = node;
            }
            *msg->drawList = node;
            node->prev = NULL;
        }
        break;
    }
    }
    return 1;
}
