/* @rodata_f32 0x4f000000=D_800321d8 */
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
#include "f5_fpu_intrinsics.h"

typedef struct { u16 cur, next, next2; } Iter_800551ac;
typedef struct { u16 f0, f2, f4, dmg; s32 f8; } DmgMsg_800551ac;
typedef struct { f32 x, y, z; } Vec3_800551ac;
typedef struct { u8 pad[0xC]; void *inst; } Obj_800551ac;
typedef struct {
    u8 pad0[0x90];
    Vec3_800551ac pos;
    u8 pad9C[0x34];
    f32 radius;
    u16 padD4;
    u16 damage;
} Bomb_800551ac;
extern s32 func_80035cac(u16, u32, void *);
extern u16 func_800362c4(Iter_800551ac *);
extern u16 func_80036ff8(u16, Iter_800551ac *);
extern Obj_800551ac *func_8003750c(u16);
extern void func_8005f6bc(void *, Vec3_800551ac *);
extern u16 D_8012a14c;
void func_800551ac(Bomb_800551ac *arg0, u16 arg1) {
    Iter_800551ac it;
    DmgMsg_800551ac msg;
    Vec3_800551ac delta;
    u16 id;
    msg.f0 = 0xFFFF;
    msg.f2 = 0xFFFF;
    msg.f4 = 9;
    msg.f8 = 0;
    id = func_80036ff8(D_8012a14c, &it);
    while (id != 0xFFFF) {
        if (id != arg1) {
            void *inst = func_8003750c(id)->inst;
            if (inst != NULL) {
                f32 r, d2;
                func_8005f6bc(inst, &delta);
                delta.x -= arg0->pos.x;
                delta.y -= arg0->pos.y;
                delta.z -= arg0->pos.z;
                r = arg0->radius;
                d2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
                if (d2 <= r * r) {
                    msg.dmg = (u32)((f32)arg0->damage * sqrtf((r - sqrtf(d2)) / r));
                    func_80035cac(id, 5, &msg);
                }
            }
        }
        id = func_800362c4(&it);
    }
}
