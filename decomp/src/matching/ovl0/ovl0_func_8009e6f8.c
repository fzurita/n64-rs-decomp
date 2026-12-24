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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[12];
} Mat3x4;

typedef struct {
    Vec3f pos;
    u8 pad[0x24];
} LegFrame;

typedef struct {
    Vec3f pos;
    f32 fallSpeed;
    Mat3x4 mat;
    u8 pad40[0xF4 - 0x40];
    u8 active;
    u8 settled;
    u8 padF6[2];
} TowSegment;

typedef struct {
    u8 state;
    u8 head;
    u8 count;
    u8 hasAnchor;
    Vec3f hook;
    u8 pad10[0x30];
    Vec3f end;
    f32 endFallSpeed;
} TowCable;

extern void func_80013c14(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern void ovl0_func_8009e660(TowCable *);

extern Vec3f ovl0_D_800fb260;
extern TowSegment *ovl0_D_800fd2d0;
extern TowCable ovl0_D_800fd2d8;
extern s32 D_80128c28;

static __inline__ void call_180f0(Mat3x4 *s, f32 w, f32 len) {
    func_800180f0(s, w, w, len);
}

static __inline__ void TowCable_SegmentMatrix(TowSegment *seg, Vec3f *d, f32 len, Vec3f *pos, Mat3x4 *m, Mat3x4 *s, Vec3f *r, Vec3f *u) {
    m->m[9] = pos->x;
    m->m[10] = pos->y;
    m->m[11] = pos->z;
    m->m[2] = d->x;
    m->m[5] = d->y;
    m->m[8] = d->z;
    func_80013f98(r, &ovl0_D_800fb260, d);
    func_800188d0(r);
    m->m[0] = r->x;
    m->m[3] = r->y;
    m->m[6] = r->z;
    func_80013f98(u, d, r);
    m->m[1] = u->x;
    m->m[4] = u->y;
    m->m[7] = u->z;
    call_180f0(s, 0.00065f, len);
    func_80013c14(m, s, &seg->mat);
}

void ovl0_func_8009e6f8(Vec3f *hook, LegFrame *legs, f32 dt) {
    Vec3f d;
    Vec3f bd;
    Mat3x4 m;
    Mat3x4 s;
    Vec3f r;
    Vec3f u;
    TowCable *tc = &ovl0_D_800fd2d8;
    f32 len;
    s32 i;
    s32 idx;
    u8 released;
    u8 state = tc->state;

    switch (state) {
    case 1:
        if (tc->hasAnchor != 0) {
            tc->hasAnchor = 0;
        }
        d.x = tc->hook.x - hook->x;
        d.y = tc->hook.y - hook->y;
        d.z = tc->hook.z - hook->z;
        len = func_800188a4(&d);
        if (len != 0.0f) {
            d.x /= len;
            d.y /= len;
            d.z /= len;
            TowCable_SegmentMatrix(&ovl0_D_800fd2d0[0], &d, len, hook, &m, &s, &r, &u);
            ovl0_D_800fd2d0[0].pos = *hook;
            ovl0_D_800fd2d0[0].fallSpeed = 0.0f;
            ovl0_D_800fd2d0[0].settled = 0;
            ovl0_D_800fd2d0[0].active = 1;
            tc->count = 1;
            tc->state = 2;
        }
        return;

    case 2:
        if (tc->hasAnchor != 0) {
            tc->hasAnchor = 0;
        }
        d.x = ovl0_D_800fd2d0[tc->head].pos.x - hook->x;
        d.y = ovl0_D_800fd2d0[tc->head].pos.y - hook->y;
        d.z = ovl0_D_800fd2d0[tc->head].pos.z - hook->z;
        len = func_800188a4(&d);
        if (len != 0.0f) {
            ovl0_D_800fd2d0[tc->head].active = 1;
            d.x /= len;
            d.y /= len;
            d.z /= len;
        }
        if (ovl0_D_800fd2d0[tc->head].active != 0) {
            TowCable_SegmentMatrix(&ovl0_D_800fd2d0[tc->head], &d, len, hook, &m, &s, &r, &u);
            if (len >= 0.33f) {
                tc->head = (tc->head + 1) % 60;
                if (tc->count < 60) {
                    tc->count++;
                }
                ovl0_D_800fd2d0[tc->head].pos = *hook;
                ovl0_D_800fd2d0[tc->head].fallSpeed = 0.0f;
                ovl0_D_800fd2d0[tc->head].settled = 0;
                ovl0_D_800fd2d0[tc->head].active = 0;
            }
        }
        /* fall through */

    case 3:
        if (legs == NULL) {
            return;
        }
        {
            f32 step = dt * 0.42f;
            for (i = 2; i < tc->count; i++) {
                idx = tc->head - i;
                if (idx < 0) {
                    idx += 60;
                }
                if (ovl0_D_800fd2d0[idx].active != 0) {
                    f32 best = 1000.0f;
                    s32 j;
                    for (j = 0; j < 4; j++) {
                        d.x = legs[j].pos.x - ovl0_D_800fd2d0[idx].pos.x;
                        d.y = legs[j].pos.y - ovl0_D_800fd2d0[idx].pos.y;
                        d.z = legs[j].pos.z - ovl0_D_800fd2d0[idx].pos.z;
                        len = func_800188a4(&d);
                        if (len < best) {
                            best = len;
                            bd = d;
                        }
                    }
                    if (best > 0.17f) {
                        f32 f = step / best;
                        ovl0_D_800fd2d0[idx].pos.x += bd.x * f;
                        ovl0_D_800fd2d0[idx].pos.y += bd.y * f;
                        ovl0_D_800fd2d0[idx].pos.z += bd.z * f;
                    }
                }
            }
        }
        i = 1;
        ovl0_func_8009e660(tc);
        released = 0;
        break;

    case 4:
        for (i = 0; i < tc->count; i++) {
            TowSegment *seg;
            idx = tc->head - i;
            if (idx < 0) {
                idx += 60;
            }
            seg = (TowSegment *)((s32)(idx * 0xF8) + (s32)ovl0_D_800fd2d0);
            if (seg->active != 0) {
                f32 h;
                seg->pos.y += seg->fallSpeed * dt;
                seg->fallSpeed += dt * 0.22f;
                h = func_8005c7e0(seg->pos.x, seg->pos.z, &D_80128c28, 0);
                if (h < seg->pos.y) {
                    ovl0_D_800fd2d0[idx].pos.y = h;
                    ovl0_D_800fd2d0[idx].settled = 1;
                }
            }
        }
        tc->end.y += tc->endFallSpeed * dt;
        tc->endFallSpeed += dt * 0.22f;
        {
            f32 h = func_8005c7e0(tc->end.x, tc->end.z, &D_80128c28, 0);
            if (h < tc->end.y) {
                tc->end.y = h;
            }
        }
        i = 0;
        released = 1;
        break;

    default:
        return;
    }

    {
        s32 unsettled = 0;
        for (; i < tc->count; i++) {
            idx = tc->head - i;
            if (idx < 0) {
                idx += 60;
            }
            if (ovl0_D_800fd2d0[idx].active != 0) {
                if (i != 0) {
                    s32 prev = (1 - i) + tc->head;
                    if (prev < 0) {
                        prev += 60;
                    }
                    d.x = ovl0_D_800fd2d0[prev].pos.x - ovl0_D_800fd2d0[idx].pos.x;
                    d.y = ovl0_D_800fd2d0[prev].pos.y - ovl0_D_800fd2d0[idx].pos.y;
                    d.z = ovl0_D_800fd2d0[prev].pos.z - ovl0_D_800fd2d0[idx].pos.z;
                } else {
                    d.x = tc->end.x - ovl0_D_800fd2d0[idx].pos.x;
                    d.y = tc->end.y - ovl0_D_800fd2d0[idx].pos.y;
                    d.z = tc->end.z - ovl0_D_800fd2d0[idx].pos.z;
                }
                unsettled |= (ovl0_D_800fd2d0[idx].settled == 0);
                len = func_800188d0(&d);
                TowCable_SegmentMatrix(&ovl0_D_800fd2d0[idx], &d, len, &ovl0_D_800fd2d0[idx].pos, &m, &s, &r, &u);
            }
        }
        if (unsettled == 0 && released) {
            tc->state = 0;
        }
    }
}
