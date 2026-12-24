/* @rodata_f32 0x3f000000=ovl0_D_8009a234 0x3d088889=ovl0_D_8009a238 0x3dcccccd=ovl0_D_8009a23c */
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

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 f14;
} S_121710;
typedef struct {
    u8 id;
    u8 pad[3];
    s32 (*fn)(u8, f32);
} LoopEvent;
typedef struct {
    u8 pad0[0x28];
    u8 f28;
} CamObj;
typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    HalNode *parent;
    HalNode *children;
    void *objects;
    s32 unk14;
    s32 unk18;
    f32 local[12];
};
typedef struct {
    void *source;
    void *prev;
    void *next;
    u32 flags;
    void *lights;
    s32 numNormals;
    s32 numVerts;
    s32 unk1C;
    void *prims;
} HalObject;
typedef struct {
    HalNode *root;
    void *unk4;
    void *bitmaps;
    void *backBitmaps;
    u8 pad10[0x4C];
} HalView;
typedef struct {
    u8 active;
    u8 pad1[3];
    CamObj *camera;
    HalView view;
    void *drawList[4];
    s32 clearCount;
    void *clearRectsPtr;
    s32 clearRects[8];
    HalNode overlayNode;
    HalObject overlayObj;
    u8 pad114[0x38];
} Viewport;
typedef struct {
    u16 f0, f2, f4, f6, f8, fA, fC, fE, f10, f12, f14, f16;
    u8 pad18[0x1C];
    u16 f34, f36, f38, f3A, f3C, f3E;
} ObjLists;
typedef struct {
    f32 pad[7];
    f32 frameStep;
    f32 sinceLastCall;
} HalFrameTiming;
typedef struct {
    HalView *view;
    void **drawList[4];
    s32 *clear;
    Vec3 camPos;
    u8 pad24[0x24];
    HalObject *overlay;
} DrawMsgArgs;

extern void func_80003724(void);
extern void func_800097c4(void);
extern void func_80009e3c(void);
extern void func_80009f70(HalFrameTiming *);
extern void func_8000a2a4(void);
extern void func_8000a3a8(void);
extern void func_80011394(HalView *);
extern void func_8001277c(void);
extern void func_80012900(HalObject *);
extern void func_80012998(u8, u8, u8);
extern void func_800129b4(s32);
extern void func_800129e4(s32);
extern f32 func_80017dc0(f32, f32);
extern void func_800180b0(f32 *, f32, f32, f32);
extern void func_80035cac(u16, s32, void *);
extern void func_8003cef0(f32);
extern void func_8003d814(f32);
extern void func_8003f1d0(void);
extern void func_800475c0(void);
extern void func_8004a484(void);
extern void func_8004ab7c(void);
extern void func_8004abf0(f32);
extern void func_8004be50(f32);
extern void func_8004c5c8(f32);
extern void func_8004d3c8(HalView *);
extern void func_8004d544(f32);
extern void func_80051578(Vec3 *, void *);
extern void func_8005b12c(f32);
extern void func_8005bd50(f32);
extern void ovl0_func_800b065c(f32);
extern void ovl0_func_800b0ab0(u8);
extern f32 ovl0_func_800b0b10(f32);
extern void ovl0_func_800b8c28(f32);
extern void ovl0_func_800e0db8(f32);
extern void ovl0_func_800ebb90(f32);
extern void ovl0_func_800ec9ac(f32);
extern void ovl0_func_800ed6ac(f32);
extern void ovl0_func_800ed708(f32);
extern void ovl0_func_800ed764(f32);
extern void ovl0_func_800ed76c(f32);
extern void ovl0_func_800ed810(f32);

extern LoopEvent ovl0_D_800fcf40[];
extern u32 ovl0_D_800fe5d0;
extern f32 ovl0_D_800fe5d4;
extern s32 ovl0_D_800fe5d8;
extern f32 ovl0_D_800fe5e8[8];
extern s32 ovl0_D_800fe60c;
extern s32 ovl0_D_800fe610;
extern S_121710 D_80121710;
extern s32 D_80121720;
extern u16 D_80121772;
extern f32 D_80121774;
extern u8 D_801279e8[3];
extern s32 D_80128e30;
extern s32 D_8012946c;
extern s32 D_801298e0;
extern Viewport D_801298e8[];
extern ObjLists D_8012a130;

