#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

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
    u16 f_0x76;
    u32 meshFlags;
    u16 flags;
    u16 f_0x7e;
} SfxEmitterParams;

extern u8 D_8012a440[];
extern u8 *D_801217d4;

extern void func_80038f5c(SfxEmitterParams *, void *, s32);
extern u16 func_8003908c(SfxEmitterParams *);
extern void func_8003915c(u16, u16, Vec3 *, f32);

u16 func_80063f90(u16 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4) {
    SfxEmitterParams p;
    Vec3 offset;
    u16 id;
    f32 zero;

    func_80038f5c(&p, arg1, 0);
    p.frames = D_8012a440;
    p.numFrames = 11;
    p.pad6e = 0x1E00;
    p.numColors = 16;
    p.colors = D_801217d4 + 0x40;
    p.flags |= 0x18;

    if (arg2 < 0.0f) {
        arg2 = -arg2;
        p.numFrames = 20;
        p.pad6e = 0;
        p.colors = NULL;
        p.numColors = 0;
        p.flags &= ~0x10;
    }

    p.sizeStart = (u16)(arg4 * 0.125f * 256.0f);
    p.sizeEnd = (u16)(arg4 / 6.0f * 256.0f);
    p.spreadDir = 0;
    p.spreadSide = 0;
    p.rate = arg3;
    p.life = arg2;
    p.unk58 = 1.0f;
    zero = 0.0f;
    p.vel.z = zero;
    p.vel.x = zero;
    p.vel.y = zero;
    p.spawnRadius = zero;
    p.drag = 0.8f;
    p.meshFlags |= 0x09000000;

    id = func_8003908c(&p);
    if (arg0 != 0xFFFF) {
        offset.x = zero;
        offset.z = zero;
        offset.y = zero;
        func_8003915c(id, arg0, &offset, zero);
    }
    return id;
}
