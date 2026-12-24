/* @rodata_f32 0x40a00000=ovl1_D_8009717c 0x3f800000=ovl1_D_80097180 0x4f000000=ovl1_D_80097184 */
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

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Mtx {
    f32 m[12];
} Mtx;

typedef struct SndEmit {
    u8 pad00[0x4C];
    u8 vol;
    u8 pad4D[3];
    Vec3 pos;
    u8 pad5C[0xC];
    Vec3 prevPos;
    u8 pad74[0x1C];
} SndEmit;

extern void func_8001700c(void *, Mtx *);
extern void func_80017e4c(Mtx *, f32, f32, f32);
extern void func_800180f0(Mtx *, f32, f32, f32);
extern void sndUpdateEmitter(void *, Vec3 *, Vec3 *, u8);
extern void sndUpdateListener(void *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, s32);

extern u8 ovl1_D_800bdbb4[];
extern f32 ovl1_D_800bdc48;
extern Mtx ovl1_D_800bfa60;
extern Vec3 ovl1_D_800bfac0;
extern u8 ovl1_D_800bfad0[];
extern SndEmit ovl1_D_800bfbd0[];
extern u8 ovl1_D_800bfe4c[];

static __inline__ void vec_sub(Vec3 *out, Vec3 *a, Vec3 *b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ Mtx *Scroller_SetMatrix(f32 y) {
    func_800180f0(&ovl1_D_800bfa60, 0.625f, 0.625f, 1.0f);
    func_80017e4c(&ovl1_D_800bfa60, 0.0f, y, 0.0f);
    func_8001700c(ovl1_D_800bfe4c, &ovl1_D_800bfa60);
    return &ovl1_D_800bfa60;
}

void ovl1_func_800aa278(f32 dt, f32 yOff, u32 group) {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
    Mtx *m;
    u16 i;

    ovl1_D_800bdc48 = (yOff != 0.0f) ? (ovl1_D_800bdc48 + (dt / 5.0f)) : 0.0f;
    if (ovl1_D_800bdc48 >= 1.0f) {
        ovl1_D_800bdc48 = 1.0f;
    }

    m = Scroller_SetMatrix(yOff);

    pos.x = m->m[9];
    pos.y = m->m[10];
    pos.z = m->m[11];

    if (dt > 0.0f) {
        vel.x = (pos.x - ovl1_D_800bfac0.x) / dt;
        vel.y = (pos.y - ovl1_D_800bfac0.y) / dt;
        vel.z = (pos.z - ovl1_D_800bfac0.z) / dt;
    } else {
        vel.z = 0.0f;
        vel.y = vel.z;
        vel.x = vel.y;
    }

    ovl1_D_800bfac0 = pos;

    fwd.x = m->m[2];
    fwd.y = m->m[5];
    fwd.z = m->m[8];

    up.x = -m->m[1];
    up.y = -m->m[4];
    up.z = -m->m[7];

    sndUpdateListener(ovl1_D_800bfad0, &pos, &vel, &fwd, &up, 0x7F);

    for (i = 0; i < ovl1_D_800bdbb4[group & 0xFF]; i++) {
        Vec3 evel;
        vec_sub(&evel, &ovl1_D_800bfbd0[i].pos, &ovl1_D_800bfbd0[i].prevPos);
        ovl1_D_800bfbd0[i].prevPos = ovl1_D_800bfbd0[i].pos;
        sndUpdateEmitter((u8 *)&ovl1_D_800bfbd0[i] + 8, &ovl1_D_800bfbd0[i].pos, &evel, (u8)((f32)ovl1_D_800bfbd0[i].vol * ovl1_D_800bdc48));
    }
}
