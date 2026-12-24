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
    f32 radius;
    Vec3 pos;
    Vec3 vel;
    f32 f_0x1c;
    Vec3 dir;
    Vec3 side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    s32 f_0x44;
    s32 f_0x48;
    f32 life;
    s32 f_0x50;
    f32 drag;
    f32 unk58;
    s32 f_0x5c;
    s32 f_0x60;
    void *frames;
    void *colors;
    u8 numFrames;
    u8 numColors;
    u16 pad6e;
    u16 sizeStart;
    u16 sizeEnd;
    u16 maxParticles;
    u16 pad76;
    u32 meshFlags;
    u16 flags;
    u16 pad7e;
} SfxEmitterParams;

extern u8 *D_801217d8;
extern s32 D_80128c28;
extern s32 D_8012a490;
extern s32 D_8012a4f0;
extern s32 func_8005e338(f32, f32, void *);
extern u16 func_8003908c(SfxEmitterParams *);

void func_800728e4(Vec3 *pos) {
    SfxEmitterParams p;
    f32 s0 = 10.0f;
    f32 s1 = 15.0f;
    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -3.0f;
    p.vel.z = 0.0f;
    p.f_0x1c = 0.0f;
    p.dir.x = 0.0f;
    p.dir.y = 0.0f;
    p.dir.z = 1.0f;
    p.side.x = 1.0f;
    p.side.y = 0.0f;
    p.side.z = 0.0f;
    p.spawnRadius = 0.1f;
    p.spreadDir = 0;
    p.spreadSide = 0;
    p.rate = 2.0f;
    p.f_0x44 = 0;
    p.f_0x48 = 0;
    p.life = 3.0f;
    p.f_0x50 = 0;
    p.drag = 0.8f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0;
    p.frames = D_801217d8 + 0x1C;
    p.numFrames = 1;
    p.colors = (func_8005e338(pos->x, pos->z, &D_80128c28) == 0) ? &D_8012a4f0 : &D_8012a490;
    p.numColors = 0x10;
    p.sizeStart = (u16)(256.0f * s0);
    p.sizeEnd = (u16)(256.0f * s1);
    p.maxParticles = 4;
    p.meshFlags = 0x09000000;
    p.flags = 1;
    func_8003908c(&p);
}
