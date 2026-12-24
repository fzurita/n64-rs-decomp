/* @rodata_f32 0x3eaaaaab=ovl1_D_800994d0 0x3f000000=ovl1_D_800994d4 0x40060abe=ovl1_D_800994e0 0x3f800000=ovl1_D_800994e4 0x40490fdb=ovl1_D_800994e8,ovl1_D_800994fc 0x43340000=ovl1_D_800994ec 0x43000000=ovl1_D_800994f0 0x430c0000=ovl1_D_800994f4 0x41a00000=ovl1_D_800994f8 0x3ebd70a4=ovl1_D_80099500 0x44000000=ovl1_D_80099504,ovl1_D_80099514 0x44200000=ovl1_D_80099508,ovl1_D_80099518 0x43800000=ovl1_D_8009950c 0x43200000=ovl1_D_80099510 */
/* @rodata_f64 0x41f0000000000000=ovl1_D_800994d8 */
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

typedef struct Layer {
    u8 pad00[0x18];
    f32 x;
    f32 y;
    u8 pad20[0x04];
    f32 sx;
    f32 sy;
} Layer;

typedef struct SaveCard {
    void *bd;
    s16 x;
    s16 y;
    f32 scale;
    u8 pad0C[0x3C];
} SaveCard;

extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
extern Layer *ovl1_func_800a4e38(void *);
extern f32 ovl1_D_800c0958;
extern SaveCard ovl1_D_800c0970[3];

void ovl1_func_800afb64(f32 arg0) {
    u32 i;
    SaveCard *c;

    if (ovl1_D_800c0958 > 0.0f) {
        arg0 -= 0.33333334f;
    }
    for (i = 0; i < 3; i++) {
        Layer *l;
        f32 ang;

        c = &ovl1_D_800c0970[i];
        l = ovl1_func_800a4e38(c->bd);
        ang = 2.0f * (arg0 + 0.5f) * 3.1415927f;
        c->x = (s16)((func_8002b2e0(ang + ((f32)i * 2.0944057f)) * 180.0f) - 128.0f);
        c->y = (s16)((func_80025000(ang + ((f32)i * 2.0944057f)) * 140.0f) - 20.0f);
        c->scale = ((func_80025000((2.0f * arg0 * 3.1415927f) + ((f32)i * 2.0944057f)) * 0.37f) + 1.0f) - 0.37f;
        l->x = (f32)c->x + (((1.0f - ((c->scale * 512.0f) / 640.0f)) * 0.5f) * 256.0f);
        l->y = (f32)c->y + (((1.0f - c->scale) * 0.5f) * 160.0f);
        l->sx = (c->scale * 512.0f) / 640.0f;
        l->sy = c->scale;
    }
}
