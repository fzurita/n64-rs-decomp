/* @rodata_f32 0x42c80000=D_8003491c 0x3f19999a=D_80034920 0x3f666666=D_80034924 0x40000000=D_80034928 0x43b40000=D_8003492c 0x3f333333=D_80034930 0x40400000=D_80034934,D_80034944 0x3e99999a=D_80034938 0x40200000=D_8003493c 0x3a83126f=D_80034940 0x3ecccccd=D_80034948 */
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
    f32 x, y, z, w;
} Quat;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} Frame;

typedef struct {
    Frame frame;
    Vec3f vel;
} ObjBody;

typedef struct {
    u8 pad00[0x34];
    f32 radius;
    u8 pad38[0x0C];
    f32 sphereScale;
} ModelDef;

typedef struct ModelNode ModelNode;
struct ModelNode {
    ModelNode *drawNext;
    ModelNode *drawPrev;
};

typedef struct {
    ModelDef *def;
    u8 pad04[0x08];
    ModelNode node;
    u8 pad14[0x14];
    u32 local;
} ModelInst;

typedef struct {
    ObjBody body;
    ModelInst *inst;
    f32 modelScale;
    Vec3f scale;
    f32 radius;
    f32 spin;
    u16 hull;
    u16 objNode;
    u16 groupNode;
    u8 unk52;
    u8 locator;
    u8 sound[0x44];
    u8 soundOn;
    u8 fading;
    u16 spray;
    ModelInst *hullInst;
} DevVortexVars;

typedef struct {
    ObjBody body;
    f32 scale[3];
    u16 owner;
    u16 locator;
    ModelInst *ownerInst;
} DevVortexInit;

typedef struct {
    u32 f00;
    DevVortexVars *data;
    Frame *frame;
    ModelInst *inst;
    u32 pad10;
    u16 flags;
    u16 id;
} GameObj;

typedef struct {
    ModelNode *root;
} HalView;

typedef struct {
    HalView *view;
} DrawMsgArgs;

typedef struct {
    u16 sourceId;
    u16 pad02;
    u16 type;
    u16 pad06;
    Vec3f *pos;
} ObjHitMsg;

typedef struct {
    u16 id;
    s16 what;
    u8 pad04[0x14];
    u8 kind;
} ActorNote;

extern void *func_800020c0(s32, s32);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017dc0(f32, f32);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern f32 func_8002b2e0(f32);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern GameObj *func_8003750c(u16);
extern ObjBody *func_8003752c(u16);
extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(HalView *, ModelInst *, Frame *, f32);
extern void func_8004fbc4(ModelInst *, char *, s32, Frame *, void *, s32);
extern void func_80050dc0(ModelInst *, void *, u32, s32);
extern void func_80051484(void *, Frame *, Vec3f *);
extern void func_80058bdc(Vec3f *, f32);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern u16 func_8006c320(u16, f32 *);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(void *);
extern void sndUpdateEmitter(void *, Vec3f *, Vec3f *, s32);

extern u8 D_80121709;
extern f32 D_80121774;
extern s32 D_80128c28;
extern u16 D_8012a130[];
extern char D_800348ec[];

