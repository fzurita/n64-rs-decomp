/* @rodata_f32 0x41f00000=ovl1_D_800965ac 0x437f0000=ovl1_D_800965b0,ovl1_D_800965b8 0x4f000000=ovl1_D_800965b4,ovl1_D_800965bc 0x40400000=ovl1_D_800965c0 0x40a00000=ovl1_D_800965c4 */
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

typedef struct View {
    void *root;
    void *light;
    void *bitmaps;
} View;

typedef struct HangarObj {
    u8 pad00[0x40];
    u32 flags;
    u8 pad44[0x234];
} HangarObj;

extern void func_80003724(void);
extern void func_800097c4(void);
extern void func_80009e3c(void);
extern void func_8000a3a8(void);
extern void func_80011394(View *);
extern void func_8001277c(void);
extern void func_800127ac(void);
extern void func_8004be50(f32);
extern void *func_80058ea8(void *);
extern void func_8006e830(void);
extern u32 func_8006eaa0(u8);
extern void func_800779e4(s32, s32, u8);
extern void func_80078874(void *, f32, f32);
extern void func_8008d91c(s32, s32, s32);
extern void ovl1_func_8009a300(u16);
extern void ovl1_func_8009c21c(void);
extern void ovl1_func_8009c6ac(u8);
extern void ovl1_func_8009ebf8(void);
extern void ovl1_func_8009fc60(u8, u8, f32);
extern void ovl1_func_800a519c(void *, View *, f32);
extern u8 ovl1_func_800a52bc(void *, View *, f32);
extern u8 ovl1_func_800a53b8(void);
extern u8 ovl1_func_800aad70(void *, f32);
extern void ovl1_func_800aaf9c(void *);
extern f32 ovl1_func_800bd404(void);

extern u8 ovl1_D_800bd744[];
extern u8 ovl1_D_800bd74c[];
extern f32 ovl1_D_800be964;
extern f32 ovl1_D_800be968;
extern void *ovl1_D_800be9c8;
extern void *ovl1_D_800be9cc;
extern View ovl1_D_800be9d0;
extern u8 ovl1_D_800bea30;
extern s32 ovl1_D_800bea34;
extern f32 ovl1_D_800bea3c;
extern f32 ovl1_D_800bea40;
extern u8 ovl1_D_800bea48;
extern u8 ovl1_D_800bed70;
extern u8 ovl1_D_800bed71;
extern f32 ovl1_D_800bed74;
extern void *ovl1_D_800bed78;
extern u16 ovl1_D_800beda2;
extern u16 ovl1_D_800bedaa;
extern u16 ovl1_D_800bedac;
extern u16 ovl1_D_800bedb4;
extern HangarObj *ovl1_D_800bedbc;

s32 ovl1_func_8009bdf0(u8 arg0) {
    s32 i;

    ovl1_D_800be964 = ovl1_func_800bd404();
    func_80003724();
    func_8006e830();
    ovl1_D_800be968 += ovl1_D_800be964 * 30.0f;
    func_8001277c();
    func_800097c4();
    func_80078874(ovl1_D_800be9cc, ovl1_D_800bea3c, ovl1_D_800be964);
    func_800779e4(0, 0, (u8)(ovl1_D_800bea3c * 255.0f));
    func_800779e4(2, 0, (u8)((ovl1_D_800bea40 * ovl1_D_800bea3c) * 255.0f));
    if (ovl1_D_800bed78 != NULL && ovl1_func_800aad70(ovl1_D_800bed78, ovl1_D_800be964) == 1) {
        ovl1_D_800bed78 = NULL;
        if (ovl1_D_800bd744[ovl1_D_800bea48] != ovl1_D_800bed71) {
            ovl1_D_800bed74 = (ovl1_D_800bed70 != 0) ? 5.0f : 3.0f;
            ovl1_D_800bed70 = 0;
        }
    }
    func_8004be50(ovl1_D_800be964);
    ovl1_func_8009fc60(arg0, ovl1_D_800bd74c[ovl1_D_800bea48], ovl1_D_800be964);
    ovl1_func_8009c6ac(arg0);

    ovl1_D_800be9d0.root = NULL;
    ovl1_D_800be9d0.bitmaps = NULL;
    ovl1_func_8009c21c();
    ovl1_func_8009a300(ovl1_D_800bedaa);
    ovl1_func_8009a300(ovl1_D_800bedac);
    if (ovl1_D_800beda2 == 0x30) {
        ovl1_func_8009a300(ovl1_D_800bedb4);
    }
    for (i = 0; i < (s32)ovl1_D_800beda2; i++) {
        if ((ovl1_D_800bedbc[i].flags & 0x08040000) == 0x40000) {
            ovl1_func_8009a300((u16)i);
        }
    }
    func_80011394(&ovl1_D_800be9d0);
    func_800127ac();

    ovl1_D_800be9d0.root = NULL;
    ovl1_D_800be9d0.bitmaps = func_80058ea8(ovl1_D_800be9c8);
    ovl1_func_8009ebf8();
    for (i = 0; i < (s32)ovl1_D_800beda2; i++) {
        if ((ovl1_D_800bedbc[i].flags & 0x08060000) == 0x20000) {
            ovl1_func_8009a300((u16)i);
        }
    }
    func_80011394(&ovl1_D_800be9d0);
    func_80009e3c();
    func_8000a3a8();

    if ((func_8006eaa0(ovl1_D_800bea30) & 0x4000) && !ovl1_func_800a53b8()) {
        func_8008d91c(0, 0x190, 0xFD);
        func_8008d91c(0, 0x190, 0xFE);
        ovl1_D_800bea34 = 0xFFFFFE;
        if (ovl1_D_800bed78 != NULL) {
            ovl1_func_800aaf9c(ovl1_D_800bed78);
        }
        ovl1_func_800a519c(ovl1_D_800be9c8, &ovl1_D_800be9d0, 24.0f);
    }
    if (ovl1_func_800a52bc(ovl1_D_800be9c8, &ovl1_D_800be9d0, ovl1_D_800be964)) {
        return ovl1_D_800bea34;
    }
    return 0xFFFFFF;
}
