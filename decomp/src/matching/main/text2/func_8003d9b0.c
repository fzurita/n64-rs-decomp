/* @rodata_f32 0x3e800000=D_80031710,D_80031714 */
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
} Vec3f;

typedef struct {
    u16 prev;
    u16 next;
    s16 unk4;
    s16 cell;
    s32 obj;
} NodeC;

typedef struct {
    s32 unk0;
    f32 originX;
    f32 originZ;
    u8 padC[8];
    s32 width;
    s32 height;
    u16 *cells;
} GridState;

extern u16 D_80127b90;
extern NodeC *D_80127b9c;
extern GridState D_801281a8;

void func_8003d9b0(s32 arg0, Vec3f *arg1) {
    s32 gx = (s32)((arg1->x - D_801281a8.originX) * 0.25f);
    s32 gz;
    s32 cell;
    u16 id;

    if (gx < 0) {
        gx = 0;
    } else if (gx >= D_801281a8.width) {
        gx = D_801281a8.width - 1;
    }
    gz = (s32)((arg1->z - D_801281a8.originZ) * 0.25f);
    if (gz < 0) {
        gz = 0;
    } else if (gz >= D_801281a8.height) {
        gz = D_801281a8.height - 1;
    }
    id = D_80127b90;
    cell = gx + gz * D_801281a8.width;
    if (id != 0xFFFF) {
        NodeC *node = &D_80127b9c[id];
        D_80127b90 = node->next;
        if (D_80127b90 != 0xFFFF) {
            D_80127b9c[D_80127b90].prev = 0xFFFF;
        }
        node->next = D_801281a8.cells[cell];
        if (node->next != 0xFFFF) {
            D_80127b9c[node->next].prev = id;
        }
        node->prev = 0xFFFF;
        node->cell = cell;
        node->unk4 = 3;
        node->obj = arg0;
        D_801281a8.cells[cell] = id;
    }
}
