/* @rodata_f32 0xc0400000=ovl0_D_80099294 0x3f800000=ovl0_D_80099298 0x3dcccccd=ovl0_D_8009929c 0x3f4ccccd=ovl0_D_800992a0 0x40800000=ovl0_D_800992a4 0xbdcccccd=ovl0_D_800992a8 0x3e99999a=ovl0_D_800992ac 0xbf19999a=ovl0_D_800992b0 0x3f19999a=ovl0_D_800992b4 */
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
} Vec3_800d4098;

typedef struct {
    u8 pad0[0x10];
    Vec3_800d4098 unk10;
    u8 pad1C[0x1C];
    f32 unk38;
    s16 unk3C;
    s16 unk3E;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    u8 pad4C[8];
    f32 unk54;
    f32 unk58;
    u8 pad5C[8];
    s32 unk64;
    s32 unk68;
    s8 unk6C;
    s8 unk6D;
    u8 pad6E[2];
    s16 unk70;
    s16 unk72;
    u8 pad74[4];
    s32 unk78;
    u16 unk7C;
    u16 pad7E;
} Emitter_800d4098;

typedef struct {
    u8 pad0[0x198];
    u16 unk198;
} Ai_800d4098;

typedef struct {
    u8 pad0[0x38];
    Ai_800d4098 *unk38;
} Obj_800d4098;

extern s32 func_80038f5c(void *, void *, s32);
extern u16 func_8003908c(void *);
extern void func_8003915c(u16, u16, void *, f32);
extern s32 D_801217d4;
extern s32 D_801217d8;

void ovl0_func_800d4098(Obj_800d4098 *arg0) {
    Emitter_800d4098 em;
    Vec3_800d4098 pos;
    f32 one = 1.0f;
    f32 z = 0.0f;
    u16 id;

    func_80038f5c(&em, arg0, 0);
    em.unk6C = 2;
    em.unk6D = 16;
    em.unk70 = 128;
    em.unk72 = 1024;
    em.unk64 = D_801217d8 + 0x18;
    em.unk10.y = -3.0f;
    em.unk3C = 0;
    em.unk3E = 0;
    em.unk68 = D_801217d4;
    em.unk7C |= 2;
    em.unk58 = one;
    em.unk10.z = z;
    em.unk10.x = z;
    em.unk40 = 4.0f;
    em.unk38 = 0.1f;
    em.unk54 = 0.8f;
    em.unk48 = one;
    em.unk78 |= 0x09000000;

    id = func_8003908c(&em);
    pos.x = z;
    pos.z = z;
    pos.y = -0.1f;
    func_8003915c(id, arg0->unk38->unk198, &pos, 0.3f);

    id = func_8003908c(&em);
    pos.x = z;
    pos.y = -0.1f;
    pos.z = -0.6f;
    func_8003915c(id, arg0->unk38->unk198, &pos, 0.3f);

    id = func_8003908c(&em);
    pos.x = z;
    pos.y = -0.1f;
    pos.z = 0.6f;
    func_8003915c(id, arg0->unk38->unk198, &pos, 0.3f);
}
