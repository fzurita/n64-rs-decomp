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

typedef struct { u16 numLangs; u16 numStrings; u32 langOffset[6]; } TextHdr_8004cea0;
typedef struct { u8 pad[6]; u8 lang; } S1710_8004cea0;
extern void *func_800020c0(u32, s32);
extern s32 func_800051dc(s32, s32, s32, void *, s32);
extern u8 func_800053a0(s32, s32);
extern u8 func_800055a0(s32, s32, s32, u32, u32, void *);
extern u8 *D_80092d70;
extern s32 D_80092d74;
extern void *D_80092d78;
extern S1710_8004cea0 D_80121710;
extern s32 D_801288cc;
extern s32 D_801294f0;
extern TextHdr_8004cea0 D_80129a30;
extern u16 D_80129a4c;
extern u32 D_80129a50;
s32 func_8004cea0(void *arg0, s32 arg1) {
    s32 slot = func_800051dc(D_801294f0, 0, D_801288cc, arg0, 1);
    u32 size;
    func_800055a0(D_801294f0, 0, slot, 0, 0x1C, &D_80129a30);
    D_80129a4c = D_80129a30.numStrings;
    if (D_80121710.lang >= D_80129a30.numLangs) {
        D_80121710.lang = 0;
    }
    if (!(arg1 & 0xFF)) {
        u8 *p;
        u8 key;
        size = D_80129a30.langOffset[D_80121710.lang + 1] - D_80129a30.langOffset[D_80121710.lang];
        D_80092d70 = func_800020c0(size, 0);
        func_800055a0(D_801294f0, 0, slot, D_80129a30.langOffset[D_80121710.lang], size, D_80092d70);
        func_800053a0(D_801294f0, slot);
        p = D_80092d70 + D_80129a4c * 2;
        key = 0xF5;
        size -= D_80129a4c * 2;
        for (; size != 0; size--, p++) {
            *p ^= key;
            key ^= *p;
        }
    } else {
        size = D_80129a30.numStrings * 2;
        D_80092d74 = slot;
        D_80092d78 = func_800020c0(size, 0);
        func_800055a0(D_801294f0, 0, slot, D_80129a30.langOffset[D_80121710.lang], size, D_80092d78);
        D_80129a50 = D_80129a30.langOffset[D_80121710.lang];
    }
    return 1;
}
