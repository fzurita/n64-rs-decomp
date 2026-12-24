/* @rodata_f32 0x40a00000=ovl2_D_8009614c */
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
    u8 hidden;
    u8 nameEnd;
    u8 pad2[0x66];
    f32 animSpeed;
    u8 pad6C[0x1C];
    u8 world[0x30];
    u16 emitters;
    u8 padBA[0x82];
} CsSlot;

typedef struct {
    union {
        u8 s[0x20];
        u32 w[8];
    } model;
    u8 pad[0x2C];
} CsObject;

typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u8 pad1[0x138C];
    CsObject objects[1];
} CsScript;

typedef struct {
    u8 pad0;
    u8 craft;
    u8 pad2[0x16];
    u32 progressFlags;
} GameInfo;

extern void *func_800020c0(u32, u32);
extern s32 func_80007e08(const void *, const void *);
extern s32 func_80007ff0(void *, s32, u32);
extern void func_80017e0c(void *);
extern s32 sprintf(char *, const void *, ...);
extern s32 func_8002bca0(const void *);
extern s32 func_8003f4d4(u32);
extern CsScript *func_80059200(const char *, u32);
extern void func_8006e5c0(void);
extern void ovl2_func_80098c1c(CsScript *, u8, s32);
extern void ovl2_func_8009a56c(CsScript *);
extern void ovl2_func_8009de6c(CsScript *, u8);
extern void ovl2_func_8009fa08(CsScript *);

extern s32 ovl2_D_8009611c;
extern const u32 ovl2_D_8009612c[];
extern s32 ovl2_D_8009613c;
extern const char *ovl2_D_800a0690[];
extern u16 ovl2_D_800a1b00;
extern CsSlot *ovl2_D_800a28e0;
extern u32 ovl2_D_800a29f0[4];
extern u32 ovl2_D_800a2a00[4];
extern GameInfo D_80121710;

CsScript *ovl2_func_800975f0(u8 level, u8 type) {
    char name[0x20];
    CsScript *script;
    u32 i;

    sprintf(name, &ovl2_D_8009611c, level, ovl2_D_800a0690[type]);
    script = func_80059200(name, 0x10);
    ovl2_func_8009de6c(script, D_80121710.craft);
    ovl2_D_800a1b00 = 0;
    if (level == 0x13 && (D_80121710.progressFlags & 2)) {
        __builtin_memcpy(script->objects[32].model.w, ovl2_D_8009612c, 16);
        __builtin_memcpy(script->objects[35].model.w, ovl2_D_8009612c, 16);
    }
    ovl2_D_800a28e0 = func_800020c0(script->numObjects * sizeof(CsSlot), 0x10);
    func_80007ff0(ovl2_D_800a28e0, 0, script->numObjects * sizeof(CsSlot));
    for (i = 0; i < script->numObjects; i++) {
        s32 k;

        ovl2_D_800a28e0[i].hidden = 0;
        ovl2_D_800a28e0[i].animSpeed = 5.0f;
        ovl2_D_800a28e0[i].emitters = 0xFFFF;
        func_80017e0c(ovl2_D_800a28e0[i].world);
        k = func_8002bca0(script->objects[i].model.s) - 1;
        ovl2_D_800a28e0[i].nameEnd = k;
        if (func_80007e08(script->objects[i].model.s, &ovl2_D_8009613c) != 0 &&
            (u32)(script->objects[i].model.s[k] - '0') < 10) {
            do {
                k--;
            } while ((u32)(script->objects[i].model.s[k] - '0') < 10 ||
                     script->objects[i].model.s[k] == '_');
            ovl2_D_800a28e0[i].nameEnd = k;
        }
    }
    ovl2_func_8009fa08(script);
    ovl2_func_80098c1c(script, level, 0);
    func_8006e5c0();
    ovl2_func_80098c1c(script, level, 1);
    if (level != 0xA) {
        func_8003f4d4(0x5DC0);
    }
    ovl2_func_8009a56c(script);
    for (i = 0; i < 4; i++) {
        ovl2_D_800a29f0[i] = 0xFFFFFFFF;
        ovl2_D_800a2a00[i] = 0xFFFFFFFF;
    }
    return script;
}
