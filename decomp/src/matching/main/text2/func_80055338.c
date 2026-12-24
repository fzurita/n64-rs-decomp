typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[0x18];
    f32 t;
    u8 pad1C[0xC];
} HitResult;

typedef struct HalSprite HalSprite;
struct HalSprite {
    HalSprite *next;
    HalSprite *prev;
    s16 pos[3];
    u16 padE;
    u16 flags;
    u16 material;
    u8 pad14[0xC];
    f32 width;
    f32 height;
    u16 pad28;
    u16 pad2A;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

typedef struct {
    HalSprite spr;
    HalSprite trailSpr[2];
    Vec3f pos;
    Vec3f trailPos[2];
    Vec3f vel;
    f32 scale;
    f32 trailScale[2];
    f32 age;
    f32 blastRadius;
    u16 owner;
    u16 damage;
    u8 weaponType;
    u8 hit;
    u16 padDA;
} BombVars;

typedef struct {
    u32 pad0;
    BombVars *vars;
    u8 pad8[0xE];
    u16 id;
} GameObj;

typedef struct {
    u8 pad0[0xC];
    void *collider;
} TargetObj;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
} SpawnSrc;

typedef struct {
    f32 scale;
    u8 pad4[8];
    SpawnSrc *src;
    u8 pad10[7];
    u8 weaponType;
    u16 owner;
    u16 pad1A;
    u16 damage;
} BombCreateParams;

typedef struct {
    void *view;
    u8 pad4[0x14];
    Vec3f camPos;
    u8 pad24[0x24];
    struct {
        u8 pad0[0x20];
        HalSprite *spriteList;
    } *drawLists;
} DrawCtx;

typedef struct {
    s16 cmd;
    u8 pad2[0x16];
    f32 val;
} SetPropMsg;

typedef struct {
    u16 pad0;
    u16 type;
} TypeQueryMsg;

typedef struct {
    u16 srcId;
    u16 ownerId;
    s16 weaponType;
    u16 damage;
    HitResult *hit;
} DamageMsg;

typedef struct {
    u16 unk0;
    u16 unk2;
    s16 unk4;
    u16 unk6;
    Vec3f delta;
} RayIter;

typedef struct {
    Vec3f pos;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    Vec3f vel;
} BombRay;

extern void *func_800020c0(s32, s32);
extern void func_80007ff0(void *, s32, s32);
extern u8 func_8001780c(void *, void *, Vec3f *, f32, void *);
extern void func_80035a54(u16, GameObj *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern u16 func_800362c4(void *);
extern u16 func_80036ff8();
extern TargetObj *func_8003750c(u16);
extern void func_800551ac(BombVars *, u16);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern s32 func_8005e338(f32, f32, void *);
extern s32 func_8005f388(void *, BombRay *, Vec3f *, HitResult *);
extern u16 func_800613c4(s32);
extern void func_8006a0b4(Vec3f *, f32);
extern void func_8006c388(Vec3f *, f32, f32, f32, f32, f32);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);

extern u8 D_80121709;
extern s32 D_80121748[];
extern s32 D_80128c28;
extern u16 D_8012a138[];
extern u16 D_8012a14c[];
extern u16 D_8012a308[];

