/* @rodata_f32 0x3f800000=ovl1_D_800967b4 0x3f000000=ovl1_D_800967b8 0x41100000=ovl1_D_800967bc 0x41300000=ovl1_D_800967c0 0xc1600000=ovl1_D_800967c4 0x41600000=ovl1_D_800967c8 0x3fa2c711=ovl1_D_800967cc 0xc2480000=ovl1_D_800967d0 0x42480000=ovl1_D_800967d4 0x40400000=ovl1_D_800967d8 */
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
    u8 pad0[0x28];
    s32 mtx[16];
} ModelInst;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} SplineObj;

typedef struct {
    s32 f00;
    ModelInst *inst;
    SplineObj *spline;
    Vec3 pos;
    Vec3 rot;
    Vec3 vel;
    Vec3 prevPos;
    f32 scale;
    u16 flags;
    u8 pad42[0x1CA];
    s32 glow;
    u8 f210[0xC];
    f32 splineT;
    f32 splineDur;
    f32 f224;
    u8 emitter[8];
    s32 emitterActive;
    u8 pad234[0x38];
    u16 pitch;
    u16 dir;
    u8 pad270[3];
    u8 vol;
    u8 pad274[4];
} HangarEntry;

extern s32 func_80017e4c(void *, f32, f32, f32);
extern s32 func_80017edc(void *, f32);
extern s32 func_80017f78(void *, f32);
extern s32 func_80018014(void *, f32);
extern s32 func_800180f0(void *, f32, f32, f32);
extern f32 func_8002b2e0(f32);
extern s32 func_8004b780(s32, s32 *, f32);
extern s32 func_8005a480(void *, void *, Vec3 *, Vec3 *, f32, f32, f32);
extern s32 func_8005acf4(void *, void *, Vec3 *, Vec3 *, f32);
extern s32 func_80086458(void *);
extern s32 sndUpdateEmitter(void *, Vec3 *, Vec3 *, u8);
extern s32 sndFXPitchbend(s32, u16);
extern void ovl1_func_8009a300(u16);
extern f32 ovl1_D_800bd728;
extern s32 ovl1_D_800bd72c;
extern f32 ovl1_D_800be964;
extern f32 ovl1_D_800be968;
extern u8 ovl1_D_800bea2e;
extern u8 ovl1_D_800bea2f;
extern u8 ovl1_D_800bea44;
extern f32 ovl1_D_800bea6c;
extern u16 ovl1_D_800beda2;
extern u16 ovl1_D_800beda8;
extern u16 ovl1_D_800bedaa;
extern u16 ovl1_D_800bedac;
extern u16 ovl1_D_800bedb2;
extern u16 ovl1_D_800bedb6;
extern HangarEntry *ovl1_D_800bedbc;

