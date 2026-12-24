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
    f32 f_0x44;
    f32 f_0x48;
    f32 life;
    f32 f_0x50;
    f32 drag;
    f32 unk58;
    f32 f_0x5c;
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

extern u16 D_8012a440[];
extern u16 func_8003908c(SfxEmitterParams *);
extern void func_8003915c(u16, u16, void *, f32);

u16 func_800686d8(Vec3 *pos, u16 parentObj, f32 size, f32 a, f32 rate, f32 count) {
    SfxEmitterParams p;
    f32 s0, s1;
    u16 id;

    if (parentObj == 0xFFFF) {
        return 0xFFFF;
    }
    s0 = a * 0.5f;
    s1 = a * 3.0f * 0.5f;
    if (rate == 0.0f) {
        rate = 1.0f;
    }
    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -0.0001f;
    p.vel.z = 0.0f;
    p.f_0x1c = 0.0f;
    p.dir.x = 0.0f;
    p.dir.y = 0.0f;
    p.dir.z = 1.0f;
    p.side.x = 1.0f;
    p.side.y = 0.0f;
    p.side.z = 0.0f;
    p.spawnRadius = size * 0.1f * 0.25f;
    p.spreadDir = 0;
    p.spreadSide = 0;
    p.rate = size * 4.0f;
    p.f_0x44 = 0.0f;
    p.f_0x48 = 0.0f;
    p.life = size / rate;
    p.f_0x50 = 0.0f;
    p.drag = 0.8f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0.0f;
    p.frames = D_8012a440;
    p.numFrames = 0x14;
    p.pad6e = 0x1400;
    p.colors = NULL;
    p.numColors = 0;
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = (u16)(p.rate * count);
    p.meshFlags = 0x09000000;
    p.flags = 0x1B;
    id = func_8003908c(&p);
    if (parentObj != 0xFFFF) {
        func_8003915c(id, parentObj, NULL, 0.0f);
    }
    return id;
}
