#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    Vec3 pos;
    u8 pad_0x0c[0x18];
    Vec3 vel;
    u8 pad_0x30[0x10];
    f32 f_0x40;
    f32 f_0x44;
    f32 f_0x48;
    u8 pad_0x4c[0xc8];
    u16 f_0x114[4];
    u8 pad_0x11c[0x96];
    s16 f_0x1b2;
    s16 f_0x1b4;
    u16 f_0x1b6[0x21];
    u8 f_0x1f8[0x30];
} Obj72ca4;

typedef struct {
    u16 f_0x00;
    u16 f_0x02;
    u16 f_0x04;
    u16 f_0x06;
    s32 f_0x08;
} Msg72ca4;

extern u8 D_80128c28[];
extern void c_memcpy(void *, void *, s32);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern void func_80036144(u16);
extern void func_80035cac(u16, s32, Msg72ca4 *);
extern void func_80072ab0(Obj72ca4 *);
extern void func_800864bc(s32, Obj72ca4 *, Vec3 *, f32, f32, s32, s32, s32, s32);

static inline void call_sfx(Obj72ca4 *obj, f32 vol, s32 flag) {
    func_800864bc(0, obj, &obj->vel, 25.0f, vol, 0, 0x74, 0x7F, 0x64);
    if (flag) {
        obj->f_0x1b2 = 4;
    }
    func_800864bc(0, obj, &obj->vel, 25.0f, vol, 0, 0x76, 0x7F, 0x64);
}

void func_80072ca4(Obj72ca4 *obj, f32 dt) {
    Msg72ca4 msg;
    f32 h;
    s32 i;

    c_memcpy(obj, obj->f_0x1f8, 0x30);
    obj->vel.y += dt * 0.7f;
    obj->pos.x += obj->vel.x * dt;
    obj->pos.y += obj->vel.y * dt;
    obj->pos.z += obj->vel.z * dt;

    h = func_8005c7e0(obj->pos.x, obj->pos.z, D_80128c28, 0);
    if (h <= obj->pos.y) {
        obj->pos.y = h;
        obj->f_0x1b2 = 3;
        obj->f_0x44 = obj->f_0x40;
        obj->f_0x48 = obj->f_0x40 * 0.9f;
        for (i = 0; i < 4; i++) {
            if (obj->f_0x114[i] != 0xFFFF) {
                func_80036144(obj->f_0x114[i]);
                obj->f_0x114[i] = 0xFFFF;
            }
        }
        msg.f_0x00 = 0xFFFF;
        msg.f_0x02 = 0xFFFF;
        msg.f_0x04 = 7;
        msg.f_0x06 = 0xFFFF;
        msg.f_0x08 = 0;
        for (i = 0; i < obj->f_0x1b4; i++) {
            if (obj->f_0x1b6[i] != 0xFFFF) {
                func_80035cac(obj->f_0x1b6[i], 5, &msg);
                obj->f_0x1b6[i] = 0xFFFF;
            }
        }
        func_80072ab0(obj);
        {
            f32 vol = 0.8f;
            call_sfx(obj, vol, 0);
        }
    }

    c_memcpy(obj->f_0x1f8, obj, 0x30);
}