void ovl1_func_8009ebf8(void) {
    u32 i;

    for (i = 0; i < ovl1_D_800beda2; i++) {
        if (!(ovl1_D_800bedbc[i].flags & 2)) {
            ovl1_D_800bedbc[i].prevPos = ovl1_D_800bedbc[i].pos;
            func_800180f0(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].scale, ovl1_D_800bedbc[i].scale, ovl1_D_800bedbc[i].scale);
            if (ovl1_D_800bedbc[i].splineDur > 0.0f) {
                if (!(ovl1_D_800bedbc[i].flags & 1)) {
                    f32 t = ovl1_D_800bedbc[i].splineT / ovl1_D_800bedbc[i].splineDur;
                    ovl1_D_800bedbc[i].splineT += ovl1_D_800be964;
                    if (t >= 1.0f) {
                        ovl1_D_800bedbc[i].splineT -= ovl1_D_800bedbc[i].splineDur;
                        t = ovl1_D_800bedbc[i].splineT / ovl1_D_800bedbc[i].splineDur;
                        func_8005acf4(ovl1_D_800bedbc[i].f210, &ovl1_D_800bedbc[i].spline->f10, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].rot, t);
                    }
                    func_8005a480(ovl1_D_800bedbc[i].f210, &ovl1_D_800bedbc[i].spline->f10, &ovl1_D_800bedbc[i].pos, &ovl1_D_800bedbc[i].rot, ovl1_D_800bedbc[i].f224, ovl1_D_800bedbc[i].scale, t);
                } else {
                    f32 amp = (i == ovl1_D_800bea44) ? ovl1_D_800bd728 : 0.5f;
                    if (ovl1_D_800bedbc[i].flags & 0x400) {
                        func_80018014(ovl1_D_800bedbc[i].inst->mtx, amp * func_8002b2e0(ovl1_D_800be968 / 9.0f));
                        func_80017edc(ovl1_D_800bedbc[i].inst->mtx, amp * func_8002b2e0(ovl1_D_800be968 / 11.0f));
                    }
                }
                func_80018014(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.z);
                func_80017edc(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.x);
                func_80017f78(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.y);
            } else {
                if (i == ovl1_D_800beda8) {
                    ovl1_D_800bedbc[i].pos.x += 2.0f * (ovl1_D_800bedbc[i].dir ? -ovl1_D_800be964 : ovl1_D_800be964);
                    if (((ovl1_D_800bedbc[i].pos.x < -14.0f) && ovl1_D_800bedbc[i].dir) || ((ovl1_D_800bedbc[i].pos.x > 14.0f) && !ovl1_D_800bedbc[i].dir)) {
                        ovl1_D_800bedbc[i].dir = ~ovl1_D_800bedbc[i].dir;
                    }
                } else if ((i == ovl1_D_800bedaa) || (i == ovl1_D_800bedac)) {
                    ovl1_D_800bedbc[i].pos.x -= ovl1_D_800be964 / 1.2717f;
                    if (ovl1_D_800bedbc[i].pos.x < -50.0f) {
                        ovl1_D_800bedbc[i].pos.x = 50.0f;
                    }
                }
                func_80017edc(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.x);
                func_80017f78(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.y);
                func_80018014(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].rot.z);
            }
            func_80017e4c(ovl1_D_800bedbc[i].inst->mtx, ovl1_D_800bedbc[i].pos.x, ovl1_D_800bedbc[i].pos.y, ovl1_D_800bedbc[i].pos.z);
            if (ovl1_D_800bedbc[i].flags & 1) {
                if (ovl1_D_800bedbc[i].flags & 0x200) {
                    func_8004b780(ovl1_D_800bedbc[i].glow, &ovl1_D_800bd72c, (i == ovl1_D_800bea44) ? ovl1_D_800bea6c : 3.0f);
                }
                if (ovl1_D_800bedbc[i].emitterActive != 0) {
                    Vec3 *pos;
                    Vec3 *vel;
                    Vec3 *prev;
                    sndFXPitchbend(func_80086458(ovl1_D_800bedbc[i].emitter), ovl1_D_800bedbc[i].pitch);
                    ovl1_D_800bedbc[i].vel.x = ovl1_D_800bedbc[i].pos.x - ovl1_D_800bedbc[i].prevPos.x;
                    pos = &ovl1_D_800bedbc[i].pos;
                    vel = &ovl1_D_800bedbc[i].vel;
                    prev = &ovl1_D_800bedbc[i].prevPos;
                    vel->y = pos->y - prev->y;
                    vel->z = pos->z - prev->z;
                    sndUpdateEmitter(ovl1_D_800bedbc[i].emitter, pos, vel, ovl1_D_800bedbc[i].vol);
                }
            }
            if ((i != ovl1_D_800bedb2) || (ovl1_D_800bea2e != 0)) {
                if (((i != ovl1_D_800bedb6) || (ovl1_D_800bea2f != 0)) && !(ovl1_D_800bedbc[i].flags & 0x800)) {
                    ovl1_func_8009a300(i);
                }
            }
        }
    }
}
