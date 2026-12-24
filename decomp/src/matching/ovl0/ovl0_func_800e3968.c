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

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[6]; u16 f6; u8 pad8[8]; Vec3 pos; } ActorRef;
typedef struct {
    u8 pad0[0x198];
    u16 f198;
    u16 pad19A;
    s32 *f19C;
    s32 *f1A0;
    u8 f1A4;
    u8 f1A5;
    u8 f1A6;
    u8 f1A7;
} AiRec;
typedef struct { s32 a, b, c, d, e, f; } Params6;
extern Vec3 *func_8003752c(u16);
extern void func_8003d9b0(ActorRef *, Vec3 *);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
s32 ovl0_func_800e3968(AiRec *arg0, u8 arg1, ActorRef *arg2, u8 arg3, void *arg4) {
    Params6 *f = (Params6 *)arg4;
    if (arg0->f1A7 == 0) {
        arg2->f6 = 0xFFFF;
        if (arg1 == 0 && arg0->f1A4 == 0 && arg0->f1A6 == 0) {
            if (arg3 == 1) {
                arg2->pos = *func_8003752c(arg0->f198);
            }
            func_8003d9b0(arg2, &arg2->pos);
        }
    } else {
        if (arg2->f6 == arg0->f198) {
            arg2->f6 = 0xFFFF;
        }
        if (arg1 == 0 && arg0->f1A4 == 0 && arg0->f1A6 == 0) {
            if (arg0->f19C != NULL) {
                (*arg0->f19C)--;
            }
        } else {
            if (arg0->f19C != NULL) {
                (*arg0->f19C)--;
            }
            if (arg0->f1A0 != NULL) {
                (*arg0->f1A0)++;
            }
        }
    }
    if (arg0->f1A5 != 0 && arg4 != NULL) {
        func_8005a334(f->a, f->b, f->c, f->d, f->e, f->f);
    }
    return 1;
}
