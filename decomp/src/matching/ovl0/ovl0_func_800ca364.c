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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[0x10];
    Vec3f vel;
    u8 pad1C[0x38 - 0x1C];
    f32 f38;
    s16 f3C;
    s16 f3E;
    f32 f40;
    u8 pad44[8];
    f32 f4C;
    u8 pad50[4];
    f32 f54;
    f32 f58;
    u8 pad5C[8];
    s32 f64;
    s32 f68;
    s8 f6C;
    s8 f6D;
    u8 pad6E[2];
    s16 f70;
    s16 f72;
    s16 f74;
    u8 pad76[2];
    u32 f78;
    u16 f7C;
    u8 pad7E[2];
} ParticleCfg;

typedef struct {
    u8 pad0[0x198];
    u16 id;
} AiObj;

typedef struct {
    u8 pad0[0x38];
    AiObj *ai;
} WingmanObj;

extern void func_80038f5c(ParticleCfg *, WingmanObj *, s32);
extern u16 func_8003908c(ParticleCfg *);
extern void func_8003915c(u16, u16, Vec3f *, f32);

extern s32 D_801217d4;
extern s32 D_801217d8;

void ovl0_func_800ca364(WingmanObj *arg0) {
    ParticleCfg cfg;
    Vec3f off;
    u16 id;

    func_80038f5c(&cfg, arg0, 0);
    cfg.f64 = D_801217d8 + 0x18;
    cfg.f6C = 2;
    cfg.f6D = 0x10;
    cfg.f70 = 0x55;
    cfg.f72 = 0x100;
    cfg.f58 = 1.0f;
    cfg.f3C = 5;
    cfg.f3E = 5;
    cfg.f74 = 0x50;
    cfg.f68 = D_801217d4;
    cfg.f7C |= 2;
    cfg.vel.z = -1.0f;
    cfg.vel.x = -1.0f;
    cfg.vel.y = -0.4f;
    cfg.f54 = 0.8f;
    cfg.f78 |= 0x09000000;
    cfg.f40 = 20.0f;
    cfg.f4C = 1.2f;
    cfg.f38 = 0.1f;
    id = func_8003908c(&cfg);
    off.x = 0.0f;
    off.z = -0.2f;
    off.y = 0.05f;
    func_8003915c(id, arg0->ai->id, &off, 0.0f);

    func_80038f5c(&cfg, arg0, 0);
    cfg.f6C = 6;
    cfg.f6D = 0x10;
    cfg.f70 = 4;
    cfg.f72 = 4;
    cfg.vel.z = -1.0f;
    cfg.vel.x = -1.0f;
    cfg.vel.y = -0.4f;
    cfg.f3C = 5;
    cfg.f3E = 5;
    cfg.f54 = 0.8f;
    cfg.f40 = 20.0f;
    cfg.f4C = 1.2f;
    cfg.f74 = 0x50;
    cfg.f58 = 1.0f;
    cfg.f64 = D_801217d8 + 0xC;
    cfg.f68 = D_801217d4;
    cfg.f7C = (cfg.f7C | 2) & ~1;
    cfg.f38 = 0.1f;
    id = func_8003908c(&cfg);
    off.x = 0.0f;
    off.z = -0.2f;
    off.y = 0.05f;
    func_8003915c(id, arg0->ai->id, &off, 0.0f);

    func_80038f5c(&cfg, arg0, 0);
    cfg.f6C = 6;
    cfg.f6D = 0x10;
    cfg.f70 = 8;
    cfg.f72 = 0x15;
    cfg.vel.z = 0.0f;
    cfg.vel.x = 0.0f;
    cfg.f3C = 5;
    cfg.f3E = 5;
    cfg.f54 = 0.0f;
    cfg.f40 = 20.0f;
    cfg.f58 = 1.0f;
    cfg.f74 = 0x14;
    cfg.f64 = D_801217d8;
    cfg.f68 = D_801217d4;
    cfg.f7C = (cfg.f7C | 2) & ~1;
    cfg.vel.y = 0.5f;
    cfg.f4C = 0.5f;
    cfg.f38 = 0.1f;
    id = func_8003908c(&cfg);
    off.x = 0.0f;
    off.z = -0.2f;
    off.y = 0.05f;
    func_8003915c(id, arg0->ai->id, &off, 0.0f);
}
