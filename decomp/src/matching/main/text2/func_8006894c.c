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
typedef struct { f32 m[9]; Vec3 t; } Mat43;
typedef struct { u8 pad_0[0x28]; Mat43 view; } Viewport;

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

extern Viewport *D_801298ec;
extern u8 *D_801217d8;
extern u8 *D_801217d4;
extern s32 D_8012b4c0;
extern f32 func_800188a4(Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
extern u16 func_8003908c(SfxEmitterParams *);
extern void func_800390d8(u16, void *);

static inline u8 Sfx_IsVisible(Vec3 *pos, f32 *outDist) {
    Mat43 *v = &D_801298ec->view;
    Vec3 d;
    Vec3 fwd;
    d.x = pos->x - v->t.x;
    d.y = pos->y - v->t.y;
    d.z = pos->z - v->t.z;
    fwd.x = v->m[2];
    fwd.y = v->m[5];
    fwd.z = v->m[8];
    *outDist = func_800188a4(&d);
    if (*outDist > 0.0f && func_80018960(&fwd, &d) / *outDist > 0.173648f) {
        return 1;
    }
    return 0;
}

u16 func_8006894c(Vec3 *pos, f32 size, f32 life) {
    SfxEmitterParams p;
    f32 dist;
    s32 maxP;
    f32 s1, s2;
    u16 id;

    if (!Sfx_IsVisible(pos, &dist)) {
        return 0xFFFF;
    }
    maxP = 20;
    if (dist > 6.0f) {
        maxP = (s32)(120.0f / dist);
        if (maxP < 1) {
            maxP = 1;
        }
    }
    size = (dist / 4.5f) * size;
    s1 = size * 3.0f * 0.5f;
    s2 = size * 0.0005f;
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
    p.spreadDir = 360;
    p.spreadSide = 360;
    p.rate = 120.0f;
    p.f_0x44 = 0;
    p.f_0x48 = 0;
    p.life = 1.0f;
    p.f_0x50 = 0;
    p.drag = 0.0f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0;
    p.frames = D_801217d8 + 0x1E;
    p.numFrames = 1;
    p.colors = D_801217d4 + 0x100;
    p.numColors = 0x10;
    p.sizeStart = (u16)(s1 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s2 * 256.0f + 1.0f);
    p.maxParticles = (u16)maxP;
    p.meshFlags = 0x09000000;
    p.flags = 0x0B;
    id = func_8003908c(&p);
    func_800390d8(id, &D_8012b4c0);
    return id;
}
