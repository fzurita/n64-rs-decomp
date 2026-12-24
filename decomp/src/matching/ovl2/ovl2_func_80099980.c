typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 r, g, b, a;
} Color4;

typedef struct {
    Color4 rgba;
    s32 word;
} CsFlashColor;

typedef struct {
    u32 kind;
    u32 frame;
    u32 arg[4];
} CsEvent;

typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u16 pad4C;
    u16 numEvents;
    f32 seconds;
    f32 fps;
    CsEvent events[200];
} CsScript;

typedef struct {
    u8 hidden;
    u8 pad1;
    u8 craft;
    u8 flags;
    u8 pad4[0x4C];
    void *instance;
    u8 pad54[0x14];
    f32 animSpeed;
    u32 pad6C;
    Vec3 pos;
    Vec3 prevPos;
    u8 world[0x30];
    u8 padB8[0x84];
} CsSlot;

typedef struct {
    const char *names[4];
} GunNames;

extern s16 func_80003b60(void);
extern void func_800188d0(Vec3 *);
extern void func_8003cb48(f32, f32);
extern s32 func_8004fbc4(void *, const char *, s32, f32 *, void *, s32);
extern void func_80051578(f32 *, void *);
extern void func_80055c10(s32, s32, f32 *, Vec3 *, u16, f32, f32);
extern void func_80056438(Vec3 *);
extern void func_80058ba0(Vec3 *, f32);
extern void *func_8005b468(u16);
extern void func_8005b934(s32, u8, f32, u16);
extern void func_80066b2c(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void func_80066e00(Vec3 *, f32, f32);
extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
extern void func_80067184(s32, Vec3 *, Vec3 *, CsFlashColor *, f32, f32, f32, f32);
extern void func_8006c0a0(Vec3 *, u16, f32, u8);
extern void func_8006c388(Vec3 *, f32, f32, f32, f32, f32);
extern void sndSeqVolume(u8, u16, s32, u8);
extern s32 func_800847e8(u16, u16, void *, void *);
extern void func_8008d91c(u8, u16, s32);
extern s32 func_8008db88(u16, u8, u8);
extern void func_8008dc34(s32);
extern void ovl2_func_8009bc50(CsEvent *);
extern void ovl2_func_8009d73c(u8, u8, void *, void *);
extern void ovl2_func_8009fbb0(u16, f32, f32, f32);
extern void ovl2_func_8009ff10(u8);
extern s32 ovl2_func_800a001c(u16);
extern void ovl2_func_800a006c(s32);
extern u8 ovl2_func_800a02b0(void *, const char *, s32);

extern const Vec3 ovl2_D_800962a0;
extern const Color4 ovl2_D_800962ac;
extern const GunNames ovl2_D_800962c0;
extern const Vec3 ovl2_D_800962d0;
extern u32 ovl2_D_800a069c;
extern u16 ovl2_D_800a069e;
extern u16 ovl2_D_800a06c8[];
extern u16 ovl2_D_800a0794[];
extern u8 ovl2_D_800a1990;
extern u8 ovl2_D_800a1af4;
extern u8 ovl2_D_800a1afc;
extern u16 ovl2_D_800a1b00;
extern u16 ovl2_D_800a1b02;
extern u16 ovl2_D_800a1b04;
extern CsSlot *ovl2_D_800a28e0;
extern s32 ovl2_D_800a29f0[4];
extern s32 ovl2_D_800a2a00[4];
extern u8 ovl2_D_800a2a10;
extern s32 D_80121740;

u8 ovl2_func_80099980(CsScript *script, u32 id, u8 a, f32 b, u8 c) {
    Vec3 up;
    CsFlashColor color;
    Vec3 dir;
    Vec3 vel;
    GunNames names;
    Vec3 params;
    f32 frame[12];
    u8 result;
    u32 k;

    up = ovl2_D_800962a0;
    color.rgba = ovl2_D_800962ac;
    result = a;

    while (ovl2_D_800a1b00 < 200) {
        CsEvent *ev;
        if (id < script->events[ovl2_D_800a1b00].frame) {
            break;
        }
        ev = &script->events[ovl2_D_800a1b00];
        switch (ev->kind) {
        case 0:
            if (c == 0) {
                func_8005b934(ev->arg[0], (ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1], 0.0f, 3);
            }
            break;
        case 4:
            result = (u8)ev->arg[0];
            ovl2_D_800a1990 = 3;
            break;
        case 3:
            if (c == 0) {
                ev->arg[3] &= 3;
                ovl2_D_800a2a00[ev->arg[3]] = func_8008db88(
                    ovl2_D_800a06c8[ev->arg[0]],
                    (ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1],
                    (ev->arg[2] == 0) ? 0x40 : (u8)ev->arg[2]
                );
            }
            break;
        case 5: {
            f32 scale = (ev->arg[1] == 0) ? 1.0f : ((f32)ev->arg[1] / 500.0f);
            switch (ev->arg[2]) {
            case 0:
                func_80058ba0(&ovl2_D_800a28e0[ev->arg[0]].pos, scale);
                func_80056438(&ovl2_D_800a28e0[ev->arg[0]].pos);
                break;
            case 1:
                func_8006c0a0(&ovl2_D_800a28e0[ev->arg[0]].pos, 0xFFFF, scale, 0);
                break;
            case 2:
                func_80067184(0, &ovl2_D_800a28e0[ev->arg[0]].pos, &up, &color, 0.5f, scale, 1.5f, 0.7f);
                scale *= 0.9f;
                func_80067184(0, &ovl2_D_800a28e0[ev->arg[0]].pos, &up, &color, 0.5f, scale, 1.5f, 1.4f);
                scale *= 0.9f;
                func_80067184(0, &ovl2_D_800a28e0[ev->arg[0]].pos, &up, &color, 0.5f, scale, 1.5f, 2.1f);
                break;
            case 3: {
                for (k = 0; k < 8; k++) {
                    f32 spin, life;
                    func_80066b2c(&dir, &vel, 1.0f, 0xF, 0x4B, k * 0x2D);
                    func_80066e00(&vel, 0.3f, 0.8f);
                    spin = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f) + 14.0f;
                    life = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 256.0f) + 0.7f;
                    func_80066e84(&ovl2_D_800a28e0[ev->arg[0]].pos, &vel, spin, life, 0.8f);
                }
                break;
            }
            case 4:
                func_8006c388(&ovl2_D_800a28e0[ev->arg[0]].pos, scale / 10.0f, scale, scale / 10.0f, scale, 1.0f);
                break;
            }
            break;
        }
        case 7:
            ovl2_D_800a28e0[ev->arg[0]].hidden = 1;
            if (ev->arg[0] < script->numObjects) {
                ovl2_func_8009ff10((u8)ev->arg[0]);
            }
            break;
        case 6:
            ovl2_D_800a28e0[ev->arg[0]].hidden = 0;
            break;
        case 1:
            ev->arg[2] &= 3;
            if (ovl2_D_800a29f0[ev->arg[2]] == -1) {
                u16 song = ovl2_D_800a0794[ev->arg[0] * 2];
                s32 grp = ovl2_func_800a001c(song);
                s32 seq = func_800847e8((u16)grp, song, func_8005b468(song), NULL);
                if (seq != -1) {
                    ovl2_D_800a29f0[ev->arg[2]] = seq;
                    sndSeqVolume((ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1], ovl2_D_800a069e, ovl2_D_800a29f0[ev->arg[2]], 0);
                    ovl2_D_800a2a10 = (ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1];
                }
            }
            break;
        case 2:
            ev->arg[0] &= 3;
            if (ovl2_D_800a29f0[ev->arg[0]] != -1) {
                sndSeqVolume(0, ovl2_D_800a069e, ovl2_D_800a29f0[ev->arg[0]], 1);
                ovl2_D_800a29f0[ev->arg[0]] = -1;
            }
            break;
        case 8:
            if (ev->arg[1] < 0xF) {
                f32 speed;

                names = ovl2_D_800962c0;
                params = ovl2_D_800962d0;
                if (ovl2_D_800a28e0[ev->arg[0]].instance != NULL) {
                    speed = (ev->arg[2] == 0) ? 2.5f : ((f32)ev->arg[2] / 10.0f);
                    if (ev->arg[1] == 0xD) {
                        func_80051578(frame, ovl2_D_800a28e0[ev->arg[0]].world);
                        frame[9] = 0.0f;
                        frame[10] = 0.0f;
                        frame[11] = 0.0f;
                        frame[0] += 0.0f;
                        frame[1] += 0.1f;
                        frame[2] += 0.0f;
                        func_80055c10(ev->arg[1], 0xFFFF, frame, &params, 1, speed, 1.0f);
                    } else {
                        if (D_80121740 == 0x13) {
                            params.x *= 2.0f;
                            params.y *= 2.0f;
                            params.z *= 2.0f;
                        }
                        for (k = 0; k < 8; k++) {
                            if (ovl2_func_800a02b0(ovl2_D_800a28e0[ev->arg[0]].instance, names.names[k >> 1], k & 1) &&
                                func_8004fbc4(ovl2_D_800a28e0[ev->arg[0]].instance, names.names[k >> 1], k & 1, frame, NULL, 0) != 0) {
                                frame[9] = 0.0f;
                                frame[10] = 0.0f;
                                frame[11] = 0.0f;
                                if (ovl2_D_800a28e0[ev->arg[0]].craft == 0xB) {
                                    frame[4] = 0.5f;
                                    func_800188d0((Vec3 *)&frame[3]);
                                }
                                func_80055c10(ev->arg[1], 0xFFFF, frame, &params, 1, speed, 1.0f);
                            }
                        }
                    }
                    if (ev->arg[3] != 0) {
                        func_8008db88((u16)ev->arg[3], 0x7F, 0x40);
                    }
                }
            }
            break;
        case 9:
            ovl2_D_800a069c = ev->arg[0];
            break;
        case 10:
            ovl2_D_800a1afc = 1;
            break;
        case 11:
            if (ev->arg[2] != 0) {
                ovl2_func_8009fbb0(
                    (u16)ev->arg[0],
                    (f32)ev->arg[1],
                    b,
                    (f32)(id + ev->arg[2]) / (script->fps * script->seconds)
                );
            }
            break;
        case 12:
            if (ovl2_D_800a2a00[ev->arg[0]] != -1) {
                func_8008dc34(ovl2_D_800a2a00[ev->arg[0]]);
                ovl2_D_800a2a00[ev->arg[0]] = -1;
            }
            break;
        case 13:
            ovl2_D_800a28e0[ev->arg[0]].animSpeed = (f32)ev->arg[1] / 10.0f;
            break;
        case 14:
            func_8008d91c((u8)ev->arg[0], (u16)ev->arg[1], 0xFD);
            break;
        case 15:
            ovl2_func_8009bc50(ev);
            break;
        case 16:
            ovl2_func_8009d73c((u8)ev->arg[0], (u8)ev->arg[1], NULL, NULL);
            break;
        case 17:
            func_8003cb48((f32)ev->arg[0], (f32)ev->arg[1]);
            break;
        case 19:
            ovl2_D_800a1b02 = (u16)ev->arg[0];
            break;
        case 20:
            ovl2_func_800a006c(3);
            break;
        case 21:
            ovl2_D_800a1b04 = (u16)ev->arg[0];
            break;
        case 22:
            ovl2_D_800a1af4 = (ev->arg[0] != 0);
            break;
        }
        ovl2_D_800a1b00++;
        if (ovl2_D_800a1b00 == script->numEvents) {
            break;
        }
    }
    return result;
}
