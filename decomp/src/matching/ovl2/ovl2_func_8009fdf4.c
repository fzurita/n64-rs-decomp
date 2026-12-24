/* @rodata_f32 0xbdcccccd=ovl2_D_80096d0c 0xbecccccd=ovl2_D_80096d10 */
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
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad0[0x88];
    u8 world[0x30];
    u16 emitters;
    u8 pad1[0x82];
} CsSlot;

typedef struct {
    u8 pad[0x4A];
    u16 numObjects;
} CsScript;

extern void func_80013e38(void *, Vec3 *, Vec3 *);
extern void func_80036498(u16);
extern u16 func_800375e8(u16);
extern void func_8003921c(u16, Vec3 *);
extern CsSlot *ovl2_D_800a28e0;

void ovl2_func_8009fdf4(CsScript *script) {
    u32 i;

    for (i = 0; i < script->numObjects; i++) {
        u16 list = ovl2_D_800a28e0[i].emitters;
        if (list != 0xFFFF) {
            u16 emitter = func_800375e8(list);
            if (emitter != 0xFFFF) {
                Vec3 local;
                Vec3 world;
                local.x = 0.0f;
                local.y = -0.1f;
                local.z = -0.4f;
                func_80013e38(ovl2_D_800a28e0[i].world, &local, &world);
                func_8003921c(emitter, &world);
            } else {
                func_80036498(list);
                ovl2_D_800a28e0[i].emitters = 0xFFFF;
            }
        }
    }
}
