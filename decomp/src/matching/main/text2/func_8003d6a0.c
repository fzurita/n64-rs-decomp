/* @rodata_f32 0x41000000=D_800316fc 0x3d888889=D_80031700 0x40000000=D_80031704 */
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
    u16 unk0;
    u16 unk2;
    u16 count;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 entries[1];
} AnimHdr;

typedef struct {
    AnimHdr *hdr;
    s16 off;
    u16 count;
    u16 unk8;
    u16 padA;
    f32 phase;
    f32 speed;
} AnimTrack;

typedef struct {
    u8 pad0[0xC];
    u16 *data;
} MapState;

extern s32 func_8005fc00(s32);
extern MapState D_80127990;
extern AnimTrack D_80127bc0[16];
extern s8 D_80127d00[16];
extern s32 D_80127d10;

void func_8003d6a0(s32 arg0) {
    f32 phase = 0.0f;
    s32 i;
    s16 off;
    AnimHdr *p;
    s8 *q;

    if (func_8005fc00(7) != 0) {
        D_80127d10 = 0;
        return;
    }
    i = 15;
    q = &D_80127d00[i];
    do {
        *q-- = i--;
    } while (i >= 0);
    p = (AnimHdr *)((u8 *)D_80127990.data + arg0 * 4);
    i = 0;
    off = arg0 + 3;
    for (; i < 16; i++) {
        s32 j;
        f32 spd;
        if (p->unk0 == 0xFFFF) {
            break;
        }
        D_80127bc0[i].hdr = p;
        D_80127bc0[i].phase = phase;
        spd = 2.0f;
        if (p->unk8 != 0) {
            spd = (f32)p->unk8;
        }
        D_80127bc0[i].speed = spd;
        if (spd > 8.0f) {
            D_80127bc0[i].speed = 8.0f;
        }
        D_80127bc0[i].off = off;
        D_80127bc0[i].count = p->count;
        D_80127bc0[i].unk8 = p->unk0;
        D_80127990.data[p->unk0 * 2] = off | 0x8000;
        for (j = 0; j < p->count; j++) {
            p->entries[(j * 2) | 1] = 0xFFFF;
        }
        off += 3 + j;
        p = (AnimHdr *)((u8 *)p + (j * 4 + 0xC));
        phase += 1.0f / 15.0f;
    }
    D_80127d10 = i;
}
