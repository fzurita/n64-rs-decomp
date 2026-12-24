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
extern u8 *D_801217d4;
extern s32 D_80121740;
extern s32 D_8012b460;
extern u16 func_8003908c(SfxEmitterParams *);
extern void func_800390d8(u16, void *);
extern void func_8003915c(u16, u16, void *, f32);

u16 func_8006b4c8(u16 parent, Vec3 *pos, void *offset, f32 size, f32 rate, void *colors) {
    SfxEmitterParams p;
    f32 s0 = size * 0.5f;
    f32 s1 = size * 3.0f * 0.5f;
    u16 id;

    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -rate;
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
    p.rate = 10.0f;
    p.f_0x44 = 0;
    p.f_0x48 = 0;
    p.life = 0.5f;
    p.f_0x50 = 0;
    p.drag = 0.05f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0;
    p.frames = D_801217d8 + 0x1C;
    p.numFrames = 1;
    if (colors == NULL) {
        if (D_80121740 == 4) {
            p.colors = D_801217d4 + 0xC0;
        } else {
            p.colors = D_801217d4 + 0x80;
        }
        p.numColors = 0x10;
    } else {
        p.colors = colors;
        p.numColors = 0x10;
    }
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = 5;
    p.meshFlags = 0x09000000;
    p.flags = 3;
    id = func_8003908c(&p);
    func_800390d8(id, &D_8012b460);
    func_8003915c(id, parent, offset, 0.0f);
    return id;
}
