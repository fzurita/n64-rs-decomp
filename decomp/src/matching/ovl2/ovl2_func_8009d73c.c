/* @rodata_f32 0x3f800000=ovl2_D_80096890,ovl2_D_800968b4,ovl2_D_800968cc,ovl2_D_800968f0,ovl2_D_80096900,ovl2_D_80096910,ovl2_D_80096920,ovl2_D_80096938 0x3f733333=ovl2_D_800968b8,ovl2_D_800968d4 0x41a00000=ovl2_D_800968bc,ovl2_D_800968d8 0x40200000=ovl2_D_800968c0,ovl2_D_800968dc 0x3c23d70a=ovl2_D_800968c4,ovl2_D_800968e0 0x3dcccccd=ovl2_D_800968c8 0x40600000=ovl2_D_800968d0 0x3f4ccccd=ovl2_D_800968f4,ovl2_D_80096904,ovl2_D_80096914,ovl2_D_80096928 0x3fe00000=ovl2_D_800968f8,ovl2_D_80096908 0x41000000=ovl2_D_800968fc,ovl2_D_8009690c,ovl2_D_8009692c 0x40100000=ovl2_D_80096918 0x40a00000=ovl2_D_8009691c 0x3fc00000=ovl2_D_80096924 0x40400000=ovl2_D_8009693c 0xbe800000=ovl2_D_80096940 0x3f99999a=ovl2_D_80096944 0x42a00000=ovl2_D_80096948 0x3ca3d70a=ovl2_D_8009694c 0x3e800000=ovl2_D_80096950 */
/* @rodata_f64 0x3fc999999999999a=ovl2_D_800968e8,ovl2_D_80096930 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad0[0x88];
    u8 world[0x30];
    u16 emitters;
    u8 padBA[0x82];
} CsSlot;

typedef struct {
    u8 pad0[0x10];
    f32 vel[3];
    u32 pad1C;
    f32 dir[3];
    f32 side[3];
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    u32 pad44;
    f32 rateDecay;
    f32 life;
    u32 pad50;
    f32 drag;
    f32 unk58;
    u8 pad5C[8];
    void *frames;
    void *colors;
    s8 numFrames;
    s8 numColors;
    s16 pad6e;
    s16 sizeStart;
    s16 sizeEnd;
    s16 maxParticles;
    u16 pad76;
    u32 meshFlags;
    u16 flags;
    u16 pad7E;
} ParticleEmitterParams;

typedef struct {
    u8 pad0[0xC];
    f32 accel[3];
    u8 pad18[8];
    u8 isPoint;
    u8 pad21[3];
} SparkForce;

extern s16 func_80003b60(void);
extern u16 func_80037558(u16, u16);
extern void func_80038f5c(ParticleEmitterParams *, f32 *, s32);
extern u16 func_8003908c(ParticleEmitterParams *);
extern void func_800390d8(u16, SparkForce *);
extern void func_80051578(f32 *, void *);
extern void ovl2_func_8009ff10(u8);

extern CsSlot *ovl2_D_800a28e0;
extern void *ovl2_D_800a2ac0[3];
extern SparkForce ovl2_D_800a2ad0;
extern u32 *D_801217d4;
extern u16 *D_801217d8;
extern u16 D_8012a440[];

void ovl2_func_8009d73c(u8 id, u8 kind, Vec3 *pos, Vec3 *out) {
    f32 frame[12];
    ParticleEmitterParams p;

    if (pos != NULL && out != NULL) {
        frame[0] = pos->x;
        frame[1] = pos->y;
        frame[2] = pos->z;
        frame[3] = out->x;
        frame[4] = out->y;
        frame[5] = out->z;
        frame[6] = 0.0f;
        frame[7] = 1.0f;
        frame[8] = 0.0f;
        frame[9] = 0.0f;
        frame[10] = 0.0f;
        frame[11] = 0.0f;
    } else {
        func_80051578(frame, ovl2_D_800a28e0[id].world);
    }
    func_80038f5c(&p, frame, 0);
    switch (kind) {
    case 0:
        p.frames = D_801217d8 + 0xC;
        p.numFrames = 2;
        p.colors = D_801217d4;
        p.numColors = 0x10;
        p.sizeStart = 0xC;
        p.sizeEnd = 0x55;
        p.unk58 = 1.0f;
        p.flags |= 8;
        p.spreadDir = 0xF;
        p.spreadSide = 0xF;
        p.spawnRadius = 0.01f;
        p.drag = 0.95f;
        p.rate = 20.0f;
        p.rateDecay = 2.5f;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[1] -= 0.1f;
        break;
    case 1:
        p.frames = D_801217d8 + 0xC;
        p.numFrames = 2;
        p.colors = D_801217d4;
        p.numColors = 0x10;
        p.sizeStart = 0xC;
        p.sizeEnd = 0x55;
        p.unk58 = 1.0f;
        p.flags |= 8;
        p.spreadDir = 0xF;
        p.spreadSide = 0xF;
        p.spawnRadius = 0.01f;
        p.drag = 0.95f;
        p.rate = 20.0f;
        p.rateDecay = 2.5f;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[1] -= 0.2;
        p.vel[0] *= 3.5f;
        p.vel[1] *= 3.5f;
        p.vel[2] *= 3.5f;
        break;
    case 2:
        p.frames = D_8012a440;
        p.numFrames = 0xB;
        p.pad6e = 0x1E00;
        p.colors = D_801217d4 + 0x10;
        p.numColors = 0x10;
        p.flags |= 0x18;
        p.sizeStart = 0x40;
        p.sizeEnd = 0x55;
        p.unk58 = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 8.0f;
        p.life = 1.0f;
        p.maxParticles = 0x64;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[0] *= 1.75f;
        p.vel[1] *= 1.75f;
        p.vel[2] *= 1.75f;
        break;
    case 4:
        p.frames = D_8012a440;
        p.numFrames = 0xB;
        p.pad6e = 0x1E00;
        p.colors = D_801217d4 + 0x10;
        p.numColors = 0x10;
        p.flags |= 0x18;
        p.sizeStart = 0x2C0;
        p.sizeEnd = 0xB00;
        p.unk58 = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 8.0f;
        p.life = 1.0f;
        p.maxParticles = 0x64;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[0] *= 1.75f;
        p.vel[1] *= 1.75f;
        p.vel[2] *= 1.75f;
        break;
    case 5:
        p.frames = D_8012a440;
        p.numFrames = 0xB;
        p.pad6e = 0x1E00;
        p.colors = D_801217d4 + 0x10;
        p.numColors = 0x10;
        p.flags |= 0x18;
        p.sizeStart = 0x230;
        p.sizeEnd = 0x8C0;
        p.unk58 = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 5.0f;
        p.life = 1.0f;
        p.maxParticles = 0x96;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[0] *= 2.25f;
        p.vel[1] *= 2.25f;
        p.vel[2] *= 2.25f;
        break;
    case 3:
        p.frames = D_8012a440;
        p.numFrames = 0x14;
        p.pad6e = 0;
        p.colors = NULL;
        p.numColors = 0;
        p.flags |= 8;
        p.sizeStart = 0x40;
        p.sizeEnd = 0x55;
        p.unk58 = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 8.0f;
        p.life = 1.0f;
        p.maxParticles = 0x64;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[1] -= 0.2;
        p.vel[0] *= 1.5f;
        p.vel[1] *= 1.5f;
        p.vel[2] *= 1.5f;
        break;
    case 6: {
        p.frames = D_801217d8 + 0x10;
        p.numFrames = 1;
        p.pad6e = 0;
        p.colors = ovl2_D_800a2ac0[(s16)(func_80003b60() % 3)];
        p.numColors = 0x20;
        p.flags |= 8;
        p.sizeStart = 0x1E;
        p.sizeEnd = 1;
        p.unk58 = 1.0f;
        p.drag = 0.0f;
        p.meshFlags |= 0x09000000;
        p.rate = 80.0f;
        p.life = 3.0f;
        p.maxParticles = 0x1E;
        p.vel[0] = 0.0f;
        p.vel[1] = -0.25f;
        p.vel[2] = 0.0f;
        p.dir[0] = 1.2f;
        p.dir[1] = 0.0f;
        p.dir[2] = 0.0f;
        p.side[0] = 0.0f;
        p.side[1] = 0.0f;
        p.side[2] = 1.2f;
        p.spreadDir = 0x1C;
        p.spreadSide = 0x1C;
        p.spawnRadius = 0.02f;
        ovl2_D_800a2ad0.accel[0] = 0.0f;
        ovl2_D_800a2ad0.accel[1] = 0.25f;
        ovl2_D_800a2ad0.accel[2] = 0.0f;
        ovl2_D_800a2ad0.isPoint = 0;
        func_800390d8(func_8003908c(&p), &ovl2_D_800a2ad0);
        return;
    }
    }

    if (pos == NULL) {
        if (ovl2_D_800a28e0[id].emitters != 0xFFFF) {
            ovl2_func_8009ff10(id);
        }
        ovl2_D_800a28e0[id].emitters = func_80037558(0xFFFF, func_8003908c(&p));
    } else {
        func_8003908c(&p);
    }
}
