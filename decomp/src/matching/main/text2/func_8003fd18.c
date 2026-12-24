typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[8];
    u16 *map;
    u8 padC[0x2C];
    u16 width;
    u16 height;
} MapState;

typedef struct {
    u8 pad0[8];
    void *obj;
} NodeC;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u8 padA[0xA];
    u16 f14;
    u16 f16;
    s16 f18;
    s16 f1A;
    u8 pad1C[0x9C];
} ThingB8;

extern ThingB8 *func_8003f8d8(s32, s32, s32);
extern void func_8003ff7c(ThingB8 *, f32);

extern MapState D_80127990;
extern NodeC *D_80127b9c;
extern ThingB8 *D_8012862c;

#define CLAMP_X(x) ((x) < 0 ? 0 : ((x) >= D_80127990.width ? D_80127990.width - 1 : (x)))
#define CLAMP_Y(y) ((y) < 0 ? 0 : ((y) >= D_80127990.height ? D_80127990.height - 1 : (y)))

ThingB8 *func_8003fd18(s32 arg0, s32 arg1) {
    s32 x;
    s32 y;
    ThingB8 *base;
    u16 tile;
    u32 t32;

    if (arg0 < 0) {
        x = 0;
        y = CLAMP_Y(arg1);
    } else if (arg0 >= D_80127990.width) {
        x = D_80127990.width - 1;
        y = CLAMP_Y(arg1);
    } else if (arg1 < 0) {
        x = CLAMP_X(arg0);
        y = 0;
    } else {
        x = CLAMP_X(arg0);
        y = D_80127990.height - 1;
    }

    tile = D_80127990.map[x + y * D_80127990.width];
    t32 = tile;
    if (t32 != 0xFFFF && (tile & 0x8000)) {
        u16 idx;
        ThingB8 *cur;

        base = (ThingB8 *)D_80127b9c[t32 & 0x7FFF].obj;
        idx = base->f6;

        while (idx != 0xFFFF) {
            cur = &D_8012862c[idx];
            if (cur->f18 == arg0 && cur->f1A == arg1) {
                break;
            }
            idx = cur->f6;
        }
        if (idx != 0xFFFF) {
            return cur;
        }

        if (((u32)base << 1) & 1U) { do { do { base->f0 = 0; base->f2 = 0; } while (0); } while (0); }
        func_8003ff7c(base, 1.0f);
        cur = func_8003f8d8(x, y, 0);
        if (cur != NULL) {
            cur->f18 = arg0;
            cur->f1A = arg1;
            cur->f14 |= 0x20;
            if ((cur->f6 = base->f6) != 0xFFFF) {
                D_8012862c[base->f6].f4 = cur->f16;
            }
            cur->f8 = base->f16;
            cur->f4 = cur->f8;
            base->f6 = cur->f16;
            if (((u32)cur << 1) & 1U) { cur->f0 = 0; }
            return cur;
        }
        return NULL;
    } else {
        base = func_8003f8d8(x, y, 1);
        if (base != NULL) {
            if (((u32)base << 1) & 1U) { do { do { base->f0 = 0; base->f2 = 0; } while (0); } while (0); }
        func_8003ff7c(base, 1.0f);
            return func_8003fd18(arg0, arg1);
        }
        return NULL;
    }
}
