/* @rodata_f32 0x3f000000=D_8003230c */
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

typedef struct { u8 pad[0xC]; u32 flags; } HalObj_8005604c;
typedef struct { u8 pad[0x10]; HalObj_8005604c *obj; } Root_8005604c;
typedef struct { u8 pad[0x10]; Root_8005604c *root; } Model_8005604c;
extern void *func_800020c0(u32, s32);
extern s32 func_800051dc(s32, s32, s32, void *, s32);
extern u8 func_800053a0(s32, s32);
extern u8 func_800055a0(s32, s32, s32, s32, s32, void *);
extern u16 func_8004ccd8(void *, s32, s32);
extern void func_8004dcec(void *, s32, s32, s32);
extern Model_8005604c *func_8004f3b0(void *);
extern void func_80057f44(void);
extern void func_80058988(void);
extern void *func_800592ac(void *);
extern s32 D_800322d8;
extern s32 D_800322ec;
extern s32 D_800322f4;
extern s32 D_80032300;
extern void *D_80092dd0[15];
extern s32 D_801288cc;
extern s32 D_801294f0;
extern Model_8005604c *D_8012a1b0[15];
extern void *D_8012a1ec;
extern u8 D_8012a300;
extern s8 D_8012a304[4];
extern u16 D_8012a308;
extern u8 D_8012a30a;
extern f32 D_8012a30c;
extern void *D_8012a310;
void func_8005604c(void) {
    s32 i;
    s32 slot;
    s8 *p;
    func_8004dcec(&D_800322ec, 0, 0, 0);
    for (i = 0; i < 15; i++) {
        if (D_80092dd0[i] != NULL) {
            D_8012a1b0[i] = func_8004f3b0(D_80092dd0[i]);
            D_8012a1b0[i]->root->obj->flags |= 0x10000;
        } else {
            D_8012a1b0[i] = NULL;
        }
    }
    D_8012a308 = func_8004ccd8(&D_800322d8, 0, 0);
    func_80058988();
    D_8012a310 = func_800020c0(0x400, 0);
    slot = func_800051dc(D_801294f0, 0, D_801288cc, &D_800322f4, 1);
    func_800055a0(D_801294f0, 0, slot, 0, 0x400, D_8012a310);
    func_800053a0(D_801294f0, slot);
    i = 3;
    p = D_8012a304 + i;
    do {
        *p = i;
        i--;
        p--;
    } while (i >= 0);
    i = 4;
    D_8012a300 = i;
    func_80057f44();
    D_8012a1ec = func_800592ac(&D_80032300);
    D_8012a30a = 0;
    D_8012a30c = 0.5f;
}
