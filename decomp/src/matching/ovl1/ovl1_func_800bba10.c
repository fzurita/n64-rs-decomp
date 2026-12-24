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
    u8 pad28[8];
    struct { s16 x; s16 y; } pos[8];
    u8 pad50[4];
    f32 scale[8];
    u8 pad74[0x21];
    u8 count;
    s16 baseY;
    u8 pad98[0x18];
    f32 posX[8];
    f32 posY[8];
} Menu;

extern void func_800779e4(s32, u16, s32);
extern f32 func_80077ca4(s32, u16, f32);
extern FontLayer *func_800799b0(s32, u16);
extern void *func_80079a70(s32, void *, u16, s16, s16);

void ovl1_func_800bba10(Menu *arg0, u32 arg1, u8 arg2) {
    u32 i;

    for (i = 0; i < arg0->count; i++) {
        if (arg1 & (1 << i)) {
            FontLayer *l;
            func_80079a70(5, arg0->text[i], i, arg0->pos[i].x - 0x100, arg0->pos[i].y + (arg0->baseY + ((s32)(i * 0x24) - (arg0->count * 0x12))));
            func_80077ca4(5, i, arg0->scale[i]);
            if (arg2 == 1) {
                func_800779e4(5, i, 0);
            }
            l = func_800799b0(5, i);
            arg0->posX[i] = l->x;
            arg0->posY[i] = l->y;
        }
    }
}
