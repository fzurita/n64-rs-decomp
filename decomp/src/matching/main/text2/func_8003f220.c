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
    u8 r, g, b, a;
} ColorRGBA;

typedef struct {
    u16 prev;
    u16 next;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 items[5];
    u16 flags;
    s16 state;
    u8 pad18[6];
    u16 unk1E;
    u8 pad20[0x15];
    s8 unk35;
    u8 pad36[0xA];
    s16 unk40;
    s16 unk42;
    s32 unk44;
    ColorRGBA *unk48;
    u16 pad4C;
    s16 unk4E;
    u8 pad50[4];
    ColorRGBA colors[25];
} ThingB8;

extern void *func_800020c0(s32, s32);
extern s32 D_801281e0;
extern s16 *D_8012861c;
extern void *D_80128624;
extern u16 D_80128628;
extern ThingB8 *D_8012862c;
extern s32 D_80128630;
extern u8 *D_80128638[2];
extern s32 D_80128640;

void func_8003f220(s32 arg0) {
    s32 i;
    s32 j;
    s32 off;
    u8 *buf;
    ThingB8 *t;

    D_8012862c = (ThingB8 *)func_800020c0(arg0 * sizeof(ThingB8), 0);
    D_801281e0 = arg0;
    for (i = 0; i < arg0; i++) {
        D_8012862c[i].state = i;
    }
    off = 5 * sizeof(ThingB8);
    for (i = 5; i < arg0; i++) {
        t = (ThingB8 *)((u8 *)D_8012862c + off);
        t->prev = i - 1;
        t->next = i + 1;
        t->unk1E = 0xFFFF;
        t->unk4 = 0xFFFF;
        t->unk6 = 0xFFFF;
        t->unk8 = 0xFFFF;
        t->unk48 = t->colors;
        t->unk35 = 0;
        t->unk4E = 0;
        t->unk40 = 5;
        t->unk42 = 0x80;
        for (j = 24; j >= 0; j--) {
            t->colors[j].a = 0xFF;
        }
        t->items[4] = 0;
        t->items[3] = 0;
        t->items[2] = 0;
        t->items[1] = 0;
        t->items[0] = 0;
        off += sizeof(ThingB8);
    }
    if (((u32)off << 1) & 1U) { do { do { D_801281e0 = off; D_80128640 = off; } while (0); } while (0); }
    D_8012862c[5].prev = 3;
    D_8012862c[arg0 - 1].next = 4;
    for (i = 0; i < 3; i++) {
        D_8012862c[i].next = 0xFFFF;
        D_8012862c[i].prev = 0xFFFF;
        D_8012862c[i].unk4 = 0xFFFF;
        D_8012862c[i].unk6 = 0xFFFF;
        D_8012862c[i].unk8 = 0xFFFF;
    }
    t = &D_8012862c[3];
    t->next = 5;
    D_8012862c[3].prev = 0xFFFF;
    t->unk4 = 0xFFFF;
    t->unk6 = 0xFFFF;
    t->unk8 = 0xFFFF;
    t = &D_8012862c[4];
    D_8012862c[4].prev = arg0 - 1;
    t->next = 0xFFFF;
    t->unk4 = 0xFFFF;
    t->unk6 = 0xFFFF;
    t->unk8 = 0xFFFF;
    D_80128640 = arg0 * 2;
    D_80128624 = func_800020c0((arg0 * 8 + D_80128640 + 1) * 12, 0);
    D_8012861c = (s16 *)func_800020c0(D_80128640 * 2, 0);
    for (i = 0; i < D_80128640; i++) {
        D_8012861c[i] = i * 5 + 1;
    }
    D_80128628 = D_80128640;
    D_80128630 = arg0 / 10;
    buf = (u8 *)func_800020c0(D_80128630 * 200, 0);
    D_80128638[0] = buf;
    D_80128638[1] = buf + D_80128630 * 100;
}
