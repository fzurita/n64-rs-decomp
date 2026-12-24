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

typedef struct { f32 m[12]; } Mtx_8006e510;
typedef struct Node_8006e510 {
    u32 f0;
    u32 f4;
    struct Node_8006e510 *parent;
    u8 padC[0x10];
    Mtx_8006e510 local;
} Node_8006e510;
extern void c_memcpy(void *, void *, u32);
extern void func_80013c14(Mtx_8006e510 *, Mtx_8006e510 *, Mtx_8006e510 *);
void func_8006e510(Node_8006e510 *arg0, Mtx_8006e510 *arg1) {
    Mtx_8006e510 buf[2];
    s32 n = 0;
    Mtx_8006e510 *acc;
    if (arg0->parent == NULL) {
        c_memcpy(arg1, &arg0->local, 0x30);
        return;
    }
    acc = &arg0->local;
    arg0 = arg0->parent;
    do {
        Mtx_8006e510 *t;
        if (arg0->parent != NULL) {
            n++;
            t = &buf[n & 1];
        } else {
            t = arg1;
        }
        func_80013c14(&arg0->local, acc, t);
        acc = t;
        arg0 = arg0->parent;
    } while (arg0 != NULL);
}
