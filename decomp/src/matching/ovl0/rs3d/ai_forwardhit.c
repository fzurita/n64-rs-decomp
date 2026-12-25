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

typedef struct { u16 sourceId; u16 shooterId; s16 type; u16 damage; s32 pos; } MsgDmg;
typedef struct { u16 flags; u16 targetId; s32 kind; u16 *damagePtr; } HitForwardMsg;
extern void actor_send_msg(u16, s32, void *);
s32 Ai_ForwardHit(void *arg0, HitForwardMsg *arg1) {
    MsgDmg m;
    u16 *p;
    if (arg1->kind != 1) {
        return 0;
    }
    p = arg1->damagePtr;
    m.sourceId = 0xFFFF;
    m.type = 7;
    m.damage = *p;
    m.pos = 0;
    actor_send_msg(arg1->targetId, 5, &m);
    return 1;
}
