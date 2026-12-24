typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u16 type;
    u8 pad2[0xE];
    Vec3f pos;
} TriggerDef;

typedef struct {
    u16 prev;
    u16 next;
    u16 kind;
    u16 pad6;
    TriggerDef *def;
} NodeC;

typedef struct {
    u32 pad0;
    f32 originX;
    f32 originZ;
    u8 padC[8];
    s32 width;
    s32 height;
    u16 *cells;
} GridState;

extern s32 func_8003f13c(Vec3f *, Vec3f *);
extern u16 func_80059dd4(TriggerDef *);
extern s32 func_8005a248(TriggerDef *);

extern u8 D_80121709;
extern u16 D_80127b90;
extern NodeC *D_80127b9c;
extern TriggerDef **D_801281a0;
extern s32 D_801281a4;
extern GridState D_801281a8;

void func_8003e6f8(Vec3f *arg0) {
    f32 gx;
    f32 gz;
    f32 r = 10.0f;
    s32 minX;
    s32 maxX;
    s32 maxZ;
    s32 x;
    s32 z;
    s32 i;

    gx = (arg0->x - D_801281a8.originX) * 0.25f;
    gz = (arg0->z - D_801281a8.originZ) * 0.25f;

    minX = (s32)(gx - r);
    if (minX < 0) {
        minX = 0;
    } else if (minX >= D_801281a8.width) {
        minX = D_801281a8.width - 1;
    }

    z = (s32)(gz - r);
    if (z < 0) {
        z = 0;
    } else if (z >= D_801281a8.height) {
        z = D_801281a8.height - 1;
    }

    maxX = (s32)(gx + r);
    if (maxX < 0) {
        maxX = 0;
    } else if (maxX >= D_801281a8.width) {
        maxX = D_801281a8.width - 1;
    }

    maxZ = (s32)(gz + r);
    if (maxZ < 0) {
        maxZ = 0;
    } else if (maxZ >= D_801281a8.height) {
        maxZ = D_801281a8.height - 1;
    }

    for (; z < maxZ; z++) {
        s32 cell;
        x = minX;
        cell = x + z * D_801281a8.width;
        for (; x < maxX; x++, cell++) {
            u16 idx = D_801281a8.cells[(u16)cell];
            while (idx != 0xFFFF) {
                TriggerDef *def = D_80127b9c[idx].def;
                s32 type = def->type;
                u8 fire;

                if (D_80121709 == 0) {
                    fire = 0;
                    if (D_80127b9c[idx].kind == 3 && func_8003f13c(arg0, &def->pos) != 0) {
                        fire = func_8005a248(D_80127b9c[idx].def) != 0;
                    }
                } else {
                    fire = 0;
                    if (D_80127b9c[idx].kind == 3) {
                        fire = func_8003f13c(arg0, &def->pos) != 0;
                    }
                }

                if (fire) {
                    u16 next = D_80127b9c[idx].next;
                    u16 prev = D_80127b9c[idx].prev;

                    if (next != 0xFFFF) {
                        D_80127b9c[next].prev = prev;
                    }
                    if (prev != 0xFFFF) {
                        D_80127b9c[prev].next = next;
                    } else {
                        D_801281a8.cells[(u16)cell] = next;
                    }

                    if (type != 0xFFFF) {
                        func_80059dd4(D_80127b9c[idx].def);
                    }

                    D_80127b9c[idx].next = D_80127b90;
                    if (D_80127b90 != 0xFFFF) {
                        D_80127b9c[D_80127b90].prev = idx;
                    }
                    D_80127b90 = idx;
                    D_80127b9c[idx].prev = 0xFFFF;
                    idx = next;
                } else {
                    idx = D_80127b9c[idx].next;
                }
            }
        }
    }

    for (i = 0; i < D_801281a4; i++) {
        if (D_801281a0[i] != NULL && func_8005a248(D_801281a0[i]) != 0) {
            func_80059dd4(D_801281a0[i]);
            D_801281a0[i] = NULL;
        }
    }
}
