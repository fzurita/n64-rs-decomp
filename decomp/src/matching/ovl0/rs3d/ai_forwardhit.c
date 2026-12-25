#include "types.h"

typedef struct { u16 sourceId; u16 shooterId; s16 type; u16 damage; s32 pos; } MsgDmg;
typedef struct { u16 flags; u16 targetId; s32 kind; F5_PTR_CELL(u16) damagePtr; } HitForwardMsg;
extern s32 actor_send_msg(u16, u32, void *);
s32 Ai_ForwardHit(void *arg0, HitForwardMsg *arg1) {
    MsgDmg m;
    u16 *p;
    if (arg1->kind != 1) {
        return 0;
    }
    p = F5_PTR_GET(arg1->damagePtr, u16);
    m.sourceId = 0xFFFF;
    m.type = 7;
    m.damage = *p;
    m.pos = 0;
    actor_send_msg(arg1->targetId, 5, &m);
    return 1;
}
