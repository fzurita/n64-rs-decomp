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

typedef struct Trans {
    u8 pad00[0x4C];
    u32 flags;
    f32 px;
    f32 py;
    f32 pz;
    f32 sx;
    f32 sy;
    f32 sz;
    f32 rot[4];
    f32 ox;
    f32 oy;
    f32 oz;
} Trans;

extern void func_80017e0c(void *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017e80(void *, f32, f32, f32);
extern void func_80018014(void *, f32);
extern void func_80018768(void *, void *);

void ovl1_func_8009f89c(u8 *a, u8 *b, Trans *ta, Trans *tb, f32 roll) {
    u16 i;

    if (a == NULL || b == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        void *mtx = (i != 0) ? (b + 0x1C) : (a + 0x1C);
        Trans *t = (i == 0) ? ta : tb;

        func_80017e0c(mtx);
        if (t->flags & 1) {
            func_80017e4c(mtx, -t->px, -t->py, -t->pz);
        }
        if (t->flags & 2) {
            func_80017e80(mtx, t->sx, t->sy, t->sz);
        }
        if (t->flags & 4) {
            func_80018768(mtx, t->rot);
        }
        func_80018014(mtx, (i != 0) ? -roll : roll);
        if ((t->flags & 9) == 9) {
            func_80017e4c(mtx, t->ox + t->px, t->oy + t->py, t->oz + t->pz);
        } else if ((t->flags & 9) == 8) {
            func_80017e4c(mtx, t->ox, t->oy, t->oz);
        } else if (t->flags & 1) {
            func_80017e4c(mtx, t->px, t->py, t->pz);
        }
    }
}
