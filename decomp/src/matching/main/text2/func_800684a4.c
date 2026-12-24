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
    f32 radius;       // 0x00 (sp+0x10)
    Vec3 pos;         // 0x04 (sp+0x14)
    Vec3 vel;         // 0x10 (sp+0x20)
    f32 f_0x1c;       // 0x1c (sp+0x2c)
    Vec3 dir;         // 0x20 (sp+0x30)
    Vec3 side;        // 0x2c (sp+0x3c)
    f32 spawnRadius;  // 0x38 (sp+0x48)
    s16 spreadDir;    // 0x3c (sp+0x4c)
    s16 spreadSide;   // 0x3e (sp+0x4e)
    f32 rate;         // 0x40 (sp+0x50)
    s32 f_0x44;       // 0x44 (sp+0x54)
    s32 f_0x48;       // 0x48 (sp+0x58)
    f32 life;         // 0x4c (sp+0x5c)
    s32 f_0x50;       // 0x50 (sp+0x60)
    f32 drag;         // 0x54 (sp+0x64)
    f32 unk58;        // 0x58 (sp+0x68)
    s32 f_0x5c;       // 0x5c (sp+0x6c)
    s32 f_0x60;       // 0x60 (sp+0x70)
    void *frames;     // 0x64 (sp+0x74)
    void *colors;     // 0x68 (sp+0x78)
    u8 numFrames;     // 0x6c (sp+0x7c)
    u8 numColors;     // 0x6d (sp+0x7d)
    u16 pad6e;        // 0x6e (sp+0x7e)
    u16 sizeStart;    // 0x70 (sp+0x80)
    u16 sizeEnd;      // 0x72 (sp+0x82)
    u16 maxParticles; // 0x74 (sp+0x84)
    u16 pad76;        // 0x76 (sp+0x86)
    u32 meshFlags;    // 0x78 (sp+0x88)
    u16 flags;        // 0x7c (sp+0x8c)
    u16 pad7e;        // 0x7e (sp+0x8e)
} SfxEmitterParams;

extern u8 *D_801217d8;
extern u8 *D_801217d4;
extern s32 D_80121740;
extern s32 D_8012b460;
extern f32 func_8006c124(Vec3 *);
extern u16 func_8003908c(SfxEmitterParams *);
extern void func_800390d8(u16, void *);

u16 func_800684a4(Vec3 *pos, f32 size, f32 life) {
    SfxEmitterParams p;
    f32 s0, s1;
    u16 id;

    size = size * (func_8006c124(pos) / 4.5f);
    s0 = size * 0.5f;
    s1 = size * 3.0f * 0.5f;

    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -life;
    p.vel.z = 0.0f;
    p.f_0x1c = 0.0f;
    p.dir.x = 0.0f;
    p.dir.y = 0.0f;
    p.dir.z = 1.0f;
    p.side.x = 1.0f;
    p.side.y = 0.0f;
    p.side.z = 0.0f;
    p.spawnRadius = 0.025f;
    p.spreadDir = 30;
    p.spreadSide = 30;
    p.rate = 60.0f;
    p.f_0x44 = 0;
    p.f_0x48 = 0;
    p.life = 0.5f;
    p.f_0x50 = 0;
    p.drag = 0.05f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0;
    p.frames = D_801217d8 + 0x1C;
    p.numFrames = 1;
    if (D_80121740 == 4) { p.colors = D_801217d4 + 0xC0; } else { p.colors = D_801217d4 + 0x80; }
    p.numColors = 0x10;
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = 0x14;
    p.meshFlags = 0x09000000;
    p.flags = 3;
    id = func_8003908c(&p);
    func_800390d8(id, &D_8012b460);
    return id;
}
