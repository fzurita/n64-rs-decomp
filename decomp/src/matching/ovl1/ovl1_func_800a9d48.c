/* @rodata_f32 0x3e99999a=ovl1_D_800970f8 0x3f000000=ovl1_D_80097164 0x3f19999a=ovl1_D_80097168,ovl1_D_8009716c 0x3f333333=ovl1_D_80097170 0x42480000=ovl1_D_80097174 0x40000000=ovl1_D_80097178 */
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

typedef struct ReverbCfg {
    u16 f00;
    u16 f02;
    u8 pad04[0xE];
    u8 f12;
    u8 pad13[7];
    u8 f1A;
    u8 f1B;
    u8 f1C;
    u8 pad1D;
    u16 f1E;
    u16 f20;
    u16 f22;
    u16 f24;
} ReverbCfg;

typedef struct FlyObj {
    u8 pad00[8];
    u8 sound[0x44];
    u8 vol;
    u8 pad4D[3];
    Vec3 pos;
    u8 pad5C[0x34];
} FlyObj;

extern void func_80007ff0(void *, s32, s32);
extern void func_8001700c(void *, Mtx *);
extern void func_80017e4c(Mtx *, f32, f32, f32);
extern void func_800180f0(Mtx *, f32, f32, f32);
extern void func_8005afcc(s32, s32);
extern void func_8005b368(s32);
extern s32 func_8005b468(s32);
extern s32 func_800847e8(s32, s32, s32, s32);
extern void func_800864bc(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern void func_8008d91c(s32, s32, s32);
extern void func_8008df84(ReverbCfg *);
extern void sndAddListener(void *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, f32, f32, f32, s32, s32);

extern s32 D_801294f0;
extern u8 ovl1_D_800bdbb4[];
extern u8 *ovl1_D_800bdbb8[][4];
extern Mtx ovl1_D_800bfa60;
extern ReverbCfg ovl1_D_800bfa90;
extern u8 ovl1_D_800bfad0[];
extern s32 ovl1_D_800bfb58;
extern FlyObj ovl1_D_800bfbd0[];
extern u8 ovl1_D_800bfe4c[];

static __inline__ Mtx *Scroller_SetMatrix(f32 y) {
    func_800180f0(&ovl1_D_800bfa60, 0.625f, 0.625f, 1.0f);
    func_80017e4c(&ovl1_D_800bfa60, 0.0f, y, 0.0f);
    func_8001700c(ovl1_D_800bfe4c, &ovl1_D_800bfa60);
    return &ovl1_D_800bfa60;
}

void ovl1_func_800a9d48(u8 idx) {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 zero;
    Mtx *m = NULL;
    u8 i;

    func_80007ff0(&zero, 0, sizeof(Vec3));
    func_8005b368(2);
    func_8005afcc(D_801294f0, 2);
    func_8008d91c(0x7F, 0x32, 0xFE);
    func_8008d91c(0x78, 0x32, 0xFD);

    ovl1_D_800bfa90.f00 = 0xA0;
    ovl1_D_800bfa90.f1A = 1;
    ovl1_D_800bfa90.f02 = 0xA0;
    ovl1_D_800bfa90.f12 = 0x78;
    ovl1_D_800bfa90.f1B = 0x32;
    ovl1_D_800bfa90.f1C = 1;
    ovl1_D_800bfa90.f1E = 0x51E;
    ovl1_D_800bfa90.f20 = 0xF5C;
    ovl1_D_800bfa90.f22 = 0x1999;
    ovl1_D_800bfa90.f24 = 0x800;
    func_8008df84(&ovl1_D_800bfa90);

    ovl1_D_800bfb58 = func_800847e8(2, 2, func_8005b468(2), 0);

    for (i = 0; i < ovl1_D_800bdbb4[idx]; i++) {
        Vec3 *epos = &ovl1_D_800bfbd0[i].pos;
        u8 *name;
        m = Scroller_SetMatrix(0.0f);
        name = ovl1_D_800bdbb8[idx][i];
        if (name == NULL) {
            break;
        }
        switch (*name) {
        case 'a':
            func_800864bc(ovl1_D_800bfbd0[i].sound, epos, &zero, 10.0f, 0.3f, 0xF, 0xE, 0, 0);
            ovl1_D_800bfbd0[i].vol = 0x78;
            break;
        case 'x':
            func_800864bc(ovl1_D_800bfbd0[i].sound, epos, &zero, 10.0f, 0.5f, 0xF, 0xD, 0, 0);
            ovl1_D_800bfbd0[i].vol = 0x78;
            break;
        case 's':
            func_800864bc(ovl1_D_800bfbd0[i].sound, epos, &zero, 10.0f, 0.0f, 0xF, 0x12, 0x78, 0);
            ovl1_D_800bfbd0[i].vol = 0x5A;
            break;
        case 'v':
            func_800864bc(ovl1_D_800bfbd0[i].sound, epos, &zero, 10.0f, 0.3f, 0xF, 0x11, 0x78, 0);
            ovl1_D_800bfbd0[i].vol = 0x64;
            break;
        case 'y':
            func_800864bc(ovl1_D_800bfbd0[i].sound, epos, &zero, 10.0f, 0.3f, 0xF, 0x10, 0x78, 0);
            ovl1_D_800bfbd0[i].vol = 0x64;
            break;
        case 't':
            func_800866c0(ovl1_D_800bfbd0[i].sound, epos, &zero, 21.0f, 0.6f, 0xF, 6, 1, 0x7F, 0x28);
            ovl1_D_800bfbd0[i].vol = 0x7F;
            break;
        case 'f':
            func_800864bc(ovl1_D_800bfbd0[i].sound, epos, &zero, 12.0f, 0.6f, 0xF, 0x2D, 0x78, 0);
            ovl1_D_800bfbd0[i].vol = 0x78;
            break;
        case 'k':
            func_800864bc(ovl1_D_800bfbd0[i].sound, epos, &zero, 10.0f, 0.7f, 0xF, 0x6E, 0x5A, 0);
            ovl1_D_800bfbd0[i].vol = 0x6E;
            break;
        }
    }

    pos.x = m->m[9];
    pos.y = m->m[10];
    pos.z = m->m[11];
    fwd.x = m->m[2];
    fwd.y = m->m[5];
    fwd.z = m->m[8];
    up.x = -m->m[1];
    up.y = -m->m[4];
    up.z = -m->m[7];
    sndAddListener(ovl1_D_800bfad0, &pos, &fwd, &fwd, &up, 2.0f, 2.0f, 50.0f, 0, 0x7F);
}
