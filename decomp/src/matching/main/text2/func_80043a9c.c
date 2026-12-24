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
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;

typedef struct {
    u16 prev;
    u16 next;
    u16 pad4;
    u16 cell;
    u32 pad8;
} LightNode;

typedef struct {
    u8 pad0[8];
    u16 *cellHeads;
    u8 padC[8];
    Vec3f origin;
} WorldMap;

typedef struct {
    Vec3f pos;
    f32 radius;
    u16 flags;
    u16 pad12;
    union {
        Color4 *palette;
        Color4 color;
    } c;
    u8 startIdx;
    u8 endIdx;
    u16 pad1A;
    f32 speed;
} LightParams;

typedef struct {
    Vec3f color;
    u8 unkC;
    u8 padD;
    u8 unkE;
    u8 padF;
    Vec3f pos;
    f32 radius;
    u16 nodes[64];
    u32 flags;
    Color4 *palette;
    u8 startIdx;
    u8 endIdx;
    u16 padAA;
    f32 speed;
    f32 frame;
} LightVars;

typedef struct {
    u32 pad0;
    LightVars *vars;
    u8 pad8[0xE];
    u16 id;
} GameObj;

extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern void func_800436a8(LightVars *, u16 *);

extern WorldMap D_80127990;
extern u16 D_80127b90;
extern LightNode *D_80127b9c;
extern u16 D_8012a166;

s32 func_80043a9c(GameObj *arg0, u32 arg1, void *arg2) {
    LightVars *vars = arg0->vars;
    u16 msg = (u16)arg1;
    s32 i;
    s32 idx;
    s32 next;
    s32 prev;

    switch (msg) {
        case 1:
            func_80035a54(D_8012a166, arg0);
            vars->flags = 0;
            vars->nodes[0] = 0xFFFF;
            vars->unkC = 1;
            vars->unkE = 0;
            if (arg2 != NULL) {
                LightParams *p = (LightParams *)arg2;
                p->flags |= 3;
                func_80043a9c(arg0, 0x1000, arg2);
                return 1;
            }
            vars->flags = 0x10000;
            break;

        case 0x1000:
            if (arg2 != NULL) {
                LightParams *p = (LightParams *)arg2;
                if (p->flags & 1) {
                    vars->pos.x = (p->pos.x - D_80127990.origin.x) * 0.5f;
                    vars->pos.y = (p->pos.y - D_80127990.origin.y) * 0.5f;
                    vars->pos.z = (p->pos.z - D_80127990.origin.z) * 0.5f;
                    vars->radius = p->radius * 0.5f;
                    vars->flags |= 1;
                }
                if (p->flags & 2) {
                    if (p->flags & 0x100) {
                        vars->palette = p->c.palette;
                        vars->startIdx = p->startIdx;
                        vars->endIdx = p->endIdx;
                        vars->speed = p->speed;
                        vars->frame = (f32)vars->startIdx;
                        vars->color.x = (f32)vars->palette[vars->startIdx].r;
                        vars->color.y = (f32)vars->palette[vars->startIdx].g;
                        vars->color.z = (f32)vars->palette[vars->startIdx].b;
                        vars->flags |= (p->flags & 0x300);
                    } else {
                        vars->color.x = (f32)p->c.color.r;
                        vars->color.y = (f32)p->c.color.g;
                        vars->color.z = (f32)p->c.color.b;
                    }
                }
            }
            return 1;

        case 2: {
            for (i = 0; i < 64; i++) {
                idx = vars->nodes[i];
                if (idx == 0xFFFF) {
                    break;
                }
                next = D_80127b9c[idx].next;
                prev = D_80127b9c[idx].prev;
                if (next != 0xFFFF) {
                    D_80127b9c[next].prev = prev;
                }
                if (prev != 0xFFFF) {
                    D_80127b9c[prev].next = next;
                } else {
                    D_80127990.cellHeads[D_80127b9c[idx].cell] = next;
                }
                next = (D_80127b9c[idx].next = D_80127b90);
                if (next != 0xFFFF) {
                    D_80127b9c[next].prev = idx;
                }
                D_80127b90 = idx;
            }
            D_80127b9c[D_80127b90].prev = 0xFFFF;
            break;
        }

        case 3:
            if (vars->flags & 0x100) {
                f32 dt = *(f32 *)arg2;
                vars->frame += dt * vars->speed;
                i = (s32)vars->frame;
                if (i >= vars->endIdx) {
                    if (vars->flags & 0x200) {
                        func_80036144(arg0->id);
                        return 1;
                    }
                    vars->frame = (vars->frame - (f32)i) + (f32)vars->startIdx;
                    i = (s32)vars->frame;
                }
                vars->color.x = (f32)vars->palette[i].r;
                vars->color.y = (f32)vars->palette[i].g;
                vars->color.z = (f32)vars->palette[i].b;
            }
            if (vars->flags & 1) {
                vars->flags &= ~1;
                for (i = 0; i < 64; i++) {
                    idx = vars->nodes[i];
                    if (idx == 0xFFFF) {
                        break;
                    }
                    next = D_80127b9c[idx].next;
                    prev = D_80127b9c[idx].prev;
                    if (next != 0xFFFF) {
                        D_80127b9c[next].prev = prev;
                    }
                    if (prev != 0xFFFF) {
                        D_80127b9c[prev].next = next;
                    } else {
                        D_80127990.cellHeads[D_80127b9c[idx].cell] = next;
                    }
                    next = (D_80127b9c[idx].next = D_80127b90);
                    if (next != 0xFFFF) {
                        D_80127b9c[next].prev = idx;
                    }
                    D_80127b90 = idx;
                }
                D_80127b9c[D_80127b90].prev = 0xFFFF;
                func_800436a8(vars, vars->nodes);
            }
            break;

        case 4:
            break;

        default:
            return 1;
    }
    return 1;
}
