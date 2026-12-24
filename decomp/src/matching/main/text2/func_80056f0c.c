typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 x, y, z, w;
} Quat;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjBody;

typedef struct {
    u32 pad0;
    ObjBody body;
    u8 pad34[0x10];
    u16 ownerId;
    u8 pad46[0x12];
    f32 damage;
    u8 pad5C[0x67];
    u8 passTarget;
} MissileVars;

typedef struct {
    s8 tag[5];
} Tag5;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    f32 w;
    f32 h;
    s32 f20;
    void *self;
    u16 f28;
    u8 f2A;
    u8 pad2B;
    u16 out[32];
} PickQuery;

typedef struct {
    u16 msg;
    u16 target;
    f32 steerInterval;
    f32 maxActiveTime;
    f32 maxSpeed;
    f32 turnRate;
    u8 mode;
    u8 pad15[11];
} MissileModifyMsg;

extern void c_memcpy(void *, void *, s32);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern void func_8001853c(Quat *, Quat *, Quat *);
extern void func_80035cac(u16, s32, void *);
extern u16 func_80055c10(s32, u16, ObjBody *, void *, s32, f32, f32);
extern s32 func_800e3088(PickQuery *);

extern Tag5 D_800323c0;
extern s32 D_80092e34;

static inline s32 Missile_PickTarget(ObjBody *body, s32 count, f32 w, f32 h, u16 *targets) {
    Tag5 tag;
    PickQuery q;
    s32 n;

    tag = D_800323c0;
    q.pos.x = body->pos.x;
    q.pos.y = body->pos.y;
    q.pos.z = body->pos.z;
    q.fwd = body->fwd;
    q.w = w;
    q.h = h;
    q.f20 = 0;
    q.f28 = 0xFFFF;
    q.self = &tag;
    q.f2A = 1;
    n = func_800e3088(&q);
    if (n > 0) {
        s32 i = 0;
        while (n < count) {
            q.out[n++] = q.out[i++];
        }
    }
    c_memcpy(targets, q.out, count * 2);
    return n;
}

s32 func_80056f0c(MissileVars *arg0) {
    u16 targets[7];

    if (arg0->passTarget == 0 || Missile_PickTarget(&arg0->body, 7, 35.0f, 35.0f, targets) == 0) {
        arg0->passTarget = 0;
    }

    {
        MissileModifyMsg msg;
        Quat tilt;
        Quat spin;
        Quat rot;
        Vec3f axis;
        ObjBody launch;
        s32 i;

        msg.steerInterval = 0.0f;
        msg.mode = 1;
        msg.maxActiveTime = 15.0f;
        msg.maxSpeed = 10.0f;
        msg.turnRate = 7.5f;
        launch.pos = arg0->body.pos;

        for (i = 0; i < 7; i++) {
            u16 id;

            if (i == 0) {
                launch.fwd = arg0->body.fwd;
                launch.up = arg0->body.up;
                launch.vel = launch.fwd;
                func_80013f98(&axis, &arg0->body.up, &arg0->body.fwd);
                func_800184c0(&tilt, &axis, 6.25f);
            } else {
                func_800184c0(&spin, &arg0->body.fwd, (f32)i * 60.0f);
                func_8001853c(&spin, &tilt, &rot);
                func_8001721c(&rot, &arg0->body.fwd, &launch.fwd);
                func_8001721c(&rot, &arg0->body.up, &launch.up);
                launch.vel = launch.fwd;
            }
            id = func_80055c10(10, arg0->ownerId, &launch, &D_80092e34, 0, arg0->damage, 1.0f);
            if (arg0->passTarget != 0) {
                msg.msg = 0;
                msg.target = targets[i];
                func_80035cac(id, 10, &msg);
            }
            msg.msg = 5;
            func_80035cac(id, 10, &msg);
        }
    }
    return 1;
}