s32 func_80076648(GameObj *obj, u16 msg, void *data) {
    DevVortexVars *vortex = obj->data;

    switch (msg) {
    case 1: {
        DevVortexInit *init = (DevVortexInit *)data;
        f32 modelScale;
        f32 dims[3];

        vortex = (DevVortexVars *)func_800020c0(0xA0, 0);
        obj->data = vortex;
        obj->flags |= 0x100;
        vortex->inst = func_8004e714(D_800348ec);
        func_80050dc0(vortex->inst, NULL, 0x10000, 0);
        vortex->body = init->body;
        vortex->body.vel.x = vortex->body.vel.y = vortex->body.vel.z = 0.0f;
        modelScale = vortex->inst->def->radius;
        vortex->modelScale = modelScale * init->scale[0];
        vortex->scale.x = modelScale * init->scale[0];
        vortex->scale.y = modelScale * init->scale[1];
        vortex->scale.z = modelScale * init->scale[2];
        func_80051484(&vortex->inst->local, &vortex->body.frame, &vortex->scale);
        obj->frame = &vortex->body.frame;
        obj->inst = vortex->inst;
        vortex->objNode = func_80035a54(D_8012a130[14], obj);
        vortex->groupNode = func_80035a54(D_8012a130[6], obj);
        vortex->radius = vortex->inst->def->sphereScale * modelScale * init->scale[1] * 100.0f;
        vortex->fading = 0;
        vortex->hull = init->owner;
        vortex->hullInst = init->ownerInst;
        *(u16 *)&vortex->unk52 = init->locator;
        vortex->soundOn = 1;
        vortex->spin = 0.0f;
        func_800866c0(vortex->sound, &vortex->body.frame.pos, &vortex->body.vel, 10.0f, 0.6f, 15, 0x65, 1, 0x78, 0x28);
        dims[0] = vortex->modelScale * 0.9f;
        dims[1] = vortex->modelScale * 0.6f;
        dims[2] = vortex->modelScale * 0.9f;
        vortex->spray = func_8006c320(obj->id, dims);
        break;
    }
    case 2:
        if (vortex->soundOn == 1) {
            func_800868bc(vortex->sound);
        }
        func_8004f000(vortex->inst);
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;
        char name[3];
        Quat q;
        ModelInst *ownerInst;

        name[0] = '0';
        name[1] = vortex->locator + '1';
        name[2] = '\0';
        ownerInst = (D_80121709 != 0) ? vortex->hullInst : func_8003750c(vortex->hull)->inst;
        func_8004fbc4(ownerInst, name, 0, &vortex->body.frame, NULL, 0);
        vortex->body.frame.up.x = -vortex->body.frame.up.x;
        vortex->body.frame.up.y = -vortex->body.frame.up.y;
        vortex->body.frame.up.z = -vortex->body.frame.up.z;
        if (D_80121709 == 0) {
            ObjBody *ownerFrame = func_8003752c(vortex->hull);
            vortex->body.vel = ownerFrame->vel;
        } else {
            vortex->body.vel.x = 0.0f;
            vortex->body.vel.y = 0.0f;
            vortex->body.vel.z = 0.0f;
        }
        vortex->spin = func_80017dc0(vortex->spin + 2.0f, 360.0f);
        func_800184c0(&q, &vortex->body.frame.up, vortex->spin);
        func_8001721c(&q, &vortex->body.frame.fwd, &vortex->body.frame.fwd);
        if (vortex->fading == 0) {
            vortex->scale.y = (func_8005c7e0(vortex->body.frame.pos.x, vortex->body.frame.pos.z, &D_80128c28, NULL) - vortex->body.frame.pos.y + 0.7f) / vortex->modelScale;
            if (D_80121709 != 0) {
                vortex->scale.y *= func_8002b2e0(D_80121774 * 3.0f) * 0.3f + 2.5f;
            }
            if (vortex->scale.y <= 0.0f) {
                vortex->scale.y = 0.001f;
            }
        } else {
            if (vortex->spray != 0xFFFF) {
                func_80036144(vortex->spray);
                vortex->spray = 0xFFFF;
            }
            vortex->scale.y -= dt * 3.0f;
            if (vortex->scale.y <= 0.0f) {
                if (D_80121709 == 0) {
                    ActorNote note;
                    note.kind = 0xF;
                    note.id = obj->id;
                    note.what = 2;
                    func_80035cac(vortex->hull, 9, &note);
                }
                func_80036144(obj->id);
                return 1;
            }
        }
        vortex->radius = vortex->inst->def->sphereScale * vortex->scale.y;
        break;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;

        func_80051484(&vortex->inst->local, &vortex->body.frame, &vortex->scale);
        if (D_80121709 != 0) {
            if ((vortex->inst->node.drawNext = args->view->root) != NULL) {
                vortex->inst->node.drawNext->drawPrev = &vortex->inst->node;
            }
            vortex->inst->node.drawPrev = NULL;
            args->view->root = &vortex->inst->node;
        } else {
            func_8004f4f0(args->view, vortex->inst, &vortex->body.frame, 100.0f);
        }
        if (vortex->soundOn != 0) {
            sndUpdateEmitter(vortex->sound, &vortex->body.frame.pos, &vortex->body.vel, 0x78);
            return 1;
        }
        break;
    }
    case 5: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        if (hit->pos != NULL) {
            func_80058bdc(hit->pos, 0.4f);
        }
        func_800864bc(NULL, &vortex->body.frame.pos, &vortex->body.vel, 20.0f, 0.4f, 0, 0x29, 0x78, 0x50);
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
            return 1;
        }
        return 1;
    }
    case 9:
        if (((ActorNote *)data)->kind == 0x10) {
            vortex->fading = 1;
        }
        return 1;
    default:
        break;
    }
    return 1;
}
