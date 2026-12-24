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
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vtx3s;

typedef struct {
    u8 pad0[0xE];
    s16 v0;
    s16 v1;
    u8 pad12[6];
    u16 u0;
    u16 pad1A;
    u16 u1;
    u16 pad1E;
    Color4 col;
} RadarTri;

typedef struct {
    u8 pad0[0x900];
    Vtx3s *verts;
    u8 pad904[0x3C];
    RadarTri *tri_ptr;
    s32 tri_cnt;
    u8 pad948[0xAF4 - 0x948];
    RadarTri tri_base;
    u8 padB18[0xDBC - 0xB18];
    f32 angle_center;
    f32 angle_half;
    f32 alpha;
    u8 padDC8[4];
    f32 flash_t;
} HudData;

extern f32 func_80016ce0(f32);
extern f32 func_80017dc0(f32, f32);
extern f32 func_8002b2e0(f32);

void ovl0_func_800b71c8(HudData *arg0, s32 arg1, f32 arg2, f32 arg3) {
    Color4 col;
    RadarTri *tri = &arg0->tri_base;
    Vtx3s *verts = arg0->verts;
    s32 count = 0;

    if (arg0->alpha > 0.0f) {
        f32 view_ang;
        f32 a0;
        f32 a1;
        f32 u_acc;
        f32 s0;
        f32 s1;
        f32 span;

        if (arg0->flash_t < 1.0f) {
            view_ang = (func_8002b2e0(2.0f * (arg0->flash_t * 3.0f) * 3.1415927f - 1.5707964f) + 1.0f) * 0.5f;
            col.r = (u8)(view_ang * 0.0f + 255.0f);
            col.g = (u8)(view_ang * 77.0f + 143.0f);
            col.b = (u8)(view_ang * 188.0f + 32.0f);
            view_ang = arg0->flash_t / (1.0f / 3.0f);
            if (view_ang < 1.0f) {
                col.a = (u8)(view_ang * 255.0f);
            } else {
                col.a = 0xFF;
            }
        } else {
            col.r = 0xFF;
            col.g = 0x8F;
            col.b = 0x20;
            col.a = 0xFF;
        }
        col.a = (u8)((f32)col.a * arg0->alpha);

        if (arg3 > 0.0f) {
            view_ang = func_80016ce0(arg2);
        } else {
            view_ang = 3.1415927f - func_80016ce0(arg2);
        }
        a0 = func_80017dc0((arg0->angle_center - arg0->angle_half) * 0.017453292f + 12.566371f - view_ang, 6.2831855f);
        a1 = func_80017dc0((arg0->angle_center + arg0->angle_half) * 0.017453292f + 12.566371f - view_ang, 6.2831855f);
        if (a1 < a0) {
            a1 += 6.2831855f;
        }
        a0 = a0 / 0.7853982f;
        a1 = a1 / 0.7853982f;
        u_acc = 0.0f;
        span = a1 - a0;
        while (a0 < a1) {
            f32 frac = a0 + 0.5f;
            s32 i0;
            frac = frac - (f32)(s32)frac;
            i0 = (s32)(a0 + 0.5f) % 8;

            tri->v0 = i0;
            tri->v1 = (i0 + 1) % 8;
            if (count == 0) {
                verts[8].x = (s16)((f32)verts[i0].x + (f32)(verts[(i0 + 1) % 8].x - verts[i0].x) * frac);
                verts[8].y = (s16)((f32)verts[i0].y + (f32)(verts[(i0 + 1) % 8].y - verts[i0].y) * frac);
                verts[8].z = (s16)((f32)verts[i0].z + (f32)(verts[(i0 + 1) % 8].z - verts[i0].z) * frac);
                tri->v0 = 8;
            }
                tri->u0 = (u16)((u_acc / span) * 4096.0f);
                u_acc += 1.0f - frac;
                if (u_acc > span) {
                    u_acc = span;
                }
                tri->u1 = (u16)((u_acc / span) * 4096.0f);
                a0 += 1.0f - frac;
                if (a0 > a1) {
                    frac = a1 + 0.5f;
                    frac = frac - (f32)(s32)frac;
                    verts[9].x = (s16)((f32)verts[i0].x + (f32)(verts[(i0 + 1) % 8].x - verts[i0].x) * frac);
                    verts[9].y = (s16)((f32)verts[i0].y + (f32)(verts[(i0 + 1) % 8].y - verts[i0].y) * frac);
                    verts[9].z = (s16)((f32)verts[i0].z + (f32)(verts[(i0 + 1) % 8].z - verts[i0].z) * frac);
                    a0 = a1;
                    tri->v1 = 9;
                }
            tri->col = col;
            tri--;
            count++;
            if (count >= 8) {
                break;
            }
        }
    }
    arg0->tri_ptr = tri + 1;
    arg0->tri_cnt = count + 8;
}
