/* @rodata_f32 0x437f0000=D_80032488,D_800324b8 0x42800000=D_8003248c 0x3b800000=D_80032490 0x3f600000=D_800324a0 0x41a00000=D_800324a4 0x3f000000=D_800324a8,D_800324bc 0x44000000=D_800324ac 0x4f000000=D_800324b0,D_800324c0 0x41000000=D_800324b4 0x43800000=D_800324c4 */
/* @rodata_f64 0x3fe4000000000000=D_80032498 */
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
    f32 x, y, z;
} Vec3;

typedef struct SpriteNode {
    struct SpriteNode *next;
    struct SpriteNode *prev;
    s16 sx, sy, sz;
    u16 pad0E;
    u16 flags;
    u16 mat;
    u32 pad14[3];
    f32 scaleX;
    f32 scaleY;
    u32 pad28;
    u8 r, g, b, a;
    Vec3 pos;
    f32 frame;
    f32 age;
    f32 alpha;
    f32 size;
    f32 growRate;
    u8 type;
} Particle;

typedef struct {
    u32 pad00;
    Particle *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;

typedef struct {
    Vec3 *pos;
    u8 *color;
    f32 startSize;
    f32 endSize;
    u8 type;
} CreateParams;

typedef struct {
    void *cam;
    u8 pad04[0x14];
    Vec3 camPos;
    u8 pad24[0x24];
    struct {
        u8 pad00[0x20];
        Particle *head;
    } *list;
} RenderCtx;

extern s32 func_80003b60(void);
extern u8 func_8001780c(void *, s32, Vec3 *, f32, s32);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern f64 fabs(f64);
extern u16 D_8012a144[];
extern u16 D_8012a4d0[];
extern u16 D_8012a4e0[];

s32 func_800581f0(GameObj *obj, u16 msg, void *data) {
    Particle *p = obj->data;

    switch (msg) {
    case 1: {
        CreateParams *cp = (CreateParams *)data;

        p->flags = 0x300;
        p->flags |= func_80003b60() & 0x1C00;
        p->a = p->r = p->g = p->b = 0xFF;
        p->alpha = 255.0f;
        p->type = cp->type;
        switch (p->type) {
        case 0:
        default:
            p->mat = D_8012a4d0[0];
            break;
        case 1:
            p->mat = D_8012a4e0[0];
            break;
        }
        p->size = (f32)((fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.00390625f)) + 0.625) * (f64)cp->startSize);
        p->growRate = cp->endSize * 0.875f - p->size;
        p->scaleX = p->scaleY = p->size;
        if (cp->color != NULL) {
            p->r = cp->color[0];
            p->g = cp->color[1];
            p->b = cp->color[2];
        }
        p->pos = *cp->pos;
        p->frame = 0.0f;
        p->age = 0.0f;
        func_80035a54(D_8012a144[0], obj);
        return 1;
    }
    case 2:
        break;
    case 3:
        p->age += *(f32 *)data;
        switch (p->type) {
        case 0:
        default:
            p->frame += *(f32 *)data * 20.0f;
            p->size += p->growRate * *(f32 *)data;
            p->scaleX = p->scaleY = p->size;
            if (p->age >= 0.5f) {
                p->alpha -= *(f32 *)data * 512.0f;
                if (p->alpha > 0.0f) {
                    p->a = (u8)p->alpha;
                } else {
                    func_80036144(obj->id);
                    return 1;
                }
            }
            break;
        case 1:
            p->frame = 2.0f * (p->age * 8.0f);
            p->alpha = 255.0f - 2.0f * (p->age * 255.0f);
            p->size += 2.0f * (p->growRate * *(f32 *)data);
            p->scaleX = p->scaleY = p->size;
            if (p->age <= 0.5f) {
                p->a = (u8)p->alpha;
            } else {
                func_80036144(obj->id);
                return 1;
            }
            break;
        }
        break;
    case 4: {
        RenderCtx *rc = (RenderCtx *)data;
        if (func_8001780c(rc->cam, 0, &p->pos, 1.0f, 0)) {
            Particle *head;
            switch (p->type) {
            case 0:
            default:
                p->mat = D_8012a4d0[(s32)p->frame % 6];
                break;
            case 1:
                p->mat = D_8012a4e0[(s32)p->frame % 8];
                break;
            }
            p->sx = (s16)(s32)((p->pos.x - rc->camPos.x) * 256.0f);
            p->sy = (s16)(s32)((p->pos.y - rc->camPos.y) * 256.0f);
            p->sz = (s16)(s32)((p->pos.z - rc->camPos.z) * 256.0f);
            head = rc->list->head;
            p->next = head;
            if (head != NULL) {
                head->prev = p;
            }
            p->prev = NULL;
            rc->list->head = p;
        }
        return 1;
    }
    }
    return 1;
}
