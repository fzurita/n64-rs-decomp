/* @rodata_base_mod8 4 */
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

typedef struct MenuOff {
    s16 x;
    s16 y;
} MenuOff;

typedef struct MenuPage {
    char *title;
    u8 pageId;
    u8 backPage;
    u8 pad06[2];
    char *items[8];
    u8 itemType[8];
    MenuOff offset[8];
    s16 titleOffX;
    s16 titleOffY;
    f32 scale[8];
    s32 itemParam[8];
    u8 selected;
    u8 count;
    s16 baseY;
    u16 activeMask;
    u8 pad9A[2];
    f32 scrollY;
    u8 padA0[4];
    s32 unkA4;
    u8 padA8[4];
    s32 unkAC;
    u8 padB0[0x40];
    f32 titleX;
    f32 titleY;
} MenuPage;

typedef struct FontLayer {
    u8 pad00[0x18];
    f32 x;
    f32 y;
} FontLayer;

typedef struct GalleryEntry {
    u16 textId;
    u8 pad02[0xE];
    s16 titleOffX;
    u8 pad12[0x12];
} GalleryEntry;

typedef struct CodeEntry {
    char *name;
    u32 unk04;
} CodeEntry;

extern void *memcpy(void *, const void *, u32);
extern void func_80007d2c(char *, char *);
extern s32 func_8002bca0(const char *);
extern char *func_8004d09c(u16);
extern u8 func_80063ae8(void);
extern void func_800779e4(s32, s32, s32);
extern FontLayer *func_800799b0(s32, s32);
extern void func_80079a70(s32, const char *, s32, s16, s16);
extern void func_80079bc8(s32, s32, void *);
extern void ovl1_func_800afa1c(MenuPage *);
extern u8 ovl1_func_800b1f18(u8, MenuPage *, s32, u8, s32);
extern void ovl1_func_800bb740(char *);
extern void ovl1_func_800bba10(MenuPage *, s32, s32);
extern u8 ovl1_func_800bd5dc(u8);
extern s32 sprintf(char *, const char *, ...);

extern u8 D_801216ff;
extern u8 D_80121716;
extern u32 D_80121728;
extern char ovl1_D_80098ba8[];
extern u8 ovl1_D_8009922c[9];
extern u8 ovl1_D_800bdc6c[];
extern GalleryEntry ovl1_D_800bdc90[];
extern u16 ovl1_D_800bddbc[];
extern CodeEntry ovl1_D_800be230[];
extern char ovl1_D_800bfec0[];
extern MenuPage ovl1_D_800bff20;
extern char ovl1_D_800c0840[];
extern s8 ovl1_D_800c0940;
extern s8 ovl1_D_800c0941;
extern u8 ovl1_D_800c162d;

