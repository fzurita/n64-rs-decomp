/* @rodata_f32 0x3f4ccccd=ovl2_D_80096a70 0x43700000=ovl2_D_80096a74 0xc2800000=ovl2_D_80096a78 0x40a00000=ovl2_D_80096a7c 0x40800000=ovl2_D_80096a80 0x3f800000=ovl2_D_80096a84,ovl2_D_80096ac8 0x3fab851f=ovl2_D_80096a88 0x437f0000=ovl2_D_80096acc,ovl2_D_80096ad4,ovl2_D_80096adc,ovl2_D_80096ae8,ovl2_D_80096af4 0x4f000000=ovl2_D_80096ad0,ovl2_D_80096ad8,ovl2_D_80096ae0,ovl2_D_80096aec,ovl2_D_80096af8 0x3fd9999a=ovl2_D_80096ae4,ovl2_D_80096af0,ovl2_D_80096afc 0x41f00000=ovl2_D_80096b00 0x3f8ccccd=ovl2_D_80096b04 0x40490fdb=ovl2_D_80096b08 0x43340000=ovl2_D_80096b0c 0x42480000=ovl2_D_80096b10 0x3f99999a=ovl2_D_80096b14 0x3fa66666=ovl2_D_80096b18 0x41200000=ovl2_D_80096b1c */
/* @rodata_f64 0x41f0000000000000=ovl2_D_80096a90,ovl2_D_80096ab0 0x4065400000000000=ovl2_D_80096a98 0x403e000000000000=ovl2_D_80096aa0,ovl2_D_80096ac0 0x3ff0000000000000=ovl2_D_80096aa8 0x4078600000000000=ovl2_D_80096ab8 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    u8 pad0[0x14];
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer;

typedef struct {
    u8 pad0[0x54];
    u8 *simpleInst;
    u8 pad58[0x30];
    u8 world[0x30];
    u8 padB8[0x84];
} CsSlot;

extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
extern void func_8004edac(void *, u8 *);
extern void func_800590cc(void *, FontLayer *, s32);
extern void ovl2_func_8009ebd8(void *, void *, f32 *, f32);
extern FontLayer *ovl2_func_800a0644(void *);

extern f32 ovl2_D_800a06a0[][3];
extern u16 ovl2_D_800a1992;
extern u16 ovl2_D_800a1996;
extern void *ovl2_D_800a1ae0;
extern void *ovl2_D_800a1af0;
extern u8 ovl2_D_800a1afd;
extern u8 ovl2_D_800a1afe;
extern f32 ovl2_D_800a1b0c;
extern f32 ovl2_D_800a1b10;
extern u8 ovl2_D_800a1b14[4];
extern CsSlot *ovl2_D_800a28e0;

void ovl2_func_8009e670(u32 a) {
    FontLayer *l;
    f32 f;

    l = ovl2_func_800a0644(ovl2_D_800a1af0);
    l->scaleX = ((f32)ovl2_D_800a1992 * 0.8f) / 240.0f;
    l->scaleY = ((f32)ovl2_D_800a1996 * 1.0f) / 240.0f;
    l->x = l->scaleX * -64.0f + 4.0f;
    l->y = l->scaleY * -64.0f + 5.0f;
    l->flags |= 0x02400003;
    func_800590cc(ovl2_D_800a1ae0, l, a < (ovl2_D_800a1afe ? 0xC8U : 0x1A4U));

    l->rgba[0] = 0xFF;
    l->rgba[1] = 0xFF;
    l->rgba[2] = 0xFF;
    ovl2_D_800a1b14[0] = 0xFF;
    ovl2_D_800a1b14[1] = 0xFF;
    ovl2_D_800a1b14[2] = 0xFF;
    f = 1.0f;
    ovl2_D_800a1b10 = 1.34f;
    if (a >= 0xAA && a <= 0xC8) {
        f = 1.0 - ((f64)(f32)a - 170.0) / 30.0;
    }
    if (a >= 0x186 && a <= 0x1A4) {
        f = ((f64)(f32)a - 390.0) / 30.0;
    }
    ovl2_D_800a1b14[3] = (u8)((1.0f - f) * 255.0f);
    l->rgba[3] = ovl2_D_800a1afe ? (u8)(f * 255.0f) : 0xFF;
    if (ovl2_D_800a1afe != 0) {
        if ((a >= 0xAA && a <= 0xC8) || (a >= 0x186 && a <= 0x1A4)) {
            ovl2_D_800a1b14[0] = (u8)(ovl2_D_800a06a0[ovl2_D_800a1afe - 1][0] * 255.0f / 1.7f);
            ovl2_D_800a1b14[1] = (u8)(ovl2_D_800a06a0[ovl2_D_800a1afe - 1][1] * 255.0f / 1.7f);
            ovl2_D_800a1b14[2] = (u8)(ovl2_D_800a06a0[ovl2_D_800a1afe - 1][2] * 255.0f / 1.7f);
            func_8004edac(ovl2_D_800a28e0[27].simpleInst, ovl2_D_800a1b14);
        }
        if (a >= 0xAB && a <= 0x1A3) {
            f32 pt[3];
            pt[0] = func_80025000((ovl2_D_800a1b0c * 30.0f * 1.1f * 3.1415927f) / 180.0f) * 50.0f;
            pt[1] = func_8002b2e0((ovl2_D_800a1b0c * 30.0f * 1.2f * 3.1415927f) / 180.0f) * 50.0f;
            pt[2] = func_8002b2e0((ovl2_D_800a1b0c * 30.0f * 1.3f * 3.1415927f) / 180.0f) * 10.0f;
            ovl2_func_8009ebd8(ovl2_D_800a28e0[27].simpleInst + 0x58, ovl2_D_800a28e0[27].world, pt, 0.9f);
        }
    }
    ovl2_D_800a1afd = a < 0x1A4U;
}
