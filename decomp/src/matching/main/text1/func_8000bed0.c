/* @rodata_f32 0x3b800000=D_80000628 0x43800000=D_8000062c 0x3c800000=D_80000630 */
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

typedef struct Node10 {
    struct Node10 *next;
} Node10;

typedef struct Group20 {
    struct Group20 *next;
    u32 f04;
    void *prims;
    u32 count;
} Group20;

typedef struct {
    u8 pad00[0xC];
    u32 flags;
    Node10 *list10;
    u8 pad14[0xC];
    Group20 *groups;
    void *verts;
} MeshObj;

typedef struct {
    f32 m[3][3];
    f32 tx, ty, tz;
} Mat34;

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    s16 x, y, z, pad;
} Vec3s;

typedef struct {
    u32 flags;
    union {
        u16 off;
        u8 f04;
    } u;
    u16 pad06;
    u16 matIdx;
} Prim;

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

extern void func_8000b4c8(Node10 *, s32);
extern SortEntry *func_8000be18(void);
extern TexBuckets D_80100498;
extern DepthBuckets D_801004a0;
extern s32 D_80105ef0[32];
extern MatSlot *D_8010c034;
extern u8 D_8010c044;

void func_8000bed0(MeshObj *obj, Mat34 *mat, s32 arg2, u8 *arg3, u8 *arg4) {
    s32 i;
    Node10 *n;
    SortEntry *pool;
    Group20 *g;

    for (i = 31; i >= 0; i--) {
        D_80105ef0[i] = 0;
    }
    for (n = obj->list10; n != NULL; n = n->next) {
        func_8000b4c8(n, arg2);
    }

    pool = func_8000be18();
    *arg3 = 0;
    *arg4 = 0;

    for (g = obj->groups; g != NULL; g = g->next) {
        Prim *p = g->prims;
        u32 j;
        for (j = 0; j < g->count; j++) {
            if (!(p->flags & 0x100)) {
                SortEntry *e;
                if (p->flags & 2) {
                    u16 vIdx;
                    s32 z;
                    *arg4 = 1;
                    vIdx = *(u16 *)((p->u.off & 0xFC) + (u32)p);
                    if (obj->flags & 1) {
                        Vec3f *v = (Vec3f *)((vIdx * 0xC) + (u32)obj->verts);
                        z = (s32)(mat->m[2][0] * v->x + mat->m[2][1] * v->y + mat->m[2][2] * v->z + mat->tz);
                    } else {
                        f32 pos[3];
                        pos[0] = (f32)((Vec3s *)((vIdx * 8) + (u32)obj->verts))->x * 0.00390625f;
                        pos[1] = (f32)((Vec3s *)((vIdx * 8) + (u32)obj->verts))->y * 0.00390625f;
                        pos[2] = (f32)((Vec3s *)((vIdx * 8) + (u32)obj->verts))->z * 0.00390625f;
                        z = (s32)(mat->m[2][0] * pos[0] + mat->m[2][1] * pos[1] + mat->m[2][2] * pos[2] + mat->tz);
                    }
                    i = (s32)(((f32)z * 256.0f) * 0.015625f);
                    i = (i < 0) ? 0 : ((i >= 0x200) ? 0x1FF : i);
                    if ((p->flags & 0x10) || (p->flags & 0x60) == 0x60) {
                        i |= 0x200;
                    }
                    e = pool++;
                    e->item = p;
                    if (D_801004a0.stamps[i] == D_8010c044) {
                        e->next = D_801004a0.heads[i];
                    } else {
                        e->next = NULL;
                        D_801004a0.stamps[i] = D_8010c044;
                    }
                    D_801004a0.heads[i] = e;
                } else {
                    MatSlot *ms;
                    *arg3 = 1;
                    i = p->matIdx;
                    ms = (MatSlot *)((i * 4) + (u32)D_8010c034);
                    if ((ms->flags & 1) && (p->flags & 4)) {
                        i = (ms->texIdx + 1) * 2;
                    } else {
                        i = 0;
                    }
                    if ((p->flags & 0x10) || (p->flags & 0x60) == 0x60) {
                        i |= 1;
                    }
                    e = pool++;
                    e->item = p;
                    if (D_80100498.stamps[i] == D_8010c044) {
                        e->next = D_80100498.heads[i];
                    } else {
                        e->next = NULL;
                        D_80100498.stamps[i] = D_8010c044;
                    }
                    D_80100498.heads[i] = e;
                }
            }
            p = (Prim *)((u8 *)p + (p->u.f04 & 0x3F) * 4);
        }
    }
}
