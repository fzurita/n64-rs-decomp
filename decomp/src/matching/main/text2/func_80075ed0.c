/* @rodata_f32 0x3f800000=D_8003488c,D_800348d0 0x3f19999a=D_80034890 0x40400000=D_80034894 0x42800000=D_80034898 0x414ccccd=D_8003489c 0x3c800000=D_800348a8 0x43a00000=D_800348b8 0x41c80000=D_800348c8 0x41f00000=D_800348cc 0x41b00000=D_800348d4 0x42080000=D_800348d8 0x3f4ccccd=D_800348dc 0x40800000=D_800348e0 0x3f333333=D_800348e4 0x3ecccccd=D_800348e8 */
/* @rodata_f64 0x4028000000000000=D_800348a0 0x3ff8000000000000=D_800348b0 0x3fc99999a0000000=D_800348c0 */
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

extern f64 fabs(f64);

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f t;
} Mtx;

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

typedef struct {
    ModelDef *def;
    u8 pad04[0x24];
    Mtx local;
} ModelInst;

typedef struct {
    ObjBody body;
    ModelInst *inst;
    void *ai;
    f32 radius;
    f32 scale;
    Mtx onHull;
    u16 hull;
    u8 pad72[6];
    u16 objNode;
    u16 groupNode;
    s16 destroyed;
    u16 pad7E;
    u8 sound[0x44];
    u8 soundOn;
} ShieldGenVars;

typedef struct {
    ObjBody body;
    f32 scale;
    u8 pad34[0x10];
    u16 owner;
} ShieldGenInit;

typedef struct {
    u32 f00;
    ShieldGenVars *data;
    Frame *frame;
    ModelInst *inst;
    u8 pad10[6];
    u16 id;
} GameObj;

typedef struct {
    void *view;
} DrawMsgArgs;

typedef struct {
    u16 sourceId;
    u16 pad02;
    u16 type;
    u16 damage;
} ObjHitMsg;

typedef struct {
    u16 id;
    s16 what;
    u8 pad04[0x14];
    u8 kind;
} ActorNote;

