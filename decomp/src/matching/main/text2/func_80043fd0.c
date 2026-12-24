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
    u8 pad0[8];
    u16 unk8;
    u8 padA[0xA];
    u16 flags;
    u8 pad16[0x1A];
    u8 unk30;
    u8 pad31[0x17];
    void *unk48;
    u8 pad4C[8];
    u8 unk54[0xB8 - 0x54];
} ThingB8;

extern void *func_8003d5a4(ThingB8 *);
extern void func_80040be4(ThingB8 *, void *);
extern void func_80040f8c(ThingB8 *, void *);
extern void func_80041388(ThingB8 *, void *);
extern void func_80041e68(ThingB8 *);
extern s32 D_80127990;
extern ThingB8 *D_8012862c;

void func_80043fd0(ThingB8 *arg0) {
    if (arg0->flags & 0x40) {
        arg0->unk48 = func_8003d5a4(arg0);
    } else {
        ThingB8 *p = &D_8012862c[arg0->unk8];
        if (!(p->flags & 0x40) && (p->flags & 3) != 0) {
            if (p->unk30 < 3 && (p->flags & 3) == 3) {
                func_80040be4(p, &D_80127990);
            }
            if (p->unk30 < 2 && (p->flags & 3) == 2) {
                func_80040f8c(p, &D_80127990);
            }
            if (p->unk30 == 0) {
                func_80041388(p, &D_80127990);
            }
            func_80041e68(p);
        }
        arg0->unk48 = p->unk54;
    }
}