void ovl0_func_800ec264(void) {
    HalFrameTiming timing;
    DrawMsgArgs draw;
    f32 upd;
    ovl0_D_800fe5d8 = 3;
    if (D_80121710.f10 & 0x20) {
        ovl0_func_800b0ab0(D_80121710.f14);
    }
    while (!(ovl0_D_800fe60c & 0x40)) {
        f32 dt;
        f32 rem;
        f32 zero = 0.0f;
        s32 i;
        func_80009f70(&timing);
        dt = timing.sinceLastCall;
        rem = func_80017dc0(dt, timing.frameStep);
        if (rem > zero) {
            if ((rem / timing.frameStep) < 0.5f) {
                dt -= rem;
            } else {
                dt = (dt + timing.frameStep) - rem;
            }
        }
        if (dt <= zero) {
            dt = 0.033333335f;
        }
        if (dt > 0.1f) {
            dt = 0.1f;
        }
        if (D_80121720 & 0x20) {
            dt = ovl0_func_800b0b10(dt);
        }
        upd = dt;
        func_80003724();
        ovl0_func_800b065c(dt);
        for (i = 0; ovl0_D_800fcf40[i].id != 0xFF; i++) {
            u8 id = ovl0_D_800fcf40[i].id;
            if ((ovl0_D_800fe5d0 & (1U << id)) && ovl0_D_800fcf40[i].fn(id, dt) != 0) {
                ovl0_D_800fe5d0 &= ~(1U << ovl0_D_800fcf40[i].id);
            }
        }
        switch (ovl0_D_800fe610) {
        case 5:
            ovl0_func_800ed764(dt);
            break;
        case 6:
            ovl0_func_800ed76c(dt);
            break;
        case 1:
            ovl0_func_800ed810(dt);
            break;
        case 4:
            ovl0_func_800ed6ac(dt);
            break;
        case 3:
            ovl0_func_800ed708(dt);
            break;
        case 0:
            ovl0_func_800ec9ac(dt);
            break;
        }
        if (!(ovl0_D_800fe60c & 1)) {
            D_80121774 += dt;
            ovl0_D_800fe5d4 += dt;
            for (i = 0; i < 8; i++) {
                ovl0_D_800fe5e8[i] += dt;
            }
            if (ovl0_D_800fe610 == 0) {
                ovl0_func_800b8c28(dt);
            }
            func_80035cac(D_8012a130.f6, 3, &upd);
            func_80035cac(D_8012a130.f8, 3, &upd);
            func_80035cac(D_8012a130.f2, 3, &upd);
            func_80035cac(D_8012a130.f14, 3, &upd);
            func_80035cac(D_8012a130.fA, 3, &upd);
            func_80035cac(D_8012a130.f0, 3, &upd);
            func_80035cac(D_8012a130.fC, 3, &upd);
            func_80035cac(D_8012a130.f10, 3, &upd);
            func_80035cac(D_8012a130.fE, 3, &upd);
            func_80035cac(D_8012a130.f12, 3, &upd);
            func_80035cac(D_8012a130.f3E, 3, &upd);
            func_80035cac(D_8012a130.f36, 3, &upd);
            func_80035cac(D_8012a130.f38, 3, &upd);
            func_80035cac(D_8012a130.f3C, 3, &upd);
            func_8003cef0(dt);
            ovl0_func_800ebb90(dt);
        } else {
            func_8003cef0(0.0f);
        }
        func_8005bd50(dt);
        func_8004d544(dt);
        func_80035cac(D_8012a130.f16, 3, &upd);
        func_800475c0();
        func_8004abf0(dt);
        func_8005b12c(dt);
        ovl0_func_800e0db8(dt);
        func_8003f1d0();
        D_801298e0++;
        func_8001277c();
        func_800097c4();
        func_8004ab7c();
        for (i = 0; i < 1; i++) {
            Viewport *vp = &D_801298e8[i];
            if (vp->active != 0) {
                HalNode *head;
                draw.view = &vp->view;
                draw.drawList[0] = &vp->drawList[0];
                draw.drawList[1] = &vp->drawList[1];
                draw.drawList[2] = &vp->drawList[2];
                draw.drawList[3] = &vp->drawList[3];
                draw.clear = &vp->clearCount;
                vp->clearCount = 0;
                vp->clearRectsPtr = vp->clearRects;
                func_80051578(&draw.camPos, &vp->camera->f28);
                vp->overlayNode.children = NULL;
                vp->overlayNode.parent = NULL;
                vp->overlayNode.prev = NULL;
                vp->overlayNode.next = NULL;
                vp->overlayNode.unk14 = 0;
                vp->overlayNode.objects = &vp->overlayObj;
                func_800180b0(vp->overlayNode.local, draw.camPos.x, draw.camPos.y, draw.camPos.z);
                vp->overlayObj.next = NULL;
                vp->overlayObj.prev = NULL;
                vp->overlayObj.source = NULL;
                vp->overlayObj.flags = 0x49000000;
                vp->overlayObj.lights = NULL;
                vp->overlayObj.numVerts = 0;
                vp->overlayObj.numNormals = 0;
                vp->overlayObj.prims = NULL;
                func_80012900(&vp->overlayObj);
                draw.overlay = &vp->overlayObj;
                func_80035cac(D_8012a130.f6, 4, &draw);
                func_80035cac(D_8012a130.f8, 4, &draw);
                func_80035cac(D_8012a130.f2, 4, &draw);
                func_80035cac(D_8012a130.fA, 4, &draw);
                func_80035cac(D_8012a130.f0, 4, &draw);
                func_80035cac(D_8012a130.fC, 4, &draw);
                func_80035cac(D_8012a130.f10, 4, &draw);
                func_80035cac(D_8012a130.fE, 4, &draw);
                func_80035cac(D_8012a130.f12, 4, &draw);
                func_80035cac(D_8012a130.f14, 4, &draw);
                func_80035cac(D_8012a130.f34, 4, &draw);
                func_80035cac(D_8012a130.f16, 4, &draw);
                if (D_80128e30 == 1 && D_80121772 != 0xFFFF) {
                    func_80035cac(D_80121772, 4, &draw);
                }
                func_8004d3c8(&vp->view);
                head = vp->view.root;
                vp->overlayNode.next = head;
                if (head != NULL) {
                    head->prev = &vp->overlayNode;
                }
                vp->overlayNode.prev = NULL;
                vp->view.root = &vp->overlayNode;
            }
        }
        if (!(ovl0_D_800fe60c & 1)) {
            func_8004be50(dt);
            func_8004c5c8(dt);
        }
        func_8003d814(dt);
        if (ovl0_D_800fe5d8 > 0) {
            func_80012998(0, 0, 0);
            for (i = 0; i < 1; i++) {
                Viewport *vp = &D_801298e8[i];
                if (vp->active != 0) {
                    vp->drawList[0] = NULL;
                    vp->drawList[1] = NULL;
                    vp->drawList[2] = NULL;
                    vp->drawList[3] = NULL;
                    vp->clearCount = 0;
                    vp->clearRectsPtr = vp->clearRects;
                    func_800129e4(0);
                    func_800129b4(1);
                    vp->view.root = NULL;
                    vp->view.backBitmaps = NULL;
                    vp->view.bitmaps = NULL;
                    func_80011394(&vp->view);
                }
            }
            ovl0_D_800fe5d8--;
        } else {
            func_80012998(D_801279e8[0], D_801279e8[1], D_801279e8[2]);
            func_8004a484();
        }
        D_8012946c++;
        func_80009e3c();
        func_8000a3a8();
    }
    func_8000a2a4();
}
