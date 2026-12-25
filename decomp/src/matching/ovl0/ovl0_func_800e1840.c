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

typedef struct { u16 f0; u16 f2; s16 f4; u16 f6; s32 f8; } MsgDmg;
typedef struct { u16 f0; u16 f2; s32 f4; u16 *f8; } Arg_e1840;
extern void actor_send_msg(u16, s32, void *);
s32 ovl0_func_800e1840(void *arg0, Arg_e1840 *arg1) {
    MsgDmg m;
    u16 *p;
    if (arg1->f4 != 1) {
        return 0;
    }
    p = arg1->f8;
    m.f0 = 0xFFFF;
    m.f4 = 7;
    m.f6 = *p;
    m.f8 = 0;
    actor_send_msg(arg1->f2, 5, &m);
    return 1;
}
