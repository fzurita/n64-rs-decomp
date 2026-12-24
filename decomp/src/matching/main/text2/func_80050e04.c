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
    u32 f0;
    u32 f4;
    u16 mat;
    u16 rest;
} Poly_80050e04;
typedef struct Mesh_80050e04 {
    struct Mesh_80050e04 *next;
    u32 f4;
    Poly_80050e04 *polys;
    s32 count;
} Mesh_80050e04;
typedef struct { u8 pad[0x20]; Mesh_80050e04 *mesh; } Obj_80050e04;
void func_80050e04(Obj_80050e04 *arg0, u16 arg1, u32 arg2) {
    Mesh_80050e04 *m = arg0->mesh;
    while (m != NULL) {
        s32 n = m->count;
        Poly_80050e04 *p = m->polys;
        while (n > 0) {
            if (arg1 == 0xFFFF || p->mat == arg1) {
                *(u32 *)&p->mat = p->rest | (arg2 << 16);
            }
            n--;
            p = (Poly_80050e04 *)((u8 *)p + ((p->f4 & 0x3F000000U) >> 22));
        }
        m = m->next;
    }
}
