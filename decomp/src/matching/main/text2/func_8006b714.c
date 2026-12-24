/* @rodata_f32 0x42800000=D_80034084 0x3e4ccccd=D_80034088,D_8003409c 0x3ecccccd=D_8003408c 0x3f800000=D_80034090 0x437f0000=D_80034094 0x4f000000=D_80034098 */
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
    Vec3f unk24;
} SfxFrame;

typedef struct {
    u8 pad00[0x44];
    f32 sphereScale;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad04[0x24];
    u32 local;
} ModelInst;

typedef struct {
    SfxFrame left;
    SfxFrame right;
    Vec3f fwd;
    Vec3f up;
    ModelInst *inst;
    ModelInst *inst2;
    Vec3f scale;
    Vec3f growth;
    u8 tint[4];
    f32 radius;
    f32 rate;
    f32 age;
} SfxWake;

typedef struct {
    SfxFrame *frame;
    Vec3f *vel;
    u8 *colA;
    void *colB;
    f32 halfSize;
    f32 c;
    f32 a;
    f32 b;
    f32 invLife;
    f32 scale;
    f32 k;
    u16 objId;
} SfxWakeParams;

typedef struct {
    u32 f00;
    SfxWake *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;

typedef struct {
    void *view;
} DrawMsgArgs;

extern s32 func_80003b60(void);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern void func_8001853c(Quat *, Quat *, Quat *);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern ModelInst *func_8004eb9c(char *);
extern void func_8004edac(ModelInst *, u8 *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, SfxFrame *, f32);
extern void func_80050dc0(ModelInst *, void *, u32, s32);
extern void func_80051484(void *, SfxFrame *, Vec3f *);
extern void func_8006b4c8(u16, Vec3f *, Vec3f *, f32, f32, void *);

extern u16 D_8012a144[1];

s32 func_8006b714(GameObj *obj, u16 msg, void *data) {
    SfxWake *wake = obj->data;

    switch (msg) {
    case 1: {
        SfxWakeParams *p = (SfxWakeParams *)data;
        Vec3f right;
        Vec3f at;
        Quat q, q1, q2;
        f32 off;

        wake->inst = func_8004eb9c("wake");
        func_80050dc0(wake->inst, NULL, 0x09010000, 0);
        wake->inst2 = func_8004eb9c("wake");
        func_80050dc0(wake->inst2, NULL, 0x09010000, 0);

        wake->left = *p->frame;
        func_80013f98(&right, &wake->left.up, &wake->left.fwd);
        off = ((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / p->halfSize);
        at.x = wake->left.pos.x + right.x * off;
        at.y = wake->left.pos.y + right.y * off;
        at.z = wake->left.pos.z + right.z * off;
        func_8006b4c8(p->objId, &at, p->vel, p->scale, p->k, p->colB);

        wake->fwd = wake->left.fwd;
        wake->up = wake->left.up;

        wake->left.pos.x -= right.x * p->halfSize;
        wake->left.pos.y -= right.y * p->halfSize;
        wake->left.pos.z -= right.z * p->halfSize;

        func_800184c0(&q, &right, 5.0f);
        func_800184c0(&q1, &wake->left.fwd, p->b);
        func_8001853c(&q, &q1, &q2);
        q1 = q2;
        func_800184c0(&q2, &wake->left.up, p->a);
        func_8001853c(&q1, &q2, &q);
        func_8001721c(&q, &wake->left.fwd, &wake->left.fwd);
        func_8001721c(&q, &wake->left.up, &wake->left.up);

        wake->right = *p->frame;
        wake->right.pos.x += right.x * p->halfSize;
        wake->right.pos.y += right.y * p->halfSize;
        wake->right.pos.z += right.z * p->halfSize;

        func_800184c0(&q, &right, 5.0f);
        func_800184c0(&q1, &wake->right.fwd, -p->b);
        func_8001853c(&q, &q1, &q2);
        q1 = q2;
        func_800184c0(&q2, &wake->right.up, -p->a);
        func_8001853c(&q1, &q2, &q);
        func_8001721c(&q, &wake->right.fwd, &wake->right.fwd);
        func_8001721c(&q, &wake->right.up, &wake->right.up);

        wake->tint[0] = p->colA[0];
        wake->tint[1] = p->colA[1];
        wake->tint[2] = p->colA[2];
        wake->tint[3] = 0xFF;
        func_8004edac(wake->inst, wake->tint);
        func_8004edac(wake->inst2, wake->tint);

        wake->radius = wake->inst->def->sphereScale;
        wake->scale.x = 0.2f;
        wake->scale.y = 0.2f;
        wake->scale.z = p->c * 0.2f;
        wake->growth.x = 0.2f;
        wake->growth.y = 0.2f;
        wake->growth.z = p->c * 0.4f;
        wake->age = 0.0f;
        wake->rate = p->invLife;
        func_80035a54(D_8012a144[0], obj);
        break;
    }
    case 2:
        func_8004f000(wake->inst);
        func_8004f000(wake->inst2);
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;

        wake->age += dt * wake->rate;
        if (wake->age < 1.0f) {
            wake->tint[3] = (u8)(255.0f - wake->age * 255.0f);
            func_8004edac(wake->inst, wake->tint);
            func_8004edac(wake->inst2, wake->tint);
            wake->scale.x += wake->growth.x * dt * wake->rate;
            wake->scale.y += wake->growth.y * dt * wake->rate;
            wake->scale.z += wake->growth.z * dt * wake->rate;
            wake->left.pos.y += dt * 0.2f;
            wake->right.pos.y += dt * 0.2f;
            break;
        }
        func_80036144(obj->id);
        return 1;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;

        func_80051484(&wake->inst->local, &wake->left, &wake->scale);
        func_8004f4f0(args->view, wake->inst, &wake->left, wake->radius);
        func_80051484(&wake->inst2->local, &wake->right, &wake->scale);
        func_8004f4f0(args->view, wake->inst2, &wake->right, wake->radius);
        return 1;
    }
    default:
        break;
    }
    return 1;
}
