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
    f32 m[12];
} Mtx3x4;

typedef struct Node4C {
    u8 pad0[8];
    struct Node4C *parent;
    u8 padC[0x10];
    Mtx3x4 mtx;
} Node4C;

typedef struct {
    void *hdr;
    u8 pad4[8];
    Node4C nodes[1];
} ModelObj;

extern void c_memcpy(void *, void *, s32);
extern void func_80013c14(void *, void *, void *);
extern void func_80013e38(void *, void *, void *);
extern void func_80013ef4(void *, void *, void *);
extern f32 func_800188d0(void *);

s32 func_8004fde0(ModelObj *arg0, u8 *arg1, s32 arg2, s32 *arg3, u8 *arg4, Mtx3x4 *arg5, s32 arg6) {
    Mtx3x4 tmp[2];
    u8 *p = *(u8 **)((u8 *)(arg0->hdr) + 0x30);
    s32 idx = 0;
    s32 i;

    if (arg1 == NULL) {
        idx = *arg3;
        while (idx > 0) {
            idx--;
            p = p + p[7] * 0x24 + 8;
        }
        goto found;
    }
    while (*p != 0) {
        for (i = 0; i < 6; i++) {
            if (p[i] != arg1[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == arg1[i] && p[i] == 0) {
            u8 *pt;
            Mtx3x4 *mat;
        found:
            if (arg2 < p[7]) {
                pt = p + arg2 * 0x24 + 8;
            } else {
                pt = p + (p[7] - 1) * 0x24 + 8;
            }
            if (arg5 != NULL && arg6 != 0) {
                mat = arg5;
            } else {
                Node4C *node = &arg0->nodes[p[6]];
                if (node->parent == NULL) {
                    if (arg5 != NULL) {
                        mat = arg5;
                        c_memcpy(mat, &node->mtx, 0x30);
                    } else {
                        mat = &node->mtx;
                    }
                } else {
                    Mtx3x4 *cur = &node->mtx;
                    node = node->parent;
                    do {
                        if (node->parent == NULL && arg5 != NULL) {
                            mat = arg5;
                        } else {
                            i++;
                            mat = &tmp[i & 1];
                        }
                        func_80013c14(&node->mtx, cur, mat);
                        node = node->parent;
                        cur = mat;
                    } while (node != NULL);
                }
            }
            func_80013e38(mat, pt, arg4);
            func_80013ef4(mat, pt + 0xC, arg4 + 0xC);
            func_800188d0(arg4 + 0xC);
            func_80013ef4(mat, pt + 0x18, arg4 + 0x18);
            func_800188d0(arg4 + 0x18);
            if (arg1 != NULL) {
                *arg3 = idx;
            }
            return 1;
        }
        idx++;
        p = p + p[7] * 0x24 + 8;
    }
    return 0;
}