s32 func_80055338(GameObj *arg0, u16 arg1, void *arg2) {
    HitResult hit;
    Vec3f tmpVec;
    BombRay ray;
    union {
        RayIter iter;
        DamageMsg dmg;
    } msg;
    BombVars *bv = arg0->vars;

    switch (arg1) {
        case 1: {
            BombCreateParams *p = (BombCreateParams *)arg2;
            bv = func_800020c0(sizeof(BombVars), 0);
            arg0->vars = bv;
            bv->spr.flags = 0x300;
            bv->spr.r = 0xFF;
            bv->spr.g = 0xFF;
            bv->spr.b = 0xFF;
            bv->spr.a = 0xFF;
            bv->spr.pos[2] = 0;
            bv->spr.pos[1] = 0;
            bv->spr.pos[0] = 0;
            bv->spr.pad2A = 0;
            bv->spr.pad28 = 0;
            bv->spr.material = D_8012a308[0];
            bv->spr.width = bv->spr.height = p->scale;
            bv->vel = p->src->vel;
            bv->scale = p->scale;
            bv->pos.x = p->src->pos.x + bv->vel.x / 30.0f;
            bv->pos.y = p->src->pos.y + bv->vel.y / 30.0f;
            bv->pos.z = p->src->pos.z + bv->vel.z / 30.0f;
            bv->trailSpr[0] = bv->spr;
            bv->trailSpr[1] = bv->spr;
            bv->trailPos[0] = bv->pos;
            bv->trailPos[1] = bv->pos;
            bv->trailSpr[0].a = 0xC0;
            bv->trailScale[0] = bv->scale;
            bv->trailSpr[1].a = 0x60;
            bv->trailScale[1] = bv->scale;
            bv->trailSpr[0].width = bv->spr.width * 1.1f;
            bv->trailSpr[0].height = bv->spr.height * 1.1f;
            bv->trailSpr[1].width = bv->spr.width * 1.2f;
            bv->trailSpr[1].height = bv->spr.height * 1.2f;
            bv->damage = p->damage;
            bv->owner = p->owner;
            bv->age = 0.0f;
            bv->weaponType = p->weaponType;
            bv->blastRadius = 2.5f;
            bv->hit = 0;
            func_80035a54(D_8012a138[0], arg0);
            return 1;
        }

        case 2:
            if (bv->hit != 0) {
                func_80007ff0(&tmpVec, 0, sizeof(Vec3f));
                func_8006a0b4(&bv->pos, 1.0f);
                if (bv->weaponType == 8) {
                    func_800864bc(0, &bv->pos, &tmpVec, 24.0f, 0.4f, 0, 0x20, 0x78, 0x50);
                } else {
                    func_800864bc(0, &bv->pos, &tmpVec, 24.0f, 0.4f, 0, 0x6D, 0x78, 0x50);
                }
            }
            return 1;

        case 3: {
            f32 dt = *(f32 *)arg2;
            u16 skipId;
            u16 bestId;
            f32 bestT;
            u16 curId;
            f32 groundY;
            f32 dt2;
            HitResult *pHit;

            bv->pos.x += bv->vel.x * dt;
            bv->pos.y += bv->vel.y * dt;
            bv->pos.z += bv->vel.z * dt;
            tmpVec.x = bv->trailPos[0].x - bv->pos.x;
            tmpVec.y = bv->trailPos[0].y - bv->pos.y;
            tmpVec.z = bv->trailPos[0].z - bv->pos.z;
            bv->trailPos[0].x = bv->pos.x + tmpVec.x * 0.1f;
            bv->trailPos[0].y = bv->pos.y + tmpVec.y * 0.1f;
            bv->trailPos[0].z = bv->pos.z + tmpVec.z * 0.1f;
            tmpVec.x = bv->trailPos[1].x - bv->trailPos[0].x;
            tmpVec.y = bv->trailPos[1].y - bv->trailPos[0].y;
            tmpVec.z = bv->trailPos[1].z - bv->trailPos[0].z;
            bv->trailPos[1].x = bv->trailPos[0].x + tmpVec.x * 0.1f;
            bv->trailPos[1].y = bv->trailPos[0].y + tmpVec.y * 0.1f;
            bv->trailPos[1].z = bv->trailPos[0].z + tmpVec.z * 0.1f;
            bv->vel.y += dt * 12.0f;

            ray.pos = bv->pos;
            ray.vel = bv->vel;
            ray.unk18 = 0.0f;
            ray.unk1C = 0.0f;
            ray.unk20 = 0.0f;
            ray.unkC = 0.0f;
            ray.unk10 = 0.0f;
            ray.unk14 = 1.0f;

            skipId = 0xFFFF;
            if (bv->age < 1.0f) {
                skipId = bv->owner;
            }
            dt2 = *(f32 *)arg2;
            bestId = 0xFFFF;
            { u16 grp = D_8012a14c[0];
            bestT = 2.0f;
            msg.iter.delta.x = ray.vel.x * dt2;
            msg.iter.delta.y = ray.vel.y * dt2;
            msg.iter.delta.z = ray.vel.z * dt2;
            curId = func_80036ff8(grp, &msg.iter); }
            pHit = &hit;
            if (curId != 0xFFFF) {
                do {
                    if (skipId == 0xFFFF || skipId != curId) {
                        void *col = func_8003750c(curId)->collider;
                        if (col != NULL && func_8005f388(col, &ray, &msg.iter.delta, pHit) != 0) {
                            if (pHit->t < bestT) {
                                bestT = pHit->t;
                                bestId = curId;
                            }
                        }
                    }
                    curId = func_800362c4(&msg.iter);
                } while (curId != 0xFFFF);
            }

            curId = bestId;
            if (curId != 0xFFFF) {
                if (D_80121709 == 0 && bv->owner == func_800613c4(0)) {
                    D_80121748[2]++;
                }
                msg.dmg.srcId = arg0->id;
                msg.dmg.ownerId = bv->owner;
                msg.dmg.weaponType = bv->weaponType;
                msg.dmg.damage = bv->damage;
                msg.dmg.hit = &hit;
                func_80035cac(curId, 5, &msg.dmg);
                bv->hit = 1;
                goto explode;
            }

            groundY = func_8005c7e0(bv->pos.x, bv->pos.z, &D_80128c28, 0);
            if (groundY <= bv->pos.y) {
                bv->pos.y = groundY;
                if (func_8005e338(bv->pos.x, bv->pos.z, &D_80128c28) == 1) {
                    func_8006c388(&bv->pos, 0.6f, 1.2f, 1.0f, 2.0f, 0.5f);
                }
            explode:
                if (bv->blastRadius > 0.0f) {
                    func_800551ac(bv, curId);
                }
                bv->hit = 1;
                func_80036144(arg0->id);
                return 1;
            }
            return 1;
        }

        case 4: {
            DrawCtx *ctx = (DrawCtx *)arg2;
            if (func_8001780c(ctx->view, NULL, &bv->pos, 0.5f, NULL)) {
                HalSprite *head;
                s32 i;
                bv->spr.pos[0] = (s16)(s32)((bv->pos.x - ctx->camPos.x) * 256.0f);
                bv->spr.pos[1] = (s16)(s32)((bv->pos.y - ctx->camPos.y) * 256.0f);
                bv->spr.pos[2] = (s16)(s32)((bv->pos.z - ctx->camPos.z) * 256.0f);
                bv->spr.next = ctx->drawLists->spriteList;
                if (bv->spr.next != NULL) {
                    bv->spr.next->prev = &bv->spr;
                }
                bv->spr.prev = NULL;
                ctx->drawLists->spriteList = &bv->spr;

                for (i = 0; i < 2; i++) {
                    bv->trailSpr[i].pos[0] = (s16)(s32)((bv->trailPos[i].x - ctx->camPos.x) * 256.0f);
                    bv->trailSpr[i].pos[1] = (s16)(s32)((bv->trailPos[i].y - ctx->camPos.y) * 256.0f);
                    bv->trailSpr[i].pos[2] = (s16)(s32)((bv->trailPos[i].z - ctx->camPos.z) * 256.0f);
                    head = ctx->drawLists->spriteList;
                    bv->trailSpr[i].next = head;
                    if (head != NULL) {
                        head->prev = &bv->trailSpr[i];
                    }
                    bv->trailSpr[i].prev = NULL;
                    ctx->drawLists->spriteList = &bv->trailSpr[i];
                }
            }
            return 1;
        }

        case 10: {
            SetPropMsg *m = (SetPropMsg *)arg2;
            switch (m->cmd) {
                case 1: {
                    f32 dmg = (f32)bv->damage * m->val;
                    if (dmg > 65535.0f) {
                        dmg = 65535.0f;
                    }
                    bv->damage = (u16)dmg;
                    break;
                }
                case 6:
                    bv->blastRadius = m->val;
                    break;
                default:
                    return 1;
            }
            break;
        }

        case 11:
            ((TypeQueryMsg *)arg2)->type = 0x1005;
            break;

        default:
            break;
    }
    return 1;
}
