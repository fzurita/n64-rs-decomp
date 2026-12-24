/* @rodata_f32 0x42800000=D_80033cf8 0x3c800000=D_80033cfc 0x3f800000=D_80033d00,D_80033d04,D_80033d0c,D_80033d10,D_80033d24,D_80033d40 0x40490fdb=D_80033d08,D_80033d18 0x3fcccccd=D_80033d14 0x3f000000=D_80033d1c 0x38d1b717=D_80033d20 0x437f0000=D_80033d28 0x4f000000=D_80033d2c 0x3c23d70a=D_80033d30 0x3ecccccd=D_80033d34 0x3d4ccccd=D_80033d38 0x3f19999a=D_80033d3c 0x400ccccd=D_80033d44 */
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

extern f64 fabs(f64);

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u8 c[4];
} Color4;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} SfxFrame;

typedef struct {
    u8 pad00[0x44];
    f32 sphereScale;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad04[0x24];
    u32 local;
} ModelInst;

typedef struct {
    SfxFrame frame;
    ModelInst *inst;
    Vec3f size;
    Color4 tint;
    f32 radius;
    f32 age;
    f32 arcHeight;
    f32 arc;
    f32 arcSpeed;
    f32 strength;
    f32 growth;
    f32 rate;
    u16 objId;
    u16 ref;
    u8 type;
    u8 flag;
} SfxSpray;

typedef struct {
    Vec3f *dims;
    Vec3f *pos;
    Color4 *dir;
    f32 grow;
    f32 invLife;
    f32 unk14;
    f32 extra;
    u16 parentObj;
    u16 type;
} SfxSprayParams;

