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
    void *ptr;
    s32 unk4;
    s32 unk8;
} TableC;

typedef struct SubMesh {
    struct SubMesh *next;
    u8 *unk4;
    u8 *unk8;
    u32 count;
} SubMesh;

typedef struct Mesh {
    struct Mesh *next;
    u8 *unk4;
    s32 unk8;
    u32 flags;
    u8 pad10[0x10];
    SubMesh *sub;
    u8 *unk24;
    u8 *unk28;
} Mesh;

void func_80050054(Mesh *arg0, s32 arg1, s32 arg2, u16 *arg3, TableC *arg4) {
    while (arg0 != NULL) {
        s32 off = arg2;
        if (arg4->ptr != NULL) {
            TableC *t = arg4;
            while (t->ptr != NULL) {
                if (arg0 == t->ptr) {
                    off = arg1;
                    break;
                }
                t++;
            }
        }
        ((u32 *)arg0)[-1] -= (u32)arg0 - arg1;
        arg0->flags |= 0x100008;
        if (arg0->next != NULL) {
            arg0->next = (Mesh *)((u8 *)arg0->next + arg1);
        }
        if (arg0->unk4 != NULL) {
            arg0->unk4 += arg1;
        }
        if (arg0->sub != NULL) {
            SubMesh *sm;
            arg0->sub = (SubMesh *)((u8 *)arg0->sub + off);
            for (sm = arg0->sub; sm != NULL; sm = sm->next) {
                if (sm->next != NULL) {
                    sm->next = (SubMesh *)((u8 *)sm->next + off);
                }
                if (sm->unk4 != NULL) {
                    sm->unk4 += off;
                }
                if (sm->unk8 != NULL && arg3 != NULL) {
                    u8 *p;
                    u32 i;
                    sm->unk8 += off;
                    p = sm->unk8;
                    for (i = 0; i < sm->count; i++) {
                        u32 stride = (*(u32 *)(p + 4) & 0x3F000000) >> 22;
                        *(u32 *)(p + 8) = arg3[*(u16 *)(p + 8)] << 16;
                        p += stride;
                    }
                }
            }
        }
        if (arg0->unk24 != NULL) {
            arg0->unk24 += off;
        }
        if (arg0->unk28 != NULL) {
            arg0->unk28 += off;
        }
        arg0 = arg0->next;
    }
}
