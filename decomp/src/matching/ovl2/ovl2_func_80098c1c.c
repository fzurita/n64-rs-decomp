/* @rodata_f32 0x40e00000=ovl2_D_80096294 0x3e4ccccd=ovl2_D_80096298 */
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
    u8 pad0[0xC];
    u32 flags;
} HalObject;

typedef struct {
    u8 pad0[0x10];
    HalObject *objects;
} HalNode;

typedef struct {
    u8 pad0[0x10];
    HalNode *root;
} ModelDef;

typedef struct {
    ModelDef *def;
    void *lodDist;
    u8 pad8[0x10];
    void *child;
    u8 pad1C[0x48];
    u32 singleObjFlags;
} ModelInst;

typedef struct {
    u8 pad0[0x10];
    f32 heightShift;
    f32 fadeHeight;
} Shadow;

typedef struct {
    u8 hidden;
    u8 nameEnd;
    u8 craft;
    u8 flags;
    u8 pad4[0x4C];
    ModelInst *instance;
    ModelInst *simpleInstance;
    s32 anim;
    s32 animTrack;
    void *craftFX;
    u8 pad64[8];
    Shadow *shadow;
    u8 pad70[0x94];
    u8 glows[0x38];
} CsSlot;

typedef struct {
    char model[0x1F];
    u8 flags;
    u8 pad20[0x2C];
} CsObject;

typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u8 pad1[0x138C];
    CsObject objects[1];
} CsScript;

typedef struct {
    u8 package[0x20];
    u8 name[0x10];
    f32 lodDist[3];
    u8 animFile[0x1C];
    u32 flags;
} CsCraftInfo;

typedef struct {
    u16 pad0;
    u16 material;
    f32 width;
    f32 length;
    u8 padC[8];
} CsShadowInfo;

extern s32 func_80007d2c(void *, const void *);
extern s32 func_80007e08(const void *, const void *);
extern s32 func_8002bca0(const void *);
extern void *func_8004bd04(ModelInst *);
extern void func_8004dcec(const void *, void *, s32, u32);
extern ModelInst *func_8004e714(const void *);
extern ModelInst *func_8004eb9c(const void *);
extern void func_80050dc0(ModelInst *, void *, u32, s32);
extern void func_80050e78(ModelInst *);
extern void *func_80059200(const void *, u32);
extern Shadow *func_80060798(f32, f32, u16);
extern s32 func_80065e08(void *, ModelInst *);
extern s32 func_80071fc0(void *, ModelInst *);
extern s32 func_8007a540(void *, void *);
extern s32 func_8007a610(void *);
extern s32 func_8007a858(s32, s32);
extern s32 func_8007ac98(s32, f32);

extern const char ovl2_D_8009612c[];
extern const char ovl2_D_80096264[];
extern const char ovl2_D_8009627c[];
extern const char ovl2_D_80096280[];
extern CsCraftInfo ovl2_D_800a090c[];
extern CsShadowInfo ovl2_D_800a148c[];
extern void *ovl2_D_800a1b20[0x20];
extern CsSlot *ovl2_D_800a28e0;
extern u32 D_80121720;
extern u32 D_80121728;

static __inline__ u8 bytes_differ(const u8 *a, const u8 *b, u32 len) {
    u16 i;

    for (i = 0; i < len; i++) {
        if (a[i] != b[i]) {
            return 1;
        }
    }
    return 0;
}

