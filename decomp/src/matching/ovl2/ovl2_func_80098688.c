/* @rodata_f32 0x40c00000=ovl2_D_80096268 0x40600000=ovl2_D_8009626c 0x3e800000=ovl2_D_80096270 0x3e638e39=ovl2_D_80096274 0x3f800000=ovl2_D_80096278 */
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
    u32 d[3];
} CsKey;

typedef union {
    s32 track;
    f32 value;
} CsValue;

typedef struct {
    char name[0x1F];
    u8 flags;
    CsValue pos[3];
    CsValue scale;
    CsValue axis[3];
    CsValue angle;
    CsValue pivot[3];
} CsObject;

typedef struct {
    u8 pad0[0x13D8];
    CsObject objects[0x3C];
    u8 pad25A8[4];
    CsKey keys[1];
} CsScript;

typedef struct {
    u8 pad0[2];
    u8 craft;
    u8 pad3[0x61];
    f32 scale;
    u8 pad68[0xD4];
} CsSlot;

typedef struct {
    u8 pad0[0x54];
    f32 scale;
    u32 pad58;
} CraftInfo;

extern void func_80017e4c(void *, f32, f32, f32);
extern void func_80017e80(void *, f32, f32, f32);
extern void func_80017f78(void *, f32);
extern void func_800180b0(void *, f32, f32, f32);
extern void func_800183d4(void *, Vec3 *, f32);
extern void func_80018768(void *, void *);
extern void ovl2_func_800978d4(CsKey *, f32 *, f32, f32, s32);
extern u8 ovl2_func_800a026c(const char *, const char *, s32);

extern const char ovl2_D_80096264[];
extern CraftInfo ovl2_D_800a090c[];
extern Vec3 ovl2_D_800a1930;
extern f32 ovl2_D_800a1b10;
extern CsSlot *ovl2_D_800a28e0;

Vec3 *ovl2_func_80098688(CsScript *script, u8 id, void *m, f32 t) {
    f32 axis[3];
    f32 pivot[3];
    f32 q[4];
    f32 scale;
    f32 angle;
    CsObject *rec = &script->objects[id];

    if (rec->flags & 0x40) {
        ovl2_func_800978d4(&script->keys[rec->pos[0].track], &ovl2_D_800a1930.x, t, 6.0f, 0);
        ovl2_func_800978d4(&script->keys[rec->pos[1].track], &ovl2_D_800a1930.y, t, 6.0f, 0);
        ovl2_func_800978d4(&script->keys[rec->pos[2].track], &ovl2_D_800a1930.z, t, 6.0f, 0);
        ovl2_func_800978d4(&script->keys[rec->scale.track], &scale, t, 6.0f, 0);
        ovl2_func_800978d4(&script->keys[rec->pivot[0].track], &pivot[0], t, 3.5f, 0);
        ovl2_func_800978d4(&script->keys[rec->pivot[1].track], &pivot[1], t, 3.5f, 0);
        ovl2_func_800978d4(&script->keys[rec->pivot[2].track], &pivot[2], t, 3.5f, 0);
        ovl2_func_800978d4(&script->keys[rec->axis[0].track], &axis[0], t, 3.5f, 1);
        ovl2_func_800978d4(&script->keys[rec->axis[1].track], &axis[1], t, 3.5f, 1);
        ovl2_func_800978d4(&script->keys[rec->axis[2].track], &axis[2], t, 3.5f, 1);
        ovl2_func_800978d4(&script->keys[rec->angle.track], &angle, t, 3.5f, 1);
    } else {
        float _htf0;
        ovl2_D_800a1930.x = rec->pos[0].value;
        _htf0 = rec->pos[1].value;
        ovl2_D_800a1930.y = _htf0;
        ovl2_D_800a1930.z = rec->pos[2].value;
        do { scale = rec->scale.value; } while (0);
        pivot[0] = rec->pivot[0].value;
        do { pivot[1] = rec->pivot[1].value; pivot[2] = rec->pivot[2].value; } while (0);
        axis[0] = rec->axis[0].value;
        axis[1] = rec->axis[1].value;
        axis[2] = rec->axis[2].value;
        angle = rec->angle.value;
    }
    ovl2_D_800a1930.x *= 0.25f;
    ovl2_D_800a1930.y *= 0.25f;
    ovl2_D_800a1930.z *= 0.25f;
    pivot[0] *= 0.25f;
    pivot[1] *= 0.25f;
    pivot[2] *= 0.25f;
    if (rec->flags & 0x80) {
        if (!ovl2_func_800a026c(rec->name, ovl2_D_80096264, 2)) {
            scale = ovl2_D_800a090c[ovl2_D_800a28e0[id].craft].scale;
        } else {
            f32 craftScale = ovl2_D_800a090c[ovl2_D_800a28e0[id].craft].scale;
            scale *= 0.22222222f;
            if (craftScale != 0.0f) {
                scale *= craftScale;
            }
        }
    } else {
        scale = 1.0f;
    }
    ovl2_D_800a28e0[id].scale = scale;
    func_800180b0(m, -pivot[0], -pivot[1], -pivot[2]);
    if (ovl2_D_800a28e0[id].craft == 0x1A) {
        func_80017f78(m, 180.0f);
    } else if (ovl2_D_800a28e0[id].craft == 0x1B) {
        func_80017f78(m, 180.0f);
    }
    func_800183d4(q, (Vec3 *)axis, angle);
    func_80018768(m, q);
    func_80017e80(m, scale, scale, scale);
    if (ovl2_D_800a28e0[id].craft == 0x1B) {
        func_80017e80(m, ovl2_D_800a1b10, ovl2_D_800a1b10, ovl2_D_800a1b10);
    }
    func_80017e4c(m, pivot[0] + ovl2_D_800a1930.x, pivot[1] + ovl2_D_800a1930.y, pivot[2] + ovl2_D_800a1930.z);
    return &ovl2_D_800a1930;
}