MenuPage *ovl1_func_800b0d04(u8 page, u8 arg1, u8 arg2) {
    u8 i;

    ovl1_D_800bff20.backPage = page;
    ovl1_D_800bff20.pageId = page;
    ovl1_D_800bff20.baseY = 0x28;
    ovl1_D_800bff20.unkA4 = 0;
    ovl1_D_800bff20.unkAC = 0;
    for (i = 0; i < 8; i++) {
        ovl1_D_800bff20.offset[i].x = 0;
        ovl1_D_800bff20.offset[i].y = 0;
        ovl1_D_800bff20.scale[i] = 1.0f;
    }
    ovl1_D_800bff20.titleOffY = 0;
    ovl1_D_800bff20.titleOffX = 0;
    ovl1_D_800bff20.selected = 0;
    i = 0;

    switch (page) {
    case 0:
        ovl1_D_800bff20.title = ovl1_D_80098ba8;
        ovl1_D_800bff20.baseY = 0xA5;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB6);
        ovl1_D_800bff20.itemType[i] = 1;
        ovl1_D_800bff20.itemParam[i] = 1;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB7);
        ovl1_D_800bff20.itemType[i] = 1;
        ovl1_D_800bff20.itemParam[i] = 2;
        i++;
        ovl1_D_800bff20.offset[0].x = -0x9C;
        ovl1_D_800bff20.offset[1].x = -0x8F;
        break;
    case 1:
        ovl1_D_800bff20.title = func_8004d09c(0xBC);
        ovl1_D_800bff20.baseY = -0x23;
        ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
        ovl1_D_800bff20.itemType[i] = 3;
        i++;
        ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
        ovl1_D_800bff20.itemType[i] = 0;
        i++;
        ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
        ovl1_D_800bff20.itemType[i] = 0;
        i++;
        ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
        ovl1_D_800bff20.itemType[i] = 0;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xBD);
        ovl1_D_800bff20.itemType[i] = 9;
        i++;
        ovl1_func_800afa1c(&ovl1_D_800bff20);
        ovl1_D_800bff20.offset[2].x = -0x46;
        ovl1_D_800bff20.offset[3].x = 0x46;
        ovl1_D_800bff20.offset[0].y = 0x8C;
        ovl1_D_800bff20.offset[1].y = 0x87;
        ovl1_D_800bff20.offset[2].y = 0xBB;
        ovl1_D_800bff20.offset[3].y = 0x97;
        ovl1_D_800bff20.offset[4].y = 0x9F;
        ovl1_D_800bff20.scale[0] = 0.9f;
        ovl1_D_800bff20.scale[1] = 0.6f;
        ovl1_D_800bff20.scale[2] = 0.6f;
        ovl1_D_800bff20.scale[3] = 0.6f;
        break;
    case 2:
        ovl1_D_800bff20.backPage = 0;
        ovl1_D_800bff20.title = func_8004d09c(0xB7);
        if (D_80121728 & 0x180000) {
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC0);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 8;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC1);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 4;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xF1);
            ovl1_D_800bff20.itemType[i] = 0x1A;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC3);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 7;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC4);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 3;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC5);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 6;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC6);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 5;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
            ovl1_D_800bff20.itemType[i] = 0x19;
            i++;
            ovl1_D_800bff20.baseY = 0x14;
            ovl1_D_800bff20.titleOffY = 0xA;
            ovl1_D_800bff20.offset[7].y = 0x14;
            ovl1_D_800bff20.offset[6].y = 0x14;
            ovl1_D_800bff20.offset[5].y = 0x14;
            ovl1_D_800bff20.offset[4].y = 0x14;
        } else {
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC0);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 8;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC1);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 4;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC3);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 7;
            i++;
            ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC4);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 3;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC5);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 6;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC6);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 5;
            i++;
            ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
            ovl1_D_800bff20.itemType[i] = 0x19;
            i++;
            ovl1_D_800bff20.baseY = 0x1E;
            ovl1_D_800bff20.titleOffY = 0xA;
            ovl1_D_800bff20.offset[7].y = -0xA;
            ovl1_D_800bff20.offset[6].y = -0xA;
            ovl1_D_800bff20.offset[5].y = -0xA;
            ovl1_D_800bff20.offset[4].y = -0xA;
        }
        break;
    case 3:
        ovl1_D_800bff20.backPage = 2;
        ovl1_D_800bff20.title = func_8004d09c(0xC4);
        i = ovl1_func_800b1f18(arg1, &ovl1_D_800bff20, 3, i, 0);
        sprintf(ovl1_D_800c0840, "%s: %s", func_8004d09c(0xC8), func_8004d09c(ovl1_D_800bddbc[D_80121716]));
        if (func_80063ae8()) {
            ovl1_D_800bff20.items[i] = func_8004d09c(0xC8);
            ovl1_D_800bff20.itemType[i] = 1;
            ovl1_D_800bff20.itemParam[i] = 9;
            i++;
        } else {
            ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
            i++;
        }
        ovl1_D_800bff20.items[i] = func_8004d09c(0xC9);
        ovl1_D_800bff20.itemType[i] = 0xE;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
        ovl1_D_800bff20.itemType[i] = 0x19;
        i++;
        break;
    case 4:
        ovl1_D_800bff20.backPage = 2;
        ovl1_D_800bff20.title = func_8004d09c(0xC1);
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
        ovl1_D_800bff20.itemType[i] = 0x19;
        i++;
        ovl1_D_800bff20.baseY = -0x5A;
        ovl1_D_800bff20.offset[0].y = 0xFA;
        break;
    case 8:
        ovl1_D_800bff20.backPage = 2;
        ovl1_D_800bff20.title = func_8004d09c(ovl1_D_800bdc90[ovl1_D_800c0940].textId);
        ovl1_D_800bff20.baseY = -0x28;
        if (ovl1_D_800c0940 > 0) {
            ovl1_D_800bff20.items[i] = "<<<";
            ovl1_D_800bff20.itemType[i] = 7;
            i++;
        } else {
            ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
            ovl1_D_800bff20.itemType[i] = 0;
            i++;
        }
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
        ovl1_D_800bff20.itemType[i] = 6;
        i++;
        if (ovl1_D_800c0940 < ovl1_func_800bd5dc(D_801216ff)) {
            ovl1_D_800bff20.items[i] = ">>>";
            ovl1_D_800bff20.itemType[i] = 8;
            i++;
        } else {
            ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
            ovl1_D_800bff20.itemType[i] = 0;
            i++;
        }
        ovl1_D_800bff20.offset[0].x = -0x80;
        ovl1_D_800bff20.offset[2].x = 0x80;
        ovl1_D_800bff20.offset[0].y = 0x10B;
        ovl1_D_800bff20.offset[1].y = 0xE7;
        ovl1_D_800bff20.offset[2].y = 0xC3;
        ovl1_D_800bff20.titleOffX = ovl1_D_800bdc90[ovl1_D_800c0940].titleOffX + 0x80;
        ovl1_D_800bff20.titleOffY = -0xA;
        ovl1_D_800bff20.selected = (ovl1_D_800c0941 != -1 && func_8002bca0(ovl1_D_800bff20.items[ovl1_D_800c0941]) != 0) ? ovl1_D_800c0941 : 1;
        break;
    case 5:
        ovl1_D_800bff20.backPage = 2;
        ovl1_func_800bb740(ovl1_D_800c0840);
        ovl1_D_800bff20.title = ovl1_D_800c0840;
        ovl1_D_800bff20.baseY = -0x5A;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
        ovl1_D_800bff20.itemType[i] = 0x19;
        i++;
        ovl1_D_800bff20.offset[0].y = 0x109;
        break;
    case 6:
        ovl1_D_800bff20.backPage = 2;
        ovl1_D_800bff20.title = func_8004d09c(0xC5);
        ovl1_D_800bff20.items[i] = func_8004d09c(0xCA);
        ovl1_D_800bff20.itemType[i] = 0x15;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xCB);
        ovl1_D_800bff20.itemType[i] = 0x16;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xCC);
        ovl1_D_800bff20.itemType[i] = 0x17;
        i++;
        i = ovl1_func_800b1f18(arg1, &ovl1_D_800bff20, 6, i, 0);
        ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xC9);
        ovl1_D_800bff20.itemType[i] = 0xF;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
        ovl1_D_800bff20.itemType[i] = 0x19;
        i++;
        break;
    case 7:
        ovl1_D_800bff20.backPage = 2;
        ovl1_D_800bff20.title = func_8004d09c(0xC3);
        ovl1_D_800bff20.baseY = -0x19;
        ovl1_D_800bff20.items[i] = "12345678";
        ovl1_D_800bff20.itemType[i] = 0x14;
        i++;
        memcpy(ovl1_D_800bff20.items[0], ovl1_D_8009922c, 9);
        ovl1_D_800bff20.items[i] = ovl1_D_80098ba8;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xCF);
        ovl1_D_800bff20.itemType[i] = 0x12;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
        ovl1_D_800bff20.itemType[i] = 0x13;
        i++;
        ovl1_D_800bff20.offset[2].y = 0x8E;
        ovl1_D_800bff20.offset[3].x = -4;
        ovl1_D_800bff20.offset[3].y = 0xA5;
        ovl1_D_800bff20.scale[0] = 1.4f;
        break;
    case 9:
        ovl1_D_800bff20.backPage = 3;
        ovl1_D_800bff20.title = func_8004d09c(0xC8);
        ovl1_D_800bff20.items[i] = func_8004d09c(0x8E);
        ovl1_D_800bff20.itemType[i] = 0x18;
        ovl1_D_800bff20.itemParam[i] = 0;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0x8F);
        ovl1_D_800bff20.itemType[i] = 0x18;
        ovl1_D_800bff20.itemParam[i] = 1;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0x90);
        ovl1_D_800bff20.itemType[i] = 0x18;
        ovl1_D_800bff20.itemParam[i] = 2;
        i++;
        if (!(arg2 & 8)) {
            ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
            ovl1_D_800bff20.itemType[i] = 0x19;
            i++;
        }
        break;
    case 11:
        ovl1_D_800bff20.title = func_8004d09c(0xF1);
        ovl1_D_800bff20.items[i] = func_8004d09c(0xF2);
        ovl1_D_800bff20.itemType[i] = 1;
        ovl1_D_800bff20.itemParam[i] = 0xC;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xF3);
        ovl1_D_800bff20.itemType[i] = 1;
        ovl1_D_800bff20.itemParam[i] = 0xD;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
        ovl1_D_800bff20.itemType[i] = 0x19;
        i++;
        ovl1_D_800bff20.scale[0] = 0.9f;
        ovl1_D_800bff20.scale[1] = 0.9f;
        ovl1_D_800bff20.scale[2] = 0.9f;
        break;
    case 12:
        ovl1_D_800bff20.title = ovl1_D_80098ba8;
        ovl1_D_800bff20.backPage = 0xB;
        ovl1_D_800bff20.items[i] = "<<<";
        ovl1_D_800bff20.itemType[i] = 0x1C;
        i++;
        ovl1_D_800bff20.items[i] = "MAY THE FORCE BE WITH YOU!!!!";
        ovl1_D_800bff20.itemType[i] = 0x1E;
        i++;
        ovl1_D_800bff20.items[i] = ">>>";
        ovl1_D_800bff20.itemType[i] = 0x1D;
        i++;
        func_80007d2c(ovl1_D_800bff20.items[1], ovl1_D_800be230[ovl1_D_800c162d].name);
        ovl1_D_800bff20.offset[0].x = -0xC8;
        ovl1_D_800bff20.offset[0].y = 0x7D;
        ovl1_D_800bff20.offset[1].y = 0x59;
        ovl1_D_800bff20.offset[2].x = 0xC8;
        ovl1_D_800bff20.offset[2].y = 0x35;
        ovl1_D_800bff20.selected = 2;
        ovl1_D_800bff20.scale[0] = 0.9f;
        ovl1_D_800bff20.scale[1] = 0.9f;
        ovl1_D_800bff20.scale[2] = 0.9f;
        break;
    case 13:
        ovl1_D_800bff20.title = ovl1_D_80098ba8;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xB8);
        ovl1_D_800bff20.itemType[i] = 1;
        ovl1_D_800bff20.itemParam[i] = 0xB;
        i++;
        break;
    case 10:
        ovl1_D_800bff20.backPage = 4;
        sprintf(ovl1_D_800bfec0, "%s %s", func_8004d09c(0xBE), func_8004d09c(0xC1));
        ovl1_D_800bff20.title = ovl1_D_800bfec0;
        ovl1_D_800bff20.baseY = 0x55;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xD2);
        ovl1_D_800bff20.itemType[i] = 0x1B;
        i++;
        ovl1_D_800bff20.items[i] = func_8004d09c(0xD3);
        ovl1_D_800bff20.itemType[i] = 1;
        ovl1_D_800bff20.itemParam[i] = 4;
        i++;
        ovl1_D_800bff20.offset[0].x = -0x66;
        ovl1_D_800bff20.offset[1].x = 0x66;
        ovl1_D_800bff20.offset[0].y = 0;
        ovl1_D_800bff20.offset[1].y = -0x24;
        ovl1_D_800bff20.selected = 1;
        break;
    }

    ovl1_D_800bff20.count = i;
    ovl1_D_800bff20.activeMask = 0;
    for (i = 0; i < ovl1_D_800bff20.count; i++) {
        if (func_8002bca0(ovl1_D_800bff20.items[i]) != 0) {
            ovl1_D_800bff20.activeMask |= 1 << i;
        }
    }
    while (!((ovl1_D_800bff20.activeMask >> ovl1_D_800bff20.selected) & 1) || ovl1_D_800bff20.itemType[ovl1_D_800bff20.selected] == 0) {
        ovl1_D_800bff20.selected++;
    }
    for (i = 0; i < ovl1_D_800bff20.count; i++) {
        if ((ovl1_D_800bff20.activeMask >> i) & 1) {
            ovl1_D_800bff20.offset[i].y += (ovl1_D_800bff20.itemType[i] == 0x19) ? 0x12 : 0;
        }
    }
    ovl1_func_800bba10(&ovl1_D_800bff20, (1 << ovl1_D_800bff20.count) - 1, 1);
    func_80079a70(5, ovl1_D_800bff20.title, 9, ovl1_D_800bff20.titleOffX - 0x100, (s16)(ovl1_D_800bff20.baseY - 0x48) - ovl1_D_800bff20.count * 0x12 + ovl1_D_800bff20.titleOffY);
    func_80079bc8(5, 9, ovl1_D_800bdc6c);
    {
        FontLayer *l = func_800799b0(5, 9);
        ovl1_D_800bff20.titleX = l->x;
        ovl1_D_800bff20.titleY = l->y;
    }
    ovl1_D_800bff20.scrollY = 0.0f;
    func_80079a70(5, ovl1_D_800bff20.items[0], 8, (s16)((f32)ovl1_D_800bff20.offset[0].x + -256.0f), (s16)((f32)(ovl1_D_800bff20.baseY - ovl1_D_800bff20.count * 0x12) + ovl1_D_800bff20.scrollY + (f32)ovl1_D_800bff20.offset[0].y));
    func_800779e4(5, 8, 0);
    func_80079a70(5, ovl1_D_800bff20.title, 10, ovl1_D_800bff20.titleOffX - 0x100, (s16)(ovl1_D_800bff20.baseY - 0x48) - ovl1_D_800bff20.count * 0x12 + ovl1_D_800bff20.titleOffY);
    func_800779e4(5, 10, 0);
    return &ovl1_D_800bff20;
}
