#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct SpriteNode {
    struct SpriteNode *next;
    struct SpriteNode *prev;
    s16 sx;
    s16 sy;
    s16 sz;
    u16 pad_0x0e;
    u16 flags;
    u16 mat;
    u8 pad_0x14[8];
    u32 f_0x1c;
    f32 scaleX;
    f32 scaleY;
    u8 pad_0x28[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    Vec3 pos;
    f32 f_0x3c;
    f32 f_0x40;
    f32 alpha;
} SpriteNode;

typedef struct {
    u32 f_0x00;
    SpriteNode *obj;
    u8 pad_0x08[0x0e];
    u16 id;
} ActorArg;

typedef struct {
    Vec3 *pos;
    f32 size;
    u8 *rgba;
} SpawnArg;

typedef struct {
    u8 pad_0x00[0x20];
    SpriteNode *head;
} RenderList;

typedef struct {
    void *cam;
    u8 pad_0x04[0x14];
    Vec3 camPos;
    u8 pad_0x24[0x24];
    RenderList *list;
} DrawArg;

typedef struct {
    u16 f;
} U16Wrap;

extern u16 D_8012a4dc;
extern U16Wrap D_8012a144;

extern s32 func_80003b60(void);
extern void func_80035a54(u16, ActorArg *);
extern void func_80036144(u16);
extern u8 func_8001780c(void *, s32, Vec3 *, f32, s32);

s32 func_80058688(ActorArg *arg0, u16 msg, void *arg2) {
    SpriteNode *obj = arg0->obj;

    switch (msg) {
        case 1: {
            SpawnArg *sp = (SpawnArg *)arg2;
            f32 s;
            obj->flags = 0x300;
            obj->flags |= func_80003b60() & 0x1C00;
            obj->f_0x1c = 0;
            obj->r = sp->rgba[0];
            obj->g = sp->rgba[1];
            obj->b = sp->rgba[2];
            obj->alpha = (f32)sp->rgba[3];
            obj->a = (u8)obj->alpha;
            obj->mat = D_8012a4dc;
            s = ((f32)(func_80003b60() & 0xFF) / 255.0f + 2.5f) * (sp->size * 0.25f);
            obj->scaleX = obj->scaleY = s;
            obj->pos = *sp->pos;
            obj->f_0x3c = 0.0f;
            obj->f_0x40 = 0.0f;
            func_80035a54(D_8012a144.f, arg0);
            return 1;
        }
        case 2:
            break;
        case 3: {
            f32 *dt = (f32 *)arg2;
            f32 da;
            obj->f_0x40 += *dt;
            da = *dt * 512.0f;
            obj->scaleX *= 1.1f;
            obj->scaleY *= 1.1f;
            obj->alpha -= da;
            obj->pos.y -= *dt;
            if (obj->alpha > 0.0f) {
                obj->a = (u8)obj->alpha;
                break;
            }
            func_80036144(arg0->id);
            return 1;
        }
        case 4: {
            DrawArg *d = (DrawArg *)arg2;
            if (!func_8001780c(d->cam, 0, &obj->pos, 1.0f, 0)) {
                return 1;
            }
            obj->sx = (s16)((obj->pos.x - d->camPos.x) * 256.0f);
            obj->sy = (s16)((obj->pos.y - d->camPos.y) * 256.0f);
            obj->sz = (s16)((obj->pos.z - d->camPos.z) * 256.0f);
            obj->next = d->list->head;
            if (obj->next != NULL) {
                obj->next->prev = obj;
            }
            obj->prev = NULL;
            d->list->head = obj;
            break;
        }
    }
    return 1;
}
