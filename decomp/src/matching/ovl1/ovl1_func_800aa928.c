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
    void *f00;
    u8 pad04[0xC];
} EntryA;

typedef struct {
    void *names[4];
} EntryB;

extern s32 func_80007e08(void *, void *);
extern s32 ovl1_D_80096f70;
extern s32 ovl1_D_80096f78;
extern s32 ovl1_D_80096f80;
extern s32 ovl1_D_80096f88;
extern s32 ovl1_D_80096f98;
extern s32 ovl1_D_80096fa8;
extern s32 ovl1_D_800971b8;
extern s32 ovl1_D_800971c8;
extern s32 ovl1_D_800971d0;
extern s32 ovl1_D_800971e8;
extern s32 ovl1_D_800971f4;
extern s32 ovl1_D_80097208;
extern s32 ovl1_D_80097210;
extern s32 ovl1_D_80097224;
extern s32 ovl1_D_80097230;
extern s32 ovl1_D_80097240;
extern s32 ovl1_D_80097244;
extern s32 ovl1_D_80097258;
extern EntryA ovl1_D_800bdbb8[];
extern EntryB ovl1_D_800bdbf8[];
extern u8 D_80121711;

void ovl1_func_800aa928(u8 arg0) {
    void *a = NULL;
    void *b = NULL;
    u8 i;

    switch (D_80121711) {
    case 0:
        b = &ovl1_D_80096fa8;
        a = &ovl1_D_80096f80;
        break;
    case 1:
        b = &ovl1_D_800971b8;
        a = &ovl1_D_800971c8;
        break;
    case 2:
        b = &ovl1_D_80096f98;
        a = &ovl1_D_80096f78;
        break;
    case 3:
        b = &ovl1_D_80096f88;
        a = &ovl1_D_80096f70;
        break;
    case 4:
        b = &ovl1_D_800971d0;
        a = &ovl1_D_800971e8;
        break;
    case 5:
        b = &ovl1_D_800971f4;
        a = &ovl1_D_80097208;
        break;
    case 6:
        b = &ovl1_D_80097210;
        a = &ovl1_D_80097224;
        break;
    case 7:
        b = &ovl1_D_80097230;
        a = &ovl1_D_80097240;
        break;
    case 8:
        b = &ovl1_D_80097244;
        a = &ovl1_D_80097258;
        break;
    default:
        return;
    }
    ovl1_D_800bdbb8[arg0].f00 = a;
    for (i = 0; i < 4; i++) {
        if (ovl1_D_800bdbf8[arg0].names[i] == NULL) {
            ovl1_D_800bdbf8[arg0].names[i] = b;
            return;
        }
        if (func_80007e08(ovl1_D_800bdbf8[arg0].names[i], b) == 0) {
            break;
        }
    }
}
