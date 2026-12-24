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
    u16 f00;
    u16 f02;
    u8 f04;
    u8 f05;
    u16 f06;
    u16 f08;
    u8 f0A;
    u8 f0B;
} OptDef;

typedef struct {
    u8 pad0[0xC];
    u32 flags[4];
    u8 pad1C[7];
    u8 f23;
} Unk80121710;

typedef struct {
    u8 pad0[8];
    void *text[8];
    u8 type[8];
    u8 pad30[0x44];
    u32 idx[8];
} Menu;

extern void *func_8004d09c(u16);
extern OptDef ovl1_D_800bdd68[7];
extern Unk80121710 D_80121710;

u8 ovl1_func_800b1f18(u8 arg0, Menu *arg1, u8 arg2, u8 arg3, u8 arg4) {
    u32 i;
    u8 out = arg3;

    for (i = 0; i < 7; i++) {
        if (((ovl1_D_800bdd68[i].f06 != 0) || (ovl1_D_800bdd68[i].f04 == 0) || (D_80121710.f23 != 0))
            && (ovl1_D_800bdd68[i].f08 == arg2) && (arg4 == ovl1_D_800bdd68[i].f0B)) {
            u16 id;
            if (ovl1_D_800bdd68[i].f04 == 0) {
                if (D_80121710.flags[arg0] & (1 << ovl1_D_800bdd68[i].f06)) {
                    id = ovl1_D_800bdd68[i].f02;
                } else {
                    id = ovl1_D_800bdd68[i].f00;
                }
            } else {
                if (D_80121710.flags[1] & (1 << ovl1_D_800bdd68[i].f06)) {
                    id = ovl1_D_800bdd68[i].f02;
                } else {
                    id = ovl1_D_800bdd68[i].f00;
                }
            }
            arg1->text[out] = func_8004d09c(id);
            arg1->type[out] = 5;
            arg1->idx[out] = i;
            out++;
        }
    }
    return out;
}
