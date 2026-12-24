/* @rodata_f32 0x3b800000=D_8000063c 0x43800000=D_80000640 0x3c800000=D_80000644 */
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

typedef struct SortEntry {
    struct SortEntry *next;
    void *item;
} SortEntry;

typedef struct PrimItem {
    struct PrimItem *next;
    u32 pad04;
    s16 x;
    s16 y;
    s16 z;
    u16 pad0E;
    u16 flags;
    u16 matIdx;
} PrimItem;

typedef struct {
    u8 pad00[0x20];
    PrimItem *head;
} ObjArg;

typedef struct {
    f32 m[3][3];
    f32 tx, ty, tz;
} Mat34;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot;

typedef struct {
    SortEntry **heads;
    u8 *stamps;
} TexBuckets;

typedef struct {
    SortEntry *heads[0x400];
    u8 stamps[0x400];
} DepthBuckets;

extern SortEntry *func_8000be18(void);
extern TexBuckets D_80100498;
extern DepthBuckets D_801004a0;
extern MatSlot *D_8010c034;
extern u8 D_8010c044;

void func_8000e0a0(ObjArg *arg0, Mat34 *arg1, u8 *arg2, u8 *arg3, u8 *arg4, u8 *arg5, u16 *arg6, u16 *arg7) {
    SortEntry *pool = func_8000be18();
    PrimItem *item;

    *arg2 = 0;
    *arg3 = 0;
    *arg4 = 0;
    *arg5 = 0;
    *arg6 = 0xFFFF;
    *arg7 = 0;

    item = arg0->head;
    while (item != NULL) {
        u16 flags = item->flags;
        s32 idx;
        SortEntry *e;
        SortEntry **headPtr;
        if (flags & 0x100) {
            Vec3 pos;
            s32 z;

            if ((flags & 3) != 0) {
                *arg5 = 1;
            } else {
                *arg4 = 1;
            }
            pos.x = (f32)item->x * 0.00390625f;
            pos.y = (f32)item->y * 0.00390625f;
            pos.z = (f32)item->z * 0.00390625f;
            z = (s32)(arg1->m[2][0] * pos.x + arg1->m[2][1] * pos.y + arg1->m[2][2] * pos.z + arg1->tz);
            idx = (s32)(((f32)z * 256.0f) * 0.015625f);
            idx = (idx < 0) ? 0 : ((idx >= 0x200) ? 0x1FF : idx);
            if (idx < *arg6) {
                *arg6 = idx;
            }
            if (idx > *arg7) {
                *arg7 = idx;
            }
            e = pool++;
            e->item = item;
            if (D_801004a0.stamps[idx] == D_8010c044) {
                e->next = D_801004a0.heads[idx];
            } else {
                e->next = NULL;
                D_801004a0.stamps[idx] = D_8010c044;
            }
            headPtr = &D_801004a0.heads[idx];
        } else {
            MatSlot *mat;

            if ((flags & 3) != 0) {
                *arg3 = 1;
            } else {
                *arg2 = 1;
            }
            idx = item->matIdx;
            mat = (MatSlot *)((idx * 4) + (u32)D_8010c034);
            if (mat->flags & 1) {
                idx = (mat->texIdx + 1) * 2;
            } else {
                idx = 0;
            }
            e = pool++;
            e->item = item;
            if (D_80100498.stamps[idx] == D_8010c044) {
                e->next = D_80100498.heads[idx];
            } else {
                e->next = NULL;
                D_80100498.stamps[idx] = D_8010c044;
            }
            headPtr = (SortEntry **)((idx * 4) + (u32)D_80100498.heads);
        }
        *headPtr = e;
        item = item->next;
    }
}
