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

typedef struct StrList8 {
    char *s[8];
} StrList8;

typedef struct StrList3 {
    char *s[3];
} StrList3;

extern void func_80003724(void);
extern void func_80003b60(void);
extern void func_800097c4(void);
extern void func_80009e3c(void);
extern void func_8000a2a4(void);
extern void func_8000a3a8(void);
extern void func_80011394(void *);
extern void func_8001277c(void);
extern void func_80017e0c(void *);
extern char *func_8004d09c(u32);
extern void func_8006e830(void);
extern u32 func_8006eaa0(s32);
extern u32 ovl1_func_800bd4c4(u8);
extern s32 sprintf(char *, char *, ...);

extern u8 D_80121710;
extern StrList8 ovl1_D_8009a22c;
extern StrList3 ovl1_D_8009a264;
extern char ovl1_D_8009a270[];
extern char ovl1_D_8009a274[];
extern u8 ovl1_D_800be81c[];
extern u8 ovl1_D_800be848[];

u32 ovl1_func_800bcc7c(u8 mode) {
    char *items[32];
    char line[128];
    StrList8 list4;
    StrList3 list5;
    char note[128];
    u32 count = 0;
    u32 sel = 0;
    u32 i;

    list4 = ovl1_D_8009a22c;
    list5 = ovl1_D_8009a264;

    func_80017e0c(ovl1_D_800be848);
    switch (mode) {
    case 1:
        count = 0x12;
        for (i = 0; i <= count; i++) {
            items[i] = func_8004d09c(i);
        }
        break;
    case 2:
        count = 8;
        for (i = 0; i <= count; i++) {
            items[i] = func_8004d09c(i + 0x18);
        }
        break;
    case 3:
        count = 3;
        for (i = 0; i <= count; i++) {
            items[i] = func_8004d09c(i + 0x14);
        }
        sel = ovl1_func_800bd4c4(D_80121710);
        break;
    case 4:
        count = 3;
        for (i = 0; i <= count; i++) {
            items[i] = list4.s[i];
        }
        break;
    case 5:
        count = 2;
        for (i = 0; i <= count; i++) {
            items[i] = list5.s[i];
        }
        break;
    }

    for (;;) {
        func_80003b60();
        func_80003724();
        func_8006e830();
        func_8001277c();
        func_800097c4();

        for (i = 0; i <= count; i++) {
            sprintf(line, ovl1_D_8009a270, items[i]);
            if (i == sel) {
                line[0] = '>';
            }
        }
        if (mode == 3) {
            sprintf(note, ovl1_D_8009a274, func_8004d09c(D_80121710), func_8004d09c(ovl1_func_800bd4c4(D_80121710) + 0x14));
        }

        if (func_8006eaa0(0) & 0x200800) {
            sel = (sel != 0) ? (sel - 1) : count;
        }
        if (func_8006eaa0(0) & 0x100400) {
            sel = (sel != count) ? (sel + 1) : 0;
        }
        if (func_8006eaa0(0) & 0x5000) {
            break;
        }
        func_80011394(ovl1_D_800be81c);
        func_80009e3c();
        func_8000a3a8();
    }

    func_8000a2a4();
    return sel;
}
