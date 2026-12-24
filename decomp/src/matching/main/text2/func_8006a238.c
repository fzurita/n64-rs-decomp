/* @rodata_f32 0x3a83126f=D_80033f54,D_80033f74 0x3f800000=D_80033f58,D_80033f60 0x3d088889=D_80033f5c 0x40490fdb=D_80033f64 0x3f000000=D_80033f68 0x40400000=D_80033f6c 0x3e800000=D_80033f70 0x437f0000=D_80033f78 0x4f000000=D_80033f7c 0x43800000=D_80033f80 */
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

typedef struct {
    u8 pad_0[0x4];
    void *data;
    u8 pad_1[0xE];
    u16 id;
} Obj_8006a238;

typedef struct {
    Vec3 *pos;
    f32 f_0x4;
    f32 f_0x8;
    f32 f_0xC;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1C;
    f32 f_0x20;
} Init_8006a238;

typedef struct {
    void *cam;
    u8 pad_0[0x14];
    Vec3 cam_pos;
    u8 pad_1[0x24];
    void *f_0x48;
} Draw_8006a238;

typedef struct {
    void *next;
    void *prev;
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad_0[0x2];
    s16 f_0x10;
    u16 f_0x12;
    u8 pad_1[0x8];
    s32 f_0x1C;
    f32 f_0x20;
    f32 f_0x24;
    s16 f_0x28;
    s16 f_0x2A;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    Vec3 pos;
    f32 f_0x3C;
    f32 f_0x40;
    f32 f_0x44;
    f32 f_0x48;
    f32 f_0x4C;
    f32 f_0x50;
    f32 f_0x54;
    f32 f_0x58;
    f32 f_0x5C;
    f32 f_0x60;
    f32 f_0x64;
} State_8006a238;

typedef struct {
    u8 pad[0x20];
    u16 f_0x20;
} G801217d8;

typedef struct {
    u8 pad[0x24];
    Vec3 pos;
} Sub801298ec;

typedef struct {
    u8 pad[0x28];
    Sub801298ec sub;
} G801298ec;

extern u8 func_8001780c(void *, void *, Vec3 *, f32, void *);
extern f32 func_80025000(f32);
extern void func_80035a54(u16, Obj_8006a238 *);
extern void func_80036144(u16);
extern G801217d8 *D_801217d8;
extern G801298ec *D_801298ec;
extern u16 D_8012a144;

s32 func_8006a238(Obj_8006a238 *arg0, u16 arg1, void *arg2) {
    State_8006a238 *s0 = (State_8006a238 *)arg0->data;

    switch (arg1) {
    case 1: {
        Init_8006a238 *init = (Init_8006a238 *)arg2;
        s0->f_0x10 = 0x301;
        s0->r = 0xFF;
        s0->g = 0xFF;
        s0->b = 0xFF;
        s0->a = 0xFF;
        s0->sz = 0;
        s0->sy = 0;
        s0->sx = 0;
        s0->f_0x2A = 0;
        s0->f_0x28 = 0;
        s0->f_0x1C = 0;
        s0->f_0x3C = init->f_0x4;
        s0->f_0x44 = init->f_0x10;
        s0->f_0x12 = D_801217d8->f_0x20;
        s0->f_0x20 = 0.001f;
        s0->f_0x24 = 0.001f;
        s0->pos = *init->pos;
        s0->f_0x60 = 0.0f;
        s0->f_0x40 = init->f_0xC;
        s0->f_0x58 = 1.0f;
        s0->f_0x5C = 1.0f;
        s0->f_0x54 = init->f_0x8 - init->f_0x4;
        s0->f_0x50 = init->f_0x1C;
        s0->f_0x48 = init->f_0x14;
        s0->f_0x4C = init->f_0x18;
        s0->f_0x64 = init->f_0x20;
        if (s0->f_0x64 == 0.0f) {
            s0->f_0x64 = 0.033333335f;
        }
        func_80035a54(D_8012a144, arg0);
        return 1;
    }
    case 2:
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        s0->f_0x60 += s0->f_0x40 * dt;
        if (s0->f_0x60 < 1.0f) {
            s0->f_0x58 = s0->f_0x3C + ((1.0f - func_80025000(s0->f_0x60 * 3.1415927f * 0.5f)) * s0->f_0x54 * (s0->f_0x44 * 3.0f) * s0->f_0x48);
            s0->f_0x5C = s0->f_0x3C + ((1.0f - func_80025000(s0->f_0x60 * 3.1415927f * 0.5f)) * s0->f_0x54 * (s0->f_0x44 * 0.25f) * s0->f_0x4C);
            s0->f_0x20 = s0->f_0x58;
            if (s0->f_0x20 < 0.001f) {
                s0->f_0x20 = 0.001f;
            }
            s0->f_0x24 = s0->f_0x5C;
            if (s0->f_0x24 < 0.001f) {
                s0->f_0x24 = 0.001f;
            }
            if (s0->f_0x60 > s0->f_0x64) {
                s0->a = (u8)((1.0f - s0->f_0x60) * (1.0f / s0->f_0x64) * 255.0f);
            }
            if (s0->f_0x50 > 0.0f) {
                f32 diff[3];
                Sub801298ec *sub = &D_801298ec->sub;
                diff[0] = sub->pos.x - s0->pos.x;
                diff[1] = sub->pos.y - s0->pos.y;
                diff[2] = sub->pos.z - s0->pos.z;
                s0->pos.x += diff[0] * s0->f_0x50 * dt;
                s0->pos.y += diff[1] * s0->f_0x50 * dt;
                s0->pos.z += diff[2] * s0->f_0x50 * dt;
            }
        } else {
            func_80036144(arg0->id);
            return 1;
        }
        break;
    }
    case 4: {
        Draw_8006a238 *draw = (Draw_8006a238 *)arg2;
        if (func_8001780c(draw->cam, NULL, &s0->pos, (s0->f_0x58 > s0->f_0x5C) ? s0->f_0x58 : s0->f_0x5C, NULL)) {
            void *head;
            s0->sx = (s16)((s0->pos.x - draw->cam_pos.x) * 256.0f);
            s0->sy = (s16)((s0->pos.y - draw->cam_pos.y) * 256.0f);
            s0->sz = (s16)((s0->pos.z - draw->cam_pos.z) * 256.0f);
            head = *(void **)((u8 *)draw->f_0x48 + 0x20);
            s0->next = head;
            if (head != NULL) {
                *(void **)((u8 *)head + 0x4) = s0;
            }
            s0->prev = NULL;
            *(void **)((u8 *)draw->f_0x48 + 0x20) = s0;
            break;
        }
        return 1;
    }
    default:
        return 1;
    }
    return 1;
}