extern s16 func_80003b60(void);
extern void func_80013c14(Mtx *, Mtx *, Mtx *);
extern void func_80013e38(Mtx *, Vec3f *, Vec3f *);
extern void func_8001700c(Mtx *, Mtx *);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern ObjBody *func_8003752c(u16);
extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, Frame *, f32);
extern void func_800513b0(Mtx *, Frame *, f32);
extern void func_80051578(Frame *, Mtx *);
extern void func_80058ba0(Vec3f *, f32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80067184(s32, Vec3f *, void *, void *, f32, f32, f32, f32);
extern void func_8006894c(Vec3f *, f32, f32);
extern void func_8006ad68(ObjHitMsg *);
extern void func_80076da8(void);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(void *);
extern void sndUpdateEmitter(void *, Vec3f *, Vec3f *, s32);
extern void func_800de048(void **, s32, GameObj *, void *, void *);
extern void func_800de144(void **);
extern void func_800de180(void *);
extern void func_800e1840(GameObj *, void *);
extern s32 func_800e3bd8(void *);
extern s32 func_800e3c0c(void *, u16);
extern void func_800e4590(GameObj *);

extern u16 D_8012a130[];
extern u16 D_8012a144[1];

s32 func_80075ed0(GameObj *obj, u16 msg, void *data) {
    ShieldGenVars *wgen = obj->data;

    switch (msg) {
    case 1: {
        ShieldGenInit *init = (ShieldGenInit *)data;
        ObjBody *hull;
        Mtx hullM, inv;
        Vec3f d;
        ObjBody rel;

        wgen->inst = func_8004e714("shldgen");
        wgen->body = init->body;
        wgen->body.vel.x = wgen->body.vel.y = wgen->body.vel.z = 0.0f;
        wgen->scale = (1.0f / wgen->inst->def->radius) * init->scale;
        func_800513b0(&wgen->inst->local, &wgen->body.frame, wgen->scale);
        obj->frame = &wgen->body.frame;
        obj->inst = wgen->inst;
        wgen->objNode = func_80035a54(D_8012a130[14], obj);
        wgen->groupNode = func_80035a54(D_8012a130[6], obj);
        wgen->radius = wgen->inst->def->sphereScale * wgen->scale;
        func_800de048(&wgen->ai, 0, obj, &func_80076da8, init);
        wgen->hull = init->owner;
        hull = func_8003752c(init->owner);
        func_800513b0(&hullM, &hull->frame, 1.0f);
        hullM.t.x = hullM.t.y = hullM.t.z = 0.0f;
        func_8001700c(&inv, &hullM);
        d.x = wgen->body.frame.pos.x - hull->frame.pos.x;
        d.y = wgen->body.frame.pos.y - hull->frame.pos.y;
        d.z = wgen->body.frame.pos.z - hull->frame.pos.z;
        func_80013e38(&inv, &d, &rel.frame.pos);
        func_80013e38(&inv, &wgen->body.frame.fwd, &rel.frame.fwd);
        func_80013e38(&inv, &wgen->body.frame.up, &rel.frame.up);
        func_800513b0(&wgen->onHull, &rel.frame, 1.0f);
        wgen->soundOn = 1;
        func_800866c0(wgen->sound, &wgen->body.frame.pos, &wgen->body.vel, 18.0f, 0.6f, 7, 0x65, 1, 0x7D, 0x50);
        return 1;
    }
    case 2:
        if (wgen->soundOn == 1) {
            func_800868bc(wgen->sound);
        }
        func_800de144(&wgen->ai);
        func_8004f000(wgen->inst);
        return 1;
    case 3: {
        ObjBody *hull = func_8003752c(wgen->hull);
        Mtx hullM, world;

        func_800513b0(&hullM, &hull->frame, 1.0f);
        func_80013c14(&hullM, &wgen->onHull, &world);
        func_80051578(&wgen->body.frame, &world);
        wgen->body.vel = hull->vel;
        switch (wgen->destroyed) {
        case 1: {
            s32 i;
            s32 pieces = (s16)(func_80003b60() % 3) + 7;

            for (i = 0; i < pieces; i++) {
                Vec3f p, v;
                f32 spin, life, scale;

                func_80066b2c(&p, &v, wgen->radius / 3.0f, 0x3C, 0, 0);
                p.x += wgen->body.frame.pos.x;
                p.y += wgen->body.frame.pos.y;
                p.z += wgen->body.frame.pos.z;
                func_80066e00(&v, 1.5f, 3.0f);
                spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f)) + 1.5);
                scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + 0.20000000298023224);
                func_80066e84(&p, &v, spin, life, scale);
                func_8006894c(&p, 0.1f, 2.0f);
            }
            func_80067184(2, &wgen->body.frame.pos, NULL, NULL, wgen->scale * 25.0f, wgen->scale * 30.0f, 1.0f, 1.0f);
            func_80067184(3, &wgen->body.frame.pos, NULL, NULL, wgen->scale * 22.0f, wgen->scale * 34.0f, 1.0f, 0.8f);
            func_80058ba0(&wgen->body.frame.pos, wgen->radius * 4.0f);
            func_800864bc(NULL, &wgen->body.frame.pos, &wgen->body.vel, 24.0f, 0.7f, 0, 0x21, 0x7F, 0x50);
            func_80036144(obj->id);
            return 1;
        }
        case 0:
        default:
            func_800de180(wgen->ai);
            return 1;
        }
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;

        func_800513b0(&wgen->inst->local, &wgen->body.frame, wgen->scale);
        func_8004f4f0(args->view, wgen->inst, &wgen->body.frame, wgen->radius);
        if (wgen->soundOn != 0) {
            sndUpdateEmitter(wgen->sound, &wgen->body.frame.pos, &wgen->body.vel, 0x7D);
            return 1;
        }
        break;
    }
    case 5: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        if (hit->type != 7 || func_800e3bd8(wgen->ai) >= 0) {
            func_8006ad68(hit);
            func_800864bc(NULL, &wgen->body.frame.pos, &wgen->body.vel, 20.0f, 0.4f, 0, 0x29, 0x78, 0x3C);
            if (func_800e3c0c(wgen->ai, hit->damage) <= 0) {
                ActorNote note;
                wgen->destroyed = 1;
                func_80035ba0(wgen->objNode, obj);
                func_80035ba0(wgen->groupNode, obj);
                func_80035a54(D_8012a144[0], obj);
                func_800e4590(obj);
                note.kind = 0xF;
                note.id = obj->id;
                note.what = 1;
                func_80035cac(wgen->hull, 9, &note);
                if (wgen->soundOn == 1) {
                    func_800868bc(wgen->sound);
                }
                wgen->soundOn = 0;
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
            return 1;
        }
        return 1;
    }
    case 7:
        func_800e1840(obj, data);
        break;
    default:
        break;
    }
    return 1;
}
