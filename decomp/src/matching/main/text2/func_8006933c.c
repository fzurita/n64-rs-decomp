#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    void *f_0x00;
    Vec3 *pos;
    u32 pad_0x08;
    f32 f_0x0c;
    f32 f_0x10;
    u32 pad_0x14;
    f32 f_0x18;
    u16 id;
    u16 type;
    f32 f_0x20;
    f32 f_0x24;
    f32 f_0x28;
} WaterRingParams;

extern u8 D_80128c28[];
extern u8 D_8012a4f0[];
extern u8 D_8012a490[];
extern f32 D_8012b450;
extern f32 D_80121774;
extern s32 D_80121740;
extern f32 D_80127b78;
extern u8 D_8012b4e4;

extern s32 func_8005e338(f32, f32, void *);
extern void func_80058c7c(Vec3 *, f32, void *);
extern u16 func_800613c4(s32);
extern void func_80061160(f32, f32, f32, f32, s32);
extern s32 func_80003b60(void);
extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
extern void func_80068250(Vec3 *, u16, f32, f32, f32, f32);
extern void func_80069100(Vec3 *, f32, f32, f32);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern void func_800684a4(Vec3 *, f32, f32);
extern u16 func_800373bc(void *, void *, s32, s32);
extern void func_800679c4(void);

static inline void spawn_ring(Vec3 *pos, f32 r0, f32 r1, f32 life, f32 a, u16 id, u16 type) {
    WaterRingParams r;

    if (D_8012b4e4) {
        r.id = id;
        r.type = type;
        r.pos = pos;
        r.f_0x20 = r0;
        r.f_0x28 = r0;
        r.f_0x24 = a;
        r.f_0x00 = &r.f_0x20;
        r.f_0x18 = life;
        r.f_0x10 = 1.0f / life;
        r.f_0x0c = r1 - r0;
        func_800373bc(func_800679c4, &r, 1, 0xF);
    }
}

s32 func_8006933c(Vec3 *pos, Vec3 *vel, u16 objId) {
    s32 type;
    Vec3 p;

    type = func_8005e338(pos->x, pos->z, D_80128c28);
    if (type == 0) {
        func_80058c7c(pos, 0.5f, D_8012a4f0);
        if (objId != func_800613c4(0)) {
            return 0;
        }
        if (D_8012b450 + 0.1f < D_80121774) {
            D_8012b450 = D_80121774;
            func_80061160(pos->x, pos->z, 0.08f, 0.08f, 12);
        }
        type = (s16)func_80003b60() % 100;
        if (type < 2) {
            p.x = vel->x;
            p.y = -1.0f;
            p.z = vel->z;
            func_80066e84(pos, &p, 20.0f, 0.5f, 0.1f);
        } else if (type < 10) {
            func_80068250(pos, 0xFFFF, 1.2f, 0.25f, 0.8f, 0.5f);
        }
        if (D_80121740 == 0xD && pos->y >= 10.0f) {
            func_80069100(pos, 0.1f, 0.4f, 1.0f);
        }
        return 0;
    }

    if (type != 1) {
        return 0;
    }

    p.x = pos->x;
    p.z = pos->z;
    p.y = func_8005c7e0(p.x, p.z, D_80128c28, 0) - D_80127b78;
    if (D_80121740 != 0xD) {
        func_800684a4(&p, 0.1f, 0.4f);
        func_80058c7c(&p, 0.5f, D_8012a490);
        spawn_ring(&p, 0.05f, 0.4f, 0.3f, 0.3f, 0xFFFF, 1);
    } else if (objId == func_800613c4(0)) {
        func_80069100(pos, 0.1f, 0.4f, 1.0f);
    }
    return 1;
}
