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
} Vec3;

typedef struct {
    u8 pad[0x1C];
    u8 local[0x40];
} ModelNode;

typedef struct {
    u8 pad[0x4C];
    u32 flags;
    Vec3 pivot;
    Vec3 scale;
    f32 rot[4];
    Vec3 offset;
} CsNodeInfo;

extern void func_80017e0c(void *);
extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017e80(void *, f32, f32, f32);
extern void func_80018014(void *, f32);
extern void func_80018768(void *, void *);

void ovl2_func_8009fc28(ModelNode *nodeA, ModelNode *nodeB, CsNodeInfo *infoA, CsNodeInfo *infoB, f32 angle) {
    u16 i;

    if (!nodeA || !nodeB) {
        return;
    }
    for (i = 0; i < 2; i++) {
        void *m = (i == 0 ? nodeA : nodeB)->local;
        CsNodeInfo *info = (i == 0 ? infoA : infoB);
        f32 a;

        func_80017e0c(m);
        if (info->flags & 1) {
            func_80017e4c(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
        }
        if (info->flags & 2) {
            func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
        }
        if (info->flags & 4) {
            func_80018768(m, info->rot);
        }
        a = (i == 0 ? angle : -angle);
        func_80018014(m, a);
        if ((info->flags & 9) == 9) {
            func_80017e4c(m, info->offset.x + info->pivot.x, info->offset.y + info->pivot.y, info->offset.z + info->pivot.z);
        } else if ((info->flags & 9) == 8) {
            func_80017e4c(m, info->offset.x, info->offset.y, info->offset.z);
        } else if (info->flags & 1) {
            func_80017e4c(m, info->pivot.x, info->pivot.y, info->pivot.z);
        }
    }
}
