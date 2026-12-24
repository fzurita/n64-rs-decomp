/* @rodata_f32 0x42480000=ovl2_D_80096448 0x3fc00000=ovl2_D_8009644c 0x4f000000=ovl2_D_80096450 0x3f800000=ovl2_D_80096454 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 m[3][3];
    Vec3 t;
} HalMatrix;

typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
} CsScript;

typedef struct {
    u8 hidden;
    u8 pad1[2];
    u8 flags;
    u8 pad4[0x6C];
    Vec3 pos;
    Vec3 prevPos;
    u8 pad88[0x34];
    u8 sound[0x44];
    u8 volume;
    u8 pad101[0x3B];
} CsSlot;

extern f32 func_800188a4(Vec3 *);
extern void func_80086234(void *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, s32);
extern void func_80086958(void *, Vec3 *, Vec3 *, u8);

extern CsSlot *ovl2_D_800a28e0;
extern Vec3 ovl2_D_800a2a20;
extern u8 ovl2_D_800a2a30[0x88];

void ovl2_func_8009b184(CsScript *script, HalMatrix *view, f32 dt) {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
    Vec3 ev;
    f32 len;
    u16 i;

    pos.x = view->t.x;
    pos.y = view->t.y;
    pos.z = view->t.z;
    if (dt > 0.0f) {
        vel.x = (pos.x - ovl2_D_800a2a20.x) / dt;
        vel.y = (pos.y - ovl2_D_800a2a20.y) / dt;
        vel.z = (pos.z - ovl2_D_800a2a20.z) / dt;
    } else {
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
    }
    ovl2_D_800a2a20 = pos;
    len = func_800188a4(&vel);
    if (len > 50.0f) {
        f32 scale = 50.0f / (len * 1.5f);
        vel.x *= scale;
        vel.y *= scale;
        vel.z *= scale;
    }
    fwd.x = view->m[0][2];
    fwd.y = view->m[1][2];
    fwd.z = view->m[2][2];
    up.x = -view->m[0][1];
    up.y = -view->m[1][1];
    up.z = -view->m[2][1];
    func_80086234(ovl2_D_800a2a30, &pos, &vel, &fwd, &up, 0x7F);

    for (i = 0; i < script->numObjects; i++) {
        if (ovl2_D_800a28e0[i].flags & 2) {
            f32 vol = (ovl2_D_800a28e0[i].hidden == 1) ? 0.0f : (f32)ovl2_D_800a28e0[i].volume;
            CsSlot *slot = (CsSlot *)((u32)(i * sizeof(CsSlot)) + (u32)ovl2_D_800a28e0);
            Vec3 *sp = &slot->pos;
            Vec3 *sprev = &slot->prevPos;
            ev.x = sp->x - sprev->x;
            ev.y = sp->y - sprev->y;
            ev.z = sp->z - sprev->z;
            if (dt > 0.0f) {
                f32 invDt = 1.0f / dt;
                ev.x *= invDt;
                ev.y *= invDt;
                ev.z *= invDt;
            }
            func_80086958(slot->sound, sp, &ev, (u8)(u32)vol);
            ovl2_D_800a28e0[i].prevPos = ovl2_D_800a28e0[i].pos;
        }
    }
}
