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
    u32 kind;
    u32 frame;
    u32 arg[4];
} CsEvent;

typedef struct {
    u32 model[8];
    u8 pad[0x2C];
} CsObject;

typedef struct {
    u8 pad0[0x4E];
    u16 numEvents;
    u8 pad1[0x8];
    CsEvent events[208];
    CsObject objects[1];
} CsScript;

extern const u32 ovl2_D_80096954[];
extern const u32 ovl2_D_80096964[];
extern const u32 ovl2_D_80096974[];
extern const u32 ovl2_D_8009612c[];
extern const u32 ovl2_D_80096984[];
extern const u32 ovl2_D_8009699c[];
extern const u32 ovl2_D_800969b0[];
extern const u32 ovl2_D_8009613c[];
extern const u32 ovl2_D_800969bc[];

extern u8 ovl2_D_800a1afe;
extern u16 ovl2_D_800a1b04;
extern u8 D_80121708;

void ovl2_func_8009de6c(CsScript *script, u8 craft) {
    u32 i;

    for (i = 0; i < script->numEvents; i++) {
        if (script->events[i].kind == 0x15) {
            ovl2_D_800a1b04 = (u16)script->events[i].arg[0];
        }
        if (D_80121708 != 0 && ovl2_D_800a1afe == 0) {
            if (script->events[i].kind == 6 && script->events[i].arg[0] == 0x1B) {
                script->events[i].kind = 7;
            }
            if (script->events[i].kind == 0) {
                script->events[i].kind = 7;
                script->events[i].arg[0] = 0x1B;
            }
        }
        if (script->events[i].kind == 0x12) {
            u32 slot = script->events[i].arg[0];
            if (script->events[i].arg[1] != 0 && craft == 5) {
                slot = script->events[i].arg[1];
                if (slot == 0x63) {
                    return;
                }
            }
            switch (craft) {
            case 0:
                __builtin_memcpy(script->objects[slot].model, ovl2_D_80096954, 16);
                break;
            case 1:
                __builtin_memcpy(script->objects[slot].model, ovl2_D_80096964, 16);
                break;
            case 2:
                __builtin_memcpy(script->objects[slot].model, ovl2_D_80096974, 16);
                break;
            case 3:
                __builtin_memcpy(script->objects[slot].model, ovl2_D_8009612c, 16);
                break;
            case 4:
                __builtin_memcpy(script->objects[slot].model, ovl2_D_80096984, 22);
                break;
            case 5:
                __builtin_memcpy(script->objects[slot].model, ovl2_D_8009699c, 17);
                break;
            case 6:
                __builtin_memcpy(script->objects[slot].model, ovl2_D_800969b0, 10);
                break;
            case 7:
                __builtin_memcpy(script->objects[slot].model, ovl2_D_8009613c, 14);
                break;
            case 8:
                __builtin_memcpy(script->objects[slot].model, ovl2_D_800969bc, 18);
                break;
            }
        }
    }
}
