/* @rodata_f32 0x3d088889=D_80034614 0x3ecccccd=D_80034618 0x40c00000=D_8003461c 0x43100000=D_80034620 0x42700000=D_80034624 0x40400000=D_80034628 0xc1c00000=D_8003462c 0x43200000=D_80034630 0x42a00000=D_80034634 0xc20c0000=D_80034638 0x42800000=D_8003463c,D_800346a8 0x422aaaab=D_80034640 0x40a00000=D_80034658,D_80034694 0xc0000000=D_8003465c 0x3f800000=D_80034660,D_8003469c 0x40000000=D_80034664 0x41200000=D_80034668 0x3fe66666=D_8003466c 0x3f4ccccd=D_80034670,D_800346a0 0x4f000000=D_80034674,D_80034688,D_8003468c,D_800346c0,D_800346c8,D_800346cc 0x43800000=D_80034680,D_80034684,D_800346bc,D_800346c4 0x3dcccccd=D_80034690 0xbfe66666=D_80034698 0x42200000=D_800346a4 0x3c800000=D_800346ac 0x3f333333=D_800346b8 */
/* @rodata_f64 0x3fe0000000000000=D_80034648 0x3fe6666660000000=D_80034650 0x3fd3333340000000=D_80034678 0x3fe3333340000000=D_800346b0 */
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
} Vec3;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 right;
} ObjFrame;

typedef struct {
    Vec3 pos;
    Vec3 accel;
    f32 radiusSq;
    f32 strength;
    u8 isPoint;
    u8 pad[3];
} ParticleForce;

typedef struct {
    u8 pad_0[0x30];
    void *inst;
    u8 pad_34[0x1F4];
    ParticleForce smokeForce[4];
    f32 smokeTimer;
} DevVars;

typedef struct {
    f32 radius;
    Vec3 pos;
    Vec3 vel;
    f32 speedVar;
    Vec3 dir;
    Vec3 side;
    f32 spawnRadius;
    u16 spreadDir;
    u16 spreadSide;
    f32 rate;
    f32 rateVar;
    f32 rateDecay;
    f32 life;
    f32 lifeVar;
    f32 drag;
    f32 unk58;
    f32 unk5C;
    void *childHandler;
    void *frames;
    void *colors;
    u8 numFrames;
    u8 numColors;
    u8 pad_6E[2];
    u16 sizeStart;
    u16 sizeEnd;
    u16 maxParticles;
    u16 pad_76;
    u32 meshFlags;
    u16 flags;
    u16 pad_7E;
} EmitterParams;

extern s16 func_80003b60(void);
extern u16 func_8003908c(EmitterParams *);
extern void func_800390d8(u16, ParticleForce *);
extern s32 func_8004fbc4(void *, u8 *, s32, ObjFrame *, void *, s32);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern f32 func_80073054(void);
extern f64 fabs(f64);
extern void *D_801217d4;
extern u8 *D_801217d8;
extern s32 D_80128c28;

