/* @rodata_f32 0x3f8ccccd=ovl1_D_8009980c 0x3f666666=ovl1_D_80099810 */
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
    u8 pad0[0x18];
    f32 x;
    f32 y;
} FontLayer;

typedef struct {
    u8 pad0[8];
    void *text[8];
    u8 type[8];
    struct { s16 x; s16 y; } pos[8];
    u8 pad50[4];
    f32 scale[8];
    u8 pad74[0x20];
    u8 f94;
    u8 count;
    s16 baseY;
    u16 mask;
    u8 pad9A[2];
    s32 f9C;
    u8 padA0[0x10];
    f32 posX[8];
    f32 posY[8];
    u8 padF0[8];
} Menu;

extern void c_memcpy(void *, void *, s32);
extern void *func_8004d09c(s32);
extern void func_800779e4(s32, u16, s32);
extern f32 func_80077ca4(s32, u16, f32);
extern FontLayer *func_800799b0(s32, u16);
extern void *func_80079a70(s32, void *, u16, s16, s16);
extern Menu ovl1_D_800c0020;

Menu *ovl1_func_800b2c64(Menu *arg0) {
    u32 i;
    u32 m;

    c_memcpy(&ovl1_D_800c0020, arg0, 0xF8);
    arg0->text[0] = func_8004d09c(0xD0);
    arg0->text[1] = func_8004d09c(0xD2);
    arg0->text[2] = func_8004d09c(0xD3);
    arg0->type[1] = 0x10;
    arg0->type[2] = 0x11;
    arg0->pos[1].x = -0x34;
    arg0->pos[2].x = 0x34;
    arg0->pos[0].y = 0x25;
    arg0->pos[1].y = 0x2F;
    arg0->pos[2].y = 0xB;
    arg0->f94 = 2;
    arg0->type[0] = 0;
    arg0->pos[0].x = 0;
    arg0->mask = 7;
    arg0->scale[0] = 1.1f;
    arg0->scale[1] = 0.9f;
    arg0->scale[2] = 0.9f;
    m = 7;
    for (i = 0; i < arg0->count; i++) {
        if (m & (1 << i)) {
            FontLayer *l;
            func_80079a70(5, arg0->text[i], i, arg0->pos[i].x - 0x100, arg0->pos[i].y + (arg0->baseY + ((s32)(i * 0x24) - (arg0->count * 0x12))));
            func_80077ca4(5, i, arg0->scale[i]);
            func_800779e4(5, i, 0);
            l = func_800799b0(5, i);
            arg0->posX[i] = l->x;
            arg0->posY[i] = l->y;
        }
    }
    arg0->f9C = 0;
    return &ovl1_D_800c0020;
}
