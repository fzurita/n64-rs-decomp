/* @rodata_f32 0x3e800000=D_80032470 0x437f0000=D_80032474 0x40200000=D_80032478 0x41a00000=D_8003247c 0x3f000000=D_80032480 0x43800000=D_80032484 */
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
} Vec3f;

typedef struct Particle {
    struct Particle *next;
    struct Particle *prev;
    s16 sx, sy, sz;
    s16 padE;
    u16 flags;
    u16 texId;
    u8 pad14[0xC];
    f32 scaleX;
    f32 scaleY;
    u8 pad28[8];
    Vec3f pos;
    f32 frame;
} Particle;

typedef struct {
    u8 pad0[4];
    Particle *data;
    u8 pad8[0xE];
    u16 selfId;
} ObjArg;

typedef struct {
    Vec3f *pos;
    s32 unk4;
    f32 scale;
} InitParams;

typedef struct {
    u8 pad0[0x20];
    Particle *head;
} RenderList;

typedef struct {
    void *cam;
    u8 pad4[0x14];
    Vec3f camPos;
    u8 pad24[0x24];
    RenderList *list;
} RenderCtx;

extern s32 func_80003b60(void);
extern u8 func_8001780c(void *, s32, Vec3f *, f32, s32);
extern void func_80035a54(u16, ObjArg *);
extern void func_80036144(u16);
extern u8 D_80121733[1];
extern u16 D_8012a144[1];
extern u16 D_8012a440[];
extern u16 D_8012a468[];

s32 func_80057f80(ObjArg *arg0, u16 arg1, void *arg2) {
    Particle *p = arg0->data;

    switch (arg1) {
        case 1: {
            InitParams *init = (InitParams *)arg2;
            f32 sc;
            p->flags = 0x100;
            p->flags |= func_80003b60() & 0x1C00;
            sc = (((f32)(func_80003b60() & 0xFF) / 255.0f) + 2.5f) * (init->scale * 0.25f);
            p->scaleY = sc;
            p->scaleX = sc;
            p->pos = *init->pos;
            p->frame = 0.0f;
            func_80035a54(D_8012a144[0], arg0);
            return 1;
        }
        case 2:
            return 1;
        case 3:
            p->frame += *(f32 *)arg2 * 20.0f;
            if ((s32)p->frame >= 20) {
                func_80036144(arg0->selfId);
                return 1;
            }
            return 1;
        case 4: {
            RenderCtx *ctx = (RenderCtx *)arg2;
            if (func_8001780c(ctx->cam, 0, &p->pos, 1.0f, 0)) {
                p->texId = D_8012a440[(s32)p->frame];
                if (D_80121733[0] != 0) {
                    s32 idx = (s32)p->frame;
                    if (idx < 19 && (p->frame - (f32)idx) > 0.5f) {
                        p->texId = D_8012a468[idx];
                    }
                }
                p->sx = (s16)((p->pos.x - ctx->camPos.x) * 256.0f);
                p->sy = (s16)((p->pos.y - ctx->camPos.y) * 256.0f);
                p->sz = (s16)((p->pos.z - ctx->camPos.z) * 256.0f);
                p->next = ctx->list->head;
                if (p->next != NULL) {
                    p->next->prev = p;
                }
                p->prev = NULL;
                ctx->list->head = p;
            }
            return 1;
        }
    }
    return 1;
}