void func_80073360(DevVars *arg0) {
    ObjFrame vent;
    Vec3 pos;
    u8 name[6];
    EmitterParams p;
    f32 sizeStart;
    f32 sizeEnd;
    u16 em;

    arg0->smokeTimer -= 0.033333335f;
    if (arg0->smokeTimer <= 0.0f) {
        arg0->smokeTimer = 0.4f;
        name[0] = 'v';
        name[1] = 'a';
        name[2] = 'c';
        name[3] = 'u';
        name[4] = (func_80003b60() % 7) + '0';
        if (name[4] == '3' || name[4] == '6') {
            name[4] = '0';
        }
        name[5] = '\0';
        func_8004fbc4(arg0->inst, name, 0, &vent, NULL, 0);
        pos.x = vent.pos.x + vent.fwd.x * 6.0f;
        pos.z = vent.pos.z + vent.fwd.z * 6.0f;
        pos.y = func_8005c7e0(pos.x, pos.z, &D_80128c28, NULL);

        arg0->smokeForce[0].pos = vent.pos;
        arg0->smokeForce[0].accel.x = 0.0f;
        arg0->smokeForce[0].accel.y = 0.0f;
        arg0->smokeForce[0].accel.z = 0.0f;
        arg0->smokeForce[0].radiusSq = 144.0f;
        arg0->smokeForce[0].strength = 60.0f;
        arg0->smokeForce[0].isPoint = 1;

        arg0->smokeForce[1].pos.x = vent.pos.x + vent.fwd.x * 3.0f;
        arg0->smokeForce[1].pos.y = vent.pos.y + vent.fwd.y * 3.0f;
        arg0->smokeForce[1].pos.z = vent.pos.z + vent.fwd.z * 3.0f;
        arg0->smokeForce[1].accel.x = 0.0f;
        arg0->smokeForce[1].accel.y = 0.0f;
        arg0->smokeForce[1].accel.z = 0.0f;
        arg0->smokeForce[1].radiusSq = 60.0f;
        arg0->smokeForce[1].strength = -24.0f;
        arg0->smokeForce[1].isPoint = 1;

        arg0->smokeForce[2].pos = vent.pos;
        arg0->smokeForce[2].accel.x = 0.0f;
        arg0->smokeForce[2].accel.y = 0.0f;
        arg0->smokeForce[2].accel.z = 0.0f;
        arg0->smokeForce[2].radiusSq = 160.0f;
        arg0->smokeForce[2].strength = 80.0f;
        arg0->smokeForce[2].isPoint = 1;

        arg0->smokeForce[3].pos.x = vent.pos.x + vent.fwd.x * 3.0f;
        arg0->smokeForce[3].pos.y = vent.pos.y + vent.fwd.y * 3.0f;
        arg0->smokeForce[3].pos.z = vent.pos.z + vent.fwd.z * 3.0f;
        arg0->smokeForce[3].accel.x = 0.0f;
        arg0->smokeForce[3].accel.y = 0.0f;
        arg0->smokeForce[3].accel.z = 0.0f;
        arg0->smokeForce[3].radiusSq = 60.0f;
        arg0->smokeForce[3].strength = -35.0f;
        arg0->smokeForce[3].isPoint = 1;

        sizeStart = (f32)((fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 42.666668f) + 0.5) * 0.7f);
        sizeEnd = (f32)((fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 42.666668f) + 0.5) * 0.3f);
        p.radius = 5.0f;
        p.pos = pos;
        p.vel.x = 0.0f;
        p.vel.y = -2.0f;
        p.vel.z = 0.0f;
        p.speedVar = 0.0f;
        p.dir.x = 0.0f;
        p.dir.y = 0.0f;
        p.dir.z = 1.0f;
        p.side.x = 1.0f;
        p.side.y = 0.0f;
        p.side.z = 0.0f;
        p.spawnRadius = 2.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.rate = 10.0f;
        p.rateVar = 0.0f;
        p.rateDecay = 0.0f;
        p.life = 1.8f;
        p.lifeVar = 0.0f;
        p.drag = 0.8f;
        p.unk58 = 1.0f;
        p.unk5C = 0.0f;
        p.frames = D_801217d8 + 0x1C;
        p.numFrames = 1;
        p.colors = D_801217d4;
        p.numColors = 16;
        p.sizeStart = (u16)(u32)(sizeStart * 256.0f);
        p.sizeEnd = (u16)(u32)(sizeEnd * 256.0f);
        p.maxParticles = (u16)(u32)p.rate;
        p.meshFlags = 0x09000000;
        p.flags = 0x41;
        p.childHandler = (void *)&func_80073054;
        em = func_8003908c(&p);
        func_800390d8(em, &arg0->smokeForce[0]);
        func_800390d8(em, &arg0->smokeForce[1]);

        sizeStart = (f32)(fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f) + 0.6f) * 0.7f;
        sizeEnd = 0.1f;
        p.radius = 5.0f;
        p.pos = pos;
        p.vel.x = 0.0f;
        p.vel.y = -1.8f;
        p.vel.z = 0.0f;
        p.speedVar = 0.0f;
        p.dir.x = 0.0f;
        p.dir.y = 0.0f;
        p.dir.z = 1.0f;
        p.side.x = 1.0f;
        p.side.y = 0.0f;
        p.side.z = 0.0f;
        p.spawnRadius = 0.8f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.rate = 40.0f;
        p.rateVar = 0.0f;
        p.rateDecay = 0.0f;
        p.life = 1.0f;
        p.lifeVar = 0.0f;
        p.drag = 0.8f;
        p.unk58 = 1.0f;
        p.unk5C = 0.0f;
        p.frames = D_801217d8 + 0x1C;
        p.numFrames = 1;
        p.colors = D_801217d4;
        p.numColors = 16;
        p.sizeStart = (u16)(u32)(sizeStart * 256.0f);
        p.sizeEnd = (u16)(u32)(sizeEnd * 256.0f);
        p.maxParticles = (u16)(u32)p.rate;
        p.meshFlags = 0x09000000;
        p.flags = 1;
        em = func_8003908c(&p);
        func_800390d8(em, &arg0->smokeForce[2]);
        func_800390d8(em, &arg0->smokeForce[3]);
    }
}
