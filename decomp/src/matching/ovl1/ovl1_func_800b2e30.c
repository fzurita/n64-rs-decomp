/* @rodata_f32 0x3f19999a=ovl1_D_80099814 0x3f800000=ovl1_D_80099818 */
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
    u8 f28;
    u8 f29;
    u8 f2A;
    u8 f2B;
    u8 f2C;
    u8 pad2D[3];
    struct { s16 x; s16 y; } pos[8];
    u8 pad50[4];
    f32 scale[8];
    u8 pad74[0x20];
    u8 f94;
    u8 count;
    s16 baseY;
    u8 pad98[4];
    s32 f9C;
    u8 padA0[0x10];
    f32 posX[8];
    f32 posY[8];
} Menu;

extern void *func_8004d09c(s32);
extern f32 func_80077ca4(s32, u16, f32);
extern FontLayer *func_800799b0(s32, u16);
extern void *func_80079a70(s32, void *, u16, s16, s16);
extern u32 ovl1_func_800afa1c(Menu *);

void ovl1_func_800b2e30(Menu *arg0) {
    u32 i;

    arg0->text[4] = func_8004d09c(0xBD);
    ovl1_func_800afa1c(arg0);
    arg0->f28 = 3;
    arg0->f2C = 9;
    arg0->pos[2].x = -0x46;
    arg0->pos[3].x = 0x46;
    arg0->pos[2].y = 0xBB;
    arg0->pos[3].y = 0x97;
    arg0->f2A = 0;
    arg0->f2B = 0;
    arg0->pos[4].x = 0;
    arg0->pos[4].y = 0x9F;
    arg0->f94 = 0;
    arg0->scale[2] = 0.6f;
    arg0->scale[3] = 0.6f;
    arg0->scale[4] = 1.0f;
    for (i = 0; i < arg0->count; i++) {
        if ((u8)(1 << i) & 0x1F) {
            FontLayer *l;
            func_80079a70(5, arg0->text[i], i, arg0->pos[i].x - 0x100, arg0->pos[i].y + (arg0->baseY + ((s32)(i * 0x24) - (arg0->count * 0x12))));
            func_80077ca4(5, i, arg0->scale[i]);
            l = func_800799b0(5, i);
            arg0->posX[i] = l->x;
            arg0->posY[i] = l->y;
        }
    }
    arg0->f9C = 0;
}
