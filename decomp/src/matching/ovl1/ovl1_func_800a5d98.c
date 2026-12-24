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

extern void func_8000227c(void *);

typedef struct {
    u8 pad0[4];
    void *f04;
    void *f08;
    u8 padC[0x9C];
} HuffTbl;

typedef struct {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[0x18];
} JpegComp;

typedef struct {
    u8 pad0[0x30];
    void *f30;
    u8 pad34[0x14];
    u8 f48;
    u8 pad49[7];
    u8 *f50;
    u8 *f54;
    HuffTbl tbl[4];
    u8 pad2F8[0x400];
    JpegComp comps[3];
    void *f77C;
    u8 pad780[0x58];
    void *f7D8;
    void *f7DC;
    void *f7E0;
    void *f7E4;
} JpegDec;

void ovl1_func_800a5d98(JpegDec *arg0) {
    u8 i;

    if (arg0 != NULL) {
        for (i = 0; i < 4; i++) {
            if ((arg0->f48 >> i) & 1) {
                func_8000227c(arg0->tbl[i].f04);
                func_8000227c(arg0->tbl[i].f08);
            }
        }
        for (i = 0; i < 3; i++) {
            if (arg0->comps[i].f10 != NULL) {
                func_8000227c(arg0->comps[i].f10);
            }
        }
        if (arg0->f77C != NULL) {
            func_8000227c(arg0->f77C);
        }
        if (arg0->f50 != NULL) {
            arg0->f50 -= 0x100;
            func_8000227c(arg0->f50);
        }
        if (arg0->f54 != NULL) {
            arg0->f54 -= 0x100;
            func_8000227c(arg0->f54);
        }
        if (arg0->f7D8 != NULL) {
            func_8000227c(arg0->f7D8);
        }
        if (arg0->f7DC != NULL) {
            func_8000227c(arg0->f7DC);
        }
        if (arg0->f7E0 != NULL) {
            func_8000227c(arg0->f7E0);
        }
        if (arg0->f7E4 != NULL) {
            func_8000227c(arg0->f7E4);
        }
        if (arg0->f30 != NULL) {
            func_8000227c(arg0->f30);
        }
    }
    func_8000227c(arg0);
}