typedef struct {
    u32 f00;
    SfxSpray *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;

typedef struct {
    void *view;
} DrawMsgArgs;

extern u32 func_80002a48(void);
extern s32 func_80003b60(void);
extern s32 func_80012b88(void);
extern f32 func_80016ce0(f32);
extern f32 func_8002b2e0(f32);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern void func_80036498(u16);
extern SfxFrame *func_8003752c(u16);
extern u16 func_80037558(u16, u16);
extern u16 func_800375e8(u16);
extern ModelInst *func_8004e714(char *);
extern ModelInst *func_8004eb9c(char *);
extern void func_8004edac(ModelInst *, Color4 *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, SfxFrame *, f32);
extern void func_80050dc0(ModelInst *, void *, u32, s32);
extern void func_80051484(void *, SfxFrame *, Vec3f *);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern s32 func_8005e338(f32, f32, void *);
extern void func_80067050(Vec3f *, void *, void *, f32, f32, f32);

extern char D_80033cb4[];
extern u8 D_80121733;
extern f32 D_80127b78;
extern s32 D_80128c28;
extern u16 D_8012a144[1];

s32 func_800679c4(GameObj *obj, u16 msg, void *data) {
    SfxSpray *water = obj->data;

    switch (msg) {
    case 1: {
        SfxSprayParams *p = (SfxSprayParams *)data;
        f32 big;

        if (D_80121733 == 0 && p->parentObj == 0xFFFF && (func_80002a48() < 0x4E20U || func_80012b88() < 0x7530)) {
            water->ref = 0xFFFF;
            water->inst = NULL;
            func_80036144(obj->id);
            return 1;
        }
        water->objId = p->parentObj;
        water->size = *p->dims;
        big = water->size.x > water->size.y ? water->size.x : water->size.y;
        if (water->size.z > big) {
            big = water->size.z;
        }
        water->type = (u8)p->type;
        switch (water->type) {
        case 0:
            water->inst = func_8004e714(D_80033cb4);
            func_80050dc0(water->inst, NULL, 0x09010000, 0);
            water->frame = *func_8003752c(water->objId);
            water->frame.pos.y = func_8005c7e0(water->frame.pos.x, water->frame.pos.z, &D_80128c28, NULL);
            water->frame.vel.x = water->frame.vel.y = water->frame.vel.z = 0.0f;
            water->ref = func_80037558(0xFFFF, water->objId);
            if (water->ref == 0xFFFF) {
                func_80036144(obj->id);
                return 1;
            }
            water->radius = water->inst->def->sphereScale * big;
            water->arc = (f32)fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f));
            water->arcSpeed = water->size.y;
            water->arcHeight = (f32)fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f));
            water->flag = 1;
            water->strength = 1.0f;
            break;
        case 1:
        case 2:
        case 3:
            water->inst = func_8004eb9c(D_80033cb4);
            func_80050dc0(water->inst, NULL, 0x09010000, 0);
            water->frame.pos = *p->pos;
            water->frame.fwd.x = 0.0f;
            water->frame.fwd.y = 0.0f;
            water->frame.fwd.z = 1.0f;
            water->frame.up.x = 0.0f;
            water->frame.up.y = 1.0f;
            water->frame.up.z = 0.0f;
            water->frame.vel.x = water->frame.vel.y = water->frame.vel.z = 0.0f;
            water->growth = p->grow;
            water->rate = p->invLife;
            water->age = 0.0f;
            if (water->type == 3) {
                water->tint = *p->dir;
            } else {
                water->tint.c[0] = 0xFF;
                water->tint.c[1] = 0xFF;
                water->tint.c[2] = 0xFF;
                water->tint.c[3] = 0xFF;
            }
            func_8004edac(water->inst, &water->tint);
            water->ref = 0xFFFF;
            water->radius = water->inst->def->sphereScale * big;
            if (water->type == 2 || water->type == 3) {
                water->arcHeight = p->extra;
                water->arc = func_80016ce0(water->size.y / water->arcHeight);
                water->arcSpeed = 3.1415927f - water->arc;
                water->flag = 0;
                water->strength = water->size.x + water->growth;
            }
            break;
        }
        func_80035a54(D_8012a144[0], obj);
        return 1;
    }
    case 2:
        if (water->ref != 0xFFFF) {
            func_80036498(water->ref);
        }
        if (water->inst != NULL) {
            switch (water->type) {
            case 0:
                func_8004f000(water->inst);
                break;
            case 1:
            case 2:
            case 3:
                func_8004f000(water->inst);
                break;
            }
        }
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;

        switch (water->type) {
        case 0:
            if (func_800375e8(water->ref) == 0xFFFF) {
                func_80036144(obj->id);
                return 1;
            }
            water->frame = *func_8003752c(water->objId);
            water->frame.fwd.x = 0.0f;
            water->frame.fwd.y = 0.0f;
            water->frame.fwd.z = 1.0f;
            water->frame.up.x = 0.0f;
            water->frame.up.y = 1.0f;
            water->frame.up.z = 0.0f;
            water->frame.pos.y = func_8005c7e0(water->frame.pos.x, water->frame.pos.z, &D_80128c28, NULL);
            water->flag = func_8005e338(water->frame.pos.x, water->frame.pos.z, &D_80128c28) != 0;
            if (!water->flag) {
                water->strength -= 2.0f * dt;
                if (water->strength <= 0.0f) {
                    water->strength = 0.0f;
                }
            } else {
                water->strength += dt;
                if (water->strength > 1.0f) {
                    water->strength = 1.0f;
                }
            }
            water->arc += dt;
            if (water->arc >= 1.0f) {
                water->arc -= 1.0f;
            }
            water->arcHeight += dt * 1.6f;
            if (water->arcHeight >= 1.0f) {
                water->arcHeight -= 1.0f;
            }
            water->size.y = water->arcSpeed + ((func_8002b2e0(2.0f * (water->arc * 3.1415927f)) + 1.0f) * 0.5f) * (2.0f * ((func_8002b2e0(2.0f * (water->arcHeight * 3.1415927f)) + 1.0f) * 0.5f));
            if (water->size.y <= 0.0f) {
                water->size.y = 0.0001f;
            }
            break;
        case 1:
        case 2:
        case 3:
            water->age += water->rate * dt;
            if (water->age < 1.0f) {
                water->size.x += water->growth * water->rate * dt;
                water->size.z += water->growth * water->rate * dt;
                water->tint.c[3] = (u8)(255.0f - water->age * 255.0f);
                func_8004edac(water->inst, &water->tint);
                if (water->type == 2 || water->type == 3) {
                    water->arc += water->arcSpeed * water->rate * dt;
                    water->size.y = func_8002b2e0(water->arc) * water->arcHeight;
                    if (water->size.y <= 0.0f) {
                        water->size.y = 0.01f;
                    }
                }
                if (water->type == 2) {
                    if (water->flag == 0 && water->age > 0.4f) {
                        Vec3f pos;
                        water->flag = 1;
                        pos.x = water->frame.pos.x;
                        pos.y = water->frame.pos.y - D_80127b78 - 0.05f;
                        pos.z = water->frame.pos.z;
                        func_80067050(&pos, NULL, NULL, 0.01f, water->strength * 0.6f, (1.0f / water->rate) * 2.2f);
                        return 1;
                    }
                }
                break;
            }
            func_80036144(obj->id);
            return 1;
        }
        return 1;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;

        switch (water->type) {
        case 0: {
            Vec3f v;
            v.x = water->size.x;
            v.y = water->size.y * water->strength;
            v.z = water->size.z;
            if (water->strength > 0.0f) {
                func_80051484(&water->inst->local, &water->frame, &v);
                func_8004f4f0(args->view, water->inst, &water->frame, water->radius);
            }
            break;
        }
        case 1:
        case 2:
        case 3:
            func_80051484(&water->inst->local, &water->frame, &water->size);
            func_8004f4f0(args->view, water->inst, &water->frame, water->radius);
            break;
        }
        return 1;
    }
    default:
        return 1;
    }
}
