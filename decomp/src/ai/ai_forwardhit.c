#include "types.h"
#include "rs_types.h"

typedef struct { u16 flags; u16 targetId; s32 kind; F5_PTR_CELL(u16) damagePtr; } HitForwardMsg;
extern s32 actor_send_msg(u16, u32, void *);
s32 Ai_ForwardHit(void *unused, HitForwardMsg *msg) {
    HitMsg m;
    u16 *p;
    if (msg->kind != 1) {
        return 0;
    }
    p = F5_PTR_GET(msg->damagePtr, u16);
    m.sourceId = 0xFFFF;
    m.type = 7;
    m.damage = *p;
    F5_PTR_SET(m.pos, void, NULL);
    actor_send_msg(msg->targetId, 5, &m);
    return 1;
}
