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

typedef struct OptDef {
    u16 offText;
    u16 onText;
    u8 kind;
    u8 pad05;
    u16 bit;
    u32 f08;
} OptDef;

typedef struct SaveGlobal {
    u8 pad00[0x0C];
    union { u32 mask[2]; struct { u8 pad[7]; u8 b; } s; } u;
} SaveGlobal;

typedef struct OptMenu {
    u8 pad00[0x08];
    void *items[8];
    u8 types[8];
    u8 pad30[0x44];
    s32 ids[8];
    u8 pad94;
    u8 count;
    s16 yBase;
} OptMenu;

extern void *func_8004d09c(u16);
extern void func_80079a70(s32, void *, u16, s32, s16);
extern OptDef ovl1_D_800bdd68[];
extern u8 ovl1_D_800c0838;
extern SaveGlobal D_80121710;

void ovl1_func_800b2fac(OptMenu *m, u8 slot) {
    u32 i;

    for (i = 0; i < 8; i++) {
        if (m->types[i] == 5) {
            s32 id = m->ids[i];
            u32 on;
            void *str;
            if (ovl1_D_800bdd68[id].kind == 1) {
                u16 bit = ovl1_D_800bdd68[id].bit;
                on = D_80121710.u.s.b & (1 << bit);
                if (bit == 4 && ovl1_D_800c0838 != 0) on = 1;
                if ((u8)on) {
                    str = func_8004d09c(ovl1_D_800bdd68[id].onText);
                } else {
                    str = func_8004d09c(ovl1_D_800bdd68[id].offText);
                }
            } else {
                on = D_80121710.u.mask[slot] & (1 << ovl1_D_800bdd68[id].bit);
                if (on) {
                    str = func_8004d09c(ovl1_D_800bdd68[id].onText);
                } else {
                    str = func_8004d09c(ovl1_D_800bdd68[id].offText);
                }
            }
            m->items[i] = str;
            func_80079a70(5, m->items[i], (u16)i, -0x100, (s16)(m->yBase + (i * 0x24 - m->count * 0x12)));
        }
    }
}