void ovl2_func_80098c1c(CsScript *script, u8 level, u8 pass) {
    u8 path[0x40];
    u8 name[0x40];
    u8 loaded[60][0x20];
    u8 nloaded = 0;
    s16 i;

    for (i = 0; i < 0x20; i++) {
        ovl2_D_800a1b20[i] = NULL;
    }
    for (i = 0; i < script->numObjects; i++) {
        s16 k;
        s16 j;
        u8 lod_index;

        if (!(script->objects[i].flags & 0x80)) {
            continue;
        }
        func_80007d2c(path, script->objects[i].model);
        path[ovl2_D_800a28e0[i].nameEnd + 1] = 0;
        k = func_8002bca0(path) - 1;
        for (; k >= 0; k--) {
            if (path[k] == '/') {
                k++;
                break;
            }
        }
        if (k < 0) {
            k = 0;
        }
        if (!bytes_differ((const u8 *)&path[k], (const u8 *)ovl2_D_80096264, 2)) {
            k += 2;
        }
        func_80007d2c(name, path);
        for (j = k; (u32)j < (u32)func_8002bca0(&name[k]); j++) {
            if ((u8)(name[j] - 'A') < 26) {
                name[j] |= 0x20;
            }
            j++;
        }
        lod_index = 0;
        while (func_80007e08(ovl2_D_800a090c[lod_index].name, ovl2_D_8009627c) != 0) {
            if (func_80007e08(&name[k], ovl2_D_800a090c[lod_index].name) == 0) {
                break;
            }
            lod_index++;
        }
        if (bytes_differ((const u8 *)path, (const u8 *)ovl2_D_80096264, 2)) {
            u8 found = 0;
            const void *pkg = (func_8002bca0(ovl2_D_800a090c[lod_index].package) != 0) ? (const void *)ovl2_D_800a090c[lod_index].package : (const void *)path;
            u8 q;

            if (level == 0x13 && (D_80121728 & 2) && func_80007e08(pkg, ovl2_D_8009612c) == 0) {
                pkg = ovl2_D_80096280;
            }
            for (q = 0; q < nloaded; q++) {
                if (func_80007e08(loaded[q], pkg) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found && pass == 0) {
                func_8004dcec(pkg, NULL, (ovl2_D_800a090c[lod_index].flags & 0x40) != 0,
                              (ovl2_D_800a090c[lod_index].flags & 0x20) ? 0x10000 : 0);
                func_80007d2c(loaded[nloaded], pkg);
                nloaded++;
            }
        }
        if (pass == 0) {
            continue;
        }
        ovl2_D_800a28e0[i].craft = lod_index;
        ovl2_D_800a28e0[i].flags = (u8)ovl2_D_800a090c[lod_index].flags;
        if (ovl2_D_800a28e0[i].flags & 0x10) {
            ovl2_D_800a28e0[i].simpleInstance = func_8004eb9c(&name[k]);
            ovl2_D_800a28e0[i].instance = ovl2_D_800a28e0[i].simpleInstance;
            ovl2_D_800a28e0[i].instance->def->root->objects->flags &= ~8;
            ovl2_D_800a28e0[i].simpleInstance->singleObjFlags &= ~8;
        } else {
            ovl2_D_800a28e0[i].instance = func_8004e714(&name[k]);
            ovl2_D_800a28e0[i].simpleInstance = NULL;
            if (ovl2_D_800a28e0[i].flags & 0x20) {
                if (!(ovl2_D_800a28e0[i].flags & 0x40)) {
                    func_80050dc0(ovl2_D_800a28e0[i].instance, NULL, 0x10000, 0);
                }
            }
            func_80065e08(ovl2_D_800a28e0[i].glows, ovl2_D_800a28e0[i].instance);
        }
        ovl2_D_800a28e0[i].instance->lodDist = ovl2_D_800a090c[lod_index].lodDist;
        ovl2_D_800a28e0[i].craftFX = NULL;
        if (ovl2_D_800a28e0[i].flags & 1) {
            ovl2_D_800a28e0[i].craftFX = func_8004bd04(ovl2_D_800a28e0[i].instance);
        }
        if (ovl2_D_800a28e0[i].flags & 4) {
            ovl2_D_800a28e0[i].shadow = func_80060798(ovl2_D_800a148c[lod_index].width,
                                                      ovl2_D_800a148c[lod_index].length,
                                                      ovl2_D_800a148c[lod_index].material);
            ovl2_D_800a28e0[i].shadow->fadeHeight = 7.0f;
            ovl2_D_800a28e0[i].shadow->heightShift = 0.2f;
        }
        ovl2_D_800a28e0[i].anim = 0xFFFF;
        if (ovl2_D_800a090c[lod_index].animFile[0] != 0) {
            if (ovl2_D_800a1b20[lod_index] == NULL) {
                ovl2_D_800a1b20[lod_index] = func_80059200(ovl2_D_800a090c[lod_index].animFile, 0x10);
                func_8007a610(ovl2_D_800a1b20[lod_index]);
            }
            ovl2_D_800a28e0[i].anim = func_8007a540(ovl2_D_800a28e0[i].instance->child, ovl2_D_800a1b20[lod_index]);
            ovl2_D_800a28e0[i].animTrack = func_8007a858(ovl2_D_800a28e0[i].anim, 0);
            func_8007ac98(ovl2_D_800a28e0[i].anim, 1.0f);
        }
        if ((ovl2_D_800a28e0[i].flags & 8) && !(D_80121720 & 1)) {
            func_80050dc0(ovl2_D_800a28e0[i].instance, NULL, 0x20000000, 0);
            func_80050e78(ovl2_D_800a28e0[i].instance);
        }
        if (ovl2_D_800a28e0[i].craft == 0xE) {
            func_80071fc0(NULL, ovl2_D_800a28e0[i].instance);
        }
    }
}
